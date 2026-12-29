#ifndef ELF_LAZY_DICTIONARY_HPP
#define ELF_LAZY_DICTIONARY_HPP

#include <cstddef>
#include <cstdint>
#include <deque>
#include <list>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace elf::chat {

using EntryId = std::uint64_t;
using MessageId = std::uint64_t;
using RequestId = std::uint64_t;

struct DictionaryContext {
    std::string session_id;
    std::string namespace_id;
    std::uint64_t generation = 0;
    std::string manifest_digest;

    bool operator==(const DictionaryContext& other) const noexcept;
    bool operator!=(const DictionaryContext& other) const noexcept { return !(*this == other); }
};

struct DictionaryEntry {
    EntryId id = 0;
    std::string unit_type;
    std::string text;
};

struct Token {
    enum class Kind { DictionaryReference, Literal };
    Kind kind = Kind::Literal;
    EntryId entry_id = 0;
    std::string literal;

    static Token reference(EntryId id);
    static Token text(std::string value);
};

struct ChatMessage {
    MessageId id = 0;
    DictionaryContext context;
    std::vector<Token> tokens;
};

enum class MessageState { Ready, WaitingForDictionary, Rejected, ResourceLimit };

struct MessageResult {
    MessageId id = 0;
    MessageState state = MessageState::Rejected;
    std::string text;
    std::vector<EntryId> missing_ids;
    std::string error;
};

struct DictionaryRequest {
    RequestId request_id = 0;
    DictionaryContext context;
    std::vector<EntryId> entry_ids;
};

struct DictionaryResponse {
    RequestId request_id = 0;
    DictionaryContext context;
    std::vector<DictionaryEntry> entries;
};

struct EngineLimits {
    std::size_t max_cached_entries = 4096;
    std::size_t max_cached_bytes = 16 * 1024 * 1024;
    std::size_t max_entry_bytes = 1024 * 1024;
    std::size_t max_pending_messages = 256;
    std::size_t max_pending_bytes = 4 * 1024 * 1024;
    std::size_t max_ids_per_request = 128;
    std::size_t max_tokens_per_message = 65536;
    std::size_t max_completed_request_ids = 4096;
};

class LazyDictionaryEngine {
public:
    explicit LazyDictionaryEngine(DictionaryContext context, EngineLimits limits = {});

    // The caller must authenticate and verify entries before passing true.
    MessageResult receive(const ChatMessage& message);
    std::vector<DictionaryRequest> take_requests(std::size_t max_requests = 64);
    std::vector<MessageResult> take_completed();
    bool apply_verified_response(const DictionaryResponse& response,
                                 bool externally_verified,
                                 std::string* error = nullptr);
    void set_online(bool online) noexcept;

    std::optional<std::string> lookup(EntryId id);
    std::size_t cached_entries() const noexcept;
    std::size_t cached_bytes() const noexcept;
    std::size_t pending_messages() const noexcept;
    std::size_t pending_bytes() const noexcept;
    const DictionaryContext& context() const noexcept;

private:
    struct CacheItem { DictionaryEntry entry; std::list<EntryId>::iterator lru; std::size_t bytes = 0; };
    struct PendingMessage { ChatMessage message; std::vector<std::optional<std::string>> resolved; std::size_t bytes = 0; };

    void queue_missing(const std::vector<EntryId>& ids);
    void install(const DictionaryEntry& entry);
    void evict_if_needed();
    std::size_t estimate_message_bytes(const ChatMessage& message) const noexcept;

    DictionaryContext context_;
    EngineLimits limits_;
    bool online_ = true;
    bool request_ids_exhausted_ = false;
    RequestId next_request_id_ = 1;
    std::map<EntryId, CacheItem> cache_;
    std::list<EntryId> lru_;
    std::map<MessageId, PendingMessage> pending_;
    std::map<RequestId, std::set<EntryId>> outstanding_;
    std::set<EntryId> requested_ids_;
    std::set<RequestId> completed_requests_;
    std::set<EntryId> queued_ids_;
    std::deque<EntryId> request_queue_;
    std::vector<MessageResult> completed_messages_;
    std::size_t pending_bytes_ = 0;
    std::size_t cache_bytes_ = 0;
};

} // namespace elf::chat

#endif
