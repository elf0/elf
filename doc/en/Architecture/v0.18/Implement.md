# Implementation

1. Add `dic/en_phrase/en_phrase.1.txt` with 41 English phrase entries.
2. Add `dic/zh_phrase/zh_phrase.1.txt` with 51 Simplified Chinese phrase entries.
3. Add a `manifest.json` for each resource with counts, provenance status, and SHA-256.
4. Change `tools/validate_dictionaries.py` to discover every `dic/*/manifest.json`.
5. Validate all four dictionaries and build the C++17 Lazy Dictionary prototype.

## Not implemented

- Corpus collection, reproducible frequency computation, or ranking.
- Phrase tokenization, normalization, or multilingual boundary handling.
- Chat-runtime or Lazy Dictionary Engine integration for phrase resources.
- Network synchronization of peer/session dynamic dictionaries.
