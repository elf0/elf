# v0.16 — 目录布局迁移

## 状态

本版本实际调整了文档目录和源码目录。它不代表目标架构已经全部实现，也不表示旧版应用已经达到生产可用状态。

## 采用的目录结构

```text
elf/
├── doc/
│   ├── en/                 # 英文参考文档
│   └── zh/                 # 简体中文译文
├── src/
│   ├── core/
│   ├── services/
│   ├── interfaces/
│   ├── adapters/
│   ├── gui/
│   ├── apps/
│   └── legacy/             # 保留的历史 C/libuv 代码
├── prototypes/
├── tests/
├── examples/
├── tools/
├── assets/
├── packaging/
└── licenses/
```

所有文档类别统一放在 `doc/en` 和 `doc/zh` 下。在每种语言目录内部，再按主题划分 `Architecture`、`Design`、`Specification` 等子目录，不再使用顶层 `design/`、`specifications/`、`docs/` 三套分散目录。存在译文的文档在两种语言目录中使用相同的相对路径。

## 已执行的迁移

- 英文项目文档迁入 `doc/en/`。
- 简体中文文档迁入 `doc/zh/`，并合并原 `translations/zh-CN/` 树。
- 架构历史统一到 `doc/{en,zh}/Architecture/vN/`。
- 历史设计笔记统一到 `doc/{en,zh}/Design/`。
- 草案规范统一到 `doc/{en,zh}/Specification/draft/`。
- `prototype/` 更名为 `prototypes/`。
- 历史 C 源码迁入 `src/legacy/`；新模块目录只是职责边界，不代表其中已有完整实现。
- 暂时保留顶层 `include/` 公共头文件，避免悄悄改变旧代码的 include 路径。

## 历史源码恢复

原始仓库档案包含 Git 历史。历史记录表明，`src/Connection.h` 在提交 `e618a9d` 中加入；`src/Connection.c` 和更新后的 `src/Connection.h` 出现在提交 `7eb3be9`（`Split connection code`）中。之后一次 I/O 代码调整删除了这两个文件。本版本从 `7eb3be9` 精确恢复原文件内容，并放入 `src/legacy/`。

检查过的 Git 历史中没有 `src/NodeUdp.h`，也没有对应 UDP 实现。因此本版本不恢复、不伪造该文件。`Node.h` 只有在定义 `NODE_UDP` 时才会包含它；在找回原始 UDP 实现或完成独立审查的新实现之前，不支持启用该选项。

## 源码职责与依赖边界

- `src/core/` 只能依赖语言运行时和明确批准的可移植基础设施。
- `src/services/` 可以依赖 Core 和稳定接口，但不能依赖 GUI 或平台 API。
- `src/interfaces/` 定义模块契约和与具体传输无关的抽象。
- `src/adapters/` 放置操作系统和传输集成，包括隔离的历史 libuv 适配边界。
- `src/gui/` 放置原生 GUI 后端和共享 GUI 契约。
- `src/apps/` 放置可执行程序入口和依赖组合根。
- `src/legacy/` 是隔离的历史代码；新的正式模块不得依赖它。
- `prototypes/` 保持实验性质，经过审查和晋升前不得成为正式模块的依赖。

## 构建与验证策略

恢复 Connection 文件不等于声明旧代码可以成功构建。构建需要兼容的 C 编译器以及 libuv 开发头文件和库。UDP 路径仍不可用。旧代码中的客户端、服务端和 `elf.c` 分别定义了 `main`，因此它们属于不同可执行程序，不能合并为一个程序构建。

本版本的验证包括压缩包完整性、源码树清点、恢复文件来源检查和双语文档目录检查。任何编译结果都必须单独报告，并且只能在具备所需依赖的环境中复现后声明。

## 非目标

- 不臆造 `NodeUdp.h`。
- 不把旧版 libuv 代码自动改造成 epoll、IOCP 或 kqueue 适配器。
- 不声称空的目标目录已经包含正式模块。
- 本次目录迁移不重设计协议、密码学或线格式。

## 当前构建环境中的验证结果

- `prototypes/lazy_dictionary`：CMake 配置和构建成功；3 个 CTest 测试全部通过。
- `prototypes/peer_context`：CMake 配置和构建成功；1 个 CTest 测试通过。
- `src/legacy`：已尝试构建，但当前环境没有 libuv 开发包和 `uv.h`，因此无法继续。Makefile 现在会明确报告该前置依赖。没有声称旧代码构建成功。
- 恢复后的 `Connection.c` 和 `Connection.h` 的 SHA-256 与 Git 提交 `7eb3be9` 中的原始对象完全一致。
- v0.12 至 v0.16 的英文和中文架构版本目录具有一致的文件相对路径。
