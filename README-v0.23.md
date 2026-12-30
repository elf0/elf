# ELF v0.23 — Encrypted Lazy Dictionary Synchronization

Adds an AES-256-GCM envelope for revisioned dictionary deltas, authenticated metadata/scope binding and strict monotonic replay checking. Install the optional dependency with `python3 -m pip install -r requirements-sync.txt`; run `python3 -m unittest discover -s tests/sync_security -v`.

Identity authentication, key agreement/rotation/storage, transport, persistent replay state and application integration are not implemented. See `doc/en/Architecture/v0.23/`.
