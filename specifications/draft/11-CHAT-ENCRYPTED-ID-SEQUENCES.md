# Encrypted Chat Token-ID Sequences

**Document ID:** ELF-CHAT-ENCRYPTED-ID-SEQUENCES  
**Version:** 0.1-draft  
**Status:** Working proposal for public review  
**Normative status:** Not yet accepted

## 1. Goal

ELF chat should be able to transmit a protected sequence of dictionary entry IDs and literal/escape segments instead of transmitting the human-readable message body as ordinary plaintext on the transport. The sequence is interpreted only with the correct session dictionary context. The encoded sequence MUST be protected by authenticated encryption before it is exposed to an untrusted transport or relay.

This is a representation and privacy design, not a claim that numeric IDs alone provide encryption. IDs are not ciphertext. Encryption, integrity, peer authentication, replay protection, and key lifecycle are separate mandatory security functions.

## 2. Conceptual processing pipeline

A logical sending pipeline is:

```text
User text
  -> language detection / segmentation
  -> choose word, phrase, sentence, grapheme or literal units
  -> resolve units in the session dictionary
  -> construct typed token-ID sequence + literal escapes
  -> bind session, dictionary generation and message sequence
  -> serialize using a negotiated canonical profile
  -> authenticated encryption
  -> transport / store-carry-forward relay
```

The receiving pipeline reverses these steps only after successful authentication and context validation:

```text
Encrypted envelope
  -> authenticate and decrypt
  -> validate session / replay / dictionary context
  -> resolve IDs using the exact dictionary generation
  -> decode literal escapes and boundaries
  -> reconstruct text
  -> deliver to the chat application
```

The exact order of compression, framing, and encryption must be specified by a future wire profile. As a security baseline, do not compress attacker-controlled and secret data together in a way that exposes compression-length oracles.

## 3. Typed token sequence

The plaintext presented to the encryption layer is a structured sequence, not an untyped array of integers. Conceptually it may contain:

```text
ChatTextSequence
  format_profile
  session_id
  dictionary_namespace_id
  dictionary_generation_or_digest
  message_sequence
  segments[]

Segment
  kind: dictionary_ref | literal | boundary | control
  unit_type: grapheme | word | phrase | sentence_pattern | sentence | ...
  entry_id (dictionary_ref only)
  literal_bytes (literal only; text encoding declared)
  boundary/control data (as defined by profile)
```

This is illustrative pseudostructure, not a finalized wire schema. A future profile must define canonical serialization, integer bounds, text encoding, segment limits, and validation rules. It must reject ambiguous encodings and integer overflow.

The receiver MUST validate that each dictionary reference exists in the bound namespace and generation and that the declared unit type is compatible with the referenced entry. It MUST reject unknown control values and malformed literal encodings.

## 4. Authenticated encryption envelope

The encoded sequence MUST be encrypted and integrity-protected using an authenticated-encryption construction selected by a future security profile. The envelope must be cryptographically bound to the intended session and relevant protocol context. The design must define nonce uniqueness, key derivation, key rotation, sender/receiver direction, replay windows, and failure behavior.

The outer envelope should expose only the metadata required for routing and protocol operation. Any visible session identifier, sender locator, length, timing, or message type is potential metadata leakage and must be assessed explicitly. Sensitive dictionary identifiers and token sequences belong inside the authenticated ciphertext wherever practical.

A relay that cannot decrypt a message may still store and forward the opaque envelope according to retention and authorization policy. End-to-end confidentiality must not depend on trusting that relay.

## 5. Dictionary-context binding

Every encrypted token sequence MUST be bound to one exact session dictionary context. At minimum, the authenticated plaintext or associated authenticated data must bind:

- session identity;
- dictionary namespace;
- dictionary generation or collision-resistant manifest digest;
- tokenization and normalization profile identifiers/versions;
- message sequence and sender context.

A dictionary ID without this context is not decodable and MUST NOT be interpreted. A receiver MUST NOT fall back to a different dictionary with matching numeric IDs. If context validation fails, decoding stops and the receiver requests synchronization or reports a protocol error.

The session context itself must be authenticated. A malicious relay must not be able to substitute a different dictionary generation, reorder updates, or cause a message to be decoded under another session's mapping.

## 6. Dictionary update ordering

