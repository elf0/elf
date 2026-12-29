# ELF Draft Specifications

**Status:** Working drafts for public review  
**Baseline:** Repository snapshot `798a441760a26d5943d4b5652a755dc0cc8a05c2`  
**Canonical language:** English

These documents are additive. They do not replace or edit the existing root documents or historical notes.

## Reading order

1. `01-SYSTEM-MODEL.md` — vocabulary, actors, identities, endpoints, objects, messages, and trust boundaries.
2. `02-CORE-REQUIREMENTS.md` — initial testable requirements with stable identifiers.
3. `03-MESSAGE-LIFECYCLE.md` — delivery states and acknowledgement semantics.
4. `04-OPEN-DECISIONS.md` — decisions that must be resolved before freezing wire formats.
5. `05-IMPLEMENTATION-BASELINE.md` — audit of the current prototype against the documented direction.
6. `06-NODE-IDENTITY.md` — node identity lifecycle, profile boundary, and threat model.
7. `07-NODE-DESCRIPTION-AND-DISCOVERY.md` — node descriptors, discovery methods, service discovery, and endpoint safety.
8. `08-OBJECT-MODEL.md` — object identity, immutable/mutable revisions, canonical representation, chunks, integrity, authorization, replication, and deletion.
9. `09-LANGUAGE-FREQUENCY-DICTIONARIES.md` — multilingual frequency resources covering characters, words, phrases, sentence patterns, and sentences for chat, documents, search, and offline applications.
10. `10-CHAT-DYNAMIC-DICTIONARIES.md` — isolated peer/session dictionaries, dynamic learning, versioned updates, late-join synchronization, and privacy boundaries.
11. `11-CHAT-ENCRYPTED-ID-SEQUENCES.md` — typed dictionary-ID sequences, context binding, authenticated encryption, literal fallback, replay handling, and side-channel limits.
12. `12-CHAT-LAZY-DICTIONARY-SYNC.md` — metadata-first bootstrap, demand-driven entry fetch, batched requests, generation pinning, partial materialization, cache policy, and offline recovery.
13. `13-LAZY-DICTIONARY-ENGINE.md` — executable local C++17 prototype contract, API behavior, resource bounds, and explicit security boundary.
14. `14-LAZY-DICTIONARY-TEST-PLAN.md` — deterministic conformance scenarios and future fault-injection/security test scope.
15. `15-RELIABLE-LAZY-SYNC.md` — per-entry outcomes, partial responses, bounded retries, expiry, and offline deadline pausing.
16. `16-DURABLE-DICTIONARY-STATE.md` — versioned local snapshots, atomic replacement, recovery, and crash-consistency limits.
17. `17-CHAT-PEER-SESSION-SECURITY-CONTEXT.md` — optional peer/session passwords, local peer context, metadata limitations, and user-controlled verification prompts.

## Status and authority

These are proposals, not stable standards. They become normative only after explicit review and acceptance. Existing design notes remain historical source material. No implementation-specific behavior is silently promoted to a protocol requirement.

The root `MANIFESTO.md` is preserved byte-for-byte. Its SHA-256 is recorded in `MANIFESTO-SHA256.txt`.

## Language maintenance

Every draft specification in this set is paired with a same-named Simplified Chinese translation under `doc/zh/Specification/draft/`. English is the normative language for these drafts. When either version changes substantively, the other version must be reviewed and synchronized; translation must not change unresolved decisions or normative status.

15. [15-RELIABLE-LAZY-SYNC.md](15-RELIABLE-LAZY-SYNC.md) — Per-entry outcomes, partial responses, bounded retries, expiry, and offline deadline pausing.
16. [16-DURABLE-DICTIONARY-STATE.md](16-DURABLE-DICTIONARY-STATE.md) — Versioned local snapshots for cache entries, pending messages, active request metadata, atomic replacement, recovery, and crash-consistency limits.

17. [17-CHAT-PEER-SESSION-SECURITY-CONTEXT.md](17-CHAT-PEER-SESSION-SECURITY-CONTEXT.md) — Optional peer/session passwords, local peer context, metadata limitations, and user-controlled verification prompts.

18. [18-INITIAL-LANGUAGE-DICTIONARIES.md](18-INITIAL-LANGUAGE-DICTIONARIES.md) — documents the shipped English lexical-unit and Simplified Chinese character bootstrap datasets, manifests, provenance limits, and validation.
