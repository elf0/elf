# Design — ELF 分层架构与平台原生后端
> 语言：简体中文（对应英文基准版）｜版本：v0.12｜状态：设计草案

## 1. 架构总览

```text
Apps
  ├── CLI
  ├── Desktop (native GUI)
  ├── Mobile (native GUI, later)
  └── Web Client (browser)
          │
Application Interfaces / Application Services
          │
Business Services
  ├── Messaging
  ├── Message Board
  ├── Peer Management
  ├── Session Management
  ├── Dictionary Service
  ├── File Service
  └── Discovery / Notification
          │
ELF Core
  ├── Identity / Trust
  ├── Protocol / Routing
  ├── Cryptography Interfaces
  ├── Peer Context
  ├── Lazy Dictionary
  ├── Message Lifecycle
  └── Storage / Recovery
          │
Platform Adapters
  ├── Network I/O
  ├── Filesystem
  ├── Database
  ├── Crypto Provider
  └── OS Services
```

依赖方向只能由上向下。Core 不得依赖 GUI、Web、Qt、GTK、Electron 或具体平台窗口系统。

## 2. 模块职责

### 2.1 Core

负责协议、数据模型、身份与信任边界、消息状态、Peer/Session 语义及持久化契约。Core 不负责窗口、控件、布局或 GUI 事件循环。

### 2.2 Services

将 Core 能力组织为可供应用调用的业务操作。例如 `MessagingService`、`MessageBoardService`、`PeerService` 和 `SessionService`。业务服务不应依赖某个 GUI Toolkit。

### 2.3 Application Interfaces

定义命令、请求/响应、异步任务、事件订阅、错误模型和取消语义。GUI、CLI、Web Gateway 通过这些接口访问业务服务。

### 2.4 Platform Adapters

封装操作系统能力，包括网络 I/O、文件系统、数据库、计时器和平台安全设施。平台差异应留在适配层。

### 2.5 GUI

提供窗口、输入、事件、渲染、控件、布局和辅助功能。GUI 只展示业务状态并提交用户意图；安全授权必须在业务层/Core 再次验证。

### 2.6 Apps

Desktop、Mobile、CLI、Web 是应用入口。它们可以有不同的交互和部署能力，但不得各自重新实现协议、安全策略和业务规则。

## 3. Native Network I/O

### 3.1 后端选择

| OS | 后端 | 模型 | 说明 |
|---|---|---|---|
| Linux | epoll | readiness | 先实现可靠的非阻塞水平触发；边缘触发作为后续优化 |
| Windows | IOCP | completion | 使用 OVERLAPPED 操作及完成队列 |
| FreeBSD | kqueue | event notification | 使用适当的 EVFILT_READ / EVFILT_WRITE 等过滤器 |
| OpenBSD | kqueue | event notification | 由 BSD 后端适配实际平台差异 |
| NetBSD | kqueue | event notification | 由 BSD 后端适配实际平台差异 |
| macOS | kqueue | event notification | 可选平台；单独验证系统 API 和构建环境 |

### 3.2 抽象原则

epoll/kqueue 通常报告 I/O readiness，IOCP 通常报告已提交异步操作的 completion。统一接口应抽象共同的操作生命周期和结果，而不是假设三者拥有完全相同的行为。

建议抽象概念：

- `IoBackend`：初始化、提交操作、等待/收集完成、取消、关闭。
- `IoOperation`：操作类型、操作 ID、连接上下文、缓冲区引用、状态。
- `IoCompletion`：操作 ID、结果、字节数、统一错误及可选原生错误码。
- `IoBuffer`：明确所有权、容量、有效长度和生命周期。
- `IoContext`：连接、Peer/Session 关联及取消令牌。

接口不应承诺所有平台都能以相同方式取消操作。取消是请求；操作可能仍会产生最终完成事件。必须定义 late completion、重复完成和关闭期间完成事件的处理规则。

### 3.3 必须处理的边界

- 非阻塞 Socket 和短读/短写。
- EINTR、EAGAIN/EWOULDBLOCK 及平台错误码映射。
- epoll ET 模式下 drain 到 EAGAIN 的要求。
- IOCP 的 OVERLAPPED 与缓冲区在完成前必须保持有效。
- kqueue 注册、删除、文件描述符复用和关闭竞态。
- 连接关闭与在途操作之间的竞态。
- 操作超时、取消和最终完成通知。
- 每连接及全局队列上限、背压和慢 Peer 处理。
- 多线程完成队列的同步和唤醒策略。

