#!/usr/bin/env python3
"""Deterministic corpus frequency counting and longest dictionary matching."""
from __future__ import annotations
import argparse
import hashlib
import json
import re
import unicodedata
from collections import Counter
from pathlib import Path
from typing import Iterable

ENGINE_VERSION = "elf.frequency-engine/1"
NORMALIZER_VERSION = "NFKC-casefold/1"
TOKENIZER_VERSION = "unicode-word-char/1"

_WORD_RE = re.compile(r"[^\W_]+(?:['’][^\W_]+)*", re.UNICODE)
_SENTENCE_RE = re.compile(r"[^.!?。！？\r\n]+(?:[.!?。！？]+|$)")


def normalize(text: str) -> str:
    return unicodedata.normalize("NFKC", text).casefold().strip()


def tokenize(text: str, language_tag: str) -> list[str]:
    """English: Unicode word tokens. Chinese: non-space Unicode characters.

    Chinese character mode is deliberately explicit; it is not lexical word segmentation.
    """
    if language_tag.lower().startswith("zh"):
        return [c for c in unicodedata.normalize("NFKC", text) if not c.isspace() and not unicodedata.category(c).startswith("P")]
    return [normalize(m.group(0)) for m in _WORD_RE.finditer(text)]


def longest_match(tokens: list[str], phrases: Iterable[str], language_tag: str) -> list[str]:
    """Greedy left-to-right longest phrase match, retaining unmatched tokens."""
    phrase_map: dict[tuple[str, ...], str] = {}
    for phrase in phrases:
        parts = tokenize(phrase, language_tag)
        if parts:
            phrase_map[tuple(parts)] = phrase
    result: list[str] = []
    i = 0
    max_len = max((len(k) for k in phrase_map), default=0)
    while i < len(tokens):
        match = None
        for n in range(min(max_len, len(tokens) - i), 0, -1):
            key = tuple(tokens[i:i+n])
            if key in phrase_map:
                match = (n, phrase_map[key])
                break
        if match:
            n, phrase = match
            result.append(phrase)
            i += n
        else:
            result.append(tokens[i])
            i += 1
    return result


def count_corpus(path: Path, language_tag: str, corpus_id: str, unit_types: set[str]) -> dict:
    raw = path.read_bytes()
    text = raw.decode("utf-8-sig")
    counts: dict[str, Counter] = {u: Counter() for u in unit_types}
    if "word" in counts or "character" in counts:
        base = tokenize(text, language_tag)
        key = "character" if language_tag.lower().startswith("zh") else "word"
        if key in counts:
            counts[key].update(base)
        elif ("word" if key == "character" else "character") in counts:
            counts["word" if key == "character" else "character"].update(base)
    if "phrase" in counts:
        base = tokenize(text, language_tag)
        for n in range(2, min(8, len(base)) + 1):
            counts["phrase"].update(" ".join(base[i:i+n]) for i in range(len(base)-n+1))
    if "sentence" in counts:
        counts["sentence"].update(normalize(m.group(0)) for m in _SENTENCE_RE.finditer(text) if m.group(0).strip())
    return {
        "schema": ENGINE_VERSION, "corpus_id": corpus_id,
        "corpus_sha256": hashlib.sha256(raw).hexdigest(),
        "language_tag": language_tag, "encoding": "utf-8-sig",
        "normalizer_version": NORMALIZER_VERSION,
        "tokenizer_version": TOKENIZER_VERSION,
        "counting_method": "raw-occurrence-count/1",
        "unit_counts": {u: [{"text": t, "frequency_count": c} for t, c in sorted(counter.items(), key=lambda x: (-x[1], x[0]))] for u, counter in sorted(counts.items())},
        "frequency_status": "verified",
    }


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("corpus", type=Path)
    p.add_argument("--language", required=True)
    p.add_argument("--corpus-id", required=True)
    p.add_argument("--unit", action="append", choices=["word", "phrase", "sentence", "character"], default=[])
    p.add_argument("--output", type=Path, required=True)
    a = p.parse_args()
    if not a.corpus_id.strip():
        p.error("--corpus-id must not be empty")
    default_base = "character" if a.language.lower().startswith("zh") else "word"
    units = set(a.unit or [default_base, "phrase", "sentence"])
    result = count_corpus(a.corpus, a.language, a.corpus_id, units)
    a.output.parent.mkdir(parents=True, exist_ok=True)
    a.output.write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"Counted corpus {a.corpus_id}; sha256={result['corpus_sha256']}; output={a.output}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
