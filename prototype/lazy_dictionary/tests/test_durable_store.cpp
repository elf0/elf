#include "elf/durable_store.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace elf::chat;
static void check(bool ok, const char* message) { if (!ok) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); } }
int main() {
    const std::string path = "/tmp/elf-durable-store-test.snapshot";
    const DictionaryContext ctx{"session-test", "dict-test", 9, "sha256:test-manifest"};
    DurableSnapshot source;
    source.context = ctx;
    source.cached_entries = {{10, "word", "hello"}, {11, "phrase", "world"}};
    source.pending_messages = {{77, ctx, {Token::text("pending "), Token::reference(12)}}};
    source.active_requests = {{501, {12, 13}, 2, 1750}};
    DurableDictionaryStore store;
    std::string error;
    check(store.save_atomic(path, source, &error), "snapshot saved atomically");
    DurableSnapshot recovered;
    check(store.load(path, &recovered, &error), "snapshot loaded");
    check(recovered.context == ctx, "dictionary context survives recovery");
    check(recovered.cached_entries.size() == 2 && recovered.cached_entries[1].text == "world", "cache entries survive recovery");
    check(recovered.pending_messages.size() == 1 && recovered.pending_messages[0].tokens.size() == 2, "pending message survives recovery");
    check(recovered.pending_messages[0].tokens[1].entry_id == 12, "pending dictionary reference survives recovery");
    check(recovered.active_requests.size() == 1 && recovered.active_requests[0].attempts == 2, "active request state survives recovery");
    check(recovered.active_requests[0].remaining_timeout_ms == 1750 && recovered.active_requests[0].unresolved_ids.size() == 2, "request deadline and unresolved IDs survive recovery");

    { std::fstream f(path, std::ios::binary | std::ios::in | std::ios::out); f.seekp(20); char c = 'X'; f.write(&c, 1); }
    DurableSnapshot untouched; untouched.context = {"sentinel", "sentinel", 1, "sentinel"};
    check(!store.load(path, &untouched, &error), "corrupt snapshot rejected");
    check(untouched.context.session_id == "sentinel", "failed load does not partially mutate output");
    std::remove(path.c_str());

    DurableStoreLimits small; small.max_file_bytes = 32;
    DurableDictionaryStore limited(small);
    check(!limited.save_atomic(path, source, &error), "oversized snapshot rejected before write");
    std::cout << "All durable store tests passed.\n";
}
