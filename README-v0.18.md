# ELF v0.18 — Phrase Dictionaries

This cumulative release adds two bootstrap phrase dictionaries while preserving the prior source tree, prototypes, tests, examples, assets, and documentation.

## Added

- English phrase inventory: `dic/en_phrase/en_phrase.1.txt` (41 entries).
- Simplified Chinese phrase inventory: `dic/zh_phrase/zh_phrase.1.txt` (51 entries).
- A manifest for each dataset, including language, unit type, counts, provenance status, and SHA-256.
- A validator that discovers all immediate dictionary manifests under `dic/`.
- Bilingual v0.18 architecture notes and phrase-resource specification.

## Limits

The phrase lists are curated starter entries, not corpus-derived frequency lists. They are not connected to the chat runtime or dynamic peer/session dictionary synchronization. Dictionary encoding is not encryption.

## Validate

```sh
python3 tools/validate_dictionaries.py
cmake -S prototypes/lazy_dictionary -B build/lazy_dictionary
cmake --build build/lazy_dictionary
ctest --test-dir build/lazy_dictionary --output-on-failure
```
