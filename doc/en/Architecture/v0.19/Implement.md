# Implement — v0.19 Layered Dictionary Record Model

- `tools/dictionary_model.py`: deterministic ID generation, record construction, and manifest compilation.
- `tests/dictionary_model/test_dictionary_model.py`: ID stability/separation and frequency-state validation.
- `build/dictionary-model/dictionary.jsonl`: generated interchange data (build output; not committed as source data).

Run:

```sh
python3 tools/validate_dictionaries.py
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/dictionary_model.py
```

The compiler reads all immediate `dic/*/manifest.json` resources, maps legacy `lexical_unit` to `word`, preserves exact entry text, emits null for unverified counts, sorts deterministically, and rejects duplicate IDs.

Not implemented: sentence resources, corpus-frequency calculation, tokenizer/normalizer, runtime lookup integration, or peer/session synchronization.
