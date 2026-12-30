# Implementation

## CLI

```sh
python3 tools/dictionary_model.py
python3 tools/dictionary_index.py build/dictionary-model/dictionary.jsonl --output build/dictionary-index/index.json
```

## Python API

`DictionaryIndex(records)` builds indexes. Use `get(token_id)`, `find(language_tag, unit_type, text)`, `prefix(language_tag, unit_type, prefix, limit=100)`, `longest_match(language_tag, unit_type, text, start=0)`, `add(record)`, `remove(token_id)`, `save(path)`, and `DictionaryIndex.load(path)`.

## Complexity

ID and normalized exact-text lookup are expected O(1). Prefix lookup returns a sorted result and therefore costs O(k log k) for k matches. Trie longest-match costs O(m), where m is the number of normalized input characters traversed. Prefix map storage is proportional to the sum of entry lengths. Trie and prefix indexes are memory-resident.

## Validation

Run `python3 -m unittest discover -s tests -v`, dictionary manifest validation, and the existing Lazy Dictionary CMake/CTest suite. The release does not claim distributed consistency or production-scale memory benchmarks.
