# ELF v0.15 — Source Inventory and Dependency Audit

本版本在 v0.14 完整项目基础上增加源码清点、include 依赖审计、暂定模块归属、依赖方向约束和分阶段迁移验收条件。

- English: `docs/architecture/v0.15/en/Source-Inventory-and-Dependency-Audit.md`
- 简体中文：`docs/architecture/v0.15/zh-CN/Source-Inventory-and-Dependency-Audit.md`
- 中文镜像：`translations/zh-CN/docs/architecture/v0.15/`

**重要：** 本版本不移动源码。静态检查发现旧 Makefile 引用的 `Connection.h/.c`，以及 `Node.h` 引用的 `NodeUdp.h`，未包含在 v0.14 压缩包中。旧版 C 构建因此不能被视为已验证。应先恢复可信源码或正式废弃旧路径，再做实际迁移。
