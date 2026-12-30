import sys, threading, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from dictionary_model import make_record
from dynamic_dictionary import DictionarySpace, DynamicDictionary

class DynamicDictionaryTests(unittest.TestCase):
    def test_peer_and_session_are_separate(self):
        peer, session = DictionarySpace("p-opaque"), DictionarySpace("p-opaque", "s-1")
        rec = make_record("en", "word", "hello", "test"); peer.add(rec)
        self.assertIsNone(session.get(rec["token_id"]))
    def test_session_overlay_and_peer_fallback(self):
        d = DynamicDictionary("peer-x"); base = make_record("en", "word", "hello", "base"); other = make_record("en", "word", "world", "session")
        d.peer.add(base); d.session("s1").add(other)
        self.assertEqual(d.resolve("s1", base["token_id"])["text"], "hello")
        self.assertEqual(d.resolve("s1", other["token_id"])["text"], "world")
        self.assertIsNone(d.resolve("s2", other["token_id"]))
    def test_session_removal_reveals_peer_value(self):
        d = DynamicDictionary("p"); base = make_record("en", "word", "same", "base"); overlay = make_record("en", "word", "same", "session")
        d.peer.add(base); d.session("s").add(overlay)
        self.assertEqual(d.resolve("s", overlay["token_id"])["source_id"], "session")
        d.session("s").remove(overlay["token_id"])
        self.assertEqual(d.resolve("s", base["token_id"])["source_id"], "base")
    def test_delta_sync_and_pagination(self):
        source, target = DictionarySpace("p", "s"), DictionarySpace("p", "s")
        a, b = make_record("en", "word", "a", "src"), make_record("en", "word", "b", "src")
        source.add(a); source.add(b); page1 = source.delta_since(0, 1)
        self.assertEqual(target.apply_delta(page1), 1)
        page2 = source.delta_since(target.revision, 1); self.assertEqual(target.apply_delta(page2), 2)
        self.assertEqual(target.get(b["token_id"]), b)
    def test_delete_delta_and_duplicate_replay(self):
        source, target = DictionarySpace("p"), DictionarySpace("p"); rec = make_record("en", "word", "gone", "src")
        source.add(rec); target.apply_delta(source.delta_since(0)); source.remove(rec["token_id"]); delete = source.delta_since(1)
        target.apply_delta(delete); self.assertIsNone(target.get(rec["token_id"])); self.assertEqual(target.apply_delta(delete), 2)
    def test_scope_mismatch_and_revision_gap_rejected(self):
        target = DictionarySpace("p", "s")
        with self.assertRaises(ValueError): target.apply_delta({"schema":"elf.dynamic-dictionary/1", "peer_id":"other", "session_id":"s", "changes":[]})
        with self.assertRaises(ValueError): target.apply_delta({"schema":"elf.dynamic-dictionary/1", "peer_id":"p", "session_id":"s", "changes":[{"revision":2,"operation":"delete","token_id":"x","record":None}]})
    def test_snapshot_checksum(self):
        s = DictionarySpace("p"); s.add(make_record("en", "word", "hi", "src")); self.assertEqual(len(s.snapshot()["content_sha256"]), 64)
    def test_concurrent_adds_are_serialized(self):
        s = DictionarySpace("p"); records = [make_record("en", "word", f"w{i}", "src") for i in range(40)]
        threads = [threading.Thread(target=s.add, args=(r,)) for r in records]
        [t.start() for t in threads]; [t.join() for t in threads]; self.assertEqual(s.revision, 40)
if __name__ == "__main__": unittest.main()
