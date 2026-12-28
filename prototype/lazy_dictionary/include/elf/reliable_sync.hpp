#ifndef ELF_RELIABLE_SYNC_HPP
#define ELF_RELIABLE_SYNC_HPP

#include "elf/lazy_dictionary.hpp"

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace elf::chat {

enum class EntryOutcomeKind { Available, Unavailable, Unauthorized };

struct EntryOutcome {
    EntryId id = 0;
    EntryOutcomeKind kind = EntryOutcomeKind::Unavailable;
    DictionaryEntry entry;
};

struct SyncPolicy {
    std::uint64_t timeout_ms = 5000;
    std::uint32_t max_attempts = 4; // Includes the initial transmission.
    std::size_t max_active_requests = 1024;
    std::size_t max_ids_per_request = 128;
    std::size_t max_outcomes_per_response = 128;
    std::size_t max_entry_bytes = 1024 * 1024;
};

struct SyncTransmission {
    RequestId request_id = 0;
    DictionaryContext context;
    std::vector<EntryId> entry_ids;
    std::uint32_t attempt = 0;
    std::uint64_t deadline_ms = 0;
};

struct ExpiredRequest {
    RequestId request_id = 0;
    std::vector<EntryId> unresolved_ids;
};

struct SyncSnapshot {
    std::size_t active_requests = 0;
    std::size_t unresolved_ids = 0;
    std::size_t terminal_available = 0;
    std::size_t terminal_unavailable = 0;
    std::size_t terminal_unauthorized = 0;
    std::size_t expired_requests = 0;
};

// Deterministic request/retry state machine. The caller supplies monotonic time.
// It does not perform I/O, authentication, persistence, or cryptographic checks.
class ReliableSyncTracker {
public:
    ReliableSyncTracker(DictionaryContext context, SyncPolicy policy = {});

    bool submit(RequestId request_id, const std::vector<EntryId>& ids,
                std::uint64_t now_ms, std::string* error = nullptr);
    std::vector<SyncTransmission> poll(std::uint64_t now_ms);
    bool apply_outcomes(RequestId request_id, const DictionaryContext& response_context,
                        const std::vector<EntryOutcome>& outcomes,
                        bool externally_verified, std::string* error = nullptr);
    void set_online(bool online, std::uint64_t now_ms);

    const std::map<EntryId, EntryOutcome>& terminal_outcomes() const noexcept;
    std::vector<ExpiredRequest> take_expired();
    SyncSnapshot snapshot() const noexcept;

private:
    struct RequestState {
        std::set<EntryId> unresolved;
        std::uint32_t attempts = 0;
        std::uint64_t deadline_ms = 0;
        bool sent = false;
    };

    DictionaryContext context_;
    SyncPolicy policy_;
    bool online_ = true;
    std::uint64_t offline_since_ms_ = 0;
    std::map<RequestId, RequestState> requests_;
    std::map<EntryId, RequestId> active_ids_;
    std::map<EntryId, EntryOutcome> terminal_;
    std::vector<ExpiredRequest> expired_;
};

} // namespace elf::chat

#endif
