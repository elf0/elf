# ELF v0.15 — 源码清点与依赖关系审计

**状态：** 架构审计与迁移规划；本文档不执行源码移动。

## 1. 目的

本文将 v0.14 的目标目录架构落实为基于现有源码的迁移计划：记录 v0.14 压缩包中实际存在的文件，识别不完整或不一致的源码引用，为模块指定暂定归属，并规定后续拆分时的依赖方向。

清点依据是压缩包文件树、源码 include 指令及旧 Makefile 的静态检查。这不是成功构建报告，也不能据此声称旧版 C 目标可以编译。

## 2. 当前仓库事实

| 区域 | 实际内容 | 当前分类 |
|---|---|---|
| `src/` | C 头文件和程序：`Type.h`、`Stack.h`、`DPool.h`、`Buffer.h`、`Packet.h`、`Io.h`、`Node.h`、`NodeTcp.h/.c`、`Client.c`、`Server.c`、`elf.c`、`Makefile` | 旧版 C 实现 |
| `include/` | `Elf.h`、`protocol.h` | 公共头文件候选；归属和使用者待确认 |
| `prototype/lazy_dictionary/` | C++17 库、头文件、源码、测试和示例 | 实验性词典/同步实现 |
| `prototype/peer_context/` | C++17 Peer Context 库及测试 | 实验性 Peer/Session Context 实现 |
| `specifications/draft/` | 编号协议和行为草案 | 规范意图草案，尚非稳定规范 |
| `design/` | 文件、HTTP、地图、聊天、分发等设计记录 | 历史设计输入，不一定代表当前决策 |
| `docs/architecture/` | v0.12、v0.14 架构文档 | 按版本保存的架构记录 |
| `translations/zh-CN/` | 中文文档镜像 | 翻译目录；需要持续校验同步情况 |

## 3. 旧版 C 代码依赖审计

### 3.1 已确认的本地 include 关系

- `Buffer.h` 依赖 `Type.h` 和 C 字符串库。
- `DPool.h` 依赖 `Type.h`、`Stack.h`。
- `NodeTcp.h` 依赖 `Type.h`、`Buffer.h`、`DPool.h`、`Packet.h`、标准 C 头文件及 libuv（`uv.h`）。
- `NodeTcp.c`、`Client.c` 包含 `Connection.h`。
- `Server.c` 包含 `Connection.h`。
- `Node.h` 根据宏条件包含 `NodeUdp.h` 和 `NodeTcp.h`。

### 3.2 压缩包中缺失或不一致的引用

v0.14 压缩包中没有 `src/Connection.h`、`src/Connection.c`、`src/NodeUdp.h`，但旧 Makefile 和源码包含了对其中部分文件的引用。Makefile 声明由 `Connection.c` 生成 `Connection.o`，而该源文件也未包含在压缩包中。因此，当前打包的旧版 `src/Makefile` 在结构上并不完整。

目录迁移时不要静默创建空壳实现，也不要直接删除这些引用。应先从可信历史版本恢复原文件，或者经过明确设计决策后废弃旧路径。

### 3.3 构建系统观察

- 旧 Makefile 使用 `gcc`、`-luv` 和最小化的 `-c -g` 编译选项。
- 未体现明确的头文件/库发现机制、依赖文件生成、语言标准声明或健壮的清理规则。
- 两个原型项目分别使用 CMake；迁移期间应保持它们独立构建。
- `src/elf.c`、`Client.c`、`Server.c` 都定义了 `main`，它们属于不同可执行程序入口，而不是同一个库目标。

以上是审计观察，不代表本阶段要立即重写构建系统。

## 4. 暂定模块归属映射

