# ELF Language Dictionaries

ELF ships four shared bootstrap resources:

| Path | Language | Unit | Entries |
|---|---|---|---:|
| `en/en.1.txt` | English | lexical unit | 65,536 |
| `zh/zh.1.txt` | Simplified Chinese | character | 17,660 |
| `en_phrase/en_phrase.1.txt` | English | phrase | 41 |
| `zh_phrase/zh_phrase.1.txt` | Simplified Chinese | phrase | 51 |

Each resource has a `manifest.json` with identity, language, unit type, entry count, provenance status, and SHA-256. The original English and Chinese base lists have undocumented upstream corpus/counting provenance; their order is not a verified frequency ranking. The phrase lists are curated starter entries and are not frequency-ranked.

All payloads are UTF-8, one entry per line. Shared bootstrap data is separate from private peer/session dictionaries. Changes to a released dataset should create a new immutable dataset version.

Run `python3 tools/validate_dictionaries.py` from the project root. It discovers all immediate dictionary manifests and checks schema, decoding, empty entries, duplicates, counts, and SHA-256. It does not establish linguistic quality, source licensing, frequency accuracy, or cryptographic authenticity.
