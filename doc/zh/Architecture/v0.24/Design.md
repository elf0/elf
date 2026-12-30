# 设计 — ELF v0.24

## 密钥生命周期

`KeyRegistry` 只跟踪不透明 Key ID 和 `ACTIVE`、`RETIRED`、`REVOKED` 状态。新加密只能选择 ACTIVE 密钥；RETIRED 密钥仍可用于解密；REVOKED 密钥不可用于解密。激活新密钥时，原 ACTIVE 密钥转为 RETIRED。注册表元数据可通过 SQLite 持久化并在重启后恢复；注册表只保存元数据，原始密钥必须由外部 `KeyProvider` 提供，并由操作系统密钥库、HSM 或经过审查的密钥管理服务保护。

## 持久化重放保护

`SQLiteReplayGuard` 按 `(sender, recipient, peer, session, key_id)` 通道保存已接受的最高序列号。通过 `BEGIN IMMEDIATE` 串行化更新，只接受恰好等于 `highest + 1` 的序列号。必须先完成 AEAD 认证和解密，再推进持久化序列状态。

## 轮换与兼容性

Envelope 中的 Key ID 指明消息使用的密钥。轮换时，发送端使用新 ACTIVE 密钥；接收端可以在策略期限内保留旧 RETIRED 密钥用于解密。REVOKED 状态会立即使注册表拒绝该密钥的解密资格。原有内存 `ReplayGuard` API 继续兼容。

## 安全限制

SQLite 重放状态的安全性取决于文件系统权限、备份和回滚防护。恢复旧数据库可能重新允许重放；生产部署需要防回滚存储或服务端单调状态。本版本没有实现密钥协商、身份认证、安全密钥持久化、自动过期执行或前向保密。
