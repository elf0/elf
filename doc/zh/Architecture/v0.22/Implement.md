# 实现说明

- `tools/dynamic_dictionary.py`：实现 `DictionarySpace`、`Change`、`DynamicDictionary`、快照元数据、分页增量生成与应用，以及简单检查 CLI。
- `tests/dynamic_dictionary/test_dynamic_dictionary.py`：测试 Peer/Session 隔离、覆盖与回退、删除行为、分页增量同步、删除重放、scope/revision 校验、快照校验和并发修改。
- 保留 v0.19 模型、v0.20 频率引擎、v0.21 索引、词典资源和 C++ 原型。

运行：

```sh
python3 -m unittest discover -s tests/dynamic_dictionary -v
python3 -m unittest discover -s tests/dictionary_model -v
python3 -m unittest discover -s tests/frequency_engine -v
python3 tools/validate_dictionaries.py
cmake -S prototypes/lazy_dictionary -B build/lazy_dictionary
cmake --build build/lazy_dictionary -j2
ctest --test-dir build/lazy_dictionary --output-on-failure
```

限制：尚未实现网络传输、身份认证、加密、持久化、变更压缩、多写入者无冲突合并或跨设备密钥管理。revision 流假设每个命名空间只有一个权威写入者。并发调用仅在单进程内串行化。
