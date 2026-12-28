# Reliable Lazy Synchronization: Retry and Per-Entry Outcomes

**Document ID:** ELF-CHAT-RELIABLE-LAZY-SYNC  
**Version:** 0.1-draft  
**Status:** Experimental engineering contract  
**Normative status:** Local state-machine contract; not a wire protocol

## 1. Purpose

This specification adds bounded request retry, deterministic timeout handling, offline pause/resume, and explicit per-entry outcomes to the lazy dictionary synchronization prototype. It is a control-plane state machine. It does not send packets, persist state, authenticate peers, or define serialization.

## 2. Per-entry outcomes

Each requested entry may reach one terminal outcome:

- `Available`: an entry payload is present and its ID matches the outcome ID.
- `Unavailable`: the responder explicitly reports that the entry is not available.
- `Unauthorized`: the responder explicitly reports that the requester is not permitted to obtain it.

An omitted ID is not a negative answer. It remains unresolved and eligible for retry. Outcomes are accepted only for IDs currently unresolved in the named request. Duplicate and unrequested IDs reject the whole outcome batch before state mutation. The response context must exactly match session, namespace, generation, and manifest digest.

The engine stores terminal outcomes as distinct states. It must not silently turn `Unavailable` or `Unauthorized` into an empty string, a literal token, or a guessed dictionary value.

## 3. Retry state machine

`ReliableSyncTracker` is driven by caller-supplied monotonic milliseconds. The initial transmission counts as attempt 1. After each transmission, its deadline is `now + timeout_ms`. At or after the deadline, `poll(now)` emits another transmission if attempts remain. Once the configured maximum has been transmitted and its final deadline passes, the request expires and returns its unresolved ID list.

Retry policy is fixed per tracker instance in this prototype:

- `timeout_ms` must be non-zero.
- `max_attempts` must be non-zero and includes the first transmission.
- Active request count, IDs per request, outcomes per response, and bytes per entry are bounded.
- Backoff, jitter, congestion control, and adaptive peer scoring are not implemented.

A retry reuses the same local request ID and includes only IDs that remain unresolved. Request IDs are local correlation identifiers, not globally unique identities or cryptographic nonces.

## 4. Partial responses

A response may contain a non-empty subset of the requested unresolved IDs. Valid outcomes become terminal immediately. Unanswered IDs remain associated with the request and retain its current deadline. At retry time, only unresolved IDs are retransmitted. This supports partial responders without treating omissions as success or permanent failure.

An ID may belong to at most one active request in a tracker. This prevents duplicate concurrent retrieval work and ambiguous outcome ownership. After a request expires, its unresolved IDs are released and may be submitted again under a new request ID.

## 5. Offline behavior

While offline, `poll` emits no transmissions and does not advance attempts. On reconnect, the tracker shifts active deadlines by the elapsed offline interval. Thus time spent offline does not consume the retry budget. The caller must supply a monotonic clock and must not move it backwards; defensive handling treats a backwards reconnect timestamp as zero paused duration.

## 6. Deterministic fault injection

The test suite exercises dropped responses (timeout then retry), partial outcomes, mixed available/unavailable/unauthorized results, out-of-order responses for independent requests, offline pauses, wrong-generation responses, unverified responses, duplicate/unrequested outcomes, and exhaustion/expiry. Tests call `poll` with explicit timestamps; no sleeping or wall-clock dependency is required.

## 7. Security and integration boundary

`externally_verified` remains a test seam. The caller must authenticate the responder, bind it to the intended session and authorization policy, verify integrity and manifest membership/proofs, and apply replay protection before passing `true`. The tracker itself performs structural and state validation only. It does not verify signatures, hashes, Merkle proofs, authorization credentials, or transport security.

The component is not thread-safe. A production adapter must serialize access or add a reviewed concurrency model. No in-memory C++ structure is a wire format. Durable journals, crash recovery, response-size quotas, exponential backoff, and real transport remain future work.
