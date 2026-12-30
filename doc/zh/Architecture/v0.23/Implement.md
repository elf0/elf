# 实现说明

- `tools/sync_security.py`：AES256GCM 适配器、`seal_delta`、`open_delta` 和 `ReplayGuard`。
- 依赖：`cryptography`，仅在实例化 AES256GCM 时导入。
- 测试：`tests/sync_security/test_sync_security.py`。

```sh
python3 -m pip install cryptography
python3 -m unittest discover -s tests/sync_security -v
```

本版本是协议构件，不是完整安全传输系统。密钥交换、身份认证、持久化重放恢复和网络集成不在本版本范围内。
