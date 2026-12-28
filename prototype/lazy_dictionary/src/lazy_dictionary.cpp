#include "elf/lazy_dictionary.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace elf::chat {

bool DictionaryContext::operator==(const DictionaryContext& other) const noexcept {
    return session_id == other.session_id && namespace_id == other.namespace_id &&
           generation == other.generation && manifest_digest == other.manifest_digest;
}

Token Token::reference(EntryId id) {
    Token token;
    token.kind = Kind::DictionaryReference;
    token.entry_id = id;
    return token;
}

Token Token::text(std::string value) {
    Token token;
    token.kind = Kind::Literal;
    token.literal = std::move(value);
    return token;
}

LazyDictionaryEngine::LazyDictionaryEngine(DictionaryContext context, EngineLimits limits)
    : context_(std::move(context)), limits_(limits) {
    if (context_.session_id.empty() || context_.namespace_id.empty() ||
        context_.manifest_digest.empty()) {
        throw std::invalid_argument("dictionary context fields must not be empty");
    }
    if (limits_.max_cached_entries == 0 || limits_.max_cached_bytes == 0 ||
        limits_.max_entry_bytes == 0 || limits_.max_pending_messages == 0 ||
        limits_.max_pending_bytes == 0 || limits_.max_ids_per_request == 0 ||
        limits_.max_tokens_per_message == 0 || limits_.max_completed_request_ids == 0) {
        throw std::invalid_argument("all engine limits must be non-zero");
    }
}

std::size_t LazyDictionaryEngine::estimate_message_bytes(const ChatMessage& message) const noexcept {
    std::size_t bytes = sizeof(message.id);
    for (const auto& token : message.tokens) {
        const std::size_t add = token.kind == Token::Kind::Literal
            ? token.literal.size() : sizeof(token.entry_id);
        if (bytes > std::numeric_limits<std::size_t>::max() - add) return std::numeric_limits<std::size_t>::max();
        bytes += add;
    }
    return bytes;
}

void LazyDictionaryEngine::queue_missing(const std::vector<EntryId>& ids) {
    for (EntryId id : ids) {
        if (cache_.find(id) == cache_.end() && queued_ids_.insert(id).second) request_queue_.push_back(id);
    }
}

MessageResult LazyDictionaryEngine::receive(const ChatMessage& message) {
    MessageResult result;
    result.id = message.id;
    if (message.context != context_) {
        result.state = MessageState::Rejected;
        result.error = "message dictionary context does not match this engine";
        return result;
    }
    if (message.tokens.size() > limits_.max_tokens_per_message) {
        result.state = MessageState::ResourceLimit;
        result.error = "message token count exceeds configured limit";
        return result;
    }
    if (pending_.find(message.id) != pending_.end()) {
        result.state = MessageState::WaitingForDictionary;
        result.error = "duplicate pending message id";
        return result;
    }

    std::vector<EntryId> missing;
    std::vector<std::optional<std::string>> resolved(message.tokens.size());
    std::size_t extra_bytes = 0;
    for (std::size_t i = 0; i < message.tokens.size(); ++i) {
        const auto& token = message.tokens[i];
        if (token.kind == Token::Kind::Literal) continue;
        auto it = cache_.find(token.entry_id);
        if (it == cache_.end()) {
            missing.push_back(token.entry_id);
            continue;
        }
        lru_.erase(it->second.lru);
        lru_.push_front(token.entry_id);
        it->second.lru = lru_.begin();
        resolved[i] = it->second.entry.text;
        if (resolved[i]->size() > std::numeric_limits<std::size_t>::max() - extra_bytes) {
            result.state = MessageState::ResourceLimit;
            result.error = "pending-message size overflow";
            return result;
        }
        extra_bytes += resolved[i]->size();
    }
    std::sort(missing.begin(), missing.end());
    missing.erase(std::unique(missing.begin(), missing.end()), missing.end());
    if (missing.empty()) {
        for (std::size_t i = 0; i < message.tokens.size(); ++i)
            result.text += message.tokens[i].kind == Token::Kind::Literal ? message.tokens[i].literal : *resolved[i];
        result.state = MessageState::Ready;
        return result;
    }

    const std::size_t base_bytes = estimate_message_bytes(message);
    if (extra_bytes > std::numeric_limits<std::size_t>::max() - base_bytes) {
        result.state = MessageState::ResourceLimit;
        result.error = "pending-message size overflow";
        return result;
    }
    const std::size_t bytes = base_bytes + extra_bytes;
    if (pending_.size() >= limits_.max_pending_messages || bytes > limits_.max_pending_bytes - pending_bytes_) {
        result.state = MessageState::ResourceLimit;
        result.error = "pending-message quota exceeded";
        return result;
    }
    pending_.emplace(message.id, PendingMessage{message, std::move(resolved), bytes});
    pending_bytes_ += bytes;
    result.state = MessageState::WaitingForDictionary;
    result.missing_ids = missing;
    queue_missing(missing);
    return result;
}

