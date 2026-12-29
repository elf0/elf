# Durable Dictionary State and Recovery

**Status:** Working draft; prototype snapshot format v1 is experimental.

## 1. Scope

This specification defines a bounded, versioned local snapshot for the lazy chat dictionary prototype. It persists the dictionary context, materialized entries, pending messages, and a transport-independent description of active synchronization requests. It does not define a network journal or a distributed consensus protocol.

## 2. Snapshot contents

A snapshot contains:

- the exact session, namespace, generation, and manifest digest;
- cached dictionary entries (ID, unit type, text);
- pending messages (message ID and typed literal/reference token sequence);
- active request records (request ID, unresolved entry IDs, attempt count, and remaining timeout duration).

Every pending message belongs to the snapshot's dictionary context. An entry ID may occur in only one active request. Duplicate entry IDs, message IDs, request IDs, or unresolved IDs are rejected.

## 3. Encoding and integrity

Prototype format v1 uses the eight-byte magic `ELFDS001`, a big-endian version field, length-prefixed UTF-8 byte strings, fixed-width unsigned integers, and a trailing CRC-32. The checksum detects accidental corruption; it is not authentication, tamper resistance, or a cryptographic integrity guarantee. The format is local storage only and is not a wire protocol.

Readers must reject unknown versions, malformed lengths, duplicate identifiers, unknown token kinds, trailing bytes, checksum mismatch, and configured resource-limit violations. A failed load must not partially mutate the caller's output object.

## 4. Atomic replacement

On POSIX, the prototype writes a same-directory temporary file, fsyncs it, and renames it over the destination. It then attempts to fsync the parent directory. A successful rename provides atomic visibility on supported local filesystems; directory-sync failure is currently best-effort and is not reported separately. The Windows fallback uses a temporary file and rename but does not yet provide equivalent durability guarantees.

## 5. Recovery procedure

1. Load and validate the snapshot before exposing any restored state.
2. Compare the stored dictionary context with the authenticated session context supplied by the caller. A mismatch requires quarantine or discard; never silently merge generations.
3. Reconstruct the cache from cached entries, subject to current runtime limits.
4. Re-submit pending messages to a fresh lazy dictionary engine. Repeated message IDs must be handled idempotently by the surrounding application.
5. Reconstruct active request scheduling from the stored unresolved IDs, attempts, and remaining timeout. The transport adapter must assign fresh transport correlation/authentication state as appropriate.
6. Reconcile requests with the re-created engine's missing-ID set before transmission. Do not blindly replay a previously transmitted network packet.

## 6. Crash consistency

The atomic snapshot is a complete replacement, not an append-only write-ahead log. A crash before rename leaves the previous snapshot authoritative; a crash after rename exposes the new snapshot, subject to filesystem durability guarantees. Temporary-file cleanup is safe only when the file is known to be an abandoned temporary file for this store.

## 7. Security and privacy

The snapshot may contain private chat text and dictionary entries. Deployments must protect its directory with restrictive permissions and an appropriate backup policy. The prototype does not encrypt snapshots, authenticate their origin, securely erase old storage blocks, or defend against a malicious local user. CRC-32 is only an accidental-corruption check.

## 8. Implementation boundary

`DurableDictionaryStore` serializes and atomically replaces a caller-provided `DurableSnapshot`. It is not yet automatically wired into `LazyDictionaryEngine` or `ReliableSyncTracker`; the caller currently exports/imports the state and reconciles it. No automatic periodic checkpoint, write-ahead log, transactional coupling to message delivery, or exactly-once delivery guarantee is claimed.

## 9. Required tests

The prototype tests round-trip recovery of context/cache/pending messages/request metadata, checksum corruption rejection, no partial output mutation on failed load, and pre-write size-limit rejection. Further work must add process-kill tests around write/fsync/rename, disk-full and permission failures, concurrent writers, filesystem-specific durability tests, and restore reconciliation tests.
