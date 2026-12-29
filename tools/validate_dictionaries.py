#!/usr/bin/env python3
"""Validate ELF bootstrap dictionary manifests and payload integrity."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DICTIONARIES = (ROOT / "dic" / "en", ROOT / "dic" / "zh")
REQUIRED = {
    "manifest_schema", "dictionary_id", "dataset_version", "language_tag",
    "unit_type", "entry_file", "encoding", "entry_count",
    "unique_entry_count", "frequency_status", "sha256",
}


def validate(directory: Path) -> list[str]:
    errors: list[str] = []
    manifest_path = directory / "manifest.json"
    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as exc:
        return [f"{manifest_path.relative_to(ROOT)}: cannot read manifest: {exc}"]

    missing = REQUIRED - manifest.keys()
    if missing:
        errors.append(f"{manifest_path.relative_to(ROOT)}: missing fields: {', '.join(sorted(missing))}")
        return errors

    payload = directory / manifest["entry_file"]
    try:
        raw = payload.read_bytes()
        lines = raw.decode(manifest["encoding"]).splitlines()
    except (OSError, UnicodeError, LookupError) as exc:
        return [f"{payload.relative_to(ROOT)}: cannot read entries: {exc}"]

    rel = payload.relative_to(ROOT)
    if any(not line for line in lines):
        errors.append(f"{rel}: blank entries are not allowed")
    if len(lines) != manifest["entry_count"]:
        errors.append(f"{rel}: entry_count mismatch ({len(lines)} != {manifest['entry_count']})")
    if len(set(lines)) != manifest["unique_entry_count"]:
        errors.append(f"{rel}: unique_entry_count mismatch")
    if len(lines) != len(set(lines)):
        errors.append(f"{rel}: duplicate entries found")
    digest = hashlib.sha256(raw).hexdigest()
    if digest != manifest["sha256"]:
        errors.append(f"{rel}: SHA-256 mismatch")
    if manifest["frequency_status"] != "not_verified":
        errors.append(f"{manifest_path.relative_to(ROOT)}: bootstrap frequency_status must remain not_verified")
    return errors


def main() -> int:
    errors = [error for directory in DICTIONARIES for error in validate(directory)]
    if errors:
        print("Dictionary validation failed:")
        for error in errors:
            print(f"  - {error}")
        return 1
    print("Dictionary validation passed:")
    for directory in DICTIONARIES:
        manifest = json.loads((directory / "manifest.json").read_text(encoding="utf-8"))
        print(f"  - {manifest['dictionary_id']}: {manifest['entry_count']} entries ({manifest['language_tag']})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
