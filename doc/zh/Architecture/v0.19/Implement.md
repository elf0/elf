# 实现 — v0.19 分层词典记录模型

- `tools/dictionary_model.py`：确定性 ID、记录构造和清单编译。
- `tests/dictionary_model/test_dictionary_model.py`：ID 稳定性、层级区分及频率状态校验。
- `build/dictionary-model/dictionary.jsonl`：生成的交换数据（构建输出，不作为源数据提交）。

执行：

```sh
python3 tools/validate_dictionaries.py
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/dictionary_model.py
```

编译器读取所有 `dic/*/manifest.json`，将旧 `lexical_unit` 映射为 `word`，保留原始词条文本；未验证频率输出 null；按确定性顺序排序，并拒绝重复 ID。

尚未实现：句子资源、语料词频统计、分词器/规范化器、运行时查询集成及 Peer/Session 同步。
