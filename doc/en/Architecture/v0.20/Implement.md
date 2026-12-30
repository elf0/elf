# Implementation

## CLI

```sh
python3 tools/frequency_engine.py corpus.txt --language en --corpus-id my-corpus-v1 --unit word --unit phrase --unit sentence --output build/frequency.json
```

Use `--language zh-CN` for the explicit character baseline. Omit `--unit` to count word/character, phrase, and sentence units (the character/word unit follows the language mode).

## Validation

```sh
python3 -m unittest discover -s tests/frequency_engine -v
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/validate_dictionaries.py
```

## Limitations

No corpus provenance registry or signed corpus manifest exists yet. No language-specific segmentation for Chinese, Japanese, Thai, or other scripts is claimed. The sentence splitter and n-gram limit are baseline heuristics. Counts are raw occurrences, not normalized per-million rates.