| 现有文件/目录 | 暂定目标位置 | 原因与边界 |
|---|---|---|
| `src/Type.h` | `core/types/` | 共享基础类型别名；固定宽度与可移植性需先审查 |
| `src/Stack.h` | `core/containers/` | 通用侵入式栈，不应依赖网络或界面 |
| `src/Buffer.h` | `core/buffer/` | 缓冲区状态管理；分配器与所有权契约需要文档化 |
| `src/DPool.h` | 初期 `core/memory/`；若依赖 OS 再考虑 `adapters/memory/` | 当前看似通用，但需要检查实际分配策略 |
| `src/Packet.h` | `core/protocol/` 或 `interfaces/transport/` | 线格式定义必须与连接实现分离 |
| `src/Io.h` | `core/events/` 或 `interfaces/io/` | 抽象事件连接；确定语义后再最终归属 |
| `src/Node.h` | `interfaces/node/` | 条件编译的传输聚合不应成为 Core 的依赖 |
| `src/NodeTcp.h/.c` | `adapters/network/libuv/`（旧实现） | 直接依赖 libuv，因此属于适配器而非可移植 Core |
| `src/Client.c`、`src/Server.c` | `apps/legacy-client/`、`apps/legacy-server/` | 可执行程序组合及终端交互 |
| `src/elf.c` | 暂定 `apps/legacy/` | 入口用途需先查明 |
| `include/Elf.h`、`include/protocol.h` | 待 API 审查后放入 `interfaces/public/` | 公共头文件不应泄露私有实现细节 |
| `prototype/lazy_dictionary/` | `prototypes/lazy_dictionary/` | 实验实现；通过 API 与测试审查后才能晋升 |
| `prototype/peer_context/` | `prototypes/peer_context/` | 实验实现；目前不能视为正式生产服务 |

此映射刻意保持暂定状态。不能仅凭文件名判断其语义归属。

## 5. 目标依赖方向

允许的依赖方向：

```text
apps -> services -> core
apps -> interfaces
adapters -> interfaces + platform APIs
services -> interfaces + core
core -> 仅依赖语言标准库/运行时
prototypes -> 显式声明的稳定接口（否则保持隔离）
tests -> 被测单元 + 测试支持代码
```

禁止的依赖关系：

1. `core` 不得包含 libuv、epoll、IOCP、kqueue、Win32、X11、Wayland、Cocoa 或 GUI 工具包头文件。
2. `core` 和 `services` 不得依赖 GUI 代码。
3. OS 适配器不得成为协议/状态机测试的必需依赖。
4. 应用层不得重复实现消息、Peer、Session、词典或安全规则。
5. 正式模块不得依赖 `prototype/` 路径。晋升时必须将经过审查的代码放到稳定接口之后。

## 6. 迁移顺序

### 阶段 A：建立可信基线

- 保存不可变的 v0.14 压缩包副本。
- 恢复或明确废弃缺失的旧文件（`Connection.h/.c`、`NodeUdp.h`）。
- 记录编译器、libuv 和平台假设。
- 建立源码清单与依赖清单。
- 分别构建两个原型并记录真实结果；不能因为存在 CMake 文件就推断构建成功。

### 阶段 B：抽取叶子工具模块

- 定义类型、栈、缓冲区、内存池的所有权与不变量。
- 移动文件之前先补充单元测试。
- 一次迁移一个模块；确有兼容需要时才保留兼容包装层。
- 避免在同一个提交中同时进行大规模改名和行为修改。

### 阶段 C：分离协议与传输

- 规范数据包序列化、帧边界、字节序、长度限制和版本机制。
- 定义与传输无关的连接和 I/O 接口。
- 当前 libuv 实现先保留为明确命名的旧适配器，直到替代实现通过测试。

### 阶段 D：应用组合

- 将 Client/Server 入口迁移到独立应用目录。
- 终端输入输出必须位于 Core Services 之外。
- 仅在经过测试的接口后引入平台后端。

### 阶段 E：原型晋升

- 审查词典和 Peer Context 的 API、持久化语义、故障处理和安全边界。
- 只有具备稳定契约、测试和兼容性保证的模块才能晋升。

## 7. 实际迁移的验收条件

只有满足以下条件，某个迁移步骤才算完成：

- 每个迁移后的源码都有唯一明确的模块归属；
- include 路径与构建目标同步更新；
- 没有引入禁止的依赖方向；
- 声明支持的平台上单元测试和集成测试通过；
- 需要兼容时完成新旧行为对照；
- 文档与中文译本在同一变更中更新；
- 重新生成压缩包清单和校验和。

## 8. 风险与未决事项

- `src/elf.c` 究竟是应用入口、已废弃实验，还是库初始化程序，尚不明确。
- 修复旧版构建前，必须从可信来源恢复缺失的 `Connection.*` 和 `NodeUdp.h`。
- 仅凭名称无法确定 `DPool` 的分配所有权、线程安全和生命周期规则。
- 不能从当前头文件名称推断数据包线格式兼容性；需要序列化测试和协议文档。
- `include/Elf.h`、`include/protocol.h` 的公共 API 兼容策略尚未确定。

## 9. 版本边界

v0.15 只增加基于现有证据的清点和迁移计划，不移动源码，不实现原生网络后端，不替换 libuv，不实现 GUI 后端，也不宣称旧版 C 构建已通过。
