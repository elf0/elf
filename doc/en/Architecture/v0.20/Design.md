# Design

`frequency_engine.py` is a standalone Python reference implementation. `tokenize()` uses Unicode word extraction for non-Chinese languages and non-space/non-punctuation character units for `zh*`. The latter intentionally does not claim lexical segmentation.

`count_corpus()` decodes UTF-8 (accepting an optional BOM), hashes the exact input bytes, and counts raw occurrences. Phrase counts are overlapping contiguous n-grams of length 2 through 8. Sentence boundaries use a documented punctuation/newline baseline. The output is deterministic for the same bytes and arguments.

`longest_match()` performs left-to-right greedy matching, trying the longest available phrase first. It returns original phrase strings for matched spans and preserves unmatched tokens. This is a matching primitive, not a complete tokenizer or ambiguity-resolution model.

Frequency counts are marked verified only because they are computed from the exact supplied corpus. They are corpus-specific and must not be compared or merged across corpora without an explicit policy. Token IDs remain governed by v0.19 and are not changed by normalized lookup keys.
