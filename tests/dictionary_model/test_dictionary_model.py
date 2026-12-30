import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from dictionary_model import make_record, stable_token_id

class DictionaryModelTests(unittest.TestCase):
    def test_id_is_deterministic(self):
        self.assertEqual(stable_token_id("en", "word", "hello"), stable_token_id("en", "word", "hello"))

    def test_id_separates_language_and_unit(self):
        a = stable_token_id("en", "word", "hello")
        self.assertNotEqual(a, stable_token_id("zh", "word", "hello"))
        self.assertNotEqual(a, stable_token_id("en", "phrase", "hello"))

    def test_unknown_frequency_is_null(self):
        r = make_record("en", "word", "hello", "test.source")
        self.assertIsNone(r["frequency_count"])
        self.assertEqual(r["frequency_status"], "not_verified")

    def test_unverified_frequency_value_rejected(self):
        with self.assertRaises(ValueError):
            make_record("en", "word", "hello", "test.source", 10, "not_verified")

    def test_negative_frequency_rejected(self):
        with self.assertRaises(ValueError):
            make_record("en", "word", "hello", "test.source", -1, "verified")

if __name__ == "__main__":
    unittest.main()
