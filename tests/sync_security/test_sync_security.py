import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from sync_security import AES256GCM, ReplayGuard, seal_delta, open_delta

class SyncSecurityTests(unittest.TestCase):
    def setUp(self):
        self.protector = AES256GCM(bytes(range(32)), "key-v1")
        self.delta = {"schema":"elf.dynamic-dictionary/1", "peer_id":"opaque-p",
                      "session_id":"opaque-s", "from_revision":0, "to_revision":1,
                      "head_revision":1, "changes":[]}

    def test_encrypt_decrypt_round_trip(self):
        env = seal_delta(self.delta, sender_id="alice", recipient_id="bob",
                         sequence=1, protector=self.protector)
        got = open_delta(env, expected_sender="alice", expected_recipient="bob",
                         protector=self.protector, replay_guard=ReplayGuard())
        self.assertEqual(got, self.delta)
        self.assertNotIn("changes", env)

    def test_ciphertext_tamper_rejected(self):
        env = seal_delta(self.delta, sender_id="a", recipient_id="b", sequence=1, protector=self.protector)
        env["ciphertext"] = ("A" if env["ciphertext"][0] != "A" else "B") + env["ciphertext"][1:]
        with self.assertRaises(Exception):
            open_delta(env, expected_sender="a", expected_recipient="b", protector=self.protector, replay_guard=ReplayGuard())

    def test_metadata_tamper_rejected(self):
        env = seal_delta(self.delta, sender_id="a", recipient_id="b", sequence=1, protector=self.protector)
        env["session_id"] = "other"
        with self.assertRaises(Exception):
            open_delta(env, expected_sender="a", expected_recipient="b", protector=self.protector, replay_guard=ReplayGuard())

    def test_sender_recipient_and_key_are_bound(self):
        env = seal_delta(self.delta, sender_id="a", recipient_id="b", sequence=1, protector=self.protector)
        with self.assertRaises(ValueError):
            open_delta(env, expected_sender="mallory", expected_recipient="b", protector=self.protector, replay_guard=ReplayGuard())
        other = AES256GCM(bytes(reversed(range(32))), "key-v1")
        with self.assertRaises(Exception):
            open_delta(env, expected_sender="a", expected_recipient="b", protector=other, replay_guard=ReplayGuard())

    def test_replay_and_out_of_order_rejected(self):
        guard = ReplayGuard()
        env = seal_delta(self.delta, sender_id="a", recipient_id="b", sequence=1, protector=self.protector)
        open_delta(env, expected_sender="a", expected_recipient="b", protector=self.protector, replay_guard=guard)
        with self.assertRaises(ValueError):
            open_delta(env, expected_sender="a", expected_recipient="b", protector=self.protector, replay_guard=guard)

    def test_sequence_gap_rejected(self):
        env = seal_delta(self.delta, sender_id="a", recipient_id="b", sequence=2, protector=self.protector)
        with self.assertRaises(ValueError):
            open_delta(env, expected_sender="a", expected_recipient="b", protector=self.protector, replay_guard=ReplayGuard())

    def test_invalid_key_length_rejected(self):
        with self.assertRaises(ValueError): AES256GCM(b"short", "k")

if __name__ == "__main__": unittest.main()
