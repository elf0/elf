# ELF Directory Architecture (v0.14)

**Status:** Proposed architecture; migration has not yet been performed.  
**Scope:** Repository organization, ownership boundaries, documentation, specifications, prototypes, and future platform adapters.

## 1. Objectives

The repository layout must make the distinction between the ELF project and any one implementation visible. It must:

1. Keep principles and normative specifications independent of implementation code.
2. Separate production/reference implementation code from experiments and compatibility snapshots.
3. Keep business logic independent of GUI toolkits and operating-system APIs.
4. Allow CLI, desktop, mobile, and web applications to share services and protocol semantics.
5. Isolate platform-specific network, storage, cryptography-provider, and GUI adapters.
6. Make tests, test vectors, examples, build files, licenses, and generated artifacts discoverable.
7. Support bilingual documentation without creating two competing sources of truth.
8. Permit incremental migration without a disruptive repository-wide rewrite.

## 2. Recommended repository layout

The following is the target layout. Directories marked `planned/` or described as future are not claims that implementations already exist.

```text
elf/
├── README.md
├── VERSION
├── LICENSE
├── CONTRIBUTING.md
├── SECURITY.md
├── CHANGELOG.md
├── CMakeLists.txt                 # top-level orchestration, introduced when migration starts
├── Makefile                       # optional convenience entry point
│
├── project/                       # project identity and governance
│   ├── MANIFESTO.md
│   ├── THOUGHT.md
│   ├── GOAL.md
│   └── governance/
│
├── specifications/                # implementation-independent specifications
│   ├── README.md
│   ├── stable/
│   ├── draft/
│   ├── deprecated/
│   ├── schemas/
│   └── test-vectors/
│
├── docs/                          # explanatory and implementation documentation
│   ├── README.md
│   ├── architecture/
│   │   ├── v0.12/
│   │   └── v0.14/
│   ├── development/
│   ├── operations/
│   ├── security/
│   ├── decisions/                 # ADRs; accepted decisions are immutable records
│   └── images/
│
├── src/                           # current legacy C implementation during migration
│   └── ...
│
├── core/                          # implementation-independent runtime/core library
│   ├── include/elf/core/
│   ├── src/
│   └── tests/
│
├── services/                      # business capabilities; no GUI dependencies
│   ├── messaging/
│   ├── message_board/
│   ├── peer/
│   ├── session/
│   ├── dictionary/
│   ├── files/
│   ├── discovery/
│   └── notification/
│
├── interfaces/                    # stable boundaries between layers
│   ├── application/               # commands, queries, results, cancellation
│   ├── events/                    # event definitions and subscription contracts
│   ├── transport/                 # I/O backend contracts, not OS implementations
│   ├── storage/                   # storage contracts
│   └── crypto/                    # provider contracts and key handles
│
├── adapters/                      # implementations of interfaces
│   ├── network/
│   │   ├── linux/epoll/
│   │   ├── windows/iocp/
│   │   ├── bsd/kqueue/
│   │   └── portable/              # mock and test adapters only unless specified
│   ├── filesystem/
│   │   ├── posix/
│   │   └── windows/
│   ├── storage/
│   ├── crypto/
│   └── os/
│
├── gui/                           # optional GUI toolkit abstraction and backends
│   ├── interface/
│   ├── windows/win32/
│   ├── unix/x11/
│   ├── unix/wayland/
│   └── macos/cocoa/
│
├── apps/                          # executable entry points, composition only
│   ├── cli/
│   ├── desktop/
│   ├── mobile/
│   └── web/
│
├── prototypes/                    # experimental, non-normative implementations
│   ├── lazy_dictionary/
│   └── peer_context/
│
├── tests/                         # cross-module and conformance tests
│   ├── conformance/
│   ├── integration/
│   ├── interoperability/
│   ├── security/
│   └── fixtures/
│
├── examples/                      # small usage examples, not production apps
├── tools/                         # developer and maintenance utilities
├── packaging/                     # distribution metadata and packaging scripts
├── licenses/                      # third-party notices and dependency inventory
├── translations/                  # translations of project content
│   └── zh-CN/
└── build/                         # ignored generated output; never committed
```

## 3. Layer ownership and dependency direction

The intended dependency direction is:

```text
apps -> GUI (optional) -> application interfaces -> services -> core
                                         services/core -> interfaces
adapters ------------------------------> interfaces
```

More precisely:

- `core/` owns domain types, protocol-independent state machines, identity/trust abstractions, validation primitives, and lifecycle rules. It must not depend on GUI, application entry points, or concrete OS APIs.
- `services/` owns user-visible business operations and orchestration. It may depend on `core/` and interface contracts, but not on concrete GUI classes.
- `interfaces/` owns contracts and shared boundary types. It must not include concrete backend headers.
- `adapters/` implements interfaces and may depend on OS APIs and approved third-party libraries. Dependencies must point inward through contracts, not leak platform types into core APIs.
- `gui/` owns presentation primitives and platform GUI integration. GUI widgets call application interfaces; they do not own protocol/security decisions.
- `apps/` composes services, adapters, and presentation into executables. It should contain minimal business logic.
- `prototypes/` may depend on core contracts but must not become a hidden production dependency. Promotion requires review, specification alignment, and tests.

No dependency cycle is allowed between these layers. A service must not include a GUI header; a core module must not include `uv.h`, Win32, X11, Wayland, Cocoa, Qt, or GTK headers.

## 4. Network backend placement