If message M references entry E introduced by dictionary update U, the receiver must have authenticated and accepted U before decoding M. This dependency can be satisfied by:

1. reliable ordered delivery and acknowledgement of U before M;
2. a message carrying a self-contained authenticated dictionary delta for E; or
3. a previously verified snapshot/delta chain proving E is present.

The protocol must tolerate duplicate, delayed, and reordered envelopes. Message sequence numbers and dictionary generations serve distinct purposes and must not be conflated. Acknowledging receipt of ciphertext is not the same as acknowledging successful dictionary resolution or application delivery.

## 6A. Lazy dictionary resolution

A receiver may authenticate and retain an encrypted token sequence before it has all referenced dictionary entries. Missing entries SHOULD be fetched lazily under the exact dictionary context, and the message MUST remain unresolved until the required mappings are verified. Dictionary requests and responses are themselves authenticated protected messages; a relay does not need plaintext access. See `12-CHAT-LAZY-DICTIONARY-SYNC.md`.

## 7. Unknown units and fallback

An encoder must not force every input span into a dictionary. Unknown, rare, sensitive, or unsupported text may be represented as a literal/escape segment inside the encrypted sequence. Literal fallback preserves correctness when peers have different dictionaries or when an update has not yet been acknowledged.

Literal content is still encrypted. The implementation should consider whether sending a literal reveals a rare expression to the recipient (which is expected for a chat) or to other participants/relays (which must not happen absent authorization). It must not silently map an unknown unit to a different known entry.

## 8. Security properties and limits

The design aims to provide, when implemented with a reviewed security profile:

- confidentiality of token IDs and literal text against transport observers;
- integrity and authenticity of the protected sequence;
- binding to the intended peer/session and dictionary generation;
- replay detection and message ordering semantics;
- opaque store-and-forward behavior for relays.

It does NOT by itself hide:

- who communicates with whom, if routing metadata exposes that fact;
- message timing, frequency, direction, or approximate size;
- endpoint/network metadata visible to transports;
- the fact that dictionary updates occur, if update traffic is observable;
- information leaked by a compromised endpoint, recipient, or local dictionary store.

Encryption cannot prevent an authorized recipient from reading and copying the reconstructed text. It also cannot make an untrusted endpoint trustworthy.

## 9. Compression and side channels

ID sequences may reduce payload size, and compression may be considered. However, dictionary encoding and compression can create length side channels. Implementations MUST NOT mix attacker-controlled text and secrets in a compression context where an observer can repeatedly measure ciphertext lengths and infer secret content. Padding, batching, disabling compression for sensitive messages, or isolating compression contexts may be necessary.

The dictionary itself may reveal topics through entry additions. Delayed or batched dictionary updates and message-local literal segments can reduce some leakage, but do not eliminate all traffic analysis.

## 10. Failure handling

The receiver must fail closed on authentication failure, invalid session binding, replay, malformed sequence, unknown mandatory profile, or invalid dictionary context. It must not display guessed text as if it were verified content.

For a missing dictionary generation, the receiver may request a verified snapshot or delta. The sender must retain enough state to retransmit it while dependent messages remain pending. If recovery is impossible, the application should report that the message cannot currently be decoded rather than silently corrupting it.

## 11. Conformance scenarios

A future interoperable implementation should test:

1. Correct decoding with matching session and dictionary generation.
2. Rejection when the same numeric ID maps to a different entry in another session.
3. Rejection of modified ciphertext, associated data, or dictionary context.
4. Replay rejection and duplicate-envelope idempotence.
5. Correct handling of update-before-message dependencies under loss and reordering.
6. Literal fallback for unknown words, phrases, names, and sentences.
7. Safe recovery when a dictionary delta or snapshot is missing.
8. Opaque relay storage and forwarding without relay access to plaintext.
9. Bounded parsing for malformed, oversized, or deeply nested sequences.
10. Tests for compression-length leakage and metadata exposure.

## 12. Decisions deferred

No cipher, key exchange, signature algorithm, KDF, nonce format, canonical serialization, integer encoding, compression algorithm, padding policy, or outer routing header is selected here. These choices require a separate security and wire-protocol review, cryptographic agility, and interoperable test vectors. Do not invent a custom cipher or treat dictionary IDs as a cryptographic primitive.
