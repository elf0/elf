# ELF v0.19 — Layered Dictionary Record Model

This cumulative release adds a deterministic interchange model for word, phrase, and sentence tiers. Existing entries are preserved. The compiler maps current bootstrap dictionaries into JSONL records with stable content-derived IDs and explicit frequency provenance. Unknown frequency values remain null.

See `doc/en/Architecture/v0.19/` and `doc/zh/Architecture/v0.19/` for bilingual documentation.

## Validate and compile

```sh
python3 tools/validate_dictionaries.py
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/dictionary_model.py
```

No sentence corpus, measured frequency ranking, runtime tokenizer, or chat synchronization is claimed in this release. Token IDs are identifiers, not cryptographic secrets.
