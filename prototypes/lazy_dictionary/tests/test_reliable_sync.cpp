#include "elf/reliable_sync.hpp"

#include <cstdlib>
#include <iostream>

using namespace elf::chat;

static void check(bool value, const char* message) {
    if (!value) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}

static DictionaryContext ctx(std::uint64_t generation = 3) {
    return {"session", "namespace", generation, "manifest-digest"};
}

int main() {
    const SyncPolicy policy{100, 3};
    {
        ReliableSyncTracker tracker(ctx(), policy);
        check(tracker.submit(1, {10, 11}, 0), "submit initial request");
        auto first = tracker.poll(0);
        check(first.size() == 1 && first[0].attempt == 1, "initial transmission");
        check(tracker.poll(99).empty(), "no retry before deadline");
        auto retry = tracker.poll(100);
        check(retry.size() == 1 && retry[0].attempt == 2, "retry after timeout");
        EntryOutcome available{10, EntryOutcomeKind::Available, {10, "word", "hello"}};
        EntryOutcome denied{11, EntryOutcomeKind::Unauthorized, {}};
        check(tracker.apply_outcomes(1, ctx(), {available, denied}, true), "apply mixed terminal outcomes");
        auto snapshot = tracker.snapshot();
        check(snapshot.active_requests == 0 && snapshot.terminal_available == 1 &&
              snapshot.terminal_unauthorized == 1, "outcome classes tracked");
    }
    {
        ReliableSyncTracker tracker(ctx(), policy);
        check(tracker.submit(2, {20, 21}, 0), "submit partial request");
        auto first = tracker.poll(0);
        EntryOutcome missing{20, EntryOutcomeKind::Unavailable, {}};
        check(tracker.apply_outcomes(2, ctx(), {missing}, true), "partial outcome accepted");
        check(tracker.snapshot().unresolved_ids == 1, "unanswered ID remains unresolved");
        check(tracker.poll(99).empty(), "partial result respects retry deadline");
        auto second = tracker.poll(100);
        check(second.size() == 1 && second[0].entry_ids.size() == 1 &&
              second[0].entry_ids[0] == 21 && second[0].attempt == 2,
              "retry contains only unresolved IDs");
        (void)first;
    }
    {
        ReliableSyncTracker tracker(ctx(), policy);
        tracker.submit(3, {30}, 0);
        tracker.poll(0);
        tracker.set_online(false, 50);
        check(tracker.poll(10000).empty(), "offline tracker emits no retries");
        tracker.set_online(true, 10000);
        check(tracker.poll(10049).empty(), "offline duration pauses deadline");
        auto resumed = tracker.poll(10050);
        check(resumed.size() == 1 && resumed[0].attempt == 2, "retry resumes after paused deadline");
    }
    {
        ReliableSyncTracker tracker(ctx(), SyncPolicy{10, 2});
        tracker.submit(4, {40, 41}, 0);
        tracker.poll(0);
        tracker.poll(10);
        check(tracker.poll(20).empty(), "exhausted request is not transmitted again");
        auto expired = tracker.take_expired();
        check(expired.size() == 1 && expired[0].unresolved_ids.size() == 2,
              "request expires with unresolved ID list");
        check(tracker.take_expired().empty(), "expiry events are drained once");
    }
    {
        ReliableSyncTracker tracker(ctx(), policy);
        tracker.submit(5, {50}, 0);
        tracker.poll(0);
        EntryOutcome ok{50, EntryOutcomeKind::Available, {50, "word", "ok"}};
        check(!tracker.apply_outcomes(5, ctx(4), {ok}, true), "wrong generation rejected");
        check(!tracker.apply_outcomes(5, ctx(), {ok}, false), "unverified response rejected");
        check(!tracker.apply_outcomes(5, ctx(), {{51, EntryOutcomeKind::Unavailable, {}}}, true),
              "unrequested ID rejected");
        check(tracker.apply_outcomes(5, ctx(), {ok}, true), "valid response accepted after invalid attempts");
    }
    {
        SyncPolicy bounded{100, 2};
        bounded.max_active_requests = 1;
        bounded.max_ids_per_request = 2;
        bounded.max_outcomes_per_response = 1;
        bounded.max_entry_bytes = 32;
        ReliableSyncTracker tracker(ctx(), bounded);
        check(tracker.submit(8, {80}, 0), "first bounded request accepted");
        check(!tracker.submit(9, {80}, 0), "same ID cannot belong to two active requests");
        check(!tracker.submit(10, {81}, 0), "active request quota enforced");
        tracker.poll(0);
        EntryOutcome too_large{80, EntryOutcomeKind::Available, {80, "word", "this payload exceeds thirty-two bytes"}};
        check(!tracker.apply_outcomes(8, ctx(), {too_large}, true), "oversized outcome rejected");
        EntryOutcome ok{80, EntryOutcomeKind::Available, {80, "word", "ok"}};
        check(tracker.apply_outcomes(8, ctx(), {ok}, true), "valid bounded outcome accepted");
    }
    {
        ReliableSyncTracker tracker(ctx(), policy);
        tracker.submit(6, {60}, 0);
        tracker.submit(7, {70}, 0);
        auto sent = tracker.poll(0);
        check(sent.size() == 2, "independent requests can be in flight");
        EntryOutcome later{70, EntryOutcomeKind::Available, {70, "word", "second"}};
        EntryOutcome earlier{60, EntryOutcomeKind::Available, {60, "word", "first"}};
        check(tracker.apply_outcomes(7, ctx(), {later}, true), "out-of-order response B accepted");
        check(tracker.apply_outcomes(6, ctx(), {earlier}, true), "out-of-order response A accepted");
    }
    std::cout << "All reliable sync tests passed.\n";
    return 0;
}
