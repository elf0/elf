#include "elf/lazy_dictionary.hpp"

#include <iostream>

using namespace elf::chat;

int main() {
    const DictionaryContext ctx{"demo-session", "demo-dictionary", 1, "sha256:demo-manifest"};
    LazyDictionaryEngine receiver(ctx);
    ChatMessage incoming{100, ctx, {Token::text("ELF "), Token::reference(17), Token::text(" "), Token::reference(29)}};

    const auto initial = receiver.receive(incoming);
    std::cout << "message state: "
              << (initial.state == MessageState::WaitingForDictionary ? "waiting for dictionary" : "unexpected")
              << '\n';

    for (const auto& request : receiver.take_requests()) {
        std::cout << "request " << request.request_id << " asks for " << request.entry_ids.size() << " entries\n";
        DictionaryResponse response{request.request_id, ctx, {}};
        for (EntryId id : request.entry_ids) {
            if (id == 17) response.entries.push_back({id, "word", "lights"});
            if (id == 29) response.entries.push_back({id, "word", "propagates"});
        }
        // A real transport adapter must authenticate and verify this response first.
        if (!receiver.apply_verified_response(response, true)) {
            std::cerr << "simulated response rejected\n";
            return 1;
        }
    }

    for (const auto& completed : receiver.take_completed())
        std::cout << "decoded message " << completed.id << ": " << completed.text << '\n';
    return 0;
}
