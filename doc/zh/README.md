# ELF 文档（简体中文）

本目录维护项目全部简体中文文档，与 `doc/en/` 保持相同的相对路径。英文是参考文本，中文是持续维护的对应译本。

## 阅读顺序

1. [项目宣言](MANIFESTO.md)
2. [项目目标](GOAL.md)
3. [思想与原则](THOUGHT.md)
4. [总体设计](DESIGN.md)
5. [实现状态](IMPLEMENTATION.md)
6. [草案规范](Specification/draft/00-README.md)
7. [架构演进记录](Architecture/)

## 文档组织

- 根目录文档描述项目目标、总体设计和实现状态。
- `Architecture/` 保存带版本号的架构决策和迁移记录。
- `Design/` 保留原有按主题组织的设计笔记。
- `Specification/` 保存规范草案和待决技术问题；草案尚不是最终标准。

所有文档类别统一放在当前语言目录下，不再拆分为顶层 `design/`、`specifications/` 和 `docs/`。

## 最新架构记录

- [v0.17 英文与中文初始词典](Architecture/v0.17/README.md) — 记录两份初始词典、清单、完整性校验和来源限制。

- [v0.16 目录布局迁移](Architecture/v0.16/Directory-Layout-Migration.md) — 记录文档统一到 `doc/en/`、`doc/zh/`，以及按职责组织 `src/` 的实际迁移。
