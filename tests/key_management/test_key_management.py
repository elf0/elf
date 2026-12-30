import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from key_management import KeyEntry, KeyRegistry, SQLiteReplayGuard
from sync_security import AES256GCM, seal_delta, open_delta

class KeyRegistryTests(unittest.TestCase):
    def test_activate_and_rotate(self):
        r = KeyRegistry()
        r.activate(KeyEntry("k1", "ACTIVE", "2026-01-01T00:00:00Z"))
        self.assertEqual(r.for_encrypt(), "k1")
        r.activate(KeyEntry("k2", "ACTIVE", "2026-02-01T00:00:00Z"))
        self.assertEqual(r.for_encrypt(), "k2")
        self.assertTrue(r.can_decrypt("k1"))
        self.assertEqual([e.state for e in r.entries()], ["RETIRED", "ACTIVE"])

    def test_retire_and_revoke(self):
        r = KeyRegistry()
        r.activate(KeyEntry("k1", "ACTIVE", "t1"))
        r.retire("k1", "t2")
        with self.assertRaises(RuntimeError):
            r.for_encrypt()
        self.assertTrue(r.can_decrypt("k1"))
        r.revoke("k1")
        self.assertFalse(r.can_decrypt("k1"))
        with self.assertRaises(ValueError):
            r.activate(KeyEntry("k1", "ACTIVE", "t3"))

    def test_no_active_key(self):
        with self.assertRaises(RuntimeError):
            KeyRegistry().for_encrypt()

    def test_registry_metadata_survives_restart(self):
        with tempfile.TemporaryDirectory() as d:
            db = str(Path(d) / "keys.sqlite")
            registry = KeyRegistry(db)
            registry.activate(KeyEntry("k1", "ACTIVE", "t1"))
            registry.activate(KeyEntry("k2", "ACTIVE", "t2"))
            restored = KeyRegistry(db)
            self.assertEqual(restored.for_encrypt(), "k2")
            self.assertTrue(restored.can_decrypt("k1"))

class DurableReplayTests(unittest.TestCase):
    def test_state_survives_reopen(self):
        with tempfile.TemporaryDirectory() as d:
            db = str(Path(d) / "replay.sqlite")
            SQLiteReplayGuard(db).accept_envelope(1, sender="a", recipient="b", peer="p", session="s", key_id="k")
            guard = SQLiteReplayGuard(db)
            with self.assertRaises(ValueError):
                guard.accept_envelope(1, sender="a", recipient="b", peer="p", session="s", key_id="k")
            guard.accept_envelope(2, sender="a", recipient="b", peer="p", session="s", key_id="k")

    def test_independent_channels(self):
        with tempfile.TemporaryDirectory() as d:
            guard = SQLiteReplayGuard(str(Path(d) / "r.db"))
            guard.accept_envelope(1, sender="a", recipient="b", peer="p", session="s1", key_id="k")
            guard.accept_envelope(1, sender="a", recipient="b", peer="p", session="s2", key_id="k")

    def test_authenticated_open_uses_durable_guard(self):
        with tempfile.TemporaryDirectory() as d:
            protector = AES256GCM(bytes(range(32)), "k")
            delta = {"schema":"elf.dynamic-dictionary/1", "peer_id":"p", "session_id":"s",
                     "from_revision":0, "to_revision":1, "head_revision":1, "changes":[]}
            env = seal_delta(delta, sender_id="a", recipient_id="b", sequence=1, protector=protector)
            guard = SQLiteReplayGuard(str(Path(d) / "r.db"))
            self.assertEqual(open_delta(env, expected_sender="a", expected_recipient="b",
                                        protector=protector, replay_guard=guard), delta)
            with self.assertRaises(ValueError):
                open_delta(env, expected_sender="a", expected_recipient="b",
                           protector=protector, replay_guard=SQLiteReplayGuard(str(Path(d) / "r.db")))

if __name__ == "__main__": unittest.main()
