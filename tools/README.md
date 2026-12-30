# Tools

Repository maintenance, code generation, validation, and release tooling.

## Dictionary validation

Run `python3 tools/validate_dictionaries.py` from the project root to validate the English and Chinese bootstrap dictionary manifests and payload hashes.

## v0.20 frequency engine

Run `python3 tools/frequency_engine.py CORPUS --language en --corpus-id ID --output build/frequency.json`.
Add `--unit word`, `--unit phrase`, and/or `--unit sentence` to select units. For `zh*`, the default base unit is `character`; this is character tokenization, not lexical segmentation. Outputs carry the exact corpus SHA-256 and algorithm versions.

### Dictionary index (v0.21)

Build a deterministic persistent index from dictionary-model JSONL:

```sh
python3 tools/dictionary_model.py
python3 tools/dictionary_index.py build/dictionary-model/dictionary.jsonl --output build/dictionary-index/index.json
```

The index provides Token-ID lookup, normalized exact-text lookup, prefix search, trie longest matching, in-memory add/remove, and SHA-256 checked JSON persistence. Normalized duplicate text is retained as multiple records; exact-text lookup deterministically returns the lexicographically smallest Token ID.
