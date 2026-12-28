#include "elf/reliable_sync.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

namespace elf::chat {

ReliableSyncTracker::ReliableSyncTracker(DictionaryContext context, SyncPolicy policy)
    : context_(std::move(context)), policy_(policy) {
    if (context_.session_id.empty() || context_.namespace_id.empty() || context_.manifest_digest.empty())
        throw std::invalid_argument("dictionary context fields must not be empty");
    if (policy_.timeout_ms == 0 || policy_.max_attempts == 0 ||
        policy_.max_active_requests == 0 || policy_.max_ids_per_request == 0 ||
        policy_.max_outcomes_per_response == 0 || policy_.max_entry_bytes == 0)
        throw std::invalid_argument("all retry and resource limits must be non-zero");
}

bool ReliableSyncTracker::submit(RequestId request_id, const std::vector<EntryId>& ids,
                                 std::uint64_t now_ms, std::string* error) {
    auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (request_id == 0 || ids.empty()) return fail("request ID and entry list must be non-empty");
    if (requests_.count(request_id)) return fail("request ID is already active");
    if (requests_.size() >= policy_.max_active_requests) return fail("active request quota exceeded");
    if (ids.size() > policy_.max_ids_per_request) return fail("request ID count exceeds configured limit");
    RequestState state;
    for (EntryId id : ids) {
        if (terminal_.count(id)) continue;
        if (active_ids_.count(id)) return fail("an entry ID is already assigned to another active request");
        state.unresolved.insert(id);
    }
    if (state.unresolved.empty()) return fail("all submitted IDs already have terminal outcomes");
    state.deadline_ms = now_ms;
    for (EntryId id : state.unresolved) active_ids_[id] = request_id;
    requests_.emplace(request_id, std::move(state));
    return true;
}

std::vector<SyncTransmission> ReliableSyncTracker::poll(std::uint64_t now_ms) {
    std::vector<SyncTransmission> sends;
    if (!online_) return sends;
    for (auto it = requests_.begin(); it != requests_.end();) {
        auto& state = it->second;
        if (state.sent && now_ms < state.deadline_ms) { ++it; continue; }
        if (state.sent && state.attempts >= policy_.max_attempts) {
            ExpiredRequest item;
            item.request_id = it->first;
            item.unresolved_ids.assign(state.unresolved.begin(), state.unresolved.end());
            expired_.push_back(std::move(item));
            for (EntryId id : state.unresolved) active_ids_.erase(id);
            it = requests_.erase(it);
            continue;
        }
        ++state.attempts;
        state.sent = true;
        state.deadline_ms = now_ms > std::numeric_limits<std::uint64_t>::max() - policy_.timeout_ms
            ? std::numeric_limits<std::uint64_t>::max() : now_ms + policy_.timeout_ms;
        SyncTransmission tx;
        tx.request_id = it->first;
        tx.context = context_;
        tx.entry_ids.assign(state.unresolved.begin(), state.unresolved.end());
        tx.attempt = state.attempts;
        tx.deadline_ms = state.deadline_ms;
        sends.push_back(std::move(tx));
        ++it;
    }
    return sends;
}

bool ReliableSyncTracker::apply_outcomes(RequestId request_id, const DictionaryContext& response_context,
                                        const std::vector<EntryOutcome>& outcomes,
                                        bool externally_verified, std::string* error) {
    auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (!externally_verified) return fail("response is not externally authenticated and integrity-verified");
    if (response_context != context_) return fail("response context mismatch");
    auto request = requests_.find(request_id);
    if (request == requests_.end()) return fail("unknown, completed, or expired request ID");
    if (outcomes.empty()) return fail("response contains no outcomes");
    if (outcomes.size() > policy_.max_outcomes_per_response)
        return fail("response outcome count exceeds configured limit");

    std::set<EntryId> seen;
    for (const auto& outcome : outcomes) {
        if (!request->second.unresolved.count(outcome.id)) return fail("outcome ID was not unresolved in this request");
        if (!seen.insert(outcome.id).second) return fail("response contains duplicate outcome IDs");
        if (outcome.kind == EntryOutcomeKind::Available) {
            if (outcome.entry.id != outcome.id || outcome.entry.unit_type.empty())
                return fail("available outcome has an invalid entry payload");
            if (outcome.entry.text.size() > policy_.max_entry_bytes ||
                outcome.entry.unit_type.size() > policy_.max_entry_bytes - outcome.entry.text.size() ||
                sizeof(outcome.entry.id) > policy_.max_entry_bytes - outcome.entry.text.size() - outcome.entry.unit_type.size())
                return fail("available entry exceeds configured byte limit");
        }
    }
    for (const auto& outcome : outcomes) {
        terminal_[outcome.id] = outcome;
        active_ids_.erase(outcome.id);
        request->second.unresolved.erase(outcome.id);
    }
    if (request->second.unresolved.empty()) requests_.erase(request);
    else {
        // Partial results are accepted; unresolved IDs keep the current retry deadline.
        request->second.sent = true;
    }
    return true;
}

void ReliableSyncTracker::set_online(bool online, std::uint64_t now_ms) {
    if (online_ == online) return;
    if (!online) {
        online_ = false;
        offline_since_ms_ = now_ms;
        return;
    }
    const std::uint64_t paused = now_ms >= offline_since_ms_ ? now_ms - offline_since_ms_ : 0;
    for (auto& item : requests_) {
        auto& state = item.second;
        if (state.sent) {
            state.deadline_ms = state.deadline_ms > std::numeric_limits<std::uint64_t>::max() - paused
                ? std::numeric_limits<std::uint64_t>::max() : state.deadline_ms + paused;
        }
    }
    online_ = true;
}

const std::map<EntryId, EntryOutcome>& ReliableSyncTracker::terminal_outcomes() const noexcept { return terminal_; }

std::vector<ExpiredRequest> ReliableSyncTracker::take_expired() {
    std::vector<ExpiredRequest> result;
    result.swap(expired_);
    return result;
}

SyncSnapshot ReliableSyncTracker::snapshot() const noexcept {
    SyncSnapshot s;
    s.active_requests = requests_.size();
    s.expired_requests = expired_.size();
    for (const auto& item : requests_) s.unresolved_ids += item.second.unresolved.size();
    for (const auto& item : terminal_) {
        switch (item.second.kind) {
        case EntryOutcomeKind::Available: ++s.terminal_available; break;
        case EntryOutcomeKind::Unavailable: ++s.terminal_unavailable; break;
        case EntryOutcomeKind::Unauthorized: ++s.terminal_unauthorized; break;
        }
    }
    return s;
}

} // namespace elf::chat