The common I/O contract belongs in `interfaces/transport/`. Concrete implementations belong under `adapters/network/`:

- Linux `epoll`: readiness-based event notification.
- Windows `IOCP`: completion-based asynchronous I/O.
- BSD `kqueue`: event notification; validate each supported BSD independently.
- macOS `kqueue`: optional, separately tested target.
- `io_uring`: future optional Linux backend, not a baseline requirement.

Do not force readiness and completion backends into identical internal mechanics. The common contract must define operation IDs, buffer ownership, completion delivery, cancellation requests, late completions, deadlines, backpressure, and shutdown behavior.

## 5. GUI placement

`gui/interface/` defines only the minimum shared presentation contract. Platform implementations remain separate:

- Windows: Win32.
- Linux/BSD: X11 and Wayland are separate backends.
- macOS: Cocoa, optional until supported and tested.

The first implementation milestone should cover a native window, event loop, input, and minimal drawing. Do not create a complete widget toolkit before text shaping, IME, accessibility, DPI, clipboard, and font licensing strategies are documented. GUI code must run on its owning UI thread; network completions are marshalled through a thread-safe event queue.

## 6. Documentation and language policy

Use English as the canonical source text for shared project documentation and specifications unless a document explicitly declares another governance rule. Store Chinese translations under `translations/zh-CN/` with the same relative path as the source:

```text
docs/architecture/v0.14/en/Directory-Architecture.md
docs/architecture/v0.14/zh-CN/Directory-Architecture.md
translations/zh-CN/docs/architecture/v0.14/Directory-Architecture.md
```

The first pair is the language-specific architecture record. The `translations/` copy is a compatibility mirror for the existing repository convention. It must be generated or checked against the language-specific Chinese file; it must not become a third independently edited version.

At the repository root, keep only short entry-point documents and stable project metadata. Detailed architecture, API, platform, and module documentation belongs under `docs/`. Avoid duplicate `Goal.md`/`GOAL.md`, `Design.md`/`DESIGN.md`, and `Implement.md`/`IMPLEMENTATION.md` as independently maintained documents. During migration, retain old names as compatibility pointers or clearly mark one as canonical.

## 7. Mapping from the current repository

| Current path | Target location | Migration action |
|---|---|---|
| `MANIFESTO.md`, `THOUGHT.md`, `GOAL.md` | `project/` | Move after updating links; keep root README pointer. |
| `specifications/draft/` | `specifications/draft/` | Keep; later add `stable/`, `deprecated/`, schemas, and vectors. |
| `design/*.txt` | `docs/legacy-design/` or `docs/design-notes/` | Preserve history; do not silently reinterpret as normative specs. |
| `src/*`, `include/*` | `src/legacy/` or a clearly named `legacy/` subtree | First document ownership; split only after dependency analysis. |
| `prototype/*` | `prototypes/*` | Rename when all build scripts and links are updated. |
| `docs/architecture/v0.12/` | `docs/architecture/v0.12/` | Preserve as historical architecture record. |
| `docs/architecture/v0.14/` | `docs/architecture/v0.14/` | Add this directory architecture proposal. |
| `translations/zh-CN/*` | `translations/zh-CN/*` | Keep the established translation mirror; validate parity. |
| `build/` | `build/` | Generated and ignored; never source-controlled. |

The existing C networking code uses libuv (`uv.h`) in `src/NodeTcp.h`; it is therefore not a native epoll/IOCP/kqueue implementation. Keep it as the current legacy/portable implementation until a replacement backend is implemented and tested. Do not move it into a platform-native backend directory merely because it performs networking.

## 8. Naming conventions

- Use lowercase `snake_case` for implementation directories and module names.
- Use stable, descriptive file names; retain established specification numbering.
- Use `include/elf/...` for public headers and private headers beside implementation files.
- Prefix platform-specific code with its platform/backend directory rather than suffixing every file.
- Keep tests adjacent to a small module for fast unit tests; put cross-module tests in top-level `tests/`.
- Do not check in generated build products, caches, binaries, or temporary files.

## 9. Migration plan

1. **Inventory:** record current source files, build targets, dependencies, tests, and include relationships.
2. **Documentation-only:** add this proposal and update README navigation. No source moves.
3. **Prototype naming:** optionally rename `prototype/` to `prototypes/` in one mechanical change; update all links and build paths.
4. **Legacy isolation:** move current C files as a unit to `legacy/c/` only after verifying Makefile paths and external consumers.
5. **Interface extraction:** define transport, storage, and crypto contracts without moving business logic prematurely.
6. **Core/services split:** move code only when ownership and dependency direction are proven by build and dependency checks.
7. **Platform adapters:** add epoll, IOCP, and kqueue separately with backend-specific tests.
8. **GUI:** add native backends incrementally, beginning with one supported platform.

Each move must be a separately reviewable commit with updated build scripts, documentation links, and tests. Keep compatibility shims where external users may rely on old include paths.

## 10. Acceptance checklist

- [ ] Every directory has one documented owner and purpose.
- [ ] Core has no GUI or OS-backend dependency.
- [ ] Services have no GUI-toolkit dependency.
- [ ] Platform-specific headers do not leak through public core/service interfaces.
- [ ] Each backend has its own build and integration tests.
- [ ] Prototypes are visibly marked experimental.
- [ ] Specifications remain implementation-independent.
- [ ] English/Chinese documentation paths and translation parity are checked.
- [ ] Legacy paths and migration status are documented.
- [ ] No unimplemented directory is represented as a completed subsystem.
