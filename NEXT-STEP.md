# ELF — Next Engineering Step

Version 0.11 adds a C++17 local peer-context assessment prototype. It does not yet implement password authentication or persistent secure storage.

## Implemented

- `prototype/peer_context/`: bounded peer/session context store and deterministic assessment API.
- Separate peer-wide and session-specific scopes.
- Observation provenance, consent basis, timestamps, expiry and bounded confidence metadata.
- Neutral handling for missing/expired observations.
- Soft deviations for network, MAC, device label, location, style and habit changes.
- Step-up recommendation for a device-key continuity change only when both baseline and current keys are marked cryptographically verified by the caller.
- Explicit scope deletion and expiry cleanup.

## Build/test

```sh
cmake -S prototype/peer_context -B build-peer-context
cmake --build build-peer-context
ctest --test-dir build-peer-context --output-on-failure
```

The existing lazy dictionary prototype remains unchanged. Its three tests and the new peer-context test pass in the development environment.

## Not implemented

- Peer/session password or PAKE handshake.
- Device-key enrollment or cryptographic verification.
- Persistent context storage, authenticated encryption, key management, sync or backup.
- Automatic behavioral profiling or raw message retention.

## Next

Define and test a sensitive-action step-up policy; then select a reviewed PAKE profile and secure-storage provider. Do not store context in the existing CRC-only durable dictionary snapshot.
