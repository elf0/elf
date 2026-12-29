# Lazy Dictionary Engine: Local Prototype Contract

**Document ID:** ELF-CHAT-LAZY-DICTIONARY-ENGINE  
**Version:** 0.1-draft  
**Status:** Engineering prototype contract  
**Normative status:** Experimental; not a wire protocol

## 1. Purpose and scope

This document defines the first executable local engine for the lazy dictionary model in `12-CHAT-LAZY-DICTIONARY-SYNC.md`. It deliberately separates local state management from transport and cryptography. The prototype is intended to test the correctness of partial materialization, missing-entry batching, context isolation, bounded pending work, and cache eviction.

The implementation is under `prototypes/lazy_dictionary/` and uses C++17 with no third-party runtime dependency. It is a standalone prototype; it does not replace the existing C/libuv node prototype and does not define a network wire format.

## 2. Context identity

Every engine instance is pinned to one `DictionaryContext`:

- `session_id`;
- `namespace_id`;
- `generation`;
- `manifest_digest`.

All four fields participate in equality. A message or response with any mismatch is rejected. This prototype intentionally uses a digest string as an opaque identifier; it does not compute or validate a cryptographic digest.

A new generation requires a new engine/context. The prototype never mutates an existing context in place and never falls back to another session or generation when an ID is missing.

## 3. Local API and state transitions

The public API is declared in `include/elf/lazy_dictionary.hpp`.

- `receive(message)` checks context and token-count limits, decodes immediately when possible, or retains the original message in a bounded pending queue.
- `take_requests()` emits queued missing IDs in bounded batches. It emits nothing while offline.
- `apply_verified_response(response, externally_verified, error)` accepts a response only when the caller asserts that an external security layer has authenticated and integrity-verified it, the context matches, the request is outstanding, and the response contains exactly the requested IDs without duplicates.
- `take_completed()` returns messages that became fully decodable after an accepted response.
- `lookup(id)` reads a cached entry and refreshes its LRU position.
- `set_online(false/true)` pauses and resumes request emission without discarding pending messages.

Message states are `Ready`, `WaitingForDictionary`, `Rejected`, and `ResourceLimit`. A waiting message is not exposed as verified plaintext. On completion, tokens are rendered in their original order; dictionary response ordering does not affect message ordering.

## 4. Request semantics

Missing IDs are deduplicated within a message and coalesced in the request queue. Requests are bound to the engine's exact context and have monotonically allocated local request IDs. Each request contains at most `max_ids_per_request` IDs.

The prototype treats a response as all-or-nothing for its request: every requested ID must be present exactly once. Explicit per-entry outcomes such as `not available` or `not authorized` are not yet modeled. This strict behavior prevents a partial response from silently clearing unresolved dependencies.

A completed response ID is idempotent when received again while it remains in the bounded completed-request history. The prototype does not yet implement retry timers, expiry, congestion control, or a durable request journal.

## 5. Cache and resource bounds

`EngineLimits` bounds:

- cached entry count and total cached bytes;
- maximum bytes per entry;
- pending message count;
- estimated pending message bytes;
- IDs per request;
- tokens per message;
- retained completed-request IDs for duplicate-response idempotence.

The cache uses least-recently-used eviction by both entry count and total cached bytes. Each entry is checked against the configured per-entry byte limit and total-cache byte limit before installation. Pending messages retain resolved token text independently of the cache, so an entry may be evicted without making an already partially resolved message undecodable. A pending message retains its original token sequence until it is decoded or the engine is destroyed. Completed plaintext is returned to the caller and is not retained by the engine.

These limits are safety controls for a prototype, not recommended production defaults. Production implementations must also bound response bytes, request count, completed-ID history, CPU cost, and persistence growth.

## 6. Security boundary

`apply_verified_response` is not cryptographic verification. Its boolean argument is a test seam representing a trust decision already made by a future transport/security adapter. A production adapter MUST authenticate the sender and session, verify the response integrity/proof against the accepted manifest/generation, enforce authorization, reject replay or stale request context, and only then call the installation API.

The prototype has no encryption, signatures, key management, canonical serialization, persistent storage, peer discovery, or relay support. Never expose its C++ structs as a wire format or serialize their in-memory layout.

## 7. Build and run

From this directory:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/lazy_dictionary_simulator
```

The tests are deterministic and require only a C++17 compiler and CMake 3.16 or newer.

## 8. Known limitations and next engineering work

This prototype does not yet implement manifest parsing/proofs, delta or snapshot recovery, explicit negative entry results, timeout/retry policy, persistent offline queues, multi-peer storage, a real authenticated transport, or a concurrency model. The next step should add explicit response outcomes and retry/expiry state, then a durable cache abstraction and deterministic fault injection. Wire encoding and cryptographic choices remain separate reviewed work.
