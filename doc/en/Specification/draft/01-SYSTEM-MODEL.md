# ELF System Model

**Document ID:** ELF-SPEC-SYS  
**Version:** 0.1-draft  
**Status:** Public review proposal  
**Normative authority:** None until accepted

## 1. Purpose

This document establishes a shared, implementation-independent model for ELF. It provides vocabulary and boundaries needed before defining wire formats, storage formats, APIs, or source-code architecture.

It is derived from the existing root documents and the historical notes in `design/`. It does not amend those documents.

## 2. System model

ELF is a set of independently operated nodes that exchange information and provide capabilities under explicit identity, authorization, privacy, retention, and resource policies.

A deployment may be:
- a private set of devices;
- a community or local-area network;
- a public network of independently operated nodes;
- an intermittently connected collection of nodes;
- a disconnected environment that exchanges data through physical media.

These modes may coexist. No single global coordinator, directory, relay, operator, or transport is assumed to be permanently available.

## 3. Terms

### 3.1 Participant

A person, group, or organization that uses, operates, contributes to, or governs an ELF deployment. A participant is not necessarily represented by one account or one device.

### 3.2 Device

A physical or virtual computing environment. A device can host multiple node processes or services. A device may be replaced, reset, offline, or destroyed.

### 3.3 Node

An independently operating software participant that can store data, communicate with peers, or provide services. A node has a logical identity within a defined identity profile. A node may move between network endpoints without thereby becoming a different logical node.

### 3.4 Service

A capability offered by a node, such as peer discovery, message relay, object retrieval, file exchange, or map query. A service has a service type and an advertised interface. A service is not a network address.

### 3.5 Endpoint

A transport-specific communication target, such as an IP address and port, a URI, or a local-link identifier. Endpoints are mutable reachability information, not stable identity.

### 3.6 Locator

Information used to find one or more endpoints or service descriptions. A locator may be stale, unavailable, malicious, or incomplete. Successful locator resolution does not authenticate the returned peer.

### 3.7 Identity

A name bound to a subject under a stated identity profile. Every identity profile must define:
- the subject represented;
- who controls creation and use;
- the verification method;
- key rotation and revocation behavior, if cryptographic;
- persistence and recovery assumptions;
- privacy and linkability properties;
- how collisions and impersonation are handled.

ELF must not collapse participant, device, node, service, session, and object identity into one identifier.

### 3.8 Object

A logical data unit with a defined type, identifier, encoding, integrity rule, version or mutation model, and access policy. A physical file or byte buffer is not automatically a valid ELF object.

### 3.9 Message

A message is information submitted for delivery to one or more recipients or services. Message transport, recipient validation, and application-level processing are distinct events.

### 3.10 Replica

A separately retained copy of an object or message. A replica count does not by itself prove independence, availability, geographic diversity, correctness, or authorization.

### 3.11 Propagation

Policy-governed movement and retention of eligible information across nodes and transports. Propagation can be direct, relayed, delayed, or physically carried. It does not mean that every item is copied to every node.

### 3.12 Durable acceptance

A node has durably accepted data only after it has committed the data and the metadata required to recover the promised state across the failures covered by its durability contract.

### 3.13 Delivery completion

Delivery completion is defined by the recipient application or service. A relay receiving or forwarding a message is not proof of recipient acceptance or application completion.

## 4. Identity and reachability separation

The following concepts must remain distinct:

| Concept | Identifies | Expected stability |
|---|---|---|
| Participant identity | Person/group/org under a profile | Profile-defined |
| Device identity | A device or installation | May change on reset/replacement |
| Node identity | A logical node instance | Stable across endpoint changes |
| Service identity | A service instance or service role | Service-lifecycle-defined |
| Session identity | One authenticated communication session | Short-lived |
| Endpoint | A transport destination | Frequently mutable |
| Locator | A way to discover endpoints | May be stale |
| Object identity | A logical data object | Stable under its object model |

A future protocol may choose self-certifying identities, authority-issued identities, locally trusted names, or multiple profiles. This document does not select a cryptographic scheme.

## 5. Trust boundaries

Specifications must identify at least these boundaries:

1. User/application to local node.
2. Local node to remote peer.
3. Peer to relay.
4. Node to external service.
5. Publisher to replica.
6. Identity/key store to runtime process.
7. Software to operating system and hardware.
8. Private/community deployment to public network.

A network connection is not proof of trust. Possession of an object is not proof of permission to publish, modify, or redistribute it.

## 6. Propagation policy classes

The following labels are proposed vocabulary, not a complete access-control system:

- **Private:** available only to a participant or explicitly authorized devices.
- **Group:** shared with an explicitly defined group.
- **Community:** shared within a defined community scope.
- **Public:** intentionally published for broad discovery and replication.
- **Ephemeral:** retained for a bounded time or task.
- **Carry-only:** eligible for physical carriage or relaying subject to explicit constraints.

Every implementation must be able to distinguish policy metadata from the mechanism that enforces it. An offline relay may not be able to evaluate every dynamic authorization condition; this limitation must be explicit in the relevant profile.

## 7. Data and message lifecycle vocabulary

An implementation should expose distinct states rather than a single ambiguous `sent` or `stored` flag.

For messages, see `03-MESSAGE-LIFECYCLE.md`.

For objects, distinguish at least:
- constructed;
- parsed;
- integrity-validated;
- authorization-validated;
- committed;
- replicated;
- superseded;
- tombstoned or withdrawn.

The semantics of mutation, deletion, tombstones, and independently retained copies require their own specifications.

## 8. Design invariants proposed for review

- **SYS-INV-001:** A logical node identity is not its endpoint.
- **SYS-INV-002:** A locator is not an authentication credential.
- **SYS-INV-003:** Propagation is policy-governed, not universally global.
- **SYS-INV-004:** Relay receipt is not recipient application completion.
- **SYS-INV-005:** Integrity, authenticity, authorization, and confidentiality are separate properties.
- **SYS-INV-006:** Every persistent-data format has a documented export and recovery path.
- **SYS-INV-007:** No global coordinator is required for basic local operation.
- **SYS-INV-008:** Protocol parsers impose explicit size, depth, and resource limits.

## 9. Out of scope

This document does not define:
- cryptographic algorithms or key formats;
- a globally unique node-ID encoding;
- packet framing or transport selection;
- DHT, gossip, routing, or consensus algorithms;
- object serialization;
- map geometry;
- a source-tree or programming language.

Those decisions require separate specifications and threat-model review.
