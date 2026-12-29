# Goal — ELF v0.12
> 语言：简体中文（对应英文基准版）｜版本：v0.12｜状态：设计草案

## 1. 总体目标

将 ELF 从当前以网络与协议原型为主的代码组织，演进为可支持多个应用入口和多个操作系统的分层系统。核心协议、Peer、Session、词典、消息和安全机制不应绑定到某一种 GUI 或操作系统 I/O API。

## 2. 目标

- 将 Core、Services、Application Interfaces、Platform Adapters、GUI 和 Apps 分离。
- 定义平台原生异步网络 I/O 后端：Linux epoll、Windows IOCP、BSD kqueue。
- 为 Linux/BSD 桌面提供 X11 与 Wayland 后端；为 Windows 提供 Win32 后端；将 macOS Cocoa 作为可选平台。
- 让 CLI、Desktop、Mobile 和 Web 客户端复用同一业务语义。
- 为 GUI 功能建立逐步实现、逐步测试、逐步验收的计划。
- 通过依赖清单、许可证清单和来源记录降低许可证风险。

## 3. 非目标

- v0.12 不要求一次性完成所有平台 GUI。
- 不要求自研完整字体排版、图形栈或窗口合成器。
- 不把浏览器 Web Client 当作原生桌面应用的完全替代品。
- 不把 IOCP 强制模拟为 epoll/kqueue 的 readiness 模型。
- 不承诺仅凭采用原生 API 就能将所有依赖自动变为 CC0 或 Public Domain。
- 不在缺乏安全审计的情况下宣称自定义加密或匿名路由已经达到生产级安全。

## 4. 交付原则

每个阶段应包含设计说明、实现范围、自动化测试、平台构建说明和已知限制。未实现的模块必须明确标记为 planned 或 draft，不得以接口声明冒充可运行功能。
