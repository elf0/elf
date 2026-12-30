#!/usr/bin/env python3
"""Deterministic in-memory and persistent indexes for ELF dictionary records."""
from __future__ import annotations
import argparse, hashlib, json, os, unicodedata
from pathlib import Path
from typing import Any, Iterable

INDEX_SCHEMA = "elf.dictionary-index/1"

def normalize_key(value: str) -> str:
    return unicodedata.normalize("NFKC", value).casefold().strip()

class DictionaryIndex:
    """Hash lookup by ID, normalized text lookup, prefix lookup and token trie."""
    def __init__(self, records: Iterable[dict[str, Any]] = ()) -> None:
        self._by_id: dict[str, dict[str, Any]] = {}
        self._by_key: dict[tuple[str, str, str], set[str]] = {}
        self._prefix: dict[tuple[str, str, str], set[str]] = {}
        self._trie: dict[tuple[str, str], dict] = {}
        for record in records: self.add(record)

    @staticmethod
    def _validate(record: dict[str, Any]) -> None:
        required = {"token_id", "language_tag", "unit_type", "text"}
        if not isinstance(record, dict) or not required.issubset(record):
            raise ValueError("record is missing required dictionary fields")
        if not all(isinstance(record[k], str) and record[k] for k in required):
            raise ValueError("required dictionary fields must be non-empty strings")

    def add(self, record: dict[str, Any]) -> bool:
        self._validate(record)
        tid = record["token_id"]
        if tid in self._by_id:
            if self._by_id[tid] == record: return False
            raise ValueError(f"conflicting record for token_id {tid}")
        lang, unit, key_text = record["language_tag"], record["unit_type"], normalize_key(record["text"])
        key = (lang, unit, key_text)
        self._by_id[tid] = dict(record); self._by_key.setdefault(key, set()).add(tid)
        for end in range(1, len(key_text) + 1): self._prefix.setdefault((lang, unit, key_text[:end]), set()).add(tid)
        node = self._trie.setdefault((lang, unit), {})
        for char in key_text: node = node.setdefault(char, {})
        node.setdefault("", []).append(tid)
        return True

    def remove(self, token_id: str) -> bool:
        rec = self._by_id.pop(token_id, None)
        if rec is None: return False
        lang, unit, key_text = rec["language_tag"], rec["unit_type"], normalize_key(rec["text"])
        key = (lang, unit, key_text); ids = self._by_key.get(key)
        if ids is not None:
            ids.discard(token_id)
            if not ids: self._by_key.pop(key, None)
        for end in range(1, len(key_text) + 1):
            key = (lang, unit, key_text[:end]); bucket = self._prefix.get(key)
            if bucket is not None:
                bucket.discard(token_id)
                if not bucket: self._prefix.pop(key, None)
        self._rebuild_trie(lang, unit)
        return True

    def _rebuild_trie(self, lang: str, unit: str) -> None:
        root: dict = {}
        for rec in self._by_id.values():
            if rec["language_tag"] == lang and rec["unit_type"] == unit:
                node = root
                for char in normalize_key(rec["text"]): node = node.setdefault(char, {})
                node.setdefault("", []).append(rec["token_id"])
        if root: self._trie[(lang, unit)] = root
        else: self._trie.pop((lang, unit), None)

    def get(self, token_id: str) -> dict[str, Any] | None:
        rec = self._by_id.get(token_id); return dict(rec) if rec is not None else None

    def find(self, language_tag: str, unit_type: str, text: str) -> dict[str, Any] | None:
        ids = self._by_key.get((language_tag, unit_type, normalize_key(text)), set())
        return self.get(sorted(ids)[0]) if ids else None

    def prefix(self, language_tag: str, unit_type: str, prefix: str, limit: int = 100) -> list[dict[str, Any]]:
        if limit < 0: raise ValueError("limit cannot be negative")
        ids = self._prefix.get((language_tag, unit_type, normalize_key(prefix)), set())
        ordered = sorted(ids, key=lambda tid: (normalize_key(self._by_id[tid]["text"]), tid))
        return [dict(self._by_id[tid]) for tid in ordered[:limit]]

    def longest_match(self, language_tag: str, unit_type: str, text: str, start: int = 0) -> tuple[dict[str, Any] | None, int]:
        normalized = normalize_key(text)
        if start < 0 or start > len(normalized): raise ValueError("start outside normalized input")
        node = self._trie.get((language_tag, unit_type), {}); best = None; pos = start
        while pos < len(normalized) and normalized[pos] in node:
            node = node[normalized[pos]]; pos += 1
            if node.get(""): best = (sorted(node[""])[0], pos - start)
        if best is None: return None, 0
        return self.get(best[0]), best[1]

    def records(self) -> list[dict[str, Any]]:
        return [dict(self._by_id[k]) for k in sorted(self._by_id)]

    def save(self, path: Path) -> None:
        records = self.records(); payload = {"schema": INDEX_SCHEMA, "record_count": len(records), "records": records}
        canonical = json.dumps(payload, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode()
        payload["content_sha256"] = hashlib.sha256(canonical).hexdigest()
        path.parent.mkdir(parents=True, exist_ok=True); temp = path.with_name(path.name + ".tmp")
        temp.write_text(json.dumps(payload, ensure_ascii=False, sort_keys=True, indent=2) + "\n", encoding="utf-8")
        os.replace(temp, path)

    @classmethod
    def load(cls, path: Path) -> "DictionaryIndex":
        payload = json.loads(path.read_text(encoding="utf-8"))
        if payload.get("schema") != INDEX_SCHEMA or payload.get("record_count") != len(payload.get("records", [])):
            raise ValueError("unsupported or inconsistent index file")
        expected = payload.get("content_sha256"); body = {k:v for k,v in payload.items() if k != "content_sha256"}
        canonical = json.dumps(body, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode()
        if expected != hashlib.sha256(canonical).hexdigest(): raise ValueError("dictionary index checksum mismatch")
        return cls(payload["records"])

def load_jsonl(path: Path) -> list[dict[str, Any]]:
    result = []
    with path.open(encoding="utf-8") as stream:
        for no, line in enumerate(stream, 1):
            if line.strip():
                try: result.append(json.loads(line))
                except json.JSONDecodeError as exc: raise ValueError(f"invalid JSONL at line {no}: {exc}") from exc
    return result

def main() -> int:
    p = argparse.ArgumentParser(description=__doc__); p.add_argument("input", type=Path)
    p.add_argument("--output", type=Path, required=True); a = p.parse_args()
    index = DictionaryIndex(load_jsonl(a.input)); index.save(a.output)
    print(f"Indexed {len(index.records())} records; output={a.output}"); return 0

if __name__ == "__main__": raise SystemExit(main())
