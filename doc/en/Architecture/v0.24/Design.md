# Design — ELF v0.24

## Key lifecycle

`KeyRegistry` tracks opaque key IDs and the states `ACTIVE`, `RETIRED`, and `REVOKED`. Only an active key is selected for new encryption. Retired keys remain eligible for decryption; revoked keys do not. Activating a replacement retires the prior active entry. The registry metadata can be persisted in SQLite and restored after restart. It stores metadata only: raw key bytes must be supplied by an external `KeyProvider` backed by an OS keystore, HSM, or reviewed secret manager.

## Durable replay protection

`SQLiteReplayGuard` stores the highest accepted sequence per `(sender, recipient, peer, session, key_id)` channel. `BEGIN IMMEDIATE` serializes updates; a sequence is accepted only when it is exactly `highest + 1`. The encrypted envelope is authenticated and decrypted before the durable sequence is advanced.

## Rotation and compatibility

Envelope key IDs identify the key used for a message. During rotation, senders use the new active key while receivers may retain the previous retired key for decryption until its policy deadline. Revocation immediately disables registry-based decryption eligibility. Existing in-memory `ReplayGuard` remains supported.

## Security limitations

SQLite replay state is only as secure as its filesystem, permissions, backup and rollback controls. Restoring an old database can re-enable replay; production deployments need anti-rollback storage or server-side monotonic state. This release does not implement key agreement, identity authentication, secure key persistence, automatic expiry enforcement, or forward secrecy.
