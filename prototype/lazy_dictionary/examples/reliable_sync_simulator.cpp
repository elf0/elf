#include "elf/reliable_sync.hpp"

#include <iostream>

using namespace elf::chat;

int main() {
    DictionaryContext context{"demo-session", "demo-dictionary", 1, "demo-manifest"};
    ReliableSyncTracker tracker(context, SyncPolicy{1000, 3});
    tracker.submit(1, {100, 101, 102}, 0);

    for (std::uint64_t now : {0ULL, 1000ULL}) {
        for (const auto& tx : tracker.poll(now)) {
            std::cout << "request=" << tx.request_id << " attempt=" << tx.attempt << " ids=";
            for (auto id : tx.entry_ids) std::cout << id << ' ';
            std::cout << '\n';
        }
    }

    std::vector<EntryOutcome> outcomes{
        {100, EntryOutcomeKind::Available, {100, "word", "hello"}},
        {101, EntryOutcomeKind::Unavailable, {}},
        {102, EntryOutcomeKind::Unauthorized, {}}
    };
    if (!tracker.apply_outcomes(1, context, outcomes, true)) return 1;
    const auto state = tracker.snapshot();
    std::cout << "terminal: available=" << state.terminal_available
              << " unavailable=" << state.terminal_unavailable
              << " unauthorized=" << state.terminal_unauthorized << '\n';
    return 0;
}
