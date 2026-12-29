# Frequency-Based Human-Language Dictionaries

**Document ID:** ELF-LANGUAGE-FREQUENCY-DICTIONARIES  
**Version:** 0.1-draft  
**Status:** Working proposal for public review  
**Normative status:** Not yet accepted

## 1. Purpose and scope

ELF should support frequency-based dictionaries for human languages. They are reusable language resources for chat, document authoring, search, input methods, reading assistance, language learning, text analysis, and other applications.

Here, **dictionary** means a machine-readable, versioned collection of language units and associated statistics. It is not limited to a conventional word-to-definition dictionary. It may contain units at several levels:

- characters, graphemes, and other script units;
- words and lexical forms;
- morphemes and subword units, where useful for a language;
- multiword expressions and phrases;
- sentence patterns and complete sentence examples;
- domain terms, named entities, abbreviations, and spelling variants;
- punctuation, emoji, and other communicative symbols where explicitly supported.

A frequency dictionary is a statistical resource, not an authority on correctness, meaning, social acceptability, or what a person ought to say.

## 2. Intended uses

The same resource format should be reusable by multiple applications, including:

1. chat composition, candidate ranking, autocomplete, and local suggestion;
2. document editors, spelling assistance, phrase completion, and terminology consistency;
3. search indexing, query suggestions, and language-aware retrieval;
4. tokenization, segmentation, normalization, and text-processing pipelines;
5. reading support, language learning, and corpus exploration;
6. offline applications that need useful language resources without contacting a central service.

Applications may combine frequency data with user preferences, grammar, semantics, context, safety rules, and explicit user choices. Frequency alone must never silently decide or send a message on behalf of a user.

## 3. Core principle: frequency is contextual evidence

A frequency value is meaningful only with its measurement context. A word common in news may be rare in a family chat; a phrase common in software documentation may be unusual in a poem. Frequency varies by language, region, script, time, domain, register, medium, and corpus composition.

Therefore, each frequency dataset MUST identify its language scope and corpus profile. Implementations MUST NOT present a corpus-specific ranking as a universal ranking for an entire language.

Frequency is evidence about observed usage in a defined sample. It is not a quality score, a moral judgment, a truth score, or a complete model of language.

## 4. Entry levels and unit types

A dataset may include one or more unit types. Each entry must declare its unit type; consumers must not infer that every entry is a word.

| Unit type | Description | Example (illustrative only) |
|---|---|---|
| `character` | A code point or language-relevant character unit | `的` |
| `grapheme` | A user-perceived text cluster | a base letter plus combining mark |
| `word` | A lexical word or word form | `network` |
| `morpheme` | A meaningful subword unit | a language-specific affix |
| `subword` | A tokenizer-oriented segment | `inter` + `oper` + `ability` |
| `phrase` | A multiword expression | `in other words` |
| `sentence_pattern` | A reusable structural pattern | `Could you help me ...?` |
| `sentence` | A complete sentence occurrence or example | a short, licensed example sentence |
| `term` | A domain-specific term | `content-addressed storage` |
| `named_entity` | A person/place/product or other entity string | an explicitly classified name |
| `symbol` | Punctuation, emoji, or communicative symbol | `?!` or an emoji sequence |

For languages without whitespace-delimited words, segmentation is profile-dependent. A Chinese word entry, for example, must identify the segmentation convention and tokenizer/dictionary version used. A Japanese entry may need surface form, reading, and segmentation metadata. No one segmentation model is assumed to fit every language.

## 5. Frequency measurements

A frequency entry SHOULD provide as many of the following as are available:

- raw occurrence count;
- normalized frequency, such as occurrences per million eligible units;
- rank within a precisely named dataset and unit type;
- document frequency (number or proportion of documents containing the unit);
- sample size and counting denominator;
- time range and corpus snapshot identifier;
- uncertainty or confidence metadata when the sampling process supports it.

