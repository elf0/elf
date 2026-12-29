# ELF v0.13——双语文档组织

ELF v0.13 整理 v0.12 架构文档并补齐中英文对应结构；本版本不宣称新增运行时功能。

## 文档目录

- `GOAL.md`、`DESIGN.md`、`IMPLEMENTATION.md`：沿用早期版本的项目级英文基础文档。
- `translations/zh-CN/GOAL.md`、`DESIGN.md`、`IMPLEMENTATION.md`：对应的简体中文文档。
- `docs/architecture/v0.12/en/`：v0.12 架构英文基准文档。
- `docs/architecture/v0.12/zh-CN/`：v0.12 架构简体中文译文。
- `translations/zh-CN/docs/architecture/v0.12/`：翻译目录中的镜像路径。
- `docs/architecture/v0.12/`：兼容旧版本链接的入口。

## v0.12 架构主题

- Core、Services、Application Interfaces、Platform Adapters、GUI 和 Apps 分层。
- Linux epoll、Windows IOCP、BSD kqueue 网络后端。
- Win32、X11、Wayland 及可选 Cocoa 原生 GUI 方向。
- CLI、Desktop、Mobile 和 Web 共用业务语义。
- Message Board 安全边界，以及词典编码与加密的区别。
- CC0/Public Domain 目标及第三方依赖、素材审查。

## 状态

本版本仅整理文档结构并补齐翻译。v0.12 项目源码和原型均予以保留；本版本没有实现计划中的网络后端、原生 GUI 或 Message Board 服务，也没有宣称新增构建或运行测试结果。

## 语言政策

英文是本组架构草案的基准文本。简体中文按相同结构镜像，并保持技术含义、状态和要求强度一致。修改时必须同步更新两种语言。
