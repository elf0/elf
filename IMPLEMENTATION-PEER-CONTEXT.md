# Peer Context Prototype — Implementation and Review

## Scope

Version 0.11 adds an isolated C++17 peer/session context component. It evaluates local observations and returns deterministic, explainable deviations. It does not authenticate a person, infer legal identity, or decide that a peer is malicious.

## Design refinements

1. **Separate identity from context.** A peer reference, session identifier, verified device key, route endpoint, device label and communication profile are distinct values.
2. **Use two explicit scopes.** Peer-wide and session-specific observations are separate namespaces. This avoids accidental cross-session contamination. A caller may assess both scopes independently and present the combined results, but must retain their origins.
3. **Treat provenance as first-class data.** `Observed`, `PeerAsserted`, `LocallyEntered`, `Inferred` and `CryptographicallyVerified` are not interchangeable. The last value is a caller assertion that must only be used after real key verification.
4. **Do not build a fake identity score.** The API returns named deviations and an overall review severity. Confidence is descriptive metadata, not a probability that the peer is genuine.
5. **Distinguish key continuity from a crypto failure.** A verified device-key change requires step-up before sensitive actions, but may be legitimate rotation or device replacement. It is not proof of compromise.
6. **Make unknown neutral.** Missing, expired or unobservable fields do not count as mismatches.
7. **Require consent for sensitive context.** MAC, coarse location, style and habit observations require explicit opt-in or user entry.
8. **Do not persist prematurely.** The current durable dictionary store uses CRC for corruption detection, not authenticated encryption. It must not hold this private context.

## API

`PeerContextStore::add` validates scope, identifiers, value bounds, timestamps, confidence and consent. `assess` compares each current value to the newest unexpired baseline of the same kind in exactly the requested scope. `expire` removes expired records. `erase_scope` removes one peer or session profile.

The caller must validate current observations before assessment. In particular, `CryptographicallyVerified` must never be assigned based on a peer-provided string or device label.

## Limitations

- In-memory only; no storage encryption, key management, backup, synchronization or audit log.
- No PAKE/password functionality. Password authentication requires selecting and integrating a maintained PAKE implementation after threat-model and interoperability review.
- No automatic learning from raw messages. Style/habit values are opaque user-approved summaries.
- No network/MAC/location discovery. The transport adapter must report only values it can actually observe and their provenance.
- No time source is selected; callers provide Unix seconds. Production code should use a trusted wall clock for expiry and monotonic time for in-process deadlines.
- No cryptographic protocol or wire format is defined.

## Build and tests

```sh
cmake -S prototype/peer_context -B build-peer-context
cmake --build build-peer-context
ctest --test-dir build-peer-context --output-on-failure
```

The tests cover consent enforcement, expiry, peer/session isolation, neutral unknown state, soft network/style deviations, and verified device-key continuity changes.

## Next engineering work

1. Add a reviewed security policy object for sensitive-action classes and step-up requirements.
2. Add a secure storage adapter only after selecting a platform key store and authenticated-encryption library.
3. Define device-key enrollment, rotation, revocation and recovery state machines.
4. Select a maintained PAKE profile and test vectors; keep peer password and session password credential namespaces independent.
5. Add property-based/fuzz tests for untrusted observation input and serialization before any persistence layer exists.
