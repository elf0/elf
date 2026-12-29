# ELF Language Dictionaries

The `en/` and `zh/` directories contain the two bootstrap language resources currently shipped with ELF. Each resource has a `manifest.json` describing its language, unit type, entry count, provenance status, and SHA-256 digest.

These lists are inherited from the supplied project archive. Their original corpus and counting method are not documented, so their order MUST NOT be treated as a verified frequency ranking. The manifests explicitly mark frequency status as `not_verified`.

## Resources

- `en/en.1.txt` — English lexical-unit seed list.
- `zh/zh.1.txt` — Simplified Chinese single-character seed list (`zh-Hans`).

Each text file is UTF-8, one entry per line, and preserves the original order. The files are immutable inputs for this release; changes should create a new dataset version and update the manifest digest. Personal/session dictionaries must remain separate from these shared bootstrap resources.

## Validation

Run `python3 tools/validate_dictionaries.py` from the project root. The validator checks manifest structure, line counts, uniqueness, UTF-8 decoding, and SHA-256 integrity. It does not validate linguistic quality, frequency accuracy, or licensing provenance.
