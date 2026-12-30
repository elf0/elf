# ELF v0.24 — Key Lifecycle and Durable Replay Protection

Adds a metadata-only key lifecycle registry (`ACTIVE`, `RETIRED`, `REVOKED`) and SQLite-persisted key metadata plus strict sequence persistence per synchronization channel. `open_delta` can use the durable guard after AEAD authentication while retaining compatibility with the in-memory guard.

Install the optional AES-GCM dependency using `python3 -m pip install -r requirements-sync.txt`. Run `python3 -m unittest discover -s tests/key_management -v`.

Raw keys, identity authentication, key agreement, secure keystore integration, anti-rollback guarantees, automatic key expiry and forward secrecy remain external or future work. See `doc/en/Architecture/v0.24/`.
