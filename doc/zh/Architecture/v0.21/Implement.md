# 实现说明

## 命令行

```sh
python3 tools/dictionary_model.py
python3 tools/dictionary_index.py build/dictionary-model/dictionary.jsonl --output build/dictionary-index/index.json
```

## Python API

`DictionaryIndex(records)` 构建索引。主要接口：`get(token_id)`、`find(language_tag, unit_type, text)`、`prefix(language_tag, unit_type, prefix, limit=100)`、`longest_match(language_tag, unit_type, text, start=0)`、`add(record)`、`remove(token_id)`、`save(path)` 和 `DictionaryIndex.load(path)`。

## 复杂度

ID 和规范化精确文本查询平均为 O(1)。前缀查询需要对 k 个结果排序，约为 O(k log k)。Trie 最长匹配为 O(m)，m 是实际遍历的规范化输入字符数。前缀表的空间与所有词条长度之和相关。Trie 和前缀索引驻留内存。

## 验证

运行 `python3 -m unittest discover -s tests -v`、词典清单校验，以及现有 Lazy Dictionary CMake/CTest。当前版本没有声称已完成分布式一致性或生产规模内存基准测试。
