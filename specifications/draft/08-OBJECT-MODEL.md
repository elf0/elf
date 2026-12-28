# ELF Object Model

**Document ID:** ELF-OBJECT-MODEL  
**Version:** 0.2-draft  
**Status:** Working proposal for public review  
**Normative status:** Not yet accepted

## 1. Purpose

This document proposes a common object model for data that ELF nodes create, store, exchange, replicate, reference, and render. Messages, files, maps, documentation, language resources, and future application data should be representable without requiring one central server or one application-specific storage engine.

An object is a logical data unit. It is not the same thing as a file, a network packet, a database row, or a physical replica. One object may be encoded as several chunks, stored in multiple places, and presented through different applications.

## 2. Design requirements

- **Local-first:** an object can be created and used locally without network access.
- **Portable:** object identity and content integrity do not depend on a particular path, host, or database.
- **Verifiable:** a receiver can verify the bytes it received against declared integrity metadata.
- **Evolvable:** formats and schemas are versioned; unknown optional fields can be handled safely.
- **Replicable by policy:** replication scope, retention, and access rules are explicit rather than implicitly global.
- **Recoverable:** objects can be exported, backed up, moved, and re-imported without relying on the original node.
- **Privacy-aware:** object metadata and content are disclosed only according to policy and recipient authorization.

## 3. Object vocabulary

- **Object:** a logical, typed unit of data with an identifier and a defined lifecycle.
- **Object type:** a registered or locally namespaced type describing the interpretation of an object.
- **Representation:** a particular byte-level encoding of an object's content.
- **Revision:** a named state or change in the history of a mutable object.
- **Manifest:** metadata describing a representation, its chunks, integrity values, and relevant format information.
- **Chunk:** a bounded byte range or independently verifiable content unit.
- **Reference:** a typed link from one object to another.
- **Replica:** a stored copy of an object or one of its representations.
- **Tombstone:** a retained record indicating that an object or revision was deleted or withdrawn under a defined policy.

## 4. Identity and content integrity

Object identity MUST be independent of its current locator. A path, URL, IP address, database key, or node address is a way to find an object, not its enduring identity.

The model should support at least two identity patterns:

1. **Content-derived identity:** identifies a specific immutable representation by a digest of canonical bytes and relevant type/format context.
2. **Persistent logical identity:** identifies a mutable logical object whose successive revisions have distinct content identities and an explicit relationship to the logical object.

The exact identifier syntax, digest algorithm, canonicalization rules, and collision policy remain open decisions. Implementations MUST NOT silently treat a digest of arbitrary non-canonical bytes as a universal semantic identity.

Integrity verification proves that received bytes match a declared digest. It does not prove authorship, truth, safety, authorization, or correctness.

## 5. Immutable and mutable objects

### 5.1 Immutable objects

An immutable object representation never changes after publication. A change creates a new object identity. Examples may include a published document snapshot, an image, an archived message, or a language-dictionary snapshot.

### 5.2 Mutable logical objects

A mutable logical object has a stable logical identity and one or more revisions. A revision SHOULD be immutable once committed. The history model must identify parent revisions or otherwise explain how concurrent updates relate.

A mutable object specification must define:

- revision identifiers and parent relationships;
- author and authorization evidence;
- ordering semantics, if any;
- concurrent-update and conflict behavior;
- merge rules, if merging is supported;
- deletion and restoration behavior.

No universal last-writer-wins rule is assumed. Wall-clock timestamps alone are not a safe conflict-resolution mechanism.

## 6. Canonical representation and schema evolution

A representation must declare enough information to be interpreted: object type, format/schema identifier, version, character encoding where relevant, and content length or equivalent framing.

A future interoperable profile must define canonical encoding before signatures or content-derived identifiers depend on serialized bytes. Canonicalization must specify such details as field ordering, integer representation, text normalization policy, absent versus null fields, and duplicate-field handling.

