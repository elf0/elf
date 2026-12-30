# Goal — v0.19 Layered Dictionary Record Model

Define a stable record contract for word, phrase, and sentence dictionary tiers. Provide deterministic token identifiers and explicit frequency provenance so later runtime integration does not invent frequency values or conflate dictionary identity with encryption.

This release compiles existing dictionary resources into a deterministic JSONL interchange file. It does not add a sentence corpus or claim measured frequency statistics.
