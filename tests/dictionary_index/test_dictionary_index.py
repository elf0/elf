import json, sys, tempfile, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from dictionary_model import make_record
from dictionary_index import DictionaryIndex

class DictionaryIndexTests(unittest.TestCase):
    def setUp(self):
        self.a=make_record("en","phrase","new york","test"); self.b=make_record("en","phrase","new york city","test")
        self.c=make_record("en","word","New","test"); self.index=DictionaryIndex([self.a,self.b,self.c])
    def test_hash_and_text_lookup(self):
        self.assertEqual(self.index.get(self.a["token_id"])["text"],"new york")
        self.assertEqual(self.index.find("en","phrase","NEW YORK")["token_id"],self.a["token_id"])
    def test_prefix_sorted_and_scoped(self):
        self.assertEqual([r["text"] for r in self.index.prefix("en","phrase","new")],["new york","new york city"])
        self.assertEqual(self.index.prefix("en","word","new")[0]["text"],"New")
    def test_longest_trie_match(self):
        rec,n=self.index.longest_match("en","phrase","new york city guide")
        self.assertEqual((rec["text"],n),("new york city",13))
    def test_incremental_add_remove(self):
        d=make_record("en","word","guide","test"); self.assertTrue(self.index.add(d)); self.assertFalse(self.index.add(d))
        self.assertTrue(self.index.remove(d["token_id"])); self.assertIsNone(self.index.get(d["token_id"])); self.assertFalse(self.index.remove(d["token_id"]))
    def test_duplicate_normalized_text_is_preserved_deterministically(self):
        duplicate=make_record("en","phrase","NEW YORK","other")
        self.assertTrue(self.index.add(duplicate))
        self.assertEqual(self.index.find("en","phrase","new york")["token_id"], min(self.a["token_id"], duplicate["token_id"]))
    def test_persistence_round_trip_and_checksum(self):
        with tempfile.TemporaryDirectory() as d:
            path=Path(d)/"index.json"; self.index.save(path); loaded=DictionaryIndex.load(path)
            self.assertEqual(loaded.records(),self.index.records()); payload=json.loads(path.read_text()); payload["records"][0]["text"]="tampered"
            path.write_text(json.dumps(payload),encoding="utf-8")
            with self.assertRaises(ValueError): DictionaryIndex.load(path)
    def test_language_and_unit_are_separate(self):
        self.assertIsNone(self.index.find("zh","phrase","new york")); self.assertIsNone(self.index.find("en","word","new york"))
if __name__ == "__main__": unittest.main()
