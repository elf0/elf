# ELF v0.19 — 分层词典记录模型

本累积版本增加 Word、Phrase、Sentence 分层词典的确定性交换模型。保留现有词条；编译器将当前初始词典转换为 JSONL 记录，生成基于内容的稳定 ID，并明确记录频率来源状态。未知频率保持为 null。

中英文文档分别位于 `doc/en/Architecture/v0.19/` 和 `doc/zh/Architecture/v0.19/`。

## 校验与编译

```sh
python3 tools/validate_dictionaries.py
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/dictionary_model.py
```

本版本不宣称提供句子语料、实测频率排名、运行时分词器或聊天同步。Token ID 只是标识，不是密码学秘密。
