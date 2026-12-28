# Dynamic Peer- and Session-Scoped Chat Dictionaries

**Document ID:** ELF-CHAT-DYNAMIC-DICTIONARIES  
**Version:** 0.1-draft  
**Status:** Working proposal for public review  
**Normative status:** Not yet accepted

## 1. Purpose

ELF chat uses dynamic dictionaries to represent human-language content compactly and consistently between peers. A dictionary may contain characters, graphemes, words, morphemes, subwords, phrases, sentence patterns, sentences, names, technical terms, and symbols. The chat runtime MUST NOT assume that all peers or sessions share one global dictionary.

A peer may maintain a private vocabulary profile; each conversation may build a separate session dictionary; and a single session may evolve as participants introduce new terms, names, abbreviations, or frequently used expressions. The dictionary is a negotiated, versioned coding context—not a universal language authority and not a substitute for message meaning or authorization.

This document defines the logical model and behavioral requirements. It does not freeze a binary encoding, cryptographic suite, or dictionary-training algorithm.

## 2. Scope and isolation

At minimum, implementations SHOULD distinguish these scopes:

- **Base language resources:** published, versioned frequency dictionaries, optionally cached locally.
- **Peer profile:** local preferences or vocabulary learned for interaction with a particular peer. It is private to the local node unless explicitly shared.
- **Session dictionary:** a dictionary namespace for one conversation/session. It is not automatically reusable in another session.
- **Message-local additions:** temporary entries needed to encode one message or a short sequence of messages.
- **Application/domain overlays:** optional terminology for a specific chat purpose, such as software development or a project.

A peer profile is not necessarily identical on both sides. A session dictionary is a negotiated shared view, but each endpoint may keep additional private candidates that are not part of that shared view. Implementations MUST prevent accidental cross-session lookup, ID collision, or disclosure of private peer-profile entries.

## 3. Dictionary identity and entry identifiers

A dictionary has a stable logical identity within its declared scope, a version or generation, and an integrity commitment. Entry IDs are meaningful only within the exact dictionary namespace and generation that defines them, unless a future profile explicitly defines a stronger globally stable identifier.

The same numeric ID MAY refer to different entries in different dictionaries. Therefore, an encoded sequence MUST be bound to the correct session and dictionary context. A receiver MUST NOT decode an ID using whichever local dictionary happens to be current.

Recommended logical fields (not a wire schema):

```text
DictionaryContext
  session_id
  dictionary_namespace_id
  generation
  parent_generation (optional)
  manifest_digest
  language/profile metadata
  entry_id_namespace

DictionaryEntry
  entry_id
  unit_type                 # grapheme, word, phrase, sentence, ...
  surface_form
  normalization_profile
  language/span metadata
  frequency/features (optional)
  entry_origin               # base, peer-approved, session-learned, message-local
  validity and privacy scope
```

Identifiers SHOULD be opaque to applications and SHOULD be allocated so that concurrent additions can be reconciled without silently assigning two meanings to one ID. An implementation may use monotonic IDs within a generation, random IDs, or another scheme, but the choice must be specified by an interoperable profile. IDs are not secret merely because they are difficult to guess.

## 4. Dynamic learning and update flow

A session dictionary may be initialized from mutually available base resources and then extended during conversation. An endpoint may propose a new entry when a tokenization result is unknown, when an expression is useful as a phrase, or when a participant explicitly teaches a name or term.

A safe logical update flow is:

1. Detect an unknown or beneficial language unit locally.
2. Apply language-specific segmentation and normalization while preserving the original surface form.
3. Decide whether the unit is eligible for session sharing. Private names, credentials, addresses, secrets, and other sensitive content MUST NOT be auto-shared.
4. Propose an entry with unit type, language metadata, scope, and a unique identifier allocation or allocation request.
5. Authenticate the proposer and bind the proposal to the intended session and current generation.
6. Validate limits, policy, and conflicts; accept, reject, or quarantine the proposal.
7. Commit an update as a new generation or ordered delta, with an integrity commitment and authenticated acknowledgement.
8. Only after the required acknowledgement may the sender encode dependent messages using the new entry, unless the message carries a safe self-contained fallback.

Updates MUST be idempotent. Duplicate delivery MUST NOT create duplicate meanings. Concurrent proposals MUST be deterministically reconciled or explicitly rejected; a conflict MUST never silently overwrite an existing ID-to-entry mapping.

## 5. Different peers and sessions

Different peers may have different peer profiles, and different sessions MUST be allowed to have different dictionaries even when they involve the same participants. A participant may join a session after it has evolved; the join procedure must establish which dictionary generation is available and provide a safe synchronization path.

A peer's local dictionary choice may influence candidate selection before sending, but the wire-level meaning must be determined by the session dictionary context. If two sessions happen to use the same entry ID, those IDs remain unrelated unless the namespace and generation binding proves otherwise.

No global dictionary synchronization service is required. Nodes may exchange only the dictionary data necessary for a particular session, subject to the session's sharing policy.

## 6. Message encoding dependency

Before sending a message that references dictionary entries, the sender MUST know that the recipient can resolve the referenced dictionary generation and IDs. This can be established by an acknowledged dictionary update, a negotiated context digest, or a self-contained message-local dictionary block.

A message should logically bind to:

- session identifier;
- dictionary namespace and generation (or an authenticated context digest);
- token/entry sequence;
- any literal or escape segments;
- message sequence number and replay context.

