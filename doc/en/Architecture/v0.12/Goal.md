# Goal — ELF v0.12
> Language: English (baseline) | Version: v0.12 | Status: Draft design

## 1. Overall goal

Evolve ELF from a codebase primarily organized around networking and protocol prototypes into a layered system that can support multiple application entry points and operating systems. Core protocol, Peer, Session, dictionary, messaging, and security semantics must not be tied to one GUI or operating-system I/O API.

## 2. Goals

- Separate Core, Services, Application Interfaces, Platform Adapters, GUI, and Apps.
- Define native asynchronous networking backends: epoll on Linux, IOCP on Windows, and kqueue on BSD.
- Plan X11 and Wayland backends for Linux/BSD desktops, Win32 for Windows, and optional Cocoa support for macOS.
- Let CLI, Desktop, Mobile, and Web clients reuse the same business semantics.
- Establish an incremental implementation and verification plan for GUI capabilities.
- Reduce licensing risk through dependency, license, and provenance inventories.

## 3. Non-goals

- v0.12 does not require every platform GUI to be completed at once.
- It does not require ELF to implement a complete font, text-layout, graphics, or window-compositing stack.
- It does not treat a browser Web Client as a complete replacement for a native desktop application.
- It does not force IOCP into the readiness model used by epoll/kqueue.
- It does not claim that native APIs automatically make all dependencies CC0 or Public Domain.
- It does not claim production-grade cryptographic security or anonymity without independent review.

## 4. Delivery principles

Each stage must include design notes, implementation scope, automated tests, platform build instructions, and known limitations. Planned or draft modules must be labelled as such; interface declarations must not be presented as working functionality.
