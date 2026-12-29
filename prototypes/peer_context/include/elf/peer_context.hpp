#ifndef ELF_PEER_CONTEXT_HPP
#define ELF_PEER_CONTEXT_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace elf::security {

// 对端级档案与会话级档案必须使用不同作用域，禁止隐式混合。
enum class ScopeKind { Peer, Session };
enum class ObservationKind { IpEndpoint, MacAddress, DeviceKey, DeviceLabel, CoarseLocation, Style, Habit };
// 最后一项只能由已完成真实密码学验证的调用方设置，不能信任对端自述。
enum class Provenance { Observed, PeerAsserted, LocallyEntered, Inferred, CryptographicallyVerified };
enum class ConsentBasis { NotRequired, ExplicitOptIn, UserEntered };
enum class Severity { Informational, ReviewSuggested, StrongReviewSuggested };

struct Scope {
    ScopeKind kind = ScopeKind::Peer;
    std::string peer_ref;
    std::string session_id; // Must be empty for Peer scope and non-empty for Session scope.
    bool operator<(const Scope& rhs) const noexcept;
};

// 每条观测独立记录来源、同意依据和生命周期；置信度不是身份概率。
struct Observation {
    std::string id;
    ObservationKind kind = ObservationKind::IpEndpoint;
    std::string value;
    Provenance provenance = Provenance::Observed;
    ConsentBasis consent = ConsentBasis::NotRequired;
    std::int64_t observed_at = 0; // Unix seconds; supplied by caller.
    std::int64_t expires_at = 0;  // Unix seconds; must be greater than observed_at.
    double confidence = 0.0;     // 0..1; descriptive only, not an identity probability.
};

struct AssessmentInput {
    ObservationKind kind = ObservationKind::IpEndpoint;
    std::string value;
    Provenance provenance = Provenance::Observed;
    std::int64_t observed_at = 0;
};

struct Deviation {
    ObservationKind kind = ObservationKind::IpEndpoint;
    std::string reason_code;
    std::string explanation;
    bool identity_continuity_mismatch = false;
    std::int64_t baseline_observed_at = 0;
    std::int64_t current_observed_at = 0;
};

struct Assessment {
    Severity severity = Severity::Informational;
    std::vector<Deviation> deviations;
    std::vector<std::string> prompt_lines;
    bool requires_step_up = false; // Only hard cryptographic failures may set this.
};

struct Limits {
    std::size_t max_scopes = 10000;
    std::size_t max_observations_per_scope = 256;
    std::size_t max_id_bytes = 128;
    std::size_t max_value_bytes = 2048;
    std::size_t max_peer_ref_bytes = 256;
    std::size_t max_session_id_bytes = 256;
};

// 本地内存上下文引擎。持久化/加密和 PAKE 特意放在
// 类外；调用方不得在没有认证加密的情况下序列化这些数据。
class PeerContextStore {
public:
    explicit PeerContextStore(Limits limits = {});

    bool add(const Scope& scope, const Observation& observation, std::string* error = nullptr);
    bool erase_scope(const Scope& scope) noexcept;
    std::size_t expire(std::int64_t now);
    Assessment assess(const Scope& scope, const std::vector<AssessmentInput>& current,
                      std::int64_t now) const;
    std::size_t observation_count(const Scope& scope) const noexcept;

private:
    bool valid_scope(const Scope& scope) const noexcept;
    Limits limits_;
    std::map<Scope, std::vector<Observation>> observations_;
};

const char* to_string(ObservationKind kind) noexcept;

} // namespace elf::security
#endif