Raw counts from corpora of different sizes must not be compared directly. A normalized frequency must name its denominator, such as tokens, words, characters, sentences, or documents. Ranks are only comparable within the same declared snapshot, unit type, normalization, and filtering profile.

A frequency profile may combine multiple corpora, but it must document weighting. A large source must not dominate merely because it is easy to collect. The method should guard against duplicated pages, bot-generated text, spam, template repetition, and other sampling distortions.

## 6. Corpus provenance and licensing

Every distributable dataset MUST include provenance metadata sufficient to explain:

- corpus sources or source categories;
- collection and snapshot dates;
- language identification and filtering methods;
- tokenization, normalization, and sentence-boundary tool versions;
- deduplication and weighting approach;
- license and redistribution conditions for the dataset and its components;
- known sampling bias and limitations.

ELF must not assume that publicly reachable text is free to copy, redistribute, or use for model training. Each corpus component must have a documented legal basis and license review. Where redistribution of source text is not allowed, a statistics-only dataset may be possible only after legal and privacy review; counts can still leak information in some circumstances.

## 7. Privacy and sentence-level material

Word and phrase counts can reveal sensitive interests when derived from small or personal corpora. Complete sentences and chat-derived phrases are substantially more likely to contain personal data, secrets, identifiers, or copyrighted expression.

Requirements:

- Personal chat, private documents, address books, and local files MUST NOT be uploaded into a shared dictionary by default.
- Local personalization dictionaries SHOULD remain on the user's device unless the user explicitly chooses to share them.
- Shared sentence examples MUST be licensed, reviewed, and screened for personal data and secrets.
- A frequency table MUST NOT be used as a covert channel for recovering private source text.
- Small-corpus counts, rare phrases, and unique sentence patterns require special protection; suppression, aggregation, or privacy-preserving methods may be needed.
- Users need controls to inspect, disable, reset, and delete locally learned language data.

A dictionary may store a sentence as a licensed example or a reusable pattern. It must not imply that arbitrary observed private sentences are safe to redistribute.

## 8. Language, locale, script, and variation

A dataset should identify BCP 47 language tags where applicable and may further identify region, script, dialect, register, medium, and domain. It should preserve distinctions that matter to users rather than collapsing all variants into one ranking.

Entries may link variants, such as spelling variants, inflections, transliterations, readings, or regional forms. Such links must state their relationship; they must not imply that variants are interchangeable in every context.

Code-switching and mixed-language text should be representable. A unit may have a primary language tag plus span-level language metadata where needed. Unknown or ambiguous language identification must be representable rather than forcibly guessed.

## 9. Text normalization and tokenization

A dataset must record its normalization policy and version. It should preserve the original observed surface form separately from any normalized lookup key.

Unicode normalization, case folding, width folding, accent handling, punctuation removal, transliteration, and compatibility mapping can change distinctions. These transformations must be explicit, versioned, and reversible where the use case requires it. No implementation may silently overwrite the original form with a lossy normalized form.

Tokenization and sentence segmentation are language-specific and versioned. When tokenization changes, the new dataset should be a new snapshot or schema-compatible revision with a clear migration path. Counts generated with incompatible tokenizers must not be merged as if they measured the same units.

## 10. Suggested logical data model

The following is conceptual, not a final wire schema:

```text
DictionaryManifest
  dictionary_id
  dataset_version
  language_tags[]
  locale/script/domain/register scope
  unit_types[]
  corpus_profile_id
  tokenizer_id + version
  normalization_profile_id + version
  measurement_definition
  created_at
  license/provenance references
  integrity metadata

DictionaryEntry
  entry_id
  unit_type
  surface_form
  normalized_key (optional)
  language/span metadata
  frequency_count (optional)
  normalized_frequency (optional)
  rank (optional)
  document_frequency (optional)
  variant/relationship references[]
  example references[]
  privacy/licensing classification
```

