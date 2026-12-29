# Lazy Dictionary Synchronization for Chat

**Document ID:** ELF-CHAT-LAZY-DICTIONARY-SYNC  
**Version:** 0.1-draft  
**Status:** Working proposal for public review  
**Normative status:** Not yet accepted

## 1. Purpose

Chat dictionaries may contain large frequency-based resources and may evolve independently for each peer and session. Synchronizing every entry at session creation or whenever a participant joins wastes bandwidth, storage, battery, and time; it can also disclose vocabulary that is never used. ELF chat therefore SHOULD use **lazy dictionary synchronization**: transfer and install only the dictionary metadata and entries needed to process actual messages, while retaining a verifiable path to fetch more when needed.

Lazy synchronization is an availability and efficiency strategy. It MUST NOT weaken authentication, confidentiality, integrity, dictionary isolation, or message correctness. It MUST NOT cause a receiver to guess the meaning of an unknown ID.

This document extends `10-CHAT-DYNAMIC-DICTIONARIES.md` and `11-CHAT-ENCRYPTED-ID-SEQUENCES.md`. It defines behavior, not a final wire format or cryptographic suite.

## 2. Core model: logical dictionary versus materialized subset

A session dictionary is a logical, versioned mapping identified by its session scope, namespace, generation (or immutable manifest digest), and entry-ID namespace. An endpoint need not store the entire mapping locally.

Distinguish:

- **Logical dictionary:** the complete accepted mapping for a particular session generation.
- **Dictionary manifest:** authenticated metadata describing the generation, parent/delta relationship, profiles, and integrity commitments. It need not contain every surface form.
- **Materialized subset:** entries and metadata currently cached by one endpoint.
- **Referenced subset:** entries actually referenced by a message or a bounded group of messages.
- **Dictionary delta:** an authenticated change from one generation to another.
- **Dictionary snapshot:** a verifiable representation sufficient to reconstruct a defined generation, or a defined portion where the profile supports partial proofs.

Two participants may have different materialized subsets while sharing the same logical session dictionary. Local cache completeness MUST NOT be confused with dictionary-generation agreement.

## 3. Synchronization principles

1. **Metadata first, entries on demand.** Exchange the minimum authenticated context required to identify the session dictionary and interpret requests. Do not eagerly transfer all entries.
2. **Demand-driven transfer.** Fetch an entry when a message actually references it, or when the user explicitly requests prefetching.
3. **Batching.** Combine missing-entry requests across a message or short time window to reduce round trips, while bounding batch size and delay.
4. **Generation pinning.** Every request and response is bound to an exact session, namespace, generation/manifest digest, and entry-ID namespace.
5. **No guessing.** An unknown ID remains unresolved until a valid entry or an authorized literal fallback is available.
6. **Verified caching.** Cache entries only after authentication, integrity, scope, type, and policy checks succeed.
7. **Bounded retention.** Cache size, pending messages, requests, and retries are subject to explicit quotas and eviction rules.
8. **Offline tolerance.** Missing entries can remain pending and be fetched when connectivity returns, without changing the meaning of the original message.

## 4. Session setup and bootstrap

A new session SHOULD exchange a compact dictionary context rather than a complete dictionary. The bootstrap context should identify:

- session identity and authorized participant context;
- dictionary namespace and accepted generation or manifest digest;
- tokenizer and normalization profile identifiers/versions;
- supported entry types and codec capabilities;
- maximum request/response sizes and relevant resource limits;
- the authentication/security context under which dictionary material is shared.

The bootstrap may include a small mandatory control vocabulary if needed to parse the synchronization protocol itself. Such control vocabulary must be fixed by a versioned profile or represented independently of the dynamic dictionary; the protocol MUST NOT depend on fetching a dictionary entry in order to understand the request that fetches it.

Base language dictionaries, peer-private dictionaries, and domain overlays are not automatically copied into the session. A session may refer to compatible published resources by immutable identifiers/digests, but each endpoint may fetch only the entries it needs and is permitted to access.

## 5. Message-driven lazy resolution

When a receiver authenticates and decrypts a message containing token IDs:

1. Validate the protected message, sender, session, sequence/replay state, and dictionary context.
2. Identify IDs not present in the local materialized subset for the exact generation.
3. Place the decoded token sequence in a bounded **waiting-for-dictionary** state; do not render guessed or partial text as verified content.
4. Issue an authenticated request for the missing IDs, grouped by generation and namespace.
5. Verify and install valid responses.
6. Decode the original sequence and deliver it in message order when all mandatory references resolve.
7. If resolution fails permanently or exceeds policy limits, expose an explicit unavailable/undecodable state; preserve the original protected message for retry or export.

A receiver MAY decode and display independent, fully resolved spans only if the UI clearly marks the message as incomplete and preserves exact ordering. The default SHOULD be all-or-nothing rendering to avoid misleading text.

## 6. Request and response behavior

A logical dictionary-entry request is bound to:

- authenticated requester and intended peer/session;
- dictionary namespace and exact generation/manifest digest;
- a bounded list or range of entry IDs;
- request identifier, expiry, and replay/idempotency context;
- authorization and privacy policy.

A response MUST bind each returned entry to the requested context and include sufficient integrity evidence to verify that the entry belongs to the accepted dictionary generation. A response may contain an explicit `not available`, `not authorized`, `generation unavailable`, or `profile unsupported` result; absence must never be silently interpreted as an empty string.

Requests and responses MUST be authenticated and protected by the session security context. A relay may store and forward these protected envelopes but MUST NOT need plaintext dictionary entries or chat content.

Implementations SHOULD batch IDs, deduplicate concurrent requests, coalesce requests from multiple waiting messages, and use bounded exponential backoff or an equivalent congestion-aware retry policy. They MUST rate-limit requests and reject oversized, duplicate-heavy, malformed, or unauthorized requests.

