# ELF v0.15 — 源码清点与依赖审计

v0.15 清点了当时的历史源码树，记录模块归属建议、依赖方向和渐进式迁移步骤。审计发现旧 C 源码引用了缺失的 `Connection.c`、`Connection.h`，并在启用 UDP 时引用缺失的 `NodeUdp.h`。

v0.16 已从原始 Git 历史恢复 `Connection.c` 和 `Connection.h`；`NodeUdp.h` 仍未找到。完整审计记录见 `Architecture/v0.15/Source-Inventory-and-Dependency-Audit.md`。
