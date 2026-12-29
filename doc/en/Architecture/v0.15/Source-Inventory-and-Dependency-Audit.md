# ELF v0.15 — Source Inventory and Dependency Audit

**Status:** architecture audit / migration planning; no source relocation is performed by this document.

## 1. Purpose

This document turns the proposed v0.14 directory architecture into a source-grounded migration plan. It records what is actually present in the v0.14 archive, identifies incomplete or inconsistent source references, assigns provisional ownership, and defines dependency rules for future extraction.

The inventory is based on the archived file tree and static inspection of include directives and the legacy Makefile. It is not a successful build report. No claim is made that the current legacy C target compiles.

## 2. Repository facts observed

| Area | Observed contents | Current classification |
|---|---|---|
| `src/` | C headers and programs: `Type.h`, `Stack.h`, `DPool.h`, `Buffer.h`, `Packet.h`, `Io.h`, `Node.h`, `NodeTcp.h/.c`, `Client.c`, `Server.c`, `elf.c`, `Makefile` | Legacy C implementation |
| `include/` | `Elf.h`, `protocol.h` | Public/header surface; ownership and consumers need confirmation |
| `prototype/lazy_dictionary/` | C++17 library, headers, sources, tests, examples | Experimental dictionary/synchronization implementation |
| `prototype/peer_context/` | C++17 peer-context library and test | Experimental peer/session context implementation |
| `specifications/draft/` | Numbered protocol and behavior drafts | Normative-intent drafts, not stable specifications |
| `design/` | File, HTTP, map, chat, distribution notes | Historical/design input; not necessarily current decisions |
| `docs/architecture/` | v0.12 and v0.14 architecture documents | Versioned architecture records |
| `translations/zh-CN/` | Chinese document mirrors | Translation tree; synchronization must be checked |

## 3. Legacy C dependency findings

### 3.1 Confirmed local include relationships

- `Buffer.h` depends on `Type.h` and the C string library.
- `DPool.h` depends on `Type.h` and `Stack.h`.
- `NodeTcp.h` depends on `Type.h`, `Buffer.h`, `DPool.h`, `Packet.h`, standard C headers, and libuv (`uv.h`).
- `NodeTcp.c` and `Client.c` include `Connection.h`.
- `Server.c` includes `Connection.h`.
- `Node.h` conditionally includes `NodeUdp.h` and `NodeTcp.h`.

### 3.2 Missing or inconsistent references in the archived tree

The v0.14 archive does not contain `src/Connection.h`, `src/Connection.c`, or `src/NodeUdp.h`, although the legacy Makefile and source include references expect some of them. The Makefile declares `Connection.o` from `Connection.c`; that source is also absent from the archived tree. Therefore the legacy `src/Makefile` target is structurally incomplete as packaged.

Do not silently create placeholder implementations or remove these references during directory migration. First recover the intended files from authoritative history or decide, with explicit design approval, whether the obsolete path should be retired.

### 3.3 Build-system observations

- The legacy Makefile uses `gcc`, `-luv`, and a minimal `-c -g` compile flag set.
- It does not show explicit include/library discovery, dependency generation, compiler standard selection, or robust clean rules.
- The prototypes have separate CMake projects; they should remain independently buildable during migration.
- `src/elf.c`, `Client.c`, and `Server.c` each define `main`; they are separate executable entry points, not one library target.

These are audit observations, not a request to modernize the build in this step.

## 4. Provisional module ownership map

