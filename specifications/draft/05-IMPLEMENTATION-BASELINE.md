# ELF Implementation Baseline Audit

**Audit basis:** uploaded repository snapshot, `master` at `798a441760a26d5943d4b5652a755dc0cc8a05c2`  
**Scope:** tracked source tree and build metadata; not a full security audit.

## 1. Repository facts

The snapshot contains:
- C source files under `src/`;
- public headers under `include/`;
- a libuv-based TCP prototype;
- a small Makefile;
- conceptual documents and historical design notes.

The code is an early transport/packet experiment. It is not yet a complete ELF node runtime or an implementation of the broader goals.

## 2. Build-system inconsistencies

The tracked `src/Makefile` names `Server.o`, `Client.o`, and `Connection.o`, and refers to `Connection.c` and `Connection.h`. The tracked tree instead contains `NodeTcp.c` and `NodeTcp.h`; it does not contain `Connection.c` or `Connection.h`.

`src/Node.h` conditionally includes `NodeUdp.h`, which is not present in the tracked tree.

The `clean` rule runs `rm *.o` without `-f`, so it fails when no object files exist. The build metadata must be reconciled with the actual source tree before it can be treated as a reproducible build.

## 3. Protocol and architecture gaps

The source contains packet structures and comments describing channel, verification, encryption, dispatch, and data layers. The current headers do not establish a complete interoperable wire protocol.

Specific gaps:
- `src/Packet.h` uses a C struct as a packet header but does not define byte order, canonical serialization, alignment rules, or a version-negotiation exchange.
- The packet type enum is a prototype enumeration, not a stable registry with compatibility rules.
- Verification and encryption are described as optional layers, but this snapshot does not define a secure-channel handshake, authenticated key exchange, replay defense, or key lifecycle.
- No durable store-carry-forward queue is defined.
- No persistent object format, object identifier, replication contract, or recovery procedure is defined.
- No discovery, peer identity, authorization, or relay trust model is complete.
- No conformance vectors or cross-implementation tests are present.

The older `include/protocol.h` has a different packet header and packet type model from `src/Packet.h`. This is a design divergence that must be resolved before either is used as a normative protocol.

## 4. Recommended treatment of existing code

Do not delete the prototype merely because it is incomplete. Preserve it as historical implementation evidence. Before reusing it:
1. make the build reproducible;
2. identify which code is genuinely reusable;
3. separate transport framing from logical message semantics;
4. replace native-struct wire assumptions with explicit serialization;
5. add parser bounds and malformed-input tests;
6. add lifecycle and ownership rules for libuv handles and buffers;
7. test clean shutdown, partial reads, partial writes, disconnects, and restart recovery.

The prototype should not dictate identity, routing, storage, or security semantics.

## 5. Immediate engineering sequence

1. Repair build metadata and missing-file references without changing protocol behavior.
2. Add a minimal build/test target and CI recipe.
3. Document current packet framing as legacy/prototype only.
4. Add unit tests for buffer growth, framing, partial input, and invalid packet sizes.
5. Define the first accepted node and message specifications before implementing persistence or relay behavior.
6. Implement the offline A → B → C → D scenario against the accepted message lifecycle.

## 6. Audit limitations

This audit is based on the supplied snapshot. It does not claim to have run every supported compiler/platform combination, fuzzed the parser, or performed a cryptographic review. Any security claims require a separate threat-model-driven assessment.
