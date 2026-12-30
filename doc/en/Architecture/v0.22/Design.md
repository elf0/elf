# Design

## Scope model

A `DictionarySpace(peer_id, session_id="")` represents one namespace. An empty session ID means peer-wide scope; a non-empty session ID means a session-local namespace. These stores are physically separate. `DynamicDictionary` provides session-first lookup with peer-wide fallback. A session entry with a different Token ID does not silently replace the peer entry; exact Token ID resolution is deterministic.

## Mutation and revision

Successful insertions and deletions increment a monotonically increasing local revision and append a `put` or `delete` change. Re-inserting an identical record and deleting a missing ID are no-ops. Conflicting content under an existing Token ID is rejected. An `RLock` serializes mutation and snapshot/delta reads within one process.

## Lazy synchronization

`delta_since(revision, limit)` returns a bounded ordered page. The receiver applies contiguous revisions only. Replayed revisions are ignored; a revision gap is rejected so the caller can request a fresh delta or snapshot. Scope and schema must match. Deletions are explicit tombstones in the change stream.

## Integrity and security boundary

Snapshots include a SHA-256 checksum to detect accidental corruption, not malicious modification. Delta messages are not authenticated. The caller must bind the opaque peer/session scope to an authenticated channel and protect transport with an appropriate secure protocol. Dictionary encoding and Token IDs are not encryption. The current implementation retains change history in memory without compaction or durable recovery.
