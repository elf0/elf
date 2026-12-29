# ELF Design

## 1. Design objective
This document defines how ELF's goals and principles become an implementation-independent specification. It does not prescribe a source tree or programming language. A human developer or AI system must be able to use the specification as a self-contained reference.

## 2. Separate four kinds of material
1. **Principles:** what must remain true about purpose and values.
2. **Requirements:** observable capabilities and constraints implementations must satisfy.
3. **Specifications:** exact protocol, data, state-machine, and API behavior.
4. **Implementation guidance:** examples and recommended approaches that are not automatically mandatory.

Normative statements must be distinguishable from recommendations.

## 3. Normative language
Use MUST, MUST NOT, SHOULD, SHOULD NOT, and MAY consistently. MUST/MUST NOT are mandatory for conformance; SHOULD/SHOULD NOT are recommendations whose deviations need documented reasons; MAY is optional. Each requirement needs a stable identifier, rationale, verification method, and version applicability.

## 4. System model
Logical components may include applications, runtime and lifecycle, identity and trust, security, discovery, connection and transport, routing and relay, messaging and delivery, object storage, synchronization and replication, platform integration, and diagnostics. These are responsibilities, not mandatory process boundaries. Small implementations may combine them; larger ones may distribute them.

## 5. Node and identity model
A node is an independently operating participant, such as a device, process, or service host. Specifications must distinguish node, user, device, session, and service identities from network locators. A locator may change without changing the identity it reaches. A user may control multiple devices; a node may host multiple services.

## 6. Connectivity model
Implementations should support available communication mechanisms through documented abstractions, potentially including IP networks, local wireless, Bluetooth, direct links, and removable media. Specifications must not assume continuous connectivity, stable addresses, globally reachable peers, or one universal topology.

## 7. Propagation model
Propagation transfers, retains, and later forwards eligible information over available paths. Specifications must define origin/destination semantics, integrity and authenticity, authorization and confidentiality, expiration and retention, duplicate detection, forwarding limits, acknowledgments, and failure behavior.

Implementations must distinguish local acceptance, durable local commitment, forwarding, remote receipt, and application-level completion.

## 8. Data model
Formats should be versioned, unambiguous, bounded against resource-exhaustion attacks, independently parseable, integrity-verifiable where required, and accompanied by canonical examples and test vectors. Logical object identity must be separated from physical storage location. Migration and compatibility must be addressed before broad deployment.

## 9. Security model
Every security specification must state protected assets, trust boundaries, attacker capabilities, authentication and authorization assumptions, confidentiality and integrity properties, metadata exposure, key lifecycle, replay and downgrade protections, failure/recovery behavior, and known limitations. Use reviewed cryptographic constructions and libraries; do not invent cryptographic algorithms.

## 10. Interoperability
Interoperability requires precise wire formats, state transitions, error behavior, version negotiation, and test vectors—not merely similarly named APIs. Conformance suites should cover valid/invalid inputs, boundaries, versions, state transitions, negative security tests, and cross-implementation exchanges.

## 11. Evolution and governance
Each normative document should include an identifier, version, status (draft/review/stable/deprecated), publication date, change history, compatibility policy, and public discussion process. Breaking changes require explicit versioning and migration guidance. Proposing, reviewing, accepting, and deprecating specifications must follow a public, documented process that preserves historical versions. The original project must not be the only source from which specifications can be understood or reconstructed.

## 12. Completion test
A design is ready for implementation when independent teams can determine accepted inputs, required outputs and state changes, possible errors, mandatory security checks, persistence requirements, compatibility rules, and conformance tests.


## v0.15 Source Architecture Audit

See `Architecture/v0.15/` for the source inventory, dependency audit, provisional ownership map, and migration acceptance criteria.
