# Design — ELF Layered Architecture and Native Platform Backends
> Language: English (baseline) | Version: v0.12 | Status: Draft design

## 1. Architecture overview

```text
Apps: CLI / Desktop / Mobile / Web
          |
Application Interfaces / Application Services
          |
Business Services: Messaging, Message Board, Peer, Session,
                   Dictionary, File, Discovery, Notification
          |
ELF Core: Identity and Trust, Protocol and Routing, Crypto Interfaces,
          Peer Context, Lazy Dictionary, Message Lifecycle, Storage/Recovery
          |
Platform Adapters: Network I/O, Filesystem, Database,
                   Crypto Provider, OS Services
```

Dependencies point downward. Core MUST NOT depend on GUI, Web, Qt, GTK, Electron, or a specific window system.

## 2. Module responsibilities

### 2.1 Core

Owns protocol semantics, data models, identity and trust boundaries, message state, Peer/Session semantics, and persistence contracts. It does not own windows, widgets, layouts, or GUI event loops.

### 2.2 Services

Compose Core capabilities into application operations such as `MessagingService`, `MessageBoardService`, `PeerService`, and `SessionService`. Services must not depend on a particular GUI toolkit.

### 2.3 Application Interfaces

Define commands, requests/responses, asynchronous tasks, event subscriptions, error models, and cancellation semantics. GUI, CLI, and an optional Web Gateway access services through these interfaces.

### 2.4 Platform Adapters

Encapsulate operating-system capabilities such as network I/O, filesystem, database, timers, and platform security facilities. Platform differences belong in this layer.

### 2.5 GUI

Provides windows, input, events, rendering, controls, layout, and accessibility. It presents business state and submits user intent; Core/services must revalidate security-sensitive authorization.

### 2.6 Apps

Desktop, Mobile, CLI, and Web are application entry points. Their interaction and deployment capabilities may differ, but they must not independently reimplement protocol, security policy, or business rules.

## 3. Native network I/O

### 3.1 Backend selection

| OS | Backend | Model | Notes |
|---|---|---|---|
| Linux | epoll | Readiness | Start with reliable nonblocking level-triggered I/O; edge-triggering is a later optimization. |
| Windows | IOCP | Completion | Uses OVERLAPPED operations and a completion queue. |
| FreeBSD | kqueue | Event notification | Use appropriate filters such as EVFILT_READ and EVFILT_WRITE. |
| OpenBSD | kqueue | Event notification | Validate platform-specific behavior in the BSD adapter. |
| NetBSD | kqueue | Event notification | Validate platform-specific behavior in the BSD adapter. |
| macOS | kqueue | Event notification | Optional; validate SDK and runtime behavior separately. |

### 3.2 Abstraction principles

epoll/kqueue generally report I/O readiness; IOCP generally reports completion of submitted asynchronous operations. A shared interface should unify operation contracts, lifecycle, and results—not pretend the underlying models are identical.

Suggested concepts:

- `IoBackend`: initialize, submit, wait/collect, cancel, and close.
- `IoOperation`: operation type and ID, connection context, buffer reference, and state.
- `IoCompletion`: operation ID, result, byte count, normalized error, and optional native error code.
- `IoBuffer`: explicit ownership, capacity, valid length, and lifetime.
- `IoContext`: connection and Peer/Session association plus cancellation token.

The API must not promise identical cancellation behavior on every platform. Cancellation is a request; a final completion may still arrive. Define handling for late completion, duplicate completion, and completion during shutdown.

### 3.3 Required edge cases

- Nonblocking sockets and short reads/writes.
- EINTR, EAGAIN/EWOULDBLOCK, and native error mapping.
- Draining to EAGAIN when using epoll edge-triggered mode.
- Keeping IOCP OVERLAPPED structures and buffers alive until completion.
- kqueue registration/removal, descriptor reuse, and close races.
- Races between connection close and in-flight operations.
- Timeouts, cancellation, and final completion notification.
- Per-connection and global queue limits, backpressure, and slow peers.
- Synchronization and wakeup strategy for multi-threaded completion queues.

