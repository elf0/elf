# ELF v0.17 — Initial English and Chinese Dictionaries

## Scope

Version 0.17 formalizes the two language resources already present in the supplied v0.16 project tree:

- `dic/en/en.1.txt`: 65,536 English lexical-unit entries.
- `dic/zh/zh.1.txt`: 17,660 Simplified Chinese single-character entries (`zh-Hans`).

The original entry order and payloads are preserved. Each dictionary now has a `manifest.json` with an identifier, dataset version, language/script metadata, unit type, entry counts, provenance status, and SHA-256 digest. The bilingual `dic/README` files explain their use and limitations.

## Frequency and provenance limitation

The supplied archive does not document the source corpus or counting procedure. The manifests therefore set `frequency_status` to `not_verified`. Entry order is preserved but MUST NOT be represented as a verified frequency ranking. The manifests also do not establish upstream licensing provenance; the project-level Public Domain declaration does not replace review of the original data source.

## Validation

Run from the project root:

```sh
python3 tools/validate_dictionaries.py
```

The validator checks UTF-8 decoding, blank and duplicate entries, declared counts, SHA-256 integrity, and the unverified-frequency status. It does not assess linguistic quality, corpus representativeness, privacy, or licensing.

## Boundaries

These are shared bootstrap resources, not peer/session dictionaries. Per-peer and per-session dynamic dictionaries, encrypted identifier sequences, and lazy synchronization remain separate runtime concerns. Dictionary encoding or compression is not encryption and MUST NOT be treated as a security boundary.

## Status

The two resources are packaged and integrity-validated. Corpus provenance, frequency computation, richer phrase/sentence datasets, locale variants, and runtime integration remain future work.
