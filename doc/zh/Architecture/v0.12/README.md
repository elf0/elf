# ELF v0.12 — Architecture Separation and Native GUI Design
> 语言：简体中文（对应英文基准版）｜版本：v0.12｜状态：设计草案

本文档定义 ELF 下一阶段的架构拆分、平台原生网络 I/O、原生 GUI、应用入口和许可证管理原则。

> 文档状态：设计提案（Draft）。本包仅包含设计文档，不代表 v0.12 源码已经实现、编译或通过测试。

## 文档

- [Goal.md](Goal.md)：目标、范围与非目标。
- [Design.md](Design.md)：总体架构、模块边界、平台后端与接口原则。
- [Implement.md](Implement.md)：分阶段实施计划、目录建议、测试和验收标准。
- [License-Policy.md](License-Policy.md)：CC0/Public Domain 目标及第三方依赖合规策略。
- [Decision-Records.md](Decision-Records.md)：关键架构决策及理由。

## 核心决策摘要

1. ELF Core 不依赖 GUI 框架。
2. GUI、业务服务、Core、平台适配层分离。
3. Linux 使用 epoll，Windows 使用 IOCP，BSD 使用 kqueue；macOS 可使用 kqueue。
4. GUI 采用平台原生 API，按平台逐步实现：Win32、X11、Wayland、BSD 桌面适配；macOS Cocoa 可选。
5. Desktop、Mobile、Web、CLI 是不同应用入口，共用业务语义和 Core 能力。
6. 统一抽象应统一操作语义，不应抹平 readiness 与 completion I/O 的差异。
7. 使用原生 API 不会自动解决许可证问题；第三方代码、SDK 条款、字体、图标、素材和专利/商标仍需分别评估。
