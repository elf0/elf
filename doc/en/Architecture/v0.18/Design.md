# Design

## Resource layers

- English base lexical units: `dic/en/`
- Chinese base characters: `dic/zh/`
- English phrases: `dic/en_phrase/`
- Chinese phrases: `dic/zh_phrase/`

Each directory contains a UTF-8 entry file and `manifest.json`. The manifest records dataset ID/version, language, script, unit type, counts, provenance status, and SHA-256. Published datasets are immutable.

## Security boundary

Shared dictionaries must not contain personal data. Peer/session dictionaries remain isolated and synchronize only through authenticated protocols. Dictionary mapping is not encryption and provides neither confidentiality nor authentication.
