# ELF

**LIGHT. PROPAGATE. FOREVER.**

ELF is a peer-oriented communication project exploring interoperable messaging, dynamic language dictionaries, lazy synchronization, and privacy-preserving peer/session contexts.

## Documentation

- [English documentation](doc/en/README.md)
- [简体中文文档](doc/zh/README.md)

All maintained project documentation lives under `doc/en/` and `doc/zh/`. The two trees use matching relative paths. English is the reference text; Chinese is its maintained translation.

## Source layout

- `src/core/` — platform- and GUI-independent primitives.
- `src/services/` — peer, session, dictionary, messaging, and security services.
- `src/interfaces/` — stable internal and public interfaces.
- `src/adapters/` — operating-system and transport adapters.
- `src/gui/` — native GUI backends and shared GUI contracts.
- `src/apps/` — application entry points.
- `src/legacy/` — preserved historical C/libuv implementation; not yet the canonical architecture.
- `prototypes/` — experimental implementations not yet promoted to production modules.
- `dic/` — versioned bootstrap language dictionaries (`en` and `zh`); see `dic/README.md` and `doc/en/Architecture/v0.17/`.
- `tests/`, `examples/`, `tools/`, `assets/`, `packaging/`, `licenses/` — supporting project material.

The directory structure is an ownership boundary, not a claim that every module is implemented. See `doc/en/Architecture/v0.16/` and `doc/zh/Architecture/v0.16/` for migration status.

## Latest cumulative release

- v0.19: layered dictionary record model (Word / Phrase / Sentence contract), deterministic token IDs, explicit frequency provenance, and JSONL compiler.
- English documentation: `doc/en/Architecture/v0.19/`.
- Chinese documentation: `doc/zh/Architecture/v0.19/`.
- Release notes: `README-v0.19.md` and `README-v0.19.zh-CN.md`.

## Latest cumulative release: v0.20

The v0.20 frequency engine counts occurrences only from caller-supplied corpora and records corpus provenance. See `README-v0.20.md` and `README-v0.20.zh-CN.md`.

## Latest cumulative release: v0.21

Dictionary Index and Search adds hash, prefix and trie indexes with incremental in-memory updates and checksummed JSON persistence. See `README-v0.21.md` and `README-v0.21.zh-CN.md`.

## Latest cumulative release: v0.22

Dynamic peer/session dictionary spaces and revisioned lazy synchronization are documented in `README-v0.22.md` and `README-v0.22.zh-CN.md`.

## Latest cumulative release: v0.23

See `README-v0.23.md` and `README-v0.23.zh-CN.md` for encrypted lazy dictionary synchronization.
