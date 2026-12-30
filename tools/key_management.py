#!/usr/bin/env python3
"""Key lifecycle metadata and durable replay protection.

Raw key material is never persisted here. A KeyProvider must be backed by an
OS keystore, HSM, or another reviewed secret-management service.
"""
from __future__ import annotations
import sqlite3
import threading
from dataclasses import dataclass
from typing import Protocol

class KeyProvider(Protocol):
    def get_key(self, key_id: str) -> bytes: ...

@dataclass(frozen=True)
class KeyEntry:
    key_id: str
    state: str
    created_at: str
    decrypt_until: str | None = None

class KeyRegistry:
    """Tracks key IDs/states only; key bytes remain in an external provider."""
    STATES = {"ACTIVE", "RETIRED", "REVOKED"}
    def __init__(self, database: str | None = None) -> None:
        self._entries: dict[str, KeyEntry] = {}
        self._active: str | None = None
        self._lock = threading.RLock()
        self._database = database
        if database is not None:
            with sqlite3.connect(database) as db:
                db.execute("CREATE TABLE IF NOT EXISTS key_registry (key_id TEXT PRIMARY KEY, state TEXT NOT NULL, created_at TEXT NOT NULL, decrypt_until TEXT)")
                rows = db.execute("SELECT key_id,state,created_at,decrypt_until FROM key_registry ORDER BY key_id").fetchall()
            self._entries = {row[0]: KeyEntry(*row) for row in rows}
            active = [entry.key_id for entry in self._entries.values() if entry.state == "ACTIVE"]
            if len(active) > 1:
                raise ValueError("key registry contains multiple ACTIVE keys")
            self._active = active[0] if active else None

    def _persist(self) -> None:
        if self._database is None:
            return
        with sqlite3.connect(self._database, timeout=30) as db:
            db.execute("BEGIN IMMEDIATE")
            db.execute("DELETE FROM key_registry")
            db.executemany("INSERT INTO key_registry VALUES(?,?,?,?)",
                           [(e.key_id, e.state, e.created_at, e.decrypt_until) for e in self._entries.values()])
            db.commit()

    def activate(self, entry: KeyEntry) -> None:
        if not entry.key_id or entry.state != "ACTIVE" or not entry.created_at:
            raise ValueError("activation requires key ID, ACTIVE state and creation time")
        with self._lock:
            old = self._entries.get(entry.key_id)
            if old is not None and old.state == "REVOKED":
                raise ValueError("revoked key IDs cannot be reactivated")
            if self._active and self._active != entry.key_id:
                previous = self._entries[self._active]
                self._entries[self._active] = KeyEntry(previous.key_id, "RETIRED", previous.created_at, entry.created_at)
            self._entries[entry.key_id] = entry
            self._active = entry.key_id
            self._persist()

    def retire(self, key_id: str, decrypt_until: str | None = None) -> None:
        with self._lock:
            entry = self._require(key_id)
            if entry.state == "REVOKED": raise ValueError("revoked key cannot be retired")
            self._entries[key_id] = KeyEntry(key_id, "RETIRED", entry.created_at, decrypt_until)
            if self._active == key_id: self._active = None
            self._persist()

    def revoke(self, key_id: str) -> None:
        with self._lock:
            entry = self._require(key_id)
            self._entries[key_id] = KeyEntry(key_id, "REVOKED", entry.created_at, None)
            if self._active == key_id: self._active = None
            self._persist()

    def for_encrypt(self) -> str:
        with self._lock:
            if self._active is None: raise RuntimeError("no active encryption key")
            return self._active

    def can_decrypt(self, key_id: str) -> bool:
        with self._lock:
            entry = self._entries.get(key_id)
            return entry is not None and entry.state in ("ACTIVE", "RETIRED")

    def entries(self) -> list[KeyEntry]:
        with self._lock: return [self._entries[k] for k in sorted(self._entries)]

    def _require(self, key_id: str) -> KeyEntry:
        try: return self._entries[key_id]
        except KeyError as exc: raise KeyError(f"unknown key ID: {key_id}") from exc

class SQLiteReplayGuard:
    """Crash-persistent, atomic strict sequence guard scoped to a sync channel."""
    def __init__(self, database: str) -> None:
        self.database = database
        with sqlite3.connect(self.database) as db:
            db.execute("PRAGMA journal_mode=WAL")
            db.execute("CREATE TABLE IF NOT EXISTS replay_state ("
                       "sender TEXT NOT NULL, recipient TEXT NOT NULL, peer TEXT NOT NULL, "
                       "session TEXT NOT NULL, key_id TEXT NOT NULL, highest INTEGER NOT NULL, "
                       "PRIMARY KEY(sender, recipient, peer, session, key_id))")

    def accept_envelope(self, sequence: int, *, sender: str, recipient: str,
                        peer: str, session: str, key_id: str) -> None:
        if not isinstance(sequence, int) or sequence < 1:
            raise ValueError("sequence must be a positive integer")
        with sqlite3.connect(self.database, timeout=30, isolation_level=None) as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute("SELECT highest FROM replay_state WHERE sender=? AND recipient=? AND peer=? AND session=? AND key_id=?",
                             (sender, recipient, peer, session, key_id)).fetchone()
            highest = row[0] if row else 0
            if sequence != highest + 1:
                db.execute("ROLLBACK")
                raise ValueError("replayed, skipped, or out-of-order sequence")
            if row:
                db.execute("UPDATE replay_state SET highest=? WHERE sender=? AND recipient=? AND peer=? AND session=? AND key_id=?",
                           (sequence, sender, recipient, peer, session, key_id))
            else:
                db.execute("INSERT INTO replay_state VALUES(?,?,?,?,?,?)",
                           (sender, recipient, peer, session, key_id, sequence))
            db.execute("COMMIT")
