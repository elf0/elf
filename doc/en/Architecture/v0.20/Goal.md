# ELF v0.20 — Frequency Engine and Tokenization

## Goal

Add a reproducible corpus-frequency pipeline and explicit baseline tokenization/matching primitives without changing the v0.19 token-ID contract.

## Scope

- Count word/character, phrase n-gram, and sentence occurrences from caller-supplied UTF-8 corpora.
- Record corpus ID, SHA-256, language, encoding, normalization/tokenizer versions, and counting method.
- Provide deterministic greedy longest-phrase matching.
- Keep language tokenization replaceable; Chinese character mode is a baseline, not a linguistic word segmenter.

## Non-goals

No built-in corpus, fabricated frequency ranking, cross-corpus merging, trained NLP model, encryption, or peer/session dictionary synchronization is introduced.
