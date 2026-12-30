# Implementation — ELF v0.24

- `tools/key_management.py`: metadata-only key registry and SQLite durable replay guard.
- `tools/sync_security.py`: `open_delta` uses `accept_envelope` when the supplied guard supports it, preserving the original in-memory guard API.
- `tests/key_management/test_key_management.py`: rotation, revocation, durable restart behavior, channel separation and encrypted-open integration.

Run:
```sh
python3 -m pip install -r requirements-sync.txt
python3 -m unittest discover -s tests/key_management -v
python3 -m unittest discover -s tests/sync_security -v
```

No raw key bytes are written to the registry database. Key provisioning and retrieval remain external.
