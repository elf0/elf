# ELF v0.21 — Dictionary Index and Search

## Goal

Provide deterministic lookup structures over v0.19 dictionary records without changing their Token ID scheme. The index supports exact ID lookup, language/unit-scoped normalized text lookup, prefix search, longest character-prefix matching, incremental in-memory add/remove, and checksummed persistence.

## Non-goals

This release does not provide a database server, distributed index replication, fuzzy ranking, stemming, language-specific morphological analysis, or a memory-mapped on-disk index. Prefix and trie structures are in-memory and rebuilt from persisted records at load time.
