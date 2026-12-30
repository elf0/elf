#!/usr/bin/env python3
"""ELF layered dictionary record model and deterministic ID helpers."""
from __future__ import annotations
import hashlib
import json
from pathlib import Path
from typing import Any

MODEL_SCHEMA = "elf.dictionary-record/1"
UNIT_TYPES = {"word", "phrase", "sentence", "character", "lexical_unit"}


def stable_token_id(language_tag: str, unit_type: str, text: str) -> str:
    """Return a deterministic, content-derived ID; this is not a secret."""
    if not language_tag or unit_type not in UNIT_TYPES or not text:
        raise ValueError("language_tag, supported unit_type, and non-empty text are required")
    payload = "\0".join(("elf-token-id-v1", language_tag, unit_type, text)).encode("utf-8")
    return hashlib.sha256(payload).hexdigest()


def make_record(language_tag: str, unit_type: str, text: str, source_id: str,
                frequency_count: int | None = None,
                frequency_status: str = "not_verified") -> dict[str, Any]:
    if frequency_count is not None and frequency_count < 0:
        raise ValueError("frequency_count cannot be negative")
    if frequency_status not in {"verified", "not_verified", "not_applicable"}:
        raise ValueError("invalid frequency_status")
    if frequency_status != "verified" and frequency_count is not None:
        raise ValueError("frequency_count must be null unless status is verified")
    return {
        "schema": MODEL_SCHEMA,
        "token_id": stable_token_id(language_tag, unit_type, text),
        "language_tag": language_tag,
        "unit_type": unit_type,
        "text": text,
        "frequency_count": frequency_count,
        "frequency_status": frequency_status,
        "source_id": source_id,
    }


def compile_manifests(project_root: Path, output: Path) -> int:
    """Compile all immediate dictionary manifests into deterministic JSONL."""
    records: list[dict[str, Any]] = []
    for manifest_path in sorted((project_root / "dic").glob("*/manifest.json")):
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
        entries = (manifest_path.parent / manifest["entry_file"]).read_text(
            encoding=manifest["encoding"]
        ).splitlines()
        unit_type = manifest["unit_type"]
        # Map legacy lexical-unit manifests into the model's explicit word tier.
        model_type = "word" if unit_type == "lexical_unit" else unit_type
        for entry in entries:
            records.append(make_record(
                manifest["language_tag"], model_type, entry,
                manifest["dictionary_id"], None,
                "not_applicable" if manifest["frequency_status"] == "not_applicable" else "not_verified",
            ))
    records.sort(key=lambda r: (r["language_tag"], r["unit_type"], r["token_id"]))
    ids = [r["token_id"] for r in records]
    if len(ids) != len(set(ids)):
        raise ValueError("token ID collision or duplicate logical entry detected")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("".join(json.dumps(r, ensure_ascii=False, sort_keys=True) + "\n" for r in records), encoding="utf-8")
    return len(records)


def main() -> int:
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--output", type=Path, default=Path("build/dictionary-model/dictionary.jsonl"))
    args = parser.parse_args()
    output = args.output if args.output.is_absolute() else args.root / args.output
    count = compile_manifests(args.root, output)
    print(f"Compiled {count} dictionary records to {output}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
