# Initial English and Chinese Dictionary Resources

**Document ID:** ELF-INITIAL-LANGUAGE-DICTIONARIES  
**Version:** 0.1-draft  
**Status:** Descriptive resource note

## 1. Included resources

ELF currently packages two bootstrap datasets:

| Dictionary ID | Path | Language | Unit type | Entries |
|---|---|---|---|---:|
| `elf.lang.en.bootstrap` | `dic/en/en.1.txt` | `en` | `lexical_unit` | 65,536 |
| `elf.lang.zh.bootstrap` | `dic/zh/zh.1.txt` | `zh-Hans` | `character` | 17,660 |

Each directory contains a `manifest.json`. The payload is UTF-8, one entry per line, and preserves the order inherited from the supplied project archive.

## 2. Interpretation

These resources are bootstrap lists. The source archive does not provide a corpus identifier, corpus snapshot, tokenizer version, counting denominator, raw counts, or normalized frequencies. Consequently, no frequency ranking can be claimed. Consumers MUST treat the order as opaque inherited order unless and until a reproducible frequency-generation process is documented.

The English resource is described conservatively as lexical units because the archive does not specify a precise segmentation policy. The Chinese resource contains one Unicode code point per line and is declared as character-level data; it is not a Chinese word segmentation dictionary.

## 3. Manifest and integrity

The manifest records dataset identity, language/script, unit type, payload filename, encoding, entry counts, frequency status, provenance note, license note, and SHA-256. The SHA-256 digest detects accidental or unauthorized payload changes when the manifest is trusted; it does not authenticate the manifest or provide a signature.

Run `python3 tools/validate_dictionaries.py` to check payload integrity and basic structural consistency.

## 4. Privacy, security, and licensing

These bootstrap files are shared project resources. Personal, peer-specific, and session-specific dictionaries MUST remain separate and private by default. A dictionary ID is not a cryptographic key. Dictionary substitution, encoding, or compression does not provide confidentiality, integrity, authentication, or replay protection.

The project LICENSE declares Public Domain, but the original source and redistribution basis of these inherited lists are undocumented. Before claiming provenance or publishing a frequency-derived replacement, record source URLs or source categories, snapshot dates, preprocessing, licenses, and any privacy review.

## 5. Future extensions

Future datasets may add words, morphemes, phrases, sentence patterns, licensed examples, domain terms, locale variants, and measured frequency statistics. Such data should use new immutable dataset versions and document tokenization, normalization, corpus weighting, deduplication, and evaluation. Do not silently change the meaning of an existing dataset ID.
