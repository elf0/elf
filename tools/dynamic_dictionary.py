#!/usr/bin/env python3
"""In-memory peer/session dictionary spaces with revisioned lazy synchronization.

Scope identifiers are opaque caller-supplied identifiers. This module does not
create identities, encrypt data, authenticate peers, or provide durable storage.
"""
from __future__ import annotations
import argparse, hashlib, json, threading
from dataclasses import dataclass
from typing import Any

SCHEMA = "elf.dynamic-dictionary/1"

@dataclass(frozen=True)
class Change:
    revision: int
    operation: str
    token_id: str
    record: dict[str, Any] | None
    def to_dict(self) -> dict[str, Any]:
        return {"revision": self.revision, "operation": self.operation, "token_id": self.token_id, "record": self.record}

class DictionarySpace:
    """One independently versioned namespace; mutation is protected by RLock."""
    def __init__(self, peer_id: str, session_id: str = "") -> None:
        if not isinstance(peer_id, str) or not peer_id: raise ValueError("peer_id must be a non-empty opaque string")
        if not isinstance(session_id, str): raise ValueError("session_id must be a string")
        self.peer_id, self.session_id = peer_id, session_id
        self._records: dict[str, dict[str, Any]] = {}; self._revision = 0
        self._changes: list[Change] = []; self._lock = threading.RLock()
    @property
    def scope(self) -> tuple[str, str]: return self.peer_id, self.session_id
    @property
    def revision(self) -> int:
        with self._lock: return self._revision
    @staticmethod
    def _validate_record(record: Any) -> None:
        fields = ("token_id", "language_tag", "unit_type", "text")
        if not isinstance(record, dict) or any(not isinstance(record.get(k), str) or not record[k] for k in fields):
            raise ValueError("record requires non-empty token_id/language_tag/unit_type/text")
    def add(self, record: dict[str, Any]) -> bool:
        self._validate_record(record); tid = record["token_id"]
        with self._lock:
            old = self._records.get(tid)
            if old == record: return False
            if old is not None: raise ValueError("token_id already maps to a different record")
            self._revision += 1; copied = dict(record); self._records[tid] = copied
            self._changes.append(Change(self._revision, "put", tid, copied)); return True
    def remove(self, token_id: str) -> bool:
        with self._lock:
            if token_id not in self._records: return False
            del self._records[token_id]; self._revision += 1
            self._changes.append(Change(self._revision, "delete", token_id, None)); return True
    def get(self, token_id: str) -> dict[str, Any] | None:
        with self._lock:
            rec = self._records.get(token_id); return dict(rec) if rec is not None else None
    def find(self, language_tag: str, unit_type: str, text: str) -> dict[str, Any] | None:
        with self._lock:
            for rec in self._records.values():
                if (rec["language_tag"], rec["unit_type"], rec["text"]) == (language_tag, unit_type, text): return dict(rec)
        return None
    def snapshot(self) -> dict[str, Any]:
        with self._lock:
            records = [dict(self._records[k]) for k in sorted(self._records)]
            body = {"schema": SCHEMA, "peer_id": self.peer_id, "session_id": self.session_id, "revision": self._revision, "records": records}
            body["content_sha256"] = hashlib.sha256(_canonical(body)).hexdigest(); return body
    def delta_since(self, revision: int, limit: int = 256) -> dict[str, Any]:
        with self._lock:
            if revision < 0 or revision > self._revision: raise ValueError("invalid base revision")
            if limit < 1: raise ValueError("limit must be positive")
            selected = [c for c in self._changes if c.revision > revision][:limit]
            changes = [c.to_dict() for c in selected]; next_revision = selected[-1].revision if selected else revision
            return {"schema": SCHEMA, "peer_id": self.peer_id, "session_id": self.session_id, "from_revision": revision, "to_revision": next_revision, "head_revision": self._revision, "changes": changes}
    def apply_delta(self, delta: dict[str, Any]) -> int:
        if delta.get("schema") != SCHEMA or (delta.get("peer_id"), delta.get("session_id")) != self.scope: raise ValueError("delta scope or schema mismatch")
        changes = delta.get("changes")
        if not isinstance(changes, list): raise ValueError("delta changes must be a list")
        with self._lock:
            for item in changes:
                rev, op, tid = item.get("revision"), item.get("operation"), item.get("token_id")
                if not isinstance(rev, int) or rev < 1 or not isinstance(tid, str) or not tid: raise ValueError("malformed change")
                if rev <= self._revision: continue
                if rev != self._revision + 1: raise ValueError("revision gap; request a fresh delta")
                if op == "put":
                    rec = item.get("record"); self._validate_record(rec)
                    if rec["token_id"] != tid: raise ValueError("put token_id mismatch")
                    self._records[tid] = dict(rec)
                elif op == "delete":
                    if item.get("record") is not None: raise ValueError("delete must not carry a record")
                    self._records.pop(tid, None)
                else: raise ValueError("unsupported operation")
                self._revision = rev; self._changes.append(Change(rev, op, tid, dict(item["record"]) if op == "put" else None))
            return self._revision

def _canonical(value: Any) -> bytes:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode("utf-8")

class DynamicDictionary:
    """Peer-wide base plus session overlay; session entries shadow peer entries."""
    def __init__(self, peer_id: str) -> None:
        self.peer = DictionarySpace(peer_id); self._sessions: dict[str, DictionarySpace] = {}; self._lock = threading.RLock()
    def session(self, session_id: str) -> DictionarySpace:
        if not session_id: raise ValueError("session_id must be non-empty")
        with self._lock: return self._sessions.setdefault(session_id, DictionarySpace(self.peer.peer_id, session_id))
    def resolve(self, session_id: str, token_id: str) -> dict[str, Any] | None:
        with self._lock: session = self._sessions.get(session_id)
        if session is not None:
            value = session.get(token_id)
            if value is not None: return value
        return self.peer.get(token_id)
    def remove_session(self, session_id: str) -> bool:
        with self._lock: return self._sessions.pop(session_id, None) is not None

def main() -> int:
    p = argparse.ArgumentParser(description=__doc__); p.add_argument("--peer", required=True); p.add_argument("--session", default=""); p.add_argument("--inspect", action="store_true"); a = p.parse_args()
    space = DictionarySpace(a.peer, a.session)
    if a.inspect: print(json.dumps(space.snapshot(), ensure_ascii=False, indent=2))
    else: print(f"Dynamic dictionary namespace ready: peer-scoped={not bool(a.session)}")
    return 0
if __name__ == "__main__": raise SystemExit(main())
