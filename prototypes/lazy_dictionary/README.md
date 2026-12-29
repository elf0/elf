# ELF Lazy Dictionary Prototype

A standalone C++17 local prototype for partial dictionary materialization and lazy chat-token resolution.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/lazy_dictionary_simulator
```

See `../../doc/en/Specification/draft/13-LAZY-DICTIONARY-ENGINE.md` for the API contract and security boundary, and `../../doc/en/Specification/draft/14-LAZY-DICTIONARY-TEST-PLAN.md` for coverage and future fault-injection scenarios.

**Important:** the simulator passes `externally_verified=true` only to stand in for a security adapter. This is not cryptographic verification. Do not use the prototype as a network protocol or production secure messaging implementation.

## Reliable synchronization tracker

`include/elf/reliable_sync.hpp` provides a separate deterministic control-plane state machine for per-entry outcomes and request retry. It supports `Available`, `Unavailable`, and `Unauthorized` results, partial responses, retry deadlines, offline deadline pausing, request expiry, and configurable resource bounds. It is intentionally not wired to the v0.7 engine request queue yet; a future adapter must compose the two components and supply authenticated responses.

The second CTest target (`reliable_sync_tests`) exercises timeout/retry, partial outcomes, offline pause/resume, expiry, response validation, out-of-order independent requests, and quotas. Run `./build/reliable_sync_simulator` to see a small retry/outcome trace.

## Durable snapshots

`include/elf/durable_store.hpp` provides a bounded, versioned snapshot serializer for the dictionary context, cached entries, pending messages, and active request metadata. The format is local-only, big-endian, and protected by CRC-32 for accidental-corruption detection (not security). POSIX builds use a same-directory temporary file, `fsync`, and `rename`; the Windows fallback has weaker durability guarantees.

The store is not yet automatically connected to the engine or retry tracker. The application must export/import state and reconcile restored requests before sending. See `../../doc/en/Specification/draft/16-DURABLE-DICTIONARY-STATE.md` for the recovery contract and limitations. The third CTest target (`durable_store_tests`) checks snapshot round-trip and corruption rejection.