Unknown required fields or unsupported major versions must fail closed with a clear error. Unknown optional fields may be ignored only where the format explicitly permits it. Parsers must impose limits on nesting, lengths, counts, decompression, and processing time.

## 7. Chunking and manifests

Large objects MAY be represented by multiple chunks. A manifest SHOULD describe:

- total logical size;
- representation format and version;
- ordered chunk references and each chunk's length;
- integrity metadata for chunks and the complete representation;
- optional media type and content hints;
- any required encryption or access-control envelope metadata.

Chunk boundaries are a transport/storage concern unless a format explicitly makes them semantically meaningful. Reassembly must verify ordering, lengths, and final integrity. Implementations must defend against oversized manifests, integer overflow, duplicate chunks, sparse-allocation abuse, and decompression bombs.

## 8. Authorship, authorization, and confidentiality

These are separate questions:

- **Integrity:** are these the bytes named by the integrity metadata?
- **Authorship:** which key, account, or actor made a verifiable statement about this object or revision?
- **Authorization:** was that actor permitted to create, modify, read, share, or delete it under the applicable policy?
- **Confidentiality:** who can learn the content or metadata?

A valid signature alone does not grant permission. A public object need not be trusted, and an encrypted object need not be authentic. Applications must not collapse these properties into one “trusted” flag.

## 9. References and relationships

References SHOULD include a relationship type and target object identity. Implementations must handle missing targets, cycles, stale references, and untrusted external locators. Fetching a reference must not automatically grant the referenced object authority to execute code or access local resources.

## 10. Replication, retention, and deletion

Each object class or object instance should carry or inherit an explicit policy covering:

- allowed propagation scope (private, selected peers, community, public, or another defined scope);
- eligible replica roles;
- retention/expiry and storage quotas;
- whether forwarding is allowed;
- whether encryption is required;
- deletion/tombstone behavior and policy authority.

Replication is not synonymous with publication. A node must not forward an object merely because it possesses a copy. Policy evaluation must consider both the object's declared policy and the local user's/node's constraints.

Deletion cannot guarantee erasure of every offline or independently controlled replica. A tombstone can communicate a deletion request or authoritative state, but its effect depends on the object policy, recipient behavior, and applicable obligations. User interfaces must state these limits honestly.

## 11. Object lifecycle (proposed)

`created -> locally_committed -> described -> eligible_for_replication -> replicated -> superseded_or_withdrawn`

These are conceptual states, not a required single state machine. A local-only object may never be replicated. A revision may be superseded while older immutable revisions remain available under policy.

## 12. Security and resource requirements

Implementations must validate type and schema identifiers, lengths, encodings, signatures, references, and policy metadata. They must treat imported objects as untrusted input. Resource controls should cover per-object size, aggregate storage, chunk count, nesting depth, decompression ratio, reference traversal, and verification cost.

Content-derived identifiers can reveal that two nodes possess the same content. Applications should consider correlation and dictionary-attack risks, especially for low-entropy or private data. Encryption and privacy-preserving identifiers may be needed for sensitive objects; their design remains profile-specific.

## 13. Interoperability tests

A conforming profile should test:

1. byte-for-byte integrity verification for immutable representations;
2. stable object references after moving replicas between nodes;
3. rejection of malformed, truncated, oversized, and unsupported representations;
4. correct chunk reassembly and detection of missing, duplicated, or reordered chunks;
5. concurrent mutable revisions and documented conflict behavior;
6. authorization failure despite a valid but unauthorized signature;
7. replication-policy enforcement, including refusal to forward private data;
8. tombstone propagation and honest reporting of deletion limits;
9. export/import and recovery without the originating node.

## 14. Open decisions

The following remain undecided: canonical serialization; identifier and digest profiles; signature and encryption profiles; mutable-object concurrency model; revision retention; schema registry and namespace governance; object-policy precedence; tombstone authority and retention; chunking profile; and privacy treatment for content-derived identifiers.

This proposal defines concepts and required questions, not a final wire format.
