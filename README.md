# ELF Foundation Documents

**LIGHT. PROPAGATE. FOREVER.**

This package preserves ELF's conceptual foundation and adds an experimental local prototype without making it the canonical implementation.

## Reading order
1. `MANIFESTO.md` — declaration and invitation.
2. `GOAL.md` — outcomes ELF seeks to make possible.
3. `THOUGHT.md` — principles, values, freedoms, and boundaries.
4. `DESIGN.md` — turning the ideas into an implementation-independent specification.
5. `IMPLEMENTATION.md` — building independent, interoperable implementations.
6. `specifications/draft/00-README.md` — current technical draft set, including lazy chat-dictionary synchronization.
7. `prototype/lazy_dictionary/` — experimental C++17 local engine and deterministic tests; not a finalized protocol or production security implementation.
8. `prototype/peer_context/` — experimental C++17 local peer/session context assessment; see `IMPLEMENTATION-PEER-CONTEXT.md`.

English is the canonical reference text in this initial draft. Simplified Chinese translations are in `translations/zh-CN/`. The draft specifications are mirrored at `translations/zh-CN/specifications/draft/`, and historical design notes are mirrored at `translations/zh-CN/design/`. See `translations/zh-CN/DOCUMENTATION-LANGUAGES.md` for the language-maintenance rules.

The specifications are public-review drafts, not a finalized technical standard. The experimental prototype does not prescribe the language or architecture of independent ELF implementations, and it does not finalize a protocol or cryptographic suite.

**A human should understand ELF without reading its source code. An AI should be able to implement it from published specifications without asking its original creator. Independent developers should be able to build compatible implementations without depending on the original implementation.**