| Existing file/group | Provisional destination | Reason / boundary |
|---|---|---|
| `src/Type.h` | `core/types/` | Shared primitive aliases; review fixed-width portability before stabilizing |
| `src/Stack.h` | `core/containers/` | Generic intrusive stack; no network or UI dependency |
| `src/Buffer.h` | `core/buffer/` | Buffer bookkeeping; allocator and ownership contracts need documentation |
| `src/DPool.h` | `core/memory/` initially; later `adapters/memory/` if OS-specific | Pool implementation is currently generic-looking but its allocation policy must be inspected |
| `src/Packet.h` | `core/protocol/` or `interfaces/transport/` | Wire-format definitions must be separated from connection implementation |
| `src/Io.h` | `core/events/` or `interfaces/io/` | Abstract event wiring; settle semantics before assigning final owner |
| `src/Node.h` | `interfaces/node/` | Conditional platform/transport aggregation should not remain a core dependency |
| `src/NodeTcp.h/.c` | `adapters/network/libuv/` (legacy) | Direct libuv dependency makes this an adapter, not a portable core module |
| `src/Client.c`, `src/Server.c` | `apps/legacy-client/`, `apps/legacy-server/` | Executable composition and terminal interaction |
| `src/elf.c` | `apps/legacy/` pending inspection | Entry point; purpose must be documented before final ownership |
| `include/Elf.h`, `include/protocol.h` | `interfaces/public/` pending API review | Public headers should not expose private implementation details |
| `prototype/lazy_dictionary/` | `prototypes/lazy_dictionary/` | Experimental implementation; promote only after API and test review |
| `prototype/peer_context/` | `prototypes/peer_context/` | Experimental implementation; not yet a production service |

This mapping is intentionally provisional. A file's name is not sufficient evidence of its semantic ownership.

## 5. Target dependency direction

The allowed dependency direction is:

```text
apps -> services -> core
apps -> interfaces
adapters -> interfaces + platform APIs
services -> interfaces + core
core -> standard language/runtime only
prototypes -> explicitly declared stable interfaces (or remain isolated)
tests -> the unit under test + test support
```

Forbidden dependencies:

1. `core` must not include libuv, epoll, IOCP, kqueue, Win32, X11, Wayland, Cocoa, or GUI toolkit headers.
2. `core` and `services` must not depend on GUI code.
3. An OS adapter must not become a required dependency of protocol/state-machine tests.
4. Applications must not duplicate message, peer, session, dictionary, or security rules.
5. Production modules must not depend on `prototype/` paths. Promotion requires moving or extracting reviewed code behind stable interfaces.

## 6. Migration sequence

### Stage A — establish a trustworthy baseline

- Preserve an immutable copy of the v0.14 archive.
- Recover or explicitly deprecate missing legacy files (`Connection.h/.c`, `NodeUdp.h`).
- Record compiler, libuv, and platform assumptions.
- Add a source inventory and dependency manifest.
- Build each prototype in isolation and record actual results; do not infer success from the existence of CMake files.

### Stage B — extract leaf utilities

- Define ownership and invariants for types, stack, buffer, and pool.
- Add unit tests before moving files.
- Move one module at a time, preserving compatibility wrappers only where needed.
- Avoid broad renames and behavior changes in the same commit.

### Stage C — separate protocol from transport

- Specify packet serialization, framing, byte order, bounds, and versioning.
- Define transport-independent connection and I/O interfaces.
- Keep the current libuv implementation under a clearly named legacy adapter until replacements are tested.

### Stage D — application composition

- Move client/server entry points to separate applications.
- Keep terminal input/output outside core services.
- Introduce platform backends only behind tested interfaces.

### Stage E — prototype promotion

- Review dictionary and peer-context APIs, persistence semantics, failure handling, and security boundaries.
- Promote only modules with stable contracts, tests, and documented compatibility guarantees.

## 7. Acceptance criteria for a real migration

A migration step is complete only when:

- every moved source has one declared owner;
- include paths and build targets are updated together;
- no forbidden dependency direction is introduced;
- unit/integration tests pass on the declared platforms;
- the old and new behavior is compared where compatibility is required;
- documentation and Chinese translation are updated in the same change;
- the archive manifest and checksums are regenerated.

## 8. Risks and unresolved decisions

- Whether `src/elf.c` is an application, an obsolete experiment, or a library bootstrap remains unknown.
- The intended contents of missing `Connection.*` and `NodeUdp.h` must be recovered before a safe legacy build repair.
- `DPool` allocation ownership, thread safety, and lifetime rules are not established by the filename alone.
- Packet wire compatibility cannot be inferred from the current header names; serialization tests and protocol documentation are required.
- Public header compatibility policy for `include/Elf.h` and `include/protocol.h` is unresolved.

## 9. Version boundary

v0.15 adds an evidence-based inventory and migration plan only. It does not move source files, implement native networking backends, replace libuv, implement GUI backends, or certify the legacy C build.
