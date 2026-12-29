# ELF v0.17 — Initial Language Dictionaries

This cumulative project release is based on the supplied v0.16 archive. It preserves the existing source tree, prototypes, tests, examples, assets, and historical documentation.

## Added in v0.17

- Formalized the existing English bootstrap dictionary (`dic/en/en.1.txt`, 65,536 entries).
- Formalized the existing Simplified Chinese character dictionary (`dic/zh/zh.1.txt`, 17,660 entries).
- Added a manifest for each dictionary, including language metadata, entry counts, provenance status, and SHA-256.
- Added bilingual dictionary resource notes and v0.17 architecture records.
- Added `tools/validate_dictionaries.py` for structural and integrity validation.

## Important limitations

The original corpus and counting procedure are undocumented. The dictionaries are therefore marked `not_verified`; their existing order is not a verified frequency ranking. This release does not implement phrase/sentence corpora, corpus-frequency computation, or runtime integration into chat. Dynamic peer/session dictionaries remain separate.

## Validation

```sh
python3 tools/validate_dictionaries.py
```

See `doc/en/Architecture/v0.17/README.md` and `doc/zh/Architecture/v0.17/README.md`.
