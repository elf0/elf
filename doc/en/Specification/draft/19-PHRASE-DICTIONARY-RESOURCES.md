# Phrase Dictionary Resource Contract

**Status:** Draft, implemented as bootstrap resource files in v0.18.

## 1. Resource identity

Phrase inventories use distinct dictionary IDs and directories. They MUST NOT overwrite character- or lexical-unit datasets. A dataset version is immutable: corrections or additions require a new version and a new payload digest.

## 2. Entry representation

The current bootstrap format is UTF-8 text with one phrase per line. Empty entries and duplicates are rejected. The format is intentionally simple and does not yet encode token boundaries, morphology, locale variants, weights, or corpus counts. Future richer formats must be versioned rather than silently reinterpreting this format.

## 3. Ordering and frequency

The current English and Chinese phrase lists are curated starter entries. Their order is not a frequency rank. A future frequency dataset must record corpus provenance, snapshot date, tokenizer/normalizer versions, counting unit, denominator, raw count, and normalization method.

## 4. Runtime use

The files are shared bootstrap resources only. Runtime peer/session dictionaries remain separate and private. The lazy dictionary engine may later load phrase entries on demand, but this release does not wire these phrase files into the chat runtime.

## 5. Security

Dictionary IDs, phrase indices, and encoded token sequences are not cryptographic secrets. Confidentiality and authenticity must come from reviewed cryptographic protocols and key management, not dictionary obscurity or phrase substitution.
