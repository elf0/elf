# ELF v0.12 — Architecture Separation and Native Platform Design

This archive is a **complete project-tree continuation** based on the supplied ELF v0.11 archive, with the v0.12 architecture documentation added. Existing source and prototype files are preserved; this release does not claim that the newly specified platform backends or GUI have been implemented.

## Contents

- `src/`: existing ELF C networking/protocol source from v0.11.
- `prototype/lazy_dictionary/`: existing C++17 lazy dictionary prototype.
- `prototype/peer_context/`: existing C++17 peer-context prototype.
- `design/`, `translations/`: existing project design and translations.
- `Goal.md`, `Design.md`, `Implement.md`: v0.12 top-level architecture documents.
- `docs/architecture/v0.12/`: complete v0.12 documentation set, including license policy and architecture decision records.

## v0.12 architecture decisions

- Separate Core, business services, application interfaces, platform adapters, GUI, and application entry points.
- Linux networking backend: epoll.
- Windows networking backend: IOCP.
- BSD networking backend: kqueue.
- Native GUI direction: Win32 on Windows; X11 and Wayland on Linux/BSD; Cocoa is optional for macOS.
- CLI, Desktop, Mobile, and Web are application clients, not separate protocol implementations.
- GUI frameworks are not mandatory dependencies.

## Status

This is a documentation-and-project-structure release. The platform I/O backends, native GUI toolkit, application services, and Message Board implementation remain planned work unless present in the preserved v0.11 source. No new cross-platform build or runtime test is claimed by this archive.

## Build

See the individual `CMakeLists.txt` files under `prototype/` for the existing C++ prototypes. The legacy C source build instructions remain in `src/Makefile`.