std::vector<DictionaryRequest> LazyDictionaryEngine::take_requests(std::size_t max_requests) {
    std::vector<DictionaryRequest> result;
    if (!online_ || max_requests == 0) return result;
    while (!request_queue_.empty() && result.size() < max_requests) {
        DictionaryRequest request;
        if (request_ids_exhausted_) break;
        request.request_id = next_request_id_;
        if (next_request_id_ == std::numeric_limits<RequestId>::max()) request_ids_exhausted_ = true;
        else ++next_request_id_;
        request.context = context_;
        while (!request_queue_.empty() && request.entry_ids.size() < limits_.max_ids_per_request) {
            const EntryId id = request_queue_.front();
            request_queue_.pop_front();
            queued_ids_.erase(id);
            if (cache_.find(id) == cache_.end() && requested_ids_.insert(id).second)
                request.entry_ids.push_back(id);
        }
        if (!request.entry_ids.empty()) {
            outstanding_[request.request_id] = std::set<EntryId>(request.entry_ids.begin(), request.entry_ids.end());
            result.push_back(std::move(request));
        }
    }
    return result;
}

void LazyDictionaryEngine::install(const DictionaryEntry& entry) {
    auto existing = cache_.find(entry.id);
    if (existing != cache_.end()) {
        lru_.erase(existing->second.lru);
        cache_bytes_ -= existing->second.bytes;
        cache_.erase(existing);
    }
    const std::size_t bytes = entry.text.size() + entry.unit_type.size() + sizeof(entry.id);
    lru_.push_front(entry.id);
    cache_.emplace(entry.id, CacheItem{entry, lru_.begin(), bytes});
    cache_bytes_ += bytes;
    evict_if_needed();
}

void LazyDictionaryEngine::evict_if_needed() {
    while ((cache_.size() > limits_.max_cached_entries || cache_bytes_ > limits_.max_cached_bytes) && !lru_.empty()) {
        const EntryId victim = lru_.back();
        lru_.pop_back();
        auto it = cache_.find(victim);
        if (it != cache_.end()) {
            cache_bytes_ -= it->second.bytes;
            cache_.erase(it);
        }
    }
}

std::vector<MessageResult> LazyDictionaryEngine::take_completed() {
    std::vector<MessageResult> result;
    result.swap(completed_messages_);
    return result;
}