Field encodings, canonical serialization, identifier algorithms, and signatures are intentionally not fixed here. A future interoperable profile must define them.

## 11. Dataset families and composition

ELF should allow several complementary dataset families rather than one global monolithic dictionary:

- **General-language profile:** broad, balanced language usage;
- **Locale or dialect profile:** regional and script-specific usage;
- **Domain profile:** medicine, law, engineering, computing, education, arts, and other fields;
- **Register/medium profile:** conversation, formal writing, technical documentation, literature, subtitles, and similar forms;
- **Task profile:** spelling, input-method candidates, phrase completion, search, or reading support;
- **Personal profile:** local adaptation learned from the user's own activity, private by default.

Applications may compose profiles with explicit weights and precedence. They should expose which profiles influence a suggestion and allow users to choose or disable them. A domain profile must not silently override a general profile in unrelated contexts.

## 12. Ranking and application behavior

Frequency can contribute a prior or candidate-ranking feature, but application ranking should also consider context, syntax, semantics, user intent, recency, explicit preferences, and task-specific constraints.

For chat and document editors:

- suggestions should be visibly suggestions, not automatically inserted content;
- user-entered text must not be silently replaced solely because another form is more frequent;
- rare names, technical terms, dialect forms, and creative language must remain usable;
- users should be able to accept, reject, or correct suggestions;
- sensitive text must not be sent to a remote service merely to obtain frequency rankings.

Frequency data should improve access and convenience, not enforce one standard dialect or erase minority language varieties.

## 13. Distribution as ELF objects

A published dictionary snapshot SHOULD be represented as an immutable ELF object with a manifest, provenance, license metadata, integrity metadata, and optional chunked payloads. A new corpus snapshot or corrected frequency computation creates a new version; it must not silently mutate an already published immutable snapshot.

Local personalized dictionaries should normally be separate local objects. A user may selectively export or share them, but such sharing requires an explicit action and a privacy review. Dictionary discovery and replication must obey the same object propagation policy as other ELF data.

Nodes may cache dictionary snapshots for offline use. Consumers must be able to pin a version, inspect its provenance, and decline updates. No mandatory central dictionary server is assumed.

## 14. Quality evaluation

A dataset release should document evaluation methods, including where applicable:

- language and domain coverage;
- frequency stability across corpus samples;
- duplicate and spam resistance;
- tokenizer and segmentation quality;
- variant and named-entity coverage;
- bias and underrepresented-variety analysis;
- privacy and license review;
- usefulness tests for target tasks, with user-controlled evaluation.

A high-frequency list alone is not sufficient evidence of dictionary quality. Evaluation must include low-frequency but important items, such as names, safety terms, specialist vocabulary, and minority varieties.

## 15. Interoperability and conformance tests

A future profile should test:

1. reading a dataset without assuming that every entry is a word;
2. preserving language tags, script, locale, unit type, and corpus provenance;
3. distinguishing raw count, normalized frequency, rank, and document frequency;
4. refusing invalid comparisons across incompatible denominators or tokenizer versions;
5. preserving surface forms while applying versioned lookup normalization;
6. representing Chinese/Japanese or other language-specific segmentation metadata without imposing a universal tokenizer;
7. keeping personal dictionaries local unless explicitly exported;
8. detecting tampered dictionary objects and manifests;
9. honoring licenses and propagation scopes;
10. pinning and reproducibly selecting a dictionary snapshot offline.

## 16. Open decisions

Still open: minimum manifest fields; BCP 47 profile requirements; tokenizer metadata schema; normalization profiles; frequency smoothing and rank tie-breaking; corpus weighting; privacy thresholds for rare units; sentence-example policy; license metadata vocabulary; update and deprecation rules; dictionary query API; and whether a first reference corpus will be maintained by the project or by independent communities.

This document specifies requirements and design boundaries. It does not select a corpus, dictate one language model, or define a final wire format.
