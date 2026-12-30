# ELF v0.18 — Phrase Dictionary Layer

## Scope

Version 0.18 adds two shared bootstrap phrase inventories alongside the existing English lexical-unit and Simplified Chinese character inventories:

| Dictionary ID | Path | Language | Unit | Entries |
|---|---|---|---|---:|
| `elf.lang.en.phrase.bootstrap` | `dic/en_phrase/en_phrase.1.txt` | English | phrase | 41 |
| `elf.lang.zh-Hans.phrase.bootstrap` | `dic/zh_phrase/zh_phrase.1.txt` | Simplified Chinese | phrase | 51 |

The phrase entries are curated starter material for resource-format and integration work. They are not corpus-derived and have no frequency ranking.

## Resource contract

Each dictionary directory contains a UTF-8, one-entry-per-line payload and a `manifest.json`. The manifest identifies language, script, unit type, immutable dataset version, entry count, provenance status, and SHA-256. The validator discovers every immediate `dic/*/manifest.json`, so adding a dictionary no longer requires editing a hard-coded directory list.

Run:

```sh
python3 tools/validate_dictionaries.py
```

## Boundaries

These are shared baseline resources, not peer/session dictionaries. Dynamic dictionaries must remain scoped to the relevant peer and session and must be synchronized through the authenticated lazy-sync protocol. Phrase lookup or token substitution is not encryption and must not expose private dictionary contents. Frequency-based ranking remains unimplemented because reproducible corpus inputs and counting rules are not yet established.

## Validation status

The release validator checks manifest schema, required fields, payload decoding, empty lines, duplicate entries, declared counts, and SHA-256. It does not prove linguistic quality, source licensing, frequency accuracy, or cryptographic authenticity.
