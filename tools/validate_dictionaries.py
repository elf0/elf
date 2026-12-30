#!/usr/bin/env python3
"""Validate all ELF language-dictionary manifests and payload integrity."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DICTIONARY_ROOT = ROOT / "dic"
REQUIRED = {
    "manifest_schema", "dictionary_id", "dataset_version", "language_tag",
    "unit_type", "entry_file", "encoding", "entry_count",
    "unique_entry_count", "frequency_status", "sha256",
}
ALLOWED_FREQUENCY_STATUS = {"not_verified", "not_applicable", "verified"}


def validate(directory: Path) -> list[str]:
    errors: list[str] = []
    manifest_path = directory / "manifest.json"
    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as exc:
        return [f"{manifest_path.relative_to(ROOT)}: cannot read manifest: {exc}"]

    missing = REQUIRED - manifest.keys()
    if missing:
        return [f"{manifest_path.relative_to(ROOT)}: missing fields: {', '.join(sorted(missing))}"]
    if manifest["manifest_schema"] != "elf.language-dictionary-manifest/1":
        errors.append(f"{manifest_path.relative_to(ROOT)}: unsupported manifest schema")
    if manifest["frequency_status"] not in ALLOWED_FREQUENCY_STATUS:
        errors.append(f"{manifest_path.relative_to(ROOT)}: invalid frequency_status")

    entry_name = manifest["entry_file"]
    if not isinstance(entry_name, str) or Path(entry_name).name != entry_name:
        return errors + [f"{manifest_path.relative_to(ROOT)}: entry_file must be a basename"]
    payload = directory / entry_name
    try:
        raw = payload.read_bytes()
        lines = raw.decode(manifest["encoding"]).splitlines()
    except (OSError, UnicodeError, LookupError) as exc:
        return errors + [f"{payload.relative_to(ROOT)}: cannot read entries: {exc}"]

    rel = payload.relative_to(ROOT)
    if any(not line for line in lines):
        errors.append(f"{rel}: blank entries are not allowed")
    if len(lines) != manifest["entry_count"]:
        errors.append(f"{rel}: entry_count mismatch ({len(lines)} != {manifest['entry_count']})")
    if len(set(lines)) != manifest["unique_entry_count"]:
        errors.append(f"{rel}: unique_entry_count mismatch")
    if len(lines) != len(set(lines)):
        errors.append(f"{rel}: duplicate entries found")
    if hashlib.sha256(raw).hexdigest() != manifest["sha256"]:
        errors.append(f"{rel}: SHA-256 mismatch")
    return errors


def main() -> int:
    manifests = sorted(DICTIONARY_ROOT.glob("*/manifest.json"))
    if not manifests:
        print("No dictionary manifests found.", file=sys.stderr)
        return 2
    errors = [error for path in manifests for error in validate(path.parent)]
    if errors:
        print("Dictionary validation failed:")
        for error in errors:
            print(f"  - {error}")
        return 1
    print("Dictionary validation passed:")
    for path in manifests:
        manifest = json.loads(path.read_text(encoding="utf-8"))
        print(f"  - {manifest['dictionary_id']}: {manifest['entry_count']} entries ({manifest['language_tag']}, {manifest['unit_type']})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