The binding is authenticated as part of the protected message. The exact field layout is deferred to the wire-format specification.

If the receiver lacks the referenced generation, it MUST NOT guess. It should request the missing delta/snapshot, or use a literal fallback if the sender supplied one and policy permits. A sender MUST NOT discard the only recoverable plaintext representation until the message is durably accepted under the agreed reliability policy.

## 7. Tokenization and mixed representation

The encoder may choose different granularities per span: character/grapheme, word, phrase, sentence pattern, or complete sentence. It may also mix dictionary IDs with literal text segments. This allows efficient representation without requiring every expression to be preloaded into a dictionary.

The tokenizer MUST preserve enough boundary and type information to reconstruct the intended text. It MUST NOT assume that concatenating decoded entries always reproduces the original message; spaces, punctuation, script behavior, normalization, and span boundaries may be significant.

The selected segmentation profile and normalization rules must be versioned and available to the decoder. Original surface forms should be preserved whenever normalization is lossy or user-visible fidelity matters.

## 8. Frequency and adaptive ranking

Frequency-based resources can influence which units are proposed, selected, or encoded compactly. Frequency MUST NOT determine semantic equivalence. The system MUST distinguish:

- corpus frequency from session frequency;
- local peer preference from shared session statistics;
- observed count from a ranking score;
- a common expression from a safe or correct expression.

Session statistics should be scoped and privacy-aware. An implementation SHOULD avoid exposing exact usage counts when they reveal a participant's behavior. Frequency changes MUST NOT retroactively change the meaning of an existing ID.

## 8A. Lazy materialization and synchronization

The logical session dictionary does not need to be fully materialized on every endpoint. Implementations SHOULD exchange a compact authenticated context and fetch entries on demand as messages reference them. A receiver may hold a message in a bounded waiting-for-dictionary state until the required entries are verified and installed. It MUST NOT guess missing mappings. See `12-CHAT-LAZY-DICTIONARY-SYNC.md` for request batching, generation pinning, acknowledgements, caching, privacy, and recovery behavior.

## 9. Privacy and security

Dynamic dictionaries can leak information even when chat payloads are encrypted. An update that adds a rare name or phrase may reveal its content to every session participant and may expose sensitive information through size, timing, or update frequency.

Requirements:

- Session dictionary updates MUST be protected by the session's authenticated security context.
- A dictionary entry MUST be bound to the session and generation in which it is valid.
- Private peer dictionaries MUST NOT be copied into a shared session implicitly.
- Sensitive strings MUST NOT be auto-proposed for sharing.
- Implementations MUST limit entry size, update rate, dictionary growth, and total memory/storage use.
- Receivers MUST validate entry type, encoding, normalization metadata, and policy before acceptance.
- Untrusted peers MUST NOT be able to redefine an existing entry ID.
- Revoked or removed participants MUST NOT gain access to future dictionary updates; the effect on already known entries must be documented.
- Logs and diagnostics MUST avoid recording decrypted content or sensitive dictionary entries by default.

Dictionary membership itself can reveal language, topic, relationships, or names. Implementations SHOULD support message-local literals, opaque IDs, delayed/batched updates, and other mitigations where appropriate, while documenting remaining leakage.

## 10. Late join, offline operation, and recovery

A late joiner needs a verified snapshot or a chain of deltas from a trusted checkpoint. A node returning from offline state must verify the session context and update chain before decoding queued messages. Missing or divergent generations must trigger synchronization, not speculative decoding.

Messages may be queued while a peer is offline. The sender should either retain the exact dictionary generation required by each queued message or include a recoverable dictionary reference and retain the required snapshot/deltas. Garbage collection MUST NOT remove dictionary generations still referenced by undelivered messages or retained message history.

If a dictionary is corrupted, the receiver should restore it from an authenticated snapshot/delta chain or request retransmission. It must never silently rebuild a different mapping under the same namespace and generation.

## 11. Evolution and compatibility

Dictionary evolution is append-only within a generation chain: an existing entry mapping is immutable. Corrections that change an entry's surface form or interpretation require a new entry ID or a new namespace/generation with an explicit migration. Old messages remain decodable using their original context.

Implementations should support explicit compatibility declarations for tokenizer, normalization, and unit-type profiles. A version mismatch must be surfaced and handled, not hidden by best-effort substitution.

## 12. Conformance scenarios

A conforming implementation should demonstrate:

1. Two sessions between the same peers maintain isolated dictionaries.
2. Two peers can use different local base dictionaries while sharing a session dictionary context.
3. A new phrase is proposed, authenticated, acknowledged, and then safely used.
4. A lost or reordered dictionary delta does not cause incorrect decoding.
5. A late joiner obtains a verified snapshot before decoding dependent messages.
6. An ID collision or conflicting proposal is detected without overwriting a mapping.
7. A private peer-profile entry is not automatically shared.
8. Unknown units can be represented with a literal/escape fallback.
9. Old queued messages remain decodable after later dictionary updates.
10. Malicious oversized or high-rate updates are bounded and rejected safely.

## 13. Open decisions

Open items include the exact namespace and ID allocation scheme; generation/delta representation; conflict resolution; dictionary snapshot retention; join synchronization; frequency update policy; privacy thresholds; literal fallback encoding; and the minimum interoperable tokenizer metadata. These must be resolved before a stable chat dictionary wire profile is declared.
