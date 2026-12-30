# Design — v0.19 Layered Dictionary Record Model

## Record fields

Each record contains `schema`, `token_id`, `language_tag`, `unit_type`, `text`, `frequency_count`, `frequency_status`, and `source_id`.

`unit_type` supports `word`, `phrase`, `sentence`, `character`, and the legacy source label `lexical_unit` (mapped to `word` during compilation). `frequency_count` is an integer only when `frequency_status` is `verified`; otherwise it is `null`. `source_id` identifies the source manifest.

## Stable identifiers

`token_id` is SHA-256 over a versioned, NUL-delimited tuple of language tag, unit type, and exact UTF-8 text. It is deterministic, not secret, and must not be used as an encryption key or authorization token. Changing text or normalization policy creates a different ID. Collision checks are performed during compilation.

## Frequency semantics

Unknown counts remain null. A verified count requires documented corpus identity, preprocessing, counting unit, and reproducible procedure. Counts from different corpora or tokenization policies are not directly comparable.

## Layering

Word, phrase, and sentence are logical tiers. This release defines the record contract; it does not implement segmentation, overlap resolution, or sentence inventory. Runtime peer/session dictionaries remain separate from shared bootstrap resources.
