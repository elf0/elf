# ELF Message Lifecycle and Acknowledgement Semantics

**Document ID:** ELF-SPEC-MSG-LIFECYCLE  
**Version:** 0.1-draft  
**Status:** Public review proposal

## 1. Purpose

This document defines the lifecycle vocabulary needed for honest message-delivery reporting. It does not define a packet format, cryptographic envelope, routing algorithm, or transport.

## 2. Required distinctions

An implementation must not use one ambiguous `sent` state to represent all of the following:

1. The application created a message.
2. The local node accepted the message for processing.
3. The local node durably queued the message.
4. A peer received the message.
5. A peer accepted responsibility for forwarding it.
6. The intended recipient received the message.
7. The recipient validated the message.
8. The recipient application processed or acknowledged it.

These events may occur at different times or never occur.

## 3. Proposed states

| State | Meaning | Does not prove |
|---|---|---|
| `created` | Application constructed a message candidate. | Any node accepted it. |
| `locally_accepted` | Local node accepted it under local policy. | It survived a crash. |
| `durably_queued` | Message and recovery metadata were committed to durable storage. | Any peer received it. |
| `forwarding` | A forwarding attempt is in progress. | A peer accepted it. |
| `peer_received` | A directly connected peer received the complete envelope. | Peer persisted or authorized it. |
| `peer_durably_accepted` | Peer committed it under a stated durability contract. | Intended recipient received it. |
| `recipient_received` | Intended recipient node received it. | Recipient validated or displayed it. |
| `recipient_validated` | Recipient validated required syntax, integrity, and applicable authorization. | User saw or acted on it. |
| `application_completed` | Recipient application performed its defined completion action. | Human recipient read or understood it. |

Possible terminal or side states:
- `rejected`: refused by a policy or validation check;
- `expired`: no longer eligible for forwarding;
- `cancelled`: cancelled under the applicable message policy;
- `undeliverable`: policy or routing conditions make delivery impossible under the current attempt;
- `failed`: an implementation error prevented progress;
- `superseded`: replaced by a newer application-level message or operation.

An implementation may use a different internal representation, but its public API and diagnostics must preserve these semantic distinctions.

## 4. Acknowledgement classes

Acknowledgements must identify what event they attest to. Suggested classes:

- **Transport acknowledgement:** bytes or frames were received by a transport peer.
- **Peer acceptance acknowledgement:** peer accepted the envelope for processing.
- **Durable acceptance acknowledgement:** peer committed the envelope and recovery metadata.
- **Recipient acknowledgement:** intended recipient node received the envelope.
- **Validation acknowledgement:** recipient validated the envelope.
- **Application acknowledgement:** recipient application completed its defined operation.

Acknowledgements are claims by the acknowledging node. Their trustworthiness depends on peer authentication, implementation behavior, and the protocol's threat model.

## 5. Retry and duplicate behavior

A future wire specification must define:
- a message identifier and its scope;
- whether retries reuse the same identifier;
- how a receiver detects duplicates;
- how long duplicate records are retained;
- whether application processing is idempotent;
- what happens when a duplicate arrives after deduplication state expires;
- whether acknowledgements themselves can be replayed;
- how a sender reconciles state after losing an acknowledgement.

Exactly-once delivery cannot be assumed merely because a message identifier exists. A practical design generally combines at-least-once forwarding attempts with deduplication and idempotent application handling, while documenting the remaining failure window.

## 6. Expiry and retention

A message profile must define:
- creation time representation and clock assumptions;
- expiry semantics;
- maximum retention at sender, relay, and recipient;
- forwarding or hop limits, if any;
- storage quotas and eviction policy;
- behavior when a node's clock is incorrect;
- whether expiry can be extended and who is authorized to do so.

A relay must not retain data indefinitely merely because the destination is offline.

## 7. Security and privacy considerations

The envelope and its metadata may reveal sender, recipient, route, timing, size, and communication patterns. Encryption of message content does not automatically hide this metadata.

A relay must not infer authorization solely from the fact that it can parse an envelope. Authorization to store, forward, inspect, or publish must be defined by the relevant profile.

## 8. Required integration scenario

The minimum offline-delivery test is:

1. Start nodes A, B, C, and D.
2. Establish a forwarding path A → B → C; keep D offline.
3. Submit a message from A to D.
4. Confirm A reports local acceptance, and only reports durable queueing after the queue commit.
5. Forward to B and C; record peer acceptance separately from recipient delivery.
6. Restart one relay while the message is pending.
7. Reconnect D and resume forwarding.
8. Verify recipient integrity and policy validation.
9. Deliver to the recipient application.
10. Force retries and duplicate frames; verify no duplicate application effect.
11. Verify expiry, quota, and failure behavior in separate negative tests.

The test passes only if state reporting remains accurate across disconnects and restart.

## 9. Open issues

This draft intentionally leaves message-ID construction, envelope encoding, cryptographic protection, routing, hop limits, and exact retry timers to later specifications.
