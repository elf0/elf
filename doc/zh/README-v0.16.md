# ELF v0.16 — 目录布局迁移

完整项目包将文档统一整理到 `doc/en/` 和 `doc/zh/`，将历史 C 实现迁入 `src/legacy/`，将 `prototype/` 更名为 `prototypes/`，并从原始 Git 历史恢复 `Connection.c` 与 `Connection.h`。检查过的历史中没有 `NodeUdp.h`，因此没有伪造该文件。

双语迁移记录见 `doc/{en,zh}/Architecture/v0.16/Directory-Layout-Migration.md`。
