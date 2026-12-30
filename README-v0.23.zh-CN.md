# ELF v0.23 — 加密惰性词典同步

新增词典增量 AES-256-GCM 封装、元数据/作用域认证绑定和严格单调重放检查。使用 `python3 -m pip install -r requirements-sync.txt` 安装可选依赖；运行 `python3 -m unittest discover -s tests/sync_security -v` 执行测试。

尚未实现身份认证、密钥协商/轮换/存储、网络传输、重放状态持久化和应用集成。详见 `doc/zh/Architecture/v0.23/`。