## 7. Dictionary generations, deltas, and old messages

A message pins the dictionary generation (or immutable manifest digest) used by its token sequence. Later dictionary updates MUST NOT reinterpret old IDs. A generation is immutable after acceptance; changes produce a new generation or authenticated delta chain.

If an endpoint has generation G but a message references G+2, it must obtain the required verified delta chain or a snapshot for G+2. It MUST NOT apply a delta to the wrong parent. If a delta is missing, the receiver requests the missing link or a suitable snapshot.

The sender and any endpoint responsible for durable message retention MUST retain enough dictionary material, or a retrievable authenticated reference to it, for as long as dependent messages may need decoding under the agreed retention policy. A session participant leaving does not automatically erase dictionary generations needed to decode messages already delivered or queued, subject to access-control and deletion policy.

## 8. Acknowledgements and send policy

Dictionary transfer has distinct acknowledgement stages:

- **received:** protected response arrived;
- **authenticated:** response passed cryptographic and sender/session checks;
- **verified:** generation and entry integrity checks passed;
- **installed:** entries are committed to the local cache;
- **usable:** the receiver confirms it can resolve the referenced IDs under the exact context.

A transport acknowledgement is not an installation acknowledgement. A sender MAY use an entry without waiting for a per-message fetch only when the session profile provides a safe mechanism to recover missing entries. For latency-sensitive chat, the sender can transmit the encrypted message immediately and let the receiver lazily request missing entries; the sender must retain or be able to reproduce the needed dictionary material until the dependency is resolved or expires.

A sender SHOULD avoid sending a newly proposed entry as an ID until the entry has been accepted into the logical session dictionary. Before acceptance, use a protected literal segment or an authenticated self-contained entry block if the profile permits it.

## 9. Privacy and information leakage

Lazy synchronization reduces unnecessary disclosure but does not eliminate leakage. A request for a rare entry ID may reveal that the recipient received a message containing that entry. Entry IDs should therefore be opaque and should not encode plaintext, language, frequency rank, or semantic category.

Implementations SHOULD consider:

- batching several missing IDs and delaying requests within a bounded latency budget;
- fetching small adjacent ranges only when the profile's privacy/cost tradeoff justifies it;
- optional padding or cover requests where threat models warrant them;
- avoiding public/global dictionary lookups that reveal private session vocabulary;
- not exposing exact per-entry request counts to other participants;
- keeping private peer dictionaries and local frequency statistics local;
- encrypting dictionary responses end-to-end and restricting them to authorized participants.

Prefetching MUST be opt-in or governed by an explicit session policy. It MUST NOT silently download an entire private or sensitive dictionary.

## 10. Resource limits and cache policy

Implementations MUST impose configurable limits for at least:

- manifest and delta size;
- entries per request and response;
- bytes per entry and aggregate bytes per response;
- concurrent requests and pending messages;
- retry count, retry interval, and request lifetime;
- per-session and global dictionary cache size;
- decompression expansion and parsing depth, if compression is used.

Eviction may remove locally cached entries but MUST NOT alter the logical dictionary mapping or invalidate an already accepted generation. If an evicted entry is needed again, it is fetched again. Implementations SHOULD prioritize entries referenced by pending or recent messages and SHOULD avoid evicting the only recoverable copy of data needed for durable queued messages.

## 11. Failure and recovery

- **Unknown entry:** request it; do not guess.
- **Missing generation/delta:** request the missing chain or a verified snapshot.
- **Unauthorized entry:** do not disclose or install it; surface an explicit failure.
- **Unavailable peer:** retain a bounded pending state and retry when policy/connectivity permits.
- **Corrupt response:** discard it, record the integrity failure, and retry from an authorized source if appropriate.
- **Conflicting mapping:** fail closed; never overwrite an existing ID meaning.
- **Expired message:** follow message expiry policy; do not keep fetching indefinitely.
- **Cache eviction:** refetch from an authorized source when needed.
- **Participant revocation:** deny future dictionary access according to the session authorization state; previously cached material cannot be cryptographically made unknown again.

If the sender cannot provide an entry, a profile may permit a separately authenticated literal recovery payload. Such fallback remains end-to-end encrypted and must be bound to the original message and dictionary context. It must not cause the same token ID to acquire a new meaning.

## 12. Conformance scenarios

A future implementation should test:

1. Session creation transfers context metadata but not the full dictionary.
2. A message with only cached IDs causes no dictionary fetch.
3. A message with several missing IDs causes a bounded batched request.
4. The receiver does not render guessed text while required IDs are missing.
5. A valid response resolves the original message without changing its sequence or meaning.
6. Responses from another session, generation, peer, or namespace are rejected.
7. Duplicate and reordered requests/responses are idempotent.
8. Missing deltas trigger a parent-chain request or snapshot recovery.
9. Cache eviction causes safe refetch, not semantic remapping.
10. Offline reception preserves a bounded waiting state and resumes after reconnection.
11. Unauthorized, oversized, poisoned, and malformed entries are rejected.
12. A relay can forward encrypted dictionary requests/responses without plaintext access.
13. Request batching and padding options do not violate configured latency/resource limits.
14. Old queued messages remain decodable for the configured retention period.

## 13. Decisions deferred

The following remain open: exact manifest and proof format; entry-ID allocation; request/response wire encoding; transport and retry algorithm; acknowledgement granularity; cache eviction defaults; prefetch policy; padding/cover-traffic profile; dictionary source authorization; and cryptographic suite. These must be decided through interoperable profiles and security review. This draft does not mandate a Merkle tree, Bloom filter, particular database, or a specific network transport.
