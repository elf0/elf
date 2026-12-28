# ELF Open Design Decisions

**Document ID:** ELF-DECISIONS  
**Version:** 0.1-draft  
**Status:** Decision register

These are unresolved choices, not hidden assumptions. Each decision should be recorded with alternatives, rationale, security impact, migration impact, and a test strategy before a normative specification is frozen.

| ID | Decision | Why it matters | Needed before |
|---|---|---|---|
| ELF-DEC-001 | Which identity profiles are required for the first interoperable node profile? | Determines enrollment, trust, revocation, and privacy behavior. | Node identity specification |
| ELF-DEC-002 | Is node identity self-certifying, locally assigned, authority-issued, or profile-dependent? | Changes verification and recovery assumptions. | Identity wire format |
| ELF-DEC-003 | What is the canonical encoding format for protocol envelopes? | Required for interoperable parsing and signatures. | First wire protocol |
| ELF-DEC-004 | Which transport is mandatory for the first profile? | Defines minimum connectivity and test environment. | Peer connection profile |
| ELF-DEC-005 | How is peer authentication bound to a session? | Prevents endpoint spoofing and session confusion. | Secure channel profile |
| ELF-DEC-006 | Which message classes can be relayed by untrusted nodes? | Determines end-to-end confidentiality and metadata exposure. | Messaging profile |
| ELF-DEC-007 | What is the first durable queue contract? | Determines crash recovery and storage requirements. | Minimal node implementation |
| ELF-DEC-008 | How are duplicate identifiers and deduplication expiry handled? | Affects retries, replay, and application idempotency. | Message envelope |
| ELF-DEC-009 | How are expiry and clock skew represented? | Affects store-carry-forward and resource use. | Message lifecycle wire fields |
| ELF-DEC-010 | What are the default storage quotas and eviction policies? | Prevents unbounded resource consumption and abuse. | Relay profile |
| ELF-DEC-011 | What object classes are immutable, append-only, or mutable? | Determines versioning and conflict semantics. | Object model |
| ELF-DEC-012 | What does deletion mean when independent replicas already exist? | Affects user expectations, legal/privacy obligations, and tombstones. | Object lifecycle |
| ELF-DEC-013 | What propagation scopes are supported in the first release? | Prevents the old “all data everywhere” note from being misread as a universal rule. | Propagation profile |
| ELF-DEC-014 | How can offline nodes evaluate authorization changes and revocation? | Offline operation conflicts with immediate global revocation. | Authorization model |
| ELF-DEC-015 | What portable exchange package supports USB/removable-media transfer? | Needed for disconnected deployments and replay protection. | Physical-carrier profile |
| ELF-DEC-016 | Which map coordinate reference system and geometry encoding are selected? | Needed for interoperable map objects and queries. | Map specification |
| ELF-DEC-017 | What governance process accepts, versions, and deprecates specifications? | Necessary for continuity beyond the original maintainers. | Stable specification process |
| ELF-DEC-018 | How should identity distinguish device, installation, and service-instance scopes? | Affects rotation, recovery, and privacy. | Node identity specification |
| ELF-DEC-019 | What descriptor serialization, expiry, and signature rules should be used? | Affects discovery interoperability and endpoint trust. | Node discovery profile |
| ELF-DEC-020 | Which canonical object identifier and digest profiles should be supported? | Affects integrity, identity, privacy, and long-term references. | Object interoperability profile |
| ELF-DEC-021 | What canonical serialization and schema evolution rules apply to objects? | Required for signatures, stable identifiers, and cross-implementation parsing. | Object wire profile |
| ELF-DEC-022 | Which mutable-object revision and conflict model is required? | Affects collaborative editing and offline concurrent updates. | Mutable object profile |
| ELF-DEC-023 | What corpus provenance and licensing metadata are mandatory for language dictionaries? | Required for lawful redistribution and reproducible frequency statistics. | Dictionary publication profile |
| ELF-DEC-024 | Which tokenizer, normalization, and measurement metadata define comparable frequency values? | Prevents incompatible counts and ranks from being mixed. | Language dictionary profile |
| ELF-DEC-025 | What privacy protections apply to rare words, phrases, and sentence-level examples? | Small samples and sentence material can expose private source text. | Shared language resource profile |
| ELF-DEC-026 | How should language profiles be combined and ranked in applications? | Frequency varies by locale, domain, register, and task. | Chat/document integration profile |

| ELF-DEC-027 | What is the dictionary manifest and partial-entry proof format? | Enables lazy retrieval without transferring the full dictionary. | Lazy dictionary synchronization profile |
| ELF-DEC-028 | What request batching, delay, and retry policy should lazy sync use? | Trades latency, bandwidth, battery, and privacy leakage. | Chat synchronization profile |
| ELF-DEC-029 | What cache retention and eviction defaults apply per session and globally? | Affects offline decoding, storage limits, and old-message recovery. | Chat implementation profile |
| ELF-DEC-030 | Which dictionary prefetch modes are permitted and user-controllable? | Controls resource use and vocabulary disclosure. | Chat privacy profile |
| ELF-DEC-031 | What acknowledgement level means a dictionary entry is usable by a peer? | Prevents senders from assuming transport receipt equals installation. | Chat delivery profile |
| ELF-DEC-032 | How are missing dictionary generations recovered when delta chains are unavailable? | Required for late join, offline peers, and long-lived queued messages. | Dictionary synchronization profile |

## Decision record template

For each decision, record:

1. Decision ID and title.
2. Status: proposed / accepted / rejected / deferred / superseded.
3. Context and problem.
4. Alternatives considered.
5. Chosen option and rationale, if accepted.
6. Security, privacy, operational, and compatibility consequences.
7. Verification tests.
8. Date and review references.

## Chat dynamic dictionaries and encrypted ID sequences (new open items)

- Session dictionary namespace and entry-ID allocation and conflict-resolution rules.
- Dynamic dictionary generations, deltas, snapshots, acknowledgements, and late-join synchronization.
- Isolation boundaries among private peer dictionaries, shared session dictionaries, and message-local dictionaries.
- Privacy policy, sensitive-entry detection, quotas, and poisoning resistance for dictionary updates.
- Canonical encoding of token-ID sequences, literal fallback, and boundary representation.
- Binding of session dictionary context to authenticated-encrypted messages.
- Key management, AEAD profile, nonce, replay window, and outer routing metadata.
- Compression, padding, batching, and length/timing side-channel mitigations.
- Retention of dictionary generations needed by old messages, undelivered queues, and history.

All items remain open; the drafts select neither a cipher suite nor a final wire format.
