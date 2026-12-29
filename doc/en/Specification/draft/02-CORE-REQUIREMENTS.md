# ELF Core Requirements Register

**Document ID:** ELF-REQ-CORE  
**Version:** 0.1-draft  
**Status:** Public review proposal

The requirements below are proposed for review. They are not binding until accepted. Each requirement has a verification direction; the eventual conformance suite must make the test deterministic and reproducible.

## 1. System and autonomy

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-SYS-001 | A node's logical identity MUST be distinguishable from its current endpoint and locator. | Change endpoint while retaining identity; verify peer identity remains stable. |
| ELF-SYS-002 | A local deployment MUST be able to perform its defined local functions without a globally available coordinator. | Disable all external services and run local-node tests. |
| ELF-SYS-003 | Essential specifications MUST be understandable without access to the original source repository. | Independent implementation exercise using published documents only. |
| ELF-SYS-004 | A deployment MUST document which functions require Internet access and which remain local/offline. | Offline capability matrix and test. |

## 2. Data integrity and persistence

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-DATA-001 | Every interoperable persistent format MUST define versioning and canonical encoding rules. | Cross-implementation byte-for-byte test vectors. |
| ELF-DATA-002 | Every object profile MUST define integrity validation and its limits. | Corruption and truncation tests. |
| ELF-DATA-003 | A node MUST distinguish volatile acceptance from durable commitment. | Power-loss/process-crash tests at state boundaries. |
| ELF-DATA-004 | User-controlled persistent data MUST have a documented export path. | Export/import round trip on an independent implementation. |
| ELF-DATA-005 | Parsers MUST enforce explicit input-size and resource limits. | Oversized, deeply nested, malformed, and fuzzed inputs. |

## 3. Messaging and propagation

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-MSG-001 | A message implementation MUST distinguish local acceptance, durable queueing, forwarding, recipient receipt, validation, and application completion. | Multi-hop test with destination offline. |
| ELF-MSG-002 | Retransmission MUST have defined duplicate-detection and idempotency behavior. | Repeat identical message across reconnects and relay restarts. |
| ELF-MSG-003 | Every propagation profile MUST define expiry, retention, forwarding limits, and resource quotas. | Expiry and quota exhaustion tests. |
| ELF-MSG-004 | Propagation MUST obey the object's declared scope and applicable authorization policy. | Unauthorized relay/publication tests. |
| ELF-MSG-005 | A node MUST NOT claim recipient delivery solely because a relay accepted or forwarded the message. | Inject relay-only acknowledgements and inspect reported state. |
| ELF-MSG-006 | Offline forwarding MUST recover pending work after a documented restart scenario. | Restart relay while message is queued, then reconnect destination. |

## 4. Security and trust

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-SEC-001 | Every security-sensitive protocol MUST document assets, trust boundaries, attacker capabilities, and known limitations. | Threat-model review checklist. |
| ELF-SEC-002 | Integrity, origin authenticity, authorization, and confidentiality MUST be specified separately. | Security property matrix and negative tests. |
| ELF-SEC-003 | Protocols MUST define replay, downgrade, and malformed-message handling. | Replay/downgrade and parser fuzz tests. |
| ELF-SEC-004 | A locator or advertised endpoint MUST NOT be accepted as proof of peer identity. | Spoofed locator test. |
| ELF-SEC-005 | Metadata exposure, including identifiers, timing, routing, and size, MUST be documented. | Privacy review against observable traces. |

## 5. Interoperability and evolution

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-INT-001 | A normative protocol MUST define exact wire encoding, state transitions, errors, and version negotiation. | Independent implementation exchange. |
| ELF-INT-002 | Each stable specification MUST include canonical valid and invalid test vectors. | Conformance suite. |
| ELF-INT-003 | Breaking changes MUST have explicit versioning and migration guidance. | Compatibility matrix and migration test. |
| ELF-INT-004 | Implementations MUST report supported specification versions and known deviations. | Machine-readable or documented conformance report. |

## 6. Human control and responsibility

| ID | Proposed requirement | Verification |
|---|---|---|
| ELF-HUM-001 | Users MUST be able to understand whether data is private, group-scoped, community-scoped, or public before sharing it. | UI and API policy tests. |
| ELF-HUM-002 | Implementations SHOULD provide understandable controls for export, retention, and sharing changes. | Usability review and API tests. |
| ELF-HUM-003 | A system MUST NOT imply guaranteed anonymity, universal delivery, or permanent availability unless a specific, bounded guarantee is actually defined. | Documentation and UI wording review. |

## 7. Requirement lifecycle

A requirement can be proposed, accepted, revised, deprecated, or rejected. Its identifier should remain stable; a change in meaning requires a recorded revision. Conformance claims must identify the exact specification version and profile tested.
