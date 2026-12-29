# ELF v0.12 — Architecture Separation and Native Platform Design
> Language: English (baseline) | Version: v0.12 | Status: Draft design

**Status:** Design proposal (draft). This document set describes intended architecture; it does not claim that the specified platform backends or GUI have been implemented.

## Reading order

1. [Goal](Goal.md) — scope, goals, and non-goals.
2. [Design](Design.md) — layers, module boundaries, native I/O, GUI, and application entry points.
3. [Implement](Implement.md) — staged implementation and acceptance plan.
4. [License Policy](License-Policy.md) — CC0/Public Domain goals and dependency compliance.
5. [Decision Records](Decision-Records.md) — accepted design decisions and constraints.

## Decisions at a glance

- Core and business services do not depend on a GUI toolkit.
- Linux uses epoll, Windows uses IOCP, and BSD uses kqueue; macOS kqueue support is optional and requires separate validation.
- Native GUI backends are planned for Win32, X11, and Wayland; Cocoa is optional.
- CLI, Desktop, Mobile, and Web are application entry points that share business semantics.
- A common I/O contract must preserve the differences between readiness-based and completion-based APIs.
- Native APIs do not automatically make the project or its dependencies CC0/Public Domain.
