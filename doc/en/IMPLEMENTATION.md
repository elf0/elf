# ELF Implementation

## 1. Purpose
This document explains how to build implementations from ELF's goals and published specifications. It is guidance, not the definition of ELF. Any suitable language, operating system, database, transport, or interface may be used if applicable normative requirements are met.

## 2. Implementation independence
An implementation must not require the original source repository at runtime, a service operated only by the original creators, private protocol knowledge, a mandatory proprietary build system, a particular AI model/vendor, or one central server for essential decentralized operation. External dependencies must be documented, versioned, and replaceable where practical.

## 3. Start from specifications
Before coding a subsystem: identify relevant goals and principles; identify normative requirements; read protocol and data specifications; define inputs, outputs, state, errors, and security boundaries; define tests and interoperability expectations; record ambiguity rather than silently inventing behavior. If a specification is incomplete, propose clarification and label implementation-specific behavior.

## 4. Reference implementation
A reference implementation demonstrates specifications but is not the sole authority on protocol meaning. Prioritize correctness, explicit errors, small testable components, documented ownership/concurrency, safe parsing of untrusted input, durable state transitions, diagnostics, and reproducible build/test instructions.

## 5. Suggested development sequence
A. Foundation: common types, errors, configuration, logging, serialization boundaries, tests.  
B. Local node: lifecycle, persistent state, identity handling, diagnostics, restart/recovery.  
C. Secure peer connection: authenticated communication over one practical transport; documented threat model and key lifecycle.  
D. Messaging: envelopes, durable queues, deduplication, expiration, acknowledgments, delivery states.  
E. Offline propagation: store-carry-forward and a repeatable multi-node offline-recipient test.  
F. Distributed storage: chunked objects, manifests, integrity, import/export, recovery.  
G. Synchronization and services: add after data ownership, authorization, and failure semantics are specified.  
H. More platforms/transports: add through conformance-tested adapters.

## 6. Engineering practices
Provide clear module boundaries and dependency direction; explicit lifecycle and shutdown; bounded queues and resource limits; safe handling of hostile input; atomic or recoverable persistence; structured logs and diagnostics; unit, integration, security, recovery, and interoperability tests; configuration/deployment docs; and data export/migration. Avoid empty placeholders, needless abstraction, hidden global state, circular dependencies, and untestable coupling.

## 7. Conformance
Publish supported specification versions, implemented mandatory/optional features, known deviations, supported platforms/transports, test results, security limitations, and migration notes. Passing tests does not prove every deployment is secure or permanently available.

## 8. AI-assisted implementation
Documentation should be usable by AI without conversation history or access to the original creator. Define terms, use stable requirement IDs, specify state machines and errors, include canonical examples and test vectors, distinguish requirements from suggestions, record open questions, and provide self-contained build/test instructions. AI-generated code still requires review, testing, security assessment, and license compliance checks.

## 9. First acceptance scenario
Start independent nodes A, B, C, D. Establish a path from A through B and C. Keep D offline. Submit a message from A to D. Confirm durable local queuing. Restart a relay while the message is pending. Reconnect D and resume forwarding. Verify integrity and recipient acceptance. Ensure duplicate forwarding does not create duplicate application delivery. Report queued, forwarded, delivered, expired, and failed states accurately.

## 10. Long-term principle
The implementation is replaceable. Published specifications, open knowledge, and the ability to independently rebuild compatible systems are the continuity mechanism.

**Build implementations that prove the ideas. Never make the ideas depend on one implementation.**

## 11. Lazy chat dictionary prototype status

The experimental C++17 prototype under `prototypes/lazy_dictionary/` currently contains two separate components: a local partial-dictionary/message-resolution engine and a deterministic reliable-sync request tracker. The tracker models `Available`, `Unavailable`, and `Unauthorized` outcomes, partial responses, bounded retries, expiry, offline deadline pausing, and resource quotas. It is not yet connected to a real transport or cryptographic adapter. Build and test instructions are in that directory's README; the detailed contract is in draft specifications 13 and 15.


## v0.15 Source Architecture Audit

See `Architecture/v0.15/` for the source inventory, dependency audit, provisional ownership map, and migration acceptance criteria.
