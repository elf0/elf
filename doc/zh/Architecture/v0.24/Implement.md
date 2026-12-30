# 实现 — ELF v0.24

- `tools/key_management.py`：仅保存元数据的密钥注册表，以及 SQLite 持久化重放保护。
- `tools/sync_security.py`：`open_delta` 在 guard 支持 `accept_envelope` 时调用它，同时保持原内存 guard API 兼容。
- `tests/key_management/test_key_management.py`：覆盖密钥轮换、撤销、重启后的持久化状态、通道隔离和加密解封集成。

运行：
```sh
python3 -m pip install -r requirements-sync.txt
python3 -m unittest discover -s tests/key_management -v
python3 -m unittest discover -s tests/sync_security -v
```

注册表数据库不会写入原始密钥字节。密钥配置和读取仍由外部系统负责。
