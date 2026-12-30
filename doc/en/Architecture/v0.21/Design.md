# Design

## Data model

Input records retain `token_id`, `language_tag`, `unit_type`, and exact `text`; all other record fields are preserved. IDs remain those produced by `elf-token-id-v1`. Search keys use NFKC plus Unicode casefold and trim, versioned in this release as `NFKC-casefold/1` in the implementation. Normalization affects lookup only, never Token ID generation or stored display text.

## Indexes

- Hash map: Token ID → record.
- Scoped text map: `(language_tag, unit_type, normalized_text)` → Token ID.
- Prefix map: `(language_tag, unit_type, normalized_prefix)` → Token ID set.
- Trie: `(language_tag, unit_type)` → character trie, with terminal Token IDs.

All queries are scoped by language and unit type. Prefix results are deterministic, sorted by normalized text and then Token ID. Longest match walks the trie and returns the deepest terminal. `start` is an offset in the normalized input string, and consumed length is measured in normalized characters.

## Persistence and integrity

The JSON index stores schema, count, sorted records, and SHA-256 over canonical JSON of the other fields. Save uses a sibling temporary file followed by atomic replacement. Load verifies schema, count and checksum before rebuilding runtime indexes. The checksum detects accidental modification; it is not an authenticity signature.

## Incremental behavior

`add` is idempotent for an identical record and rejects conflicting IDs or normalized duplicate entries. `remove` updates hash, text and prefix maps and rebuilds only the affected language/unit trie. This is an in-memory update API, not a transactional multi-process database.
