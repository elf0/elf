# Architecture Decision Records
> Language: English (baseline) | Version: v0.12 | Status: Draft design

## ADR-001: Separate Core from GUI

**Status:** Accepted (design)

**Decision:** Core and business services must not depend on a specific GUI toolkit. GUI clients call services through Application Interfaces.

**Rationale:** Supports CLI, Desktop, Mobile, and Web entry points; enables headless tests; prevents UI lifecycle concerns from leaking into protocol and business logic.

## ADR-002: Use native platform network I/O

**Status:** Accepted (design)

**Decision:** Linux uses epoll, Windows uses IOCP, and BSD uses kqueue. macOS may use kqueue but requires independent validation.

**Rationale:** Use mature native I/O facilities without requiring a third-party networking framework.

**Constraint:** Readiness and completion are different models. The public API unifies operation contracts, lifecycle, and results without assuming identical underlying behavior.

## ADR-003: Native platform GUI

**Status:** Accepted (design)

**Decision:** Use Win32 on Windows; support X11 and Wayland separately on Linux/BSD; treat Cocoa on macOS as optional. Implement incrementally.

**Rationale:** Avoid mandatory dependence on a large GUI toolkit and keep platform capabilities/deployment controllable.

**Constraint:** Native APIs do not mean zero dependencies or automatic CC0 compliance. Fonts, icons, rendering, input methods, and accessibility still require design and review.

## ADR-004: Web is an independent application entry point

**Status:** Accepted (design)

**Decision:** Web reuses business semantics but respects browser sandbox constraints. A Gateway is optional and does not impose a centralized architecture.

**Rationale:** Keeps Web technology constraints out of Native Core while enabling browser access.

## ADR-005: Implement GUI incrementally

**Status:** Accepted (design)

**Decision:** Implement Native Window, Event Loop, Rendering, Basic Controls, Layout, ELF Desktop, and Accessibility in that order.

**Rationale:** Each stage can be built, verified, and ported independently, reducing the risk of attempting a complete GUI toolkit at once.
