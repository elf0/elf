# 设计

## Scope 模型

`DictionarySpace(peer_id, session_id="")` 表示一个独立命名空间。空 session ID 表示 Peer 级空间；非空 session ID 表示 Session 级空间。两者物理隔离。`DynamicDictionary` 提供 Session 优先、Peer 回退的查询规则。Session 中不同 Token ID 的条目不会隐式覆盖 Peer 条目；按 Token ID 查询具有确定性。

## 修改与版本

成功插入或删除时，revision 单调递增，并追加 `put` 或 `delete` 变更记录。重复插入完全相同的记录、删除不存在的 ID 均为 no-op。同一 Token ID 对应不同内容时拒绝操作。进程内使用 `RLock` 串行化修改、快照和增量读取。

## Lazy Sync

`delta_since(revision, limit)` 返回有界、按序排列的增量页。接收方只应用连续 revision；重复 revision 会忽略，出现 revision 缺口则拒绝应用，调用方应重新请求增量或完整快照。同步数据必须匹配 schema 和 scope。删除通过显式 tombstone 表示。

## 完整性与安全边界

快照包含 SHA-256，用于检测意外损坏，不足以防御恶意篡改。Delta 本身没有认证。调用方必须将 opaque Peer/Session scope 与已认证连接绑定，并使用适当的安全传输协议保护数据。词典编码和 Token ID 都不是加密。本实现将变更历史保存在内存中，尚无压缩和持久化恢复。