bool LazyDictionaryEngine::apply_verified_response(const DictionaryResponse& response,
                                                    bool externally_verified,
                                                    std::string* error) {
    auto fail = [&](const std::string& reason) {
        if (error) *error = reason;
        return false;
    };
    if (!externally_verified) return fail("response has not been authenticated and integrity-verified by the security layer");
    if (response.context != context_) return fail("response dictionary context mismatch");
    if (completed_requests_.count(response.request_id)) return true;
    auto request = outstanding_.find(response.request_id);
    if (request == outstanding_.end()) return fail("unknown or expired request id");

    std::set<EntryId> seen;
    for (const auto& entry : response.entries) {
        if (!request->second.count(entry.id)) return fail("response contains an entry that was not requested");
        if (!seen.insert(entry.id).second) return fail("response contains duplicate entry ids");
        if (entry.unit_type.empty()) return fail("entry unit type must not be empty");
        if (entry.text.size() + entry.unit_type.size() + sizeof(entry.id) > limits_.max_entry_bytes ||
            entry.text.size() + entry.unit_type.size() + sizeof(entry.id) > limits_.max_cached_bytes)
            return fail("entry exceeds configured byte limit");
    }

    if (seen != request->second) return fail("response is incomplete; each requested id needs an explicit result");

    std::size_t additional_pending_bytes = 0;
    for (const auto& item : pending_) {
        const auto& pending = item.second;
        for (std::size_t i = 0; i < pending.message.tokens.size(); ++i) {
            const auto& token = pending.message.tokens[i];
            if (token.kind != Token::Kind::DictionaryReference || pending.resolved[i]) continue;
            auto entry = std::find_if(response.entries.begin(), response.entries.end(),
                                      [&](const DictionaryEntry& value) { return value.id == token.entry_id; });
            if (entry != response.entries.end()) {
                if (entry->text.size() > std::numeric_limits<std::size_t>::max() - additional_pending_bytes)
                    return fail("pending-message size overflow");
                additional_pending_bytes += entry->text.size();
            }
        }
    }
    if (additional_pending_bytes > limits_.max_pending_bytes - pending_bytes_)
        return fail("resolving pending messages would exceed the pending-byte quota");

    for (const auto& entry : response.entries) {
        install(entry);
        requested_ids_.erase(entry.id);
    }
    for (EntryId id : request->second) requested_ids_.erase(id);
    outstanding_.erase(request);
    completed_requests_.insert(response.request_id);
    while (completed_requests_.size() > limits_.max_completed_request_ids)
        completed_requests_.erase(completed_requests_.begin());

    for (auto it = pending_.begin(); it != pending_.end();) {
        auto& pending = it->second;
        for (std::size_t i = 0; i < pending.message.tokens.size(); ++i) {
            const auto& token = pending.message.tokens[i];
            if (token.kind != Token::Kind::DictionaryReference || pending.resolved[i]) continue;
            auto entry = std::find_if(response.entries.begin(), response.entries.end(),
                                      [&](const DictionaryEntry& value) { return value.id == token.entry_id; });
            if (entry != response.entries.end()) {
                pending.resolved[i] = entry->text;
                pending.bytes += entry->text.size();
                pending_bytes_ += entry->text.size();
            }
        }
        bool complete = true;
        std::vector<EntryId> missing;
        for (std::size_t i = 0; i < pending.message.tokens.size(); ++i) {
            const auto& token = pending.message.tokens[i];
            if (token.kind == Token::Kind::DictionaryReference && !pending.resolved[i]) {
                complete = false;
                missing.push_back(token.entry_id);
            }
        }
        if (complete) {
            MessageResult completed;
            completed.id = it->first;
            completed.state = MessageState::Ready;
            for (std::size_t i = 0; i < pending.message.tokens.size(); ++i) {
                const auto& token = pending.message.tokens[i];
                completed.text += token.kind == Token::Kind::Literal ? token.literal : *pending.resolved[i];
            }
            completed_messages_.push_back(std::move(completed));
            pending_bytes_ -= pending.bytes;
            it = pending_.erase(it);
        } else {
            queue_missing(missing);
            ++it;
        }
    }
    return true;
}

void LazyDictionaryEngine::set_online(bool online) noexcept { online_ = online; }

std::optional<std::string> LazyDictionaryEngine::lookup(EntryId id) {
    auto it = cache_.find(id);
    if (it == cache_.end()) return std::nullopt;
    lru_.erase(it->second.lru);
    lru_.push_front(id);
    it->second.lru = lru_.begin();
    return it->second.entry.text;
}

std::size_t LazyDictionaryEngine::cached_entries() const noexcept { return cache_.size(); }
std::size_t LazyDictionaryEngine::cached_bytes() const noexcept { return cache_bytes_; }
std::size_t LazyDictionaryEngine::pending_messages() const noexcept { return pending_.size(); }
std::size_t LazyDictionaryEngine::pending_bytes() const noexcept { return pending_bytes_; }
const DictionaryContext& LazyDictionaryEngine::context() const noexcept { return context_; }

} // namespace elf::chat
