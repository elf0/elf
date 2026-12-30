# Implementation

- `tools/sync_security.py`: AES256GCM adapter, `seal_delta`, `open_delta`, `ReplayGuard`.
- Dependency: `cryptography`; imported when AES256GCM is instantiated.
- Tests: `tests/sync_security/test_sync_security.py`.

```sh
python3 -m pip install cryptography
python3 -m unittest discover -s tests/sync_security -v
```

This is a protocol building block, not a complete secure transport. Key exchange, identity authentication, durable replay recovery and network integration are outside this release.
