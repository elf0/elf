import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from frequency_engine import count_corpus, longest_match, tokenize

class FrequencyEngineTests(unittest.TestCase):
    def test_english_unicode_tokenization(self):
        self.assertEqual(tokenize("Hello, HELLO! don't", "en"), ["hello", "hello", "don't"])

    def test_chinese_character_mode_is_explicit(self):
        self.assertEqual(tokenize("你好，世界！", "zh-CN"), ["你", "好", "世", "界"])

    def test_longest_phrase_wins(self):
        tokens = tokenize("new york city guide", "en")
        self.assertEqual(longest_match(tokens, ["new york", "new york city"], "en"), ["new york city", "guide"])

    def test_frequency_has_corpus_provenance(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "corpus.txt"
            path.write_text("Hello hello. World!", encoding="utf-8")
            data = count_corpus(path, "en", "sample-1", {"word", "sentence"})
            words = {x["text"]: x["frequency_count"] for x in data["unit_counts"]["word"]}
            self.assertEqual(words["hello"], 2)
            self.assertEqual(data["frequency_status"], "verified")
            self.assertEqual(len(data["corpus_sha256"]), 64)

    def test_phrase_ngrams_count_overlapping_occurrences(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "corpus.txt"
            path.write_text("a b a b", encoding="utf-8")
            data = count_corpus(path, "en", "sample-2", {"phrase"})
            rows = data["unit_counts"]["phrase"]
            self.assertEqual(next(x["frequency_count"] for x in rows if x["text"] == "a b"), 2)

if __name__ == "__main__":
    unittest.main()