### 3.4 Linux io_uring

`io_uring` may be an optional future backend, not a v0.12 requirement. First make epoll portable and testable; then evaluate kernel versions, deployment, and security requirements for io_uring.

## 4. Native GUI

### 4.1 Platform mapping

| Platform | Native interface | Notes |
|---|---|---|
| Windows | Win32 API | Native windows, message loop, input, and controls. |
| Linux | X11 / Wayland | Distinct protocols and ecosystems; implement and test separately. |
| BSD | X11 / Wayland | Some shared code is possible, but platform dependencies need separate validation. |
| macOS | Cocoa | Optional future platform. |

X11 and Wayland must not be treated as one backend. Their connection, window, input, and presentation mechanisms differ. A shared GUI semantic layer and some rendering code may be reused, but the platform backends remain distinct.

### 4.2 GUI layers

- `Window`: creation, destruction, title, size, position, show, and hide.
- `EventLoop`: system event dispatch, exit, wakeup, and timers.
- `Input`: keyboard, pointer, optional touch, input methods, and focus.
- `Renderer`: drawing context, primitives, images, text, clipping, and redraw requests.
- `Widget`: buttons, labels, text inputs, checkboxes, lists, menus, and related controls.
- `Layout`: horizontal, vertical, grid, dock, and scrolling layouts.
- `Accessibility`: keyboard navigation, accessible names/roles/states, and system assistive-technology bridges.

### 4.3 Do not build a complete toolkit too early

The first stage should implement only windows, an event loop, and minimal drawing. Add basic controls and layouts later. Font rasterization, text shaping, complex input methods, and accessibility bridges may require system services or independent dependencies; define their interfaces and dependency policy before implementation.

### 4.4 GUI and network event loops

GUI and network I/O loops may have different thread-affinity rules. Prefer a separate I/O executor or worker pool and post state changes to the GUI thread through a thread-safe event queue. Never manipulate native GUI controls directly from an I/O completion thread.

## 5. Web and application clients

The Web Client is another application entry point, not a replacement for ELF Core and not a requirement for centralized hosting.

- Frontend: browser UI, user input, and presentation.
- Optional Gateway: authentication, API translation, HTTP/WebSocket access, or relay; deployment is optional.
- Browser sandbox restrictions affect files, networking, background work, and local secret storage.
- A Web Client must not send private keys or long-term secrets to an untrusted Gateway.
- Web and native apps must follow the same business authorization and protocol semantics.

## 6. Message Board and security boundary

Message Board is a business service, not a GUI submodule. Plain Notice and Encrypted Notice may share a business entry point but require different access policies.

Encoding with a dictionary is not encryption. Private content requires reviewed cryptographic mechanisms and key management. Hiding a Peer identifier also involves traffic metadata, timing, message length, network addresses, and relay paths; hiding an application-level target ID does not guarantee network anonymity.

## 7. Threads and lifecycle

- Core objects must not assume GUI-thread ownership unless explicitly specified.
- Every asynchronous operation must define ownership and termination conditions.
- GUI objects may only be accessed from their owning GUI thread.
- Peer/Session destruction must cancel or invalidate associated operations and safely handle late events.
- Event subscriptions must be removable to prevent callbacks from accessing destroyed objects.

## 8. Suggested directory structure

```text
elf/
├── core/
├── services/
├── interfaces/{application,events,plugins}/
├── adapters/{network,filesystem,database,platform}/
├── gui/{interface,windows/win32,unix/x11,unix/wayland,macos/cocoa}/
├── apps/{cli,desktop,mobile,web}/
├── tests/
├── docs/
└── licenses/
```

This is a target organization, not a claim that the current repository already uses it. Migrate incrementally and avoid a large one-time rewrite.
