# ELF v0.23 — Encrypted Lazy Dictionary Synchronization

Define an authenticated-encryption envelope for revisioned dictionary deltas. The reference adapter uses AES-256-GCM via Python `cryptography`. Protocol schema, algorithm, key ID, peer/session scope, sender, recipient and sequence are authenticated as AAD; the delta body is encrypted and authenticated.

Not implemented: identity verification, key agreement/rotation/storage, network transport, durable replay-state storage, or application integration.
