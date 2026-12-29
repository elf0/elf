# Lazy Dictionary Engine: Deterministic Test Plan

**Document ID:** ELF-CHAT-LAZY-DICTIONARY-TEST-PLAN  
**Version:** 0.1-draft  
**Status:** Engineering test plan  
**Normative status:** Experimental

## 1. Purpose

This plan defines deterministic tests for the local prototype in `prototypes/lazy_dictionary/`. It tests local state correctness only. It does not claim interoperability, network reliability, or cryptographic security.

## 2. Required scenarios

| ID | Scenario | Expected result |
|---|---|---|
| LDE-001 | Message references entries already cached | Immediate `Ready` result; no request |
| LDE-002 | Message contains repeated missing ID | One missing ID in the request set |
| LDE-003 | Several IDs are missing | IDs are split into batches no larger than the configured maximum |
| LDE-004 | Response arrives in a different order than message references | Decoded text follows original message token order |
| LDE-005 | Same completed response is delivered twice | Second delivery is idempotent |
| LDE-006 | Response uses another session, namespace, generation, or digest | Response rejected; cache unchanged |
| LDE-007 | Caller has not verified the response | Response rejected; cache unchanged |
| LDE-008 | Response omits a requested ID or repeats an ID | Entire response rejected atomically |
| LDE-009 | Message context uses another generation | Message rejected; no fallback lookup |
| LDE-010 | Engine goes offline with unresolved IDs | Pending message remains; no request emitted |
| LDE-011 | Engine returns online | Previously queued request becomes emit-able |
| LDE-012 | Cache exceeds entry-count limit | Least-recently-used entry is evicted |
| LDE-013 | Pending-message count or token count exceeds limit | Message receives `ResourceLimit` |
| LDE-014 | Pending message becomes fully resolvable | It is returned once through `take_completed()` |
| LDE-015 | One response exceeds the local cache entry-count capacity | Pending message still resolves; cache remains bounded |
| LDE-016 | Entry exceeds configured byte limit | Response rejected atomically; cache unchanged |

## 3. Fault-injection extensions

A future deterministic simulator SHOULD inject:

- request and response loss;
- response duplication and reordering;
- delayed response after request expiry;
- generation changes while messages are queued;
- peer disconnect and reconnect;
- malformed IDs, oversized entry text, and integer-boundary values;
- cache eviction while other messages still depend on the same entry;
- storage interruption during cache commit.

The simulator must use a fixed seed or a scripted event sequence. A test must not depend on wall-clock timing or nondeterministic thread scheduling.

## 4. Security tests outside this prototype

A future security adapter requires independent tests for sender authentication, manifest membership proofs, authorization, replay protection, session binding, canonical parsing, denial-of-service limits, and end-to-end confidentiality. Passing the local engine tests MUST NOT be described as passing these security tests.

## 5. Current automated coverage

The CMake test target currently covers missing-ID deduplication, request batching, message-order decoding, generation mismatch, offline/online request behavior, response context mismatch, unverified and incomplete response rejection, duplicate response idempotence, LRU eviction, pending-message quotas, resolution across cache eviction, and oversized-entry rejection.
