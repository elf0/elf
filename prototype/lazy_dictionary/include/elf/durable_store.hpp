#ifndef ELF_DURABLE_STORE_HPP
#define ELF_DURABLE_STORE_HPP

#include "elf/lazy_dictionary.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace elf::chat {

struct DurableRequestState {
    RequestId request_id = 0;
    std::vector<EntryId> unresolved_ids;
    std::uint32_t attempts = 0;
    std::uint64_t remaining_timeout_ms = 0;
};

struct DurableSnapshot {
    DictionaryContext context;
    std::vector<DictionaryEntry> cached_entries;
    std::vector<ChatMessage> pending_messages;
    std::vector<DurableRequestState> active_requests;
};

struct DurableStoreLimits {
    std::size_t max_file_bytes = 64 * 1024 * 1024;
    std::size_t max_entries = 100000;
    std::size_t max_pending_messages = 10000;
    std::size_t max_active_requests = 10000;
    std::size_t max_ids_per_request = 4096;
    std::size_t max_tokens_per_message = 65536;
    std::size_t max_string_bytes = 4 * 1024 * 1024;
};

// Atomic snapshot persistence. The caller must provide authenticated state and
// must replay pending messages through a freshly constructed engine on recovery.
class DurableDictionaryStore {
public:
    explicit DurableDictionaryStore(DurableStoreLimits limits = {});

    bool save_atomic(const std::string& path, const DurableSnapshot& snapshot,
                     std::string* error = nullptr) const;
    bool load(const std::string& path, DurableSnapshot* snapshot,
              std::string* error = nullptr) const;

private:
    DurableStoreLimits limits_;
};

} // namespace elf::chat

#endif
