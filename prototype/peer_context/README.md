# ELF Peer Context Prototype (C++17)

This is an experimental, local-only context assessment component. It is not an authentication protocol and does not implement PAKE, device-key registration, transport security, persistence, or encrypted storage.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Model

- A `Scope` is either peer-wide (`session_id` empty) or session-specific (`session_id` non-empty). The two namespaces never implicitly merge.
- Each observation has a source/provenance, consent basis, observation time, expiry and a bounded confidence descriptor.
- Style, habit, MAC and coarse location require explicit opt-in or user entry.
- Expired observations are ignored during assessment and can be physically removed with `expire(now)`.
- A device-key change requires step-up only when both baseline and current key observations are marked `CryptographicallyVerified`. This flag is a caller assertion: the caller must have completed a real cryptographic verification before supplying it.
- IP, MAC, device labels, location, style and habits can never independently trigger step-up.
- Missing history is neutral, not suspicious.

The store is deliberately in-memory. Do not persist its contents using the CRC-only durable dictionary snapshot. Any future persistence must use authenticated encryption, explicit key management, schema versioning and deletion/backup rules.
