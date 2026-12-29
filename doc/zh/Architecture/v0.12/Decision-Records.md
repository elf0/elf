# Architecture Decision Records
> 语言：简体中文（对应英文基准版）｜版本：v0.12｜状态：设计草案

## ADR-001：Core 与 GUI 分离

**状态：Accepted (design)**

**决定：** Core 和业务服务不依赖具体 GUI Toolkit。GUI 通过 Application Interfaces 调用服务。

**理由：** 支持 CLI、Desktop、Mobile 和 Web 多种入口；便于无头测试；避免界面生命周期污染协议和业务逻辑。

## ADR-002：采用平台原生网络 I/O

**状态：Accepted (design)**

**决定：** Linux 使用 epoll，Windows 使用 IOCP，BSD 使用 kqueue。macOS 可使用 kqueue，但需独立验证。

**理由：** 采用各平台成熟的原生 I/O 模型，避免引入不必要的统一第三方网络框架。

**约束：** readiness 与 completion 语义不同；公共 API 只统一操作契约、生命周期和结果，不假设底层机制相同。

## ADR-003：平台原生 GUI

**状态：Accepted (design)**

**决定：** Windows 使用 Win32；Linux/BSD 分别支持 X11 与 Wayland；macOS Cocoa 可选。按阶段逐步实现。

**理由：** 降低对大型 GUI Toolkit 的强制依赖，保持平台能力和部署方式可控。

**约束：** 原生 API 不等于没有依赖或自动满足 CC0。字体、图标、渲染、输入法和无障碍能力仍需设计。

## ADR-004：Web 是独立应用入口

**状态：** Accepted (design)

**决定：** Web Client 复用业务语义，但受浏览器沙箱限制；Gateway 可选，不要求中心化架构。

**理由：** 避免将 Web 技术限制带入 Native Core，同时支持浏览器访问。

## ADR-005：逐步实现 GUI

**状态：** Accepted (design)

**决定：** 依次实现 Native Window、Event Loop、Rendering、Basic Controls、Layout、ELF Desktop、Accessibility。

**理由：** 每一步可独立构建、验证和移植，降低一次性实现完整 GUI Toolkit 的风险。
