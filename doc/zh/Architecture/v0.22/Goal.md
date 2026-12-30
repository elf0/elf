# ELF v0.22 — 动态词典目标

为每个 Peer 和每个 Peer Session 提供独立、带版本号的词典空间。Session 词典作为覆盖层：查询优先查 Session，再回退到 Peer 公共词典。本版本同时建立基于连续 revision 的分页增量同步接口，以支持 Lazy Dictionary Sync。

本版本是仅驻留内存的参考实现，不负责 Peer 身份认证、词典内容加密、密钥建立或私有词典持久化。Opaque scope ID 由调用方提供，不是凭据。
