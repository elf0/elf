#include "elf/peer_context.hpp"

#include <algorithm>
#include <cmath>
#include <set>
#include <stdexcept>
#include <utility>

namespace elf::security {

bool Scope::operator<(const Scope& rhs) const noexcept {
    if (kind != rhs.kind) return kind < rhs.kind;
    if (peer_ref != rhs.peer_ref) return peer_ref < rhs.peer_ref;
    return session_id < rhs.session_id;
}

PeerContextStore::PeerContextStore(Limits limits) : limits_(limits) {
    if (!limits_.max_scopes || !limits_.max_observations_per_scope || !limits_.max_id_bytes ||
        !limits_.max_value_bytes || !limits_.max_peer_ref_bytes || !limits_.max_session_id_bytes)
        throw std::invalid_argument("peer-context limits must be non-zero");
}

// 验证作用域形状，避免把 peer-wide 与 session-specific 记录混为一谈。
bool PeerContextStore::valid_scope(const Scope& s) const noexcept {
    if (s.peer_ref.empty() || s.peer_ref.size() > limits_.max_peer_ref_bytes) return false;
    if (s.kind == ScopeKind::Peer) return s.session_id.empty();
    return s.kind == ScopeKind::Session && !s.session_id.empty() &&
           s.session_id.size() <= limits_.max_session_id_bytes;
}

// 添加前执行边界、生命周期、置信度和敏感字段同意检查。
bool PeerContextStore::add(const Scope& scope, const Observation& o, std::string* error) {
    auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (!valid_scope(scope)) return fail("invalid peer/session scope");
    if (o.id.empty() || o.id.size() > limits_.max_id_bytes || o.value.empty() ||
        o.value.size() > limits_.max_value_bytes) return fail("invalid observation ID or value");
    if (o.expires_at <= o.observed_at) return fail("observation expiry must follow observation time");
    if (!std::isfinite(o.confidence) || o.confidence < 0.0 || o.confidence > 1.0)
        return fail("confidence must be finite and within [0,1]");
    if ((o.kind == ObservationKind::CoarseLocation || o.kind == ObservationKind::MacAddress ||
         o.kind == ObservationKind::Style || o.kind == ObservationKind::Habit) &&
        o.consent != ConsentBasis::ExplicitOptIn && o.consent != ConsentBasis::UserEntered)
        return fail("sensitive observation requires explicit consent or user entry");
    if (o.provenance == Provenance::CryptographicallyVerified &&
        o.kind != ObservationKind::DeviceKey)
        return fail("cryptographic verification provenance is only valid for device keys");
    auto it = observations_.find(scope);
    if (it == observations_.end()) {
        if (observations_.size() >= limits_.max_scopes) return fail("scope limit exceeded");
        it = observations_.emplace(scope, std::vector<Observation>{}).first;
    }
    auto& list = it->second;
    if (std::any_of(list.begin(), list.end(), [&](const Observation& x) { return x.id == o.id; }))
        return fail("duplicate observation ID in scope");
    if (list.size() >= limits_.max_observations_per_scope) return fail("observation limit exceeded");
    list.push_back(o);
    return true;
}

bool PeerContextStore::erase_scope(const Scope& scope) noexcept { return observations_.erase(scope) != 0; }

// 过期数据不仅在评估时忽略，也允许调用方主动物理清理。
std::size_t PeerContextStore::expire(std::int64_t now) {
    std::size_t removed = 0;
    for (auto it = observations_.begin(); it != observations_.end();) {
        auto& list = it->second;
        const auto old = list.size();
        list.erase(std::remove_if(list.begin(), list.end(), [&](const Observation& o) {
            return o.expires_at <= now;
        }), list.end());
        removed += old - list.size();
        if (list.empty()) it = observations_.erase(it); else ++it;
    }
    return removed;
}

// 只比较调用方指定作用域内的最新有效基线；未知不等于可疑。
Assessment PeerContextStore::assess(const Scope& scope,
                                    const std::vector<AssessmentInput>& current,
                                    std::int64_t now) const {
    Assessment result;
    if (!valid_scope(scope)) {
        result.severity = Severity::ReviewSuggested;
        result.prompt_lines.push_back("无法评估：对端/会话作用域无效。请先确认会话上下文。");
        return result;
    }
    const auto found = observations_.find(scope);
    if (found == observations_.end()) return result; // Unknown is not suspicious.
    if (current.size() > limits_.max_observations_per_scope) {
        result.severity = Severity::ReviewSuggested;
        result.prompt_lines.push_back("当前上下文项目超过评估上限；已拒绝完整评估，请检查调用方输入边界。");
        return result;
    }

    std::set<ObservationKind> assessed_kinds;
    for (const auto& input : current) {
        if (input.value.empty() || input.value.size() > limits_.max_value_bytes ||
            !assessed_kinds.insert(input.kind).second) continue;
        const Observation* baseline = nullptr;
        for (const auto& candidate : found->second) {
            if (candidate.kind != input.kind || candidate.expires_at <= now) continue;
            // 对设备密钥优先保留密码学验证过的基线，防止后续自述值覆盖可信记录。
            if (input.kind == ObservationKind::DeviceKey &&
                candidate.provenance == Provenance::CryptographicallyVerified) {
                if (!baseline || baseline->provenance != Provenance::CryptographicallyVerified ||
                    candidate.observed_at > baseline->observed_at) baseline = &candidate;
                continue;
            }
            if (!baseline || (baseline->provenance != Provenance::CryptographicallyVerified &&
                              candidate.observed_at > baseline->observed_at)) baseline = &candidate;
        }
        if (!baseline || input.value.empty()) continue;
        if (baseline->value == input.value) continue;

        Deviation d;
        d.kind = input.kind;
        d.baseline_observed_at = baseline->observed_at;
        d.current_observed_at = input.observed_at;
        switch (input.kind) {
        case ObservationKind::DeviceKey:
            d.reason_code = "device_key_changed";
            d.explanation = "设备密钥与此前记录不同；密钥轮换或设备更换也可能造成此情况。";
            d.identity_continuity_mismatch =
                baseline->provenance == Provenance::CryptographicallyVerified &&
                input.provenance == Provenance::CryptographicallyVerified;
            if (d.identity_continuity_mismatch)
                result.requires_step_up = true;
            else
                d.explanation += " 至少一项记录未经过密码学验证，因此只能作为普通上下文偏差。";
            break;
        case ObservationKind::IpEndpoint:
            d.reason_code = "network_endpoint_changed";
            d.explanation = "网络端点发生变化；VPN、代理、移动网络或中继均可能导致此情况。";
            break;
        case ObservationKind::MacAddress:
            d.reason_code = "link_address_changed";
            d.explanation = "本地链路地址发生变化或不可复用；MAC 地址可随机化或伪造。";
            break;
        case ObservationKind::DeviceLabel:
            d.reason_code = "device_label_changed";
            d.explanation = "设备自述标签发生变化；该标签不是密码学身份凭证。";
            break;
        case ObservationKind::CoarseLocation:
            d.reason_code = "coarse_location_changed";
            d.explanation = "粗略位置与此前记录不同；位置估计可能不准确或因旅行而变化。";
            break;
        case ObservationKind::Style:
            d.reason_code = "communication_style_changed";
            d.explanation = "沟通风格与此前摘要不同；语言、翻译、辅助工具或情境变化都可能造成差异。";
            break;
        case ObservationKind::Habit:
            d.reason_code = "interaction_habit_changed";
            d.explanation = "交互习惯与此前摘要不同；单次偏差不能证明身份异常。";
            break;
        }
        result.deviations.push_back(std::move(d));
    }

    const auto hard = std::count_if(result.deviations.begin(), result.deviations.end(),
                                    [](const Deviation& d) { return d.identity_continuity_mismatch; });
    if (hard) result.severity = Severity::StrongReviewSuggested;
    else if (!result.deviations.empty()) result.severity = Severity::ReviewSuggested;

    if (!result.deviations.empty()) {
        result.prompt_lines.push_back("此交互与该对端的部分近期记录不同。差异是验证线索，不代表已确认冒名顶替：");
        for (const auto& d : result.deviations) result.prompt_lines.push_back("- " + d.explanation);
        if (result.requires_step_up)
            result.prompt_lines.push_back("建议：在执行敏感操作前，必须通过此前已验证的独立渠道重新确认设备密钥；不要把密钥变化直接解释为攻击。");
        else
            result.prompt_lines.push_back("建议：在分享敏感信息或批准权限变更前，可通过此前已验证的独立渠道确认。不要仅凭网络、位置或风格差异作出身份结论。");
    }
    return result;
}

std::size_t PeerContextStore::observation_count(const Scope& scope) const noexcept {
    const auto it = observations_.find(scope);
    return it == observations_.end() ? 0 : it->second.size();
}

const char* to_string(ObservationKind kind) noexcept {
    switch (kind) {
    case ObservationKind::IpEndpoint: return "ip_endpoint";
    case ObservationKind::MacAddress: return "mac_address";
    case ObservationKind::DeviceKey: return "device_key";
    case ObservationKind::DeviceLabel: return "device_label";
    case ObservationKind::CoarseLocation: return "coarse_location";
    case ObservationKind::Style: return "style";
    case ObservationKind::Habit: return "habit";
    }
    return "unknown";
}

} // namespace elf::security
