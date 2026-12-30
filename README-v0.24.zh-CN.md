# ELF v0.24 — 密钥生命周期与持久化重放保护

新增仅保存元数据的密钥生命周期注册表（`ACTIVE`、`RETIRED`、`REVOKED`），以及通过 SQLite 持久化密钥元数据和按同步通道持久化严格序列状态的实现。AEAD 认证成功后，`open_delta` 可使用持久化 guard，同时兼容原内存 guard。

使用 `python3 -m pip install -r requirements-sync.txt` 安装可选 AES-GCM 依赖。运行 `python3 -m unittest discover -s tests/key_management -v`。

原始密钥、身份认证、密钥协商、安全密钥库集成、防回滚保证、自动密钥过期和前向保密仍属于外部或后续工作。详见 `doc/zh/Architecture/v0.24/`。
