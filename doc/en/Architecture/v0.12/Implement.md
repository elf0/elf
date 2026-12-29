# Implement — Staged Implementation Plan
> Language: English (baseline) | Version: v0.12 | Status: Draft design

## 0. Implementation rules

Every stage must:
1. Define input, output, and error semantics.
2. Keep Core independent of GUI toolkits.
3. Provide unit tests and platform integration tests.
4. Document build/run instructions and platform prerequisites.
5. Label unfinished functionality honestly.
6. Avoid duplicating business logic across platform backends.

## 1. Stage A: architecture boundaries and interfaces

Inventory existing C/C++ source and prototypes; classify Core, Service, Adapter, and App responsibilities; define errors, async tasks, cancellation, event subscriptions, object lifetimes, dependency direction, and build targets.

**Acceptance:** Core builds without GUI dependencies; CLI can call at least one business service; an architecture dependency check detects forbidden GUI-to-Core reverse dependencies.

## 2. Stage B: Transport API

Define `IoBackend`, `IoOperation`, `IoCompletion`, `IoBuffer`, and `IoContext`. Specify connect, accept, read, write, timeout, cancellation, close, backpressure, queue limits, and error mapping.

**Acceptance:** documentation explains readiness versus completion; ownership and buffer lifetime are explicit; mock-backend tests pass.

## 3. Stage C: Linux epoll

Start with nonblocking sockets and level-triggered operation. Treat edge-triggered operation as a later optimization.

Test accept/read/write/half-close, short I/O, EAGAIN, EINTR, reset, timeout, cancellation, close races, high connection counts, queue limits, and backpressure.

## 4. Stage D: Windows IOCP

Associate sockets with a completion port, use OVERLAPPED operations, manage operation/buffer lifetimes, and handle completions that arrive after cancellation.

Test accept/connect/read/write, cancellation and close races, duplicate/late completions, multi-threaded completion workers, and memory/queue limits.

## 5. Stage E: BSD kqueue

Adapt EVFILT_READ/EVFILT_WRITE and handle registration, update, deletion, descriptor reuse, normalized errors, timeouts, and close semantics.

Test accept/read/write, short I/O, registration/deletion races, descriptor reuse after close, multiple connections, and backpressure. If macOS is supported, validate its SDK and behavior independently; sharing kqueue does not prove automatic compatibility.

## 6. Stage F: GUI step by step

- **GUI-01 Native Window:** create/destroy, title, size, position, visibility, close requests, and state.
- **GUI-02 Event Loop:** dispatch, keyboard, pointer, focus, window events, exit, wakeup, and timers.
- **GUI-03 Rendering:** drawing context, primitives, images, text, clipping, DPI, scaling, redraw, and resource lifetime.
- **GUI-04 Basic Controls:** Button, Label, TextBox, CheckBox, List, Menu, input methods, clipboard, and focus.
- **GUI-05 Layout:** horizontal, vertical, grid, dock, scroll, minimum size, constraints, and resize.
- **GUI-06 ELF Desktop:** Chat, Message Board, Peer/Session, Dictionary, Settings, and Diagnostics.
- **GUI-07 Accessibility:** keyboard navigation, assistive-technology names/roles/states, high DPI, font scaling, and accessibility tests.

Complete and validate a runnable version on one primary platform before porting each step. Do not treat one platform's implementation as proof of support on another.

## 7. Stage G: application entry points

- CLI for diagnostics, automation, and headless operation.
- Desktop with native GUI.
- Mobile according to selected target platforms and native APIs.
- Web as an independent frontend; Gateway deployment remains optional.

## 8. Quality and acceptance

- Build: independent build configuration for every supported platform.
- Tests: shared behavior tests plus platform-specific tests.
- Reliability: long-running operation, network loss/recovery, resource exhaustion, and shutdown races.
- Performance: connection count, throughput, latency, CPU, and memory baselines.
- Security: input validation, authorization, key boundaries, replay protection, and log redaction.
- Accessibility: keyboard operation and system assistive-technology support.
- Licensing: record source, version, license, and use mode for every external dependency.

## 9. Claims that must wait for evidence

Do not claim all platforms are supported, all GUI code is fully native or dependency-free, epoll/IOCP/kqueue have identical cancellation semantics, Web and native apps have identical system permissions, or the project and all dependencies are CC0/Public Domain before implementation and review establish those facts.
