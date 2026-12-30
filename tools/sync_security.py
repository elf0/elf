#!/usr/bin/env python3
"""Authenticated encrypted envelope for dictionary deltas (AES-256-GCM).

Key establishment, identity authentication, secure key storage and transport
security are deliberately external responsibilities.
"""
from __future__ import annotations
import base64
import json
import os
from dataclasses import dataclass
from typing import Any, Protocol

ENVELOPE_SCHEMA = "elf.dictionary-sync-envelope/1"
ALGORITHM = "AES-256-GCM"

class AeadProtector(Protocol):
    key_id: str
    def seal(self, nonce: bytes, plaintext: bytes, aad: bytes) -> bytes: ...
    def open(self, nonce: bytes, ciphertext: bytes, aad: bytes) -> bytes: ...

class AES256GCM:
    """Production adapter backed by cryptography; accepts a 32-byte external key."""
    def __init__(self, key: bytes, key_id: str):
        if len(key) != 32: raise ValueError("AES-256-GCM requires a 32-byte key")
        if not key_id: raise ValueError("key_id must be non-empty")
        try:
            from cryptography.hazmat.primitives.ciphers.aead import AESGCM
        except ImportError as exc:
            raise RuntimeError("install cryptography to use AES-256-GCM") from exc
        self._cipher = AESGCM(key)
        self.key_id = key_id
    def seal(self, nonce: bytes, plaintext: bytes, aad: bytes) -> bytes:
        return self._cipher.encrypt(nonce, plaintext, aad)
    def open(self, nonce: bytes, ciphertext: bytes, aad: bytes) -> bytes:
        return self._cipher.decrypt(nonce, ciphertext, aad)

@dataclass
class ReplayGuard:
    """Strict in-order sequence guard; persist its state for crash-safe replay defense."""
    highest: int = 0
    def accept(self, sequence: int) -> None:
        if not isinstance(sequence, int) or sequence != self.highest + 1:
            raise ValueError("replayed, skipped, or out-of-order sequence")
        self.highest = sequence

def _canonical(value: Any) -> bytes:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode("utf-8")

def _aad(schema: str, peer_id: str, session_id: str, sender_id: str,
         recipient_id: str, sequence: int, key_id: str) -> bytes:
    return _canonical({"schema": schema, "peer_id": peer_id, "session_id": session_id,
                       "sender_id": sender_id, "recipient_id": recipient_id,
                       "sequence": sequence, "key_id": key_id, "algorithm": ALGORITHM})

def seal_delta(delta: dict[str, Any], *, sender_id: str, recipient_id: str,
               sequence: int, protector: AeadProtector) -> dict[str, Any]:
    if not sender_id or not recipient_id: raise ValueError("sender and recipient IDs are required")
    if sequence < 1: raise ValueError("sequence must be positive")
    if delta.get("schema") != "elf.dynamic-dictionary/1": raise ValueError("unsupported delta schema")
    peer_id, session_id = delta.get("peer_id"), delta.get("session_id")
    if not isinstance(peer_id, str) or not peer_id or not isinstance(session_id, str):
        raise ValueError("delta scope is invalid")
    nonce = os.urandom(12)
    aad = _aad(ENVELOPE_SCHEMA, peer_id, session_id, sender_id, recipient_id, sequence, protector.key_id)
    ciphertext = protector.seal(nonce, _canonical(delta), aad)
    return {"schema": ENVELOPE_SCHEMA, "algorithm": ALGORITHM, "key_id": protector.key_id,
            "peer_id": peer_id, "session_id": session_id, "sender_id": sender_id,
            "recipient_id": recipient_id, "sequence": sequence,
            "nonce": base64.b64encode(nonce).decode("ascii"),
            "ciphertext": base64.b64encode(ciphertext).decode("ascii")}

def open_delta(envelope: dict[str, Any], *, expected_sender: str,
               expected_recipient: str, protector: AeadProtector,
               replay_guard: ReplayGuard) -> dict[str, Any]:
    fields = ("schema", "algorithm", "key_id", "peer_id", "session_id", "sender_id",
              "recipient_id", "sequence", "nonce", "ciphertext")
    if not isinstance(envelope, dict) or any(k not in envelope for k in fields):
        raise ValueError("malformed sync envelope")
    if envelope["schema"] != ENVELOPE_SCHEMA or envelope["algorithm"] != ALGORITHM:
        raise ValueError("unsupported envelope schema or algorithm")
    if envelope["key_id"] != protector.key_id: raise ValueError("unknown key identifier")
    if envelope["sender_id"] != expected_sender or envelope["recipient_id"] != expected_recipient:
        raise ValueError("unexpected sender or recipient")
    seq = envelope["sequence"]
    if not isinstance(seq, int) or seq < 1: raise ValueError("invalid sequence")
    try:
        nonce = base64.b64decode(envelope["nonce"], validate=True)
        ciphertext = base64.b64decode(envelope["ciphertext"], validate=True)
    except Exception as exc: raise ValueError("invalid base64 envelope field") from exc
    if len(nonce) != 12: raise ValueError("AES-GCM nonce must be 12 bytes")
    aad = _aad(envelope["schema"], envelope["peer_id"], envelope["session_id"],
               envelope["sender_id"], envelope["recipient_id"], seq, envelope["key_id"])
    # Authenticate/decrypt before advancing replay state.
    plaintext = protector.open(nonce, ciphertext, aad)
    try: delta = json.loads(plaintext.decode("utf-8"))
    except Exception as exc: raise ValueError("decrypted delta is not valid UTF-8 JSON") from exc
    if delta.get("peer_id") != envelope["peer_id"] or delta.get("session_id") != envelope["session_id"]:
        raise ValueError("authenticated envelope scope does not match delta")
    if delta.get("schema") != "elf.dynamic-dictionary/1": raise ValueError("unsupported inner delta schema")
    if hasattr(replay_guard, "accept_envelope"):
        replay_guard.accept_envelope(
            seq, sender=envelope["sender_id"], recipient=envelope["recipient_id"],
            peer=envelope["peer_id"], session=envelope["session_id"],
            key_id=envelope["key_id"])
    else:
        replay_guard.accept(seq)
    return delta
