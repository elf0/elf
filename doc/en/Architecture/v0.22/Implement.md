# Implementation

- `tools/dynamic_dictionary.py`: `DictionarySpace`, `Change`, `DynamicDictionary`, snapshot metadata, bounded delta generation/application, and a small inspection CLI.
- `tests/dynamic_dictionary/test_dynamic_dictionary.py`: scope separation, overlay/fallback, removal behavior, paginated delta sync, delete replay, scope/revision validation, checksum presence, and concurrent mutation tests.
- Existing v0.19 model, v0.20 frequency engine, v0.21 index, dictionary resources, and C++ prototypes are retained.

Run:

```sh
python3 -m unittest discover -s tests/dynamic_dictionary -v
python3 -m unittest discover -s tests/dictionary_model -v
python3 -m unittest discover -s tests/frequency_engine -v
python3 tools/validate_dictionaries.py
cmake -S prototypes/lazy_dictionary -B build/lazy_dictionary
cmake --build build/lazy_dictionary -j2
ctest --test-dir build/lazy_dictionary --output-on-failure
```

Limitations: no network transport, authentication, encryption, durable storage, compaction, conflict-free multi-writer merge, or cross-device key management. Revision streams assume a single authoritative writer per namespace. Concurrent calls are serialized only inside a single process.
