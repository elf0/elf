# v0.16 — Directory Layout Migration

## Status

This release performs a physical documentation and source-tree reorganization. It does not claim that the target architecture is fully implemented or that the legacy application is production-ready.

## Accepted layout

The repository uses two language roots for documentation and one source root:

```text
elf/
├── doc/
│   ├── en/                 # English reference documentation
│   └── zh/                 # Simplified Chinese translations
├── src/
│   ├── core/
│   ├── services/
│   ├── interfaces/
│   ├── adapters/
│   ├── gui/
│   ├── apps/
│   └── legacy/             # Preserved historical C/libuv code
├── prototypes/
├── tests/
├── examples/
├── tools/
├── assets/
├── packaging/
└── licenses/
```

All documentation categories are grouped under `doc/en` and `doc/zh`. Within each language tree, content is grouped by subject (`Architecture`, `Design`, `Specification`, and so on), not by separate top-level documentation roots. Matching documents use the same relative path in both language trees wherever a translation exists.

## Migration performed

- Moved English project documents into `doc/en/`.
- Moved Simplified Chinese documents into `doc/zh/` and merged the former `translations/zh-CN/` tree.
- Consolidated architecture history under `doc/{en,zh}/Architecture/vN/`.
- Consolidated historical design notes under `doc/{en,zh}/Design/`.
- Consolidated draft specifications under `doc/{en,zh}/Specification/draft/`.
- Renamed `prototype/` to `prototypes/`.
- Moved the historical C source files under `src/legacy/`; the new module directories are ownership boundaries, not claims of completed implementation.
- Preserved the public headers under the existing top-level `include/` directory to avoid silently changing historical include paths.

## Historical source recovery

The original repository archive contains Git history. The history shows that `src/Connection.h` was added in commit `e618a9d`, and `src/Connection.c` plus an updated `src/Connection.h` were present in commit `7eb3be9` (`Split connection code`). The files were deleted in a later commit when the I/O code was reorganized. This release restores those exact historical file contents from commit `7eb3be9` into `src/legacy/`.

The inspected Git history contains no `src/NodeUdp.h` (or corresponding UDP implementation). It is therefore not restored or fabricated. `Node.h` includes it only when `NODE_UDP` is defined; enabling that option remains unsupported until the original UDP implementation is recovered or a separately reviewed replacement is designed.

## Source ownership and dependency boundaries

- `src/core/` must depend only on the language runtime and explicitly approved portable primitives.
- `src/services/` may depend on `core` and stable interfaces, but not GUI or platform APIs.
- `src/interfaces/` defines contracts and protocol-independent abstractions.
- `src/adapters/` contains OS and transport integration, including the preserved libuv adapter boundary.
- `src/gui/` contains native GUI backends and shared GUI contracts.
- `src/apps/` contains executable entry points and composition roots.
- `src/legacy/` is isolated historical code. New production modules must not depend on it.
- `prototypes/` remains experimental and must not become a production dependency without review and promotion.

## Build and validation policy

The legacy code is not declared buildable merely because the missing Connection files were recovered. A build requires a compatible C compiler and libuv development headers/libraries. The UDP path is unavailable. The code also contains separate `main` functions in the client, server, and `elf.c` translation units, so these are distinct executables rather than one combined program.

Validation for this release consists of archive integrity, source-tree inventory, recovered-file provenance, and bilingual document-layout checks. Any compile result is reported separately and must be reproduced in an environment with the required dependencies.

## Non-goals

- No speculative `NodeUdp.h` implementation.
- No automatic conversion of the legacy libuv code into epoll, IOCP, or kqueue adapters.
- No claim that empty target directories contain production modules.
- No protocol, cryptographic, or wire-format redesign in this directory-only release.

## Validation results in the authoring environment

- `prototypes/lazy_dictionary`: CMake configure and build succeeded; all 3 CTest tests passed.
- `prototypes/peer_context`: CMake configure and build succeeded; its 1 CTest test passed.
- `src/legacy`: the build was attempted but could not proceed because this environment does not provide the libuv development package or `uv.h`. The Makefile now reports this prerequisite explicitly. No legacy build success is claimed.
- The restored `Connection.c` and `Connection.h` SHA-256 hashes match the blobs from Git commit `7eb3be9` exactly.
- English and Chinese architecture version directories have matching file paths for v0.12 through v0.16.
