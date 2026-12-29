# ELF v0.13 — Bilingual Documentation Organization

ELF v0.13 reorganizes the v0.12 architecture documentation without claiming new runtime functionality.

## Documentation layout

- `GOAL.md`, `DESIGN.md`, `IMPLEMENTATION.md`: project-wide English foundation documents retained from earlier versions.
- `translations/zh-CN/GOAL.md`, `DESIGN.md`, `IMPLEMENTATION.md`: Simplified Chinese counterparts.
- `docs/architecture/v0.12/en/`: English v0.12 architecture specification.
- `docs/architecture/v0.12/zh-CN/`: Simplified Chinese v0.12 architecture specification.
- `translations/zh-CN/docs/architecture/v0.12/`: mirrored Chinese translation path for the project translation tree.
- `docs/architecture/v0.12/`: compatibility entry point for older links.

## v0.12 architecture topics

- Layer separation: Core, Services, Application Interfaces, Platform Adapters, GUI, and Apps.
- Linux epoll, Windows IOCP, and BSD kqueue networking backends.
- Native GUI direction: Win32, X11, Wayland, and optional Cocoa.
- Shared business semantics for CLI, Desktop, Mobile, and Web.
- Message Board security boundaries and dictionary-encoding versus encryption.
- CC0/Public Domain goals and third-party dependency/asset review.

## Status

This is a documentation organization and translation-completion release. It preserves the v0.12 project source tree and prototypes. It does not implement the planned network backends, native GUI, or Message Board service. No new build or runtime test result is claimed.

## Language policy

English is the baseline text for these architecture drafts. Simplified Chinese mirrors the same document structure and must preserve technical meaning, status, and requirement strength. Update both language versions together.
