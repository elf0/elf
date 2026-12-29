#include "elf/lazy_dictionary.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace elf::chat;

static void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

static DictionaryContext context(std::uint64_t generation = 7) {
    return {"session-A", "dict-A", generation, "sha256:manifest-A"};
}

static ChatMessage message(MessageId id, const DictionaryContext& ctx,
                           std::initializer_list<Token> tokens) {
    return {id, ctx, std::vector<Token>(tokens)};
}

int main() {
    {
        EngineLimits limits;
        limits.max_ids_per_request = 2;
        LazyDictionaryEngine engine(context(), limits);
        auto r = engine.receive(message(1, context(), {Token::text("Hi "), Token::reference(10),
                                                       Token::reference(11), Token::reference(10)}));
        check(r.state == MessageState::WaitingForDictionary, "message waits for missing entries");
        check(r.missing_ids.size() == 2, "missing IDs are deduplicated");
        auto requests = engine.take_requests();
        check(requests.size() == 1 && requests[0].entry_ids.size() == 2, "missing IDs are batched");

        DictionaryResponse response{requests[0].request_id, context(),
            {{11, "word", "works"}, {10, "word", "ELF"}}};
        check(engine.apply_verified_response(response, true), "verified response installs");
        auto done = engine.take_completed();
        check(done.size() == 1 && done[0].text == "Hi ELFworksELF", "pending message resolves in order");
        check(engine.pending_messages() == 0, "resolved message leaves pending queue");
    }
    {
        LazyDictionaryEngine engine(context());
        auto r = engine.receive(message(2, context(8), {Token::reference(1)}));
        check(r.state == MessageState::Rejected, "generation mismatch is rejected");
    }
    {
        LazyDictionaryEngine engine(context());
        engine.set_online(false);
        engine.receive(message(3, context(), {Token::reference(42)}));
        check(engine.take_requests().empty(), "offline engine does not emit requests");
        engine.set_online(true);
        auto requests = engine.take_requests();
        check(requests.size() == 1 && requests[0].entry_ids[0] == 42, "queued request resumes online");
    }
    {
        LazyDictionaryEngine engine(context());
        engine.receive(message(4, context(), {Token::reference(5)}));
        auto requests = engine.take_requests();
        DictionaryResponse wrong{requests[0].request_id,
            {"other-session", "dict-A", 7, "sha256:manifest-A"}, {{5, "word", "wrong"}}};
        check(!engine.apply_verified_response(wrong, true), "wrong session response rejected");
        DictionaryResponse unverified{requests[0].request_id, context(), {{5, "word", "nope"}}};
        check(!engine.apply_verified_response(unverified, false), "unverified response rejected");
        DictionaryResponse partial{requests[0].request_id, context(), {}};
        check(!engine.apply_verified_response(partial, true), "partial response rejected atomically");
        check(engine.cached_entries() == 0, "invalid response changes no cache state");
        DictionaryResponse valid{requests[0].request_id, context(), {{5, "word", "valid"}}};
        check(engine.apply_verified_response(valid, true), "valid response accepted after rejected attempts");
        check(engine.apply_verified_response(valid, true), "duplicate completed response is idempotent");
    }
    {
        EngineLimits limits;
        limits.max_cached_entries = 2;
        LazyDictionaryEngine engine(context(), limits);
        engine.receive(message(5, context(), {Token::reference(1)}));
        auto a = engine.take_requests();
        engine.apply_verified_response({a[0].request_id, context(), {{1, "word", "one"}}}, true);
        engine.take_completed();
        engine.receive(message(6, context(), {Token::reference(2)}));
        auto b = engine.take_requests();
        engine.apply_verified_response({b[0].request_id, context(), {{2, "word", "two"}}}, true);
        engine.take_completed();
        engine.receive(message(7, context(), {Token::reference(3)}));
        auto c = engine.take_requests();
        engine.apply_verified_response({c[0].request_id, context(), {{3, "word", "three"}}}, true);
        engine.take_completed();
        check(engine.cached_entries() == 2, "cache respects entry quota");
        check(!engine.lookup(1).has_value(), "least-recently-used entry is evicted");
        check(engine.lookup(3).value_or("") == "three", "new entry remains cached");
    }
    {
        EngineLimits limits;
        limits.max_pending_messages = 1;
        LazyDictionaryEngine engine(context(), limits);
        auto first = engine.receive(message(8, context(), {Token::reference(80)}));
        auto second = engine.receive(message(9, context(), {Token::reference(90)}));
        check(first.state == MessageState::WaitingForDictionary, "first pending message accepted");
        check(second.state == MessageState::ResourceLimit, "pending-message quota enforced");
    }
    {
        EngineLimits limits;
        limits.max_cached_entries = 1;
        LazyDictionaryEngine engine(context(), limits);
        auto waiting = engine.receive(message(70, context(), {Token::reference(701), Token::reference(702)}));
        auto requests = engine.take_requests();
        check(waiting.state == MessageState::WaitingForDictionary, "multi-entry message is queued");
        DictionaryResponse response{requests[0].request_id, context(),
                                     {{701, "word", "alpha"}, {702, "word", "beta"}}};
        check(engine.apply_verified_response(response, true), "response can resolve a message larger than cache capacity");
        auto completed = engine.take_completed();
        check(completed.size() == 1 && completed[0].text == "alphabeta",
              "pending message pins resolved text independently of cache eviction");
        check(engine.cached_entries() == 1, "cache remains within one-entry limit");
    }
    {
        EngineLimits limits;
        limits.max_cached_bytes = 24;
        limits.max_entry_bytes = 24;
        LazyDictionaryEngine engine(context(), limits);
        engine.receive(message(71, context(), {Token::reference(711)}));
        auto requests = engine.take_requests();
        DictionaryResponse oversized{requests[0].request_id, context(), {{711, "word", "this entry is too large"}}};
        check(!engine.apply_verified_response(oversized, true), "oversized entry is rejected");
        check(engine.cached_entries() == 0 && engine.cached_bytes() == 0, "oversized entry changes no cache state");
    }
    {
        EngineLimits limits;
        limits.max_cached_bytes = 40;
        limits.max_entry_bytes = 40;
        LazyDictionaryEngine engine(context(), limits);
        engine.receive(message(72, context(), {Token::reference(721)}));
        auto first = engine.take_requests();
        engine.apply_verified_response({first[0].request_id, context(), {{721, "word", "0123456789"}}}, true);
        engine.take_completed();
        engine.receive(message(73, context(), {Token::reference(722)}));
        auto second = engine.take_requests();
        engine.apply_verified_response({second[0].request_id, context(), {{722, "word", "abcdefghij"}}}, true);
        engine.take_completed();
        check(engine.cached_bytes() <= limits.max_cached_bytes, "cache byte quota is enforced");
        check(!engine.lookup(721).has_value(), "byte pressure evicts least-recently-used entry");
    }
    {
        EngineLimits limits;
        limits.max_ids_per_request = 1;
        LazyDictionaryEngine engine(context(), limits);
        engine.receive(message(74, context(), {Token::reference(741), Token::reference(742)}));
        auto requests = engine.take_requests();
        check(requests.size() == 2, "missing IDs are split across bounded request batches");
        check(requests[0].entry_ids.size() == 1 && requests[1].entry_ids.size() == 1,
              "each request respects the configured ID limit");
    }
    std::cout << "All lazy dictionary tests passed.\n";
    return 0;
}