### 3.4 Linux io_uring

`io_uring` 可作为未来可选后端，不作为 v0.12 的必需依赖。先保证 epoll 后端可移植、可测试，再评估 io_uring 的内核版本、部署策略和安全策略要求。

## 4. Native GUI

### 4.1 平台映射

| 平台 | 原生接口 | 备注 |
|---|---|---|
| Windows | Win32 API | 原生窗口、消息循环、输入和控件 |
| Linux | X11 / Wayland | 两者是不同协议/生态，分别实现和测试 |
| BSD | X11 / Wayland | 可共享部分通用代码，但需分别验证平台依赖 |
| macOS | Cocoa | 可选后续平台 |

Linux/BSD 不应将 X11 与 Wayland 视为同一个后端。X11 客户端与 Wayland 客户端的连接、窗口、输入和呈现机制不同。可共享 GUI 语义层和部分渲染代码，但底层后端应分开。

### 4.2 GUI 层次

- `Window`：窗口创建、销毁、标题、尺寸、位置、显示/隐藏。
- `EventLoop`：系统事件分发、退出、唤醒和定时事件。
- `Input`：键盘、鼠标、触摸（如支持）、输入法和焦点。
- `Renderer`：绘制上下文、矩形、线条、图像、文字、裁剪和重绘请求。
- `Widget`：按钮、标签、文本输入、复选框、列表、菜单等。
- `Layout`：水平、垂直、网格、停靠和滚动布局。
- `Accessibility`：键盘导航、可访问名称/角色/状态及系统辅助技术桥接。

### 4.3 不要过早自研完整 Toolkit

第一阶段只实现窗口、事件循环和最小绘制能力。随后再增加基础控件和布局。字体栅格化、文本 shaping、复杂输入法、无障碍桥接等功能可能涉及系统服务或独立依赖，应先定义接口和依赖策略，不要为了“零依赖”而复制大型第三方实现。

### 4.4 GUI 与网络事件循环

GUI 事件循环和网络 I/O 事件循环可能有不同线程约束。建议将网络 I/O 运行在独立执行器/线程池中，通过线程安全事件队列将状态变化投递到 GUI 线程。不得从 I/O 完成线程直接操作原生 GUI 控件。

## 5. Web 与 App

Web Client 是另一种应用入口，不是 ELF Core 的替代品，也不意味着必须部署中心化服务器。

- Frontend：浏览器 UI、用户输入和呈现。
- Optional Gateway：认证、API 转换、WebSocket/HTTP 接入或 Relay；部署可选。
- 浏览器能力受安全沙箱限制；文件、网络、后台任务和本地密钥存储必须按浏览器能力设计。
- Web 不应把私钥或长期秘密发送到不可信 Gateway。
- Web 与 Native App 必须遵守同一业务权限和协议语义。

## 6. Message Board 与安全边界

Message Board 是业务服务，不是 GUI 子模块。Plain Notice 与 Encrypted Notice 使用统一业务入口，但有不同的访问策略。

Encoded/Dictionary 编码不等于加密。私密内容必须使用经过审查的密码学方案和密钥管理。隐藏 Peer 标识还涉及流量元数据、时间、长度、网络地址和转发路径；应用层隐藏目标 ID 不能保证网络层匿名。

## 7. 线程与生命周期

- Core 对象不得假设由 GUI 线程独占，除非接口明确规定。
- 每个异步操作必须定义所有权和结束条件。
- GUI 对象只能在所属 GUI 线程访问。
- Peer/Session 销毁时应取消或失效关联操作，并安全处理迟到事件。
- 事件订阅必须可解除，避免回调访问已销毁对象。

## 8. 目录建议

```text
elf/
├── core/
├── services/
├── interfaces/
│   ├── application/
│   ├── events/
│   └── plugins/
├── adapters/
│   ├── network/
│   │   ├── linux/epoll/
│   │   ├── windows/iocp/
│   │   └── bsd/kqueue/
│   ├── filesystem/
│   ├── database/
│   └── platform/
├── gui/
│   ├── interface/
│   ├── windows/win32/
│   ├── unix/x11/
│   ├── unix/wayland/
│   └── macos/cocoa/
├── apps/
│   ├── cli/
│   ├── desktop/
│   ├── mobile/
│   └── web/
├── tests/
├── docs/
└── licenses/
```

这是目标组织建议，不表示当前仓库已经采用该结构。迁移应逐步进行，避免一次性大规模重写。
