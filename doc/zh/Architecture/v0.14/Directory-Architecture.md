# ELF 目录架构（v0.14）

**状态：** 建议架构，尚未执行源码迁移。  
**范围：** 仓库组织、模块归属、文档、规范、实验原型及未来平台适配器。

## 1. 目标

目录结构必须清楚区分 ELF 项目本身与某一个具体实现，并满足以下要求：

1. 原则和规范独立于实现代码。
2. 参考/正式实现与实验原型、兼容性快照分离。
3. 业务逻辑不依赖 GUI Toolkit 或操作系统 API。
4. CLI、Desktop、Mobile、Web 共用服务和协议语义。
5. 网络、存储、密码学提供者和 GUI 的平台实现位于适配层。
6. 测试、测试向量、示例、构建文件、许可证和生成文件容易定位。
7. 支持双语文档，同时避免多份独立维护的重复内容。
8. 可以逐步迁移，不要求一次性重写整个仓库。

## 2. 建议的目标目录

以下是目标结构。`planned/` 或未来模块仅表示规划，不代表已有实现。

```text
elf/
├── README.md
├── VERSION
├── LICENSE
├── CONTRIBUTING.md
├── SECURITY.md
├── CHANGELOG.md
├── CMakeLists.txt                 # 开始迁移后引入的顶层构建编排
├── Makefile                       # 可选便捷入口
│
├── project/                       # 项目身份与治理
│   ├── MANIFESTO.md
│   ├── THOUGHT.md
│   ├── GOAL.md
│   └── governance/
│
├── specifications/                # 与实现无关的技术规范
│   ├── README.md
│   ├── stable/
│   ├── draft/
│   ├── deprecated/
│   ├── schemas/
│   └── test-vectors/
│
├── docs/                          # 解释性文档和实现文档
│   ├── README.md
│   ├── architecture/
│   │   ├── v0.12/
│   │   └── v0.14/
│   ├── development/
│   ├── operations/
│   ├── security/
│   ├── decisions/                 # ADR；已接受的决策作为不可变记录保存
│   └── images/
│
├── src/                           # 迁移期间保留的现有 C 实现
│   └── ...
│
├── core/                          # 不依赖具体平台的核心运行库
│   ├── include/elf/core/
│   ├── src/
│   └── tests/
│
├── services/                      # 业务能力，不依赖 GUI
│   ├── messaging/
│   ├── message_board/
│   ├── peer/
│   ├── session/
│   ├── dictionary/
│   ├── files/
│   ├── discovery/
│   └── notification/
│
├── interfaces/                    # 分层边界契约
│   ├── application/               # 命令、查询、结果、取消
│   ├── events/                    # 事件定义与订阅契约
│   ├── transport/                 # I/O 后端契约，不放操作系统实现
│   ├── storage/                   # 存储契约
│   └── crypto/                    # 密码学提供者契约与密钥句柄
│
├── adapters/                      # 接口的具体实现
│   ├── network/
│   │   ├── linux/epoll/
│   │   ├── windows/iocp/
│   │   ├── bsd/kqueue/
│   │   └── portable/              # 除非规范明确，否则仅放 mock/测试适配器
│   ├── filesystem/
│   │   ├── posix/
│   │   └── windows/
│   ├── storage/
│   ├── crypto/
│   └── os/
│
├── gui/                           # 可选 GUI 抽象与平台后端
│   ├── interface/
│   ├── windows/win32/
│   ├── unix/x11/
│   ├── unix/wayland/
│   └── macos/cocoa/
│
├── apps/                          # 可执行程序入口，负责组合模块
│   ├── cli/
│   ├── desktop/
│   ├── mobile/
│   └── web/
│
├── prototypes/                    # 实验性、非规范实现
│   ├── lazy_dictionary/
│   └── peer_context/
│
├── tests/                         # 跨模块与一致性测试
│   ├── conformance/
│   ├── integration/
│   ├── interoperability/
│   ├── security/
│   └── fixtures/
│
├── examples/                      # 小型用法示例，不是正式应用
├── tools/                         # 开发与维护工具
├── packaging/                     # 分发元数据和打包脚本
├── licenses/                      # 第三方声明和依赖清单
├── translations/                  # 项目内容的翻译
│   └── zh-CN/
└── build/                         # 忽略的生成目录，不提交到版本库
```

## 3. 分层归属与依赖方向

预期依赖方向：

```text
apps -> GUI（可选）-> application interfaces -> services -> core
                                  services/core -> interfaces
adapters ---------------------------------------> interfaces
```

具体职责：

- `core/`：领域类型、协议无关状态机、身份/信任抽象、验证基础设施和生命周期规则。不得依赖 GUI、应用入口或具体 OS API。
- `services/`：用户可见业务操作及编排。可以依赖 `core/` 和接口契约，不得依赖具体 GUI 类。
- `interfaces/`：契约和边界共享类型，不包含具体后端头文件。
- `adapters/`：实现接口，可以调用 OS API 和经过批准的第三方库。平台类型不得泄漏到 Core 公共接口。
- `gui/`：呈现基础设施和平台 GUI 集成。GUI 控件调用应用接口，不负责协议或安全决策。
- `apps/`：将服务、适配器和界面组合成可执行程序，业务逻辑应尽量少。
- `prototypes/`：可以依赖 Core 契约，但不能成为隐藏的正式依赖。晋升为正式模块前必须经过评审、规范对齐和测试。

这些层之间不允许循环依赖。Service 不得包含 GUI 头文件；Core 不得包含 `uv.h`、Win32、X11、Wayland、Cocoa、Qt 或 GTK 头文件。

## 4. 网络后端目录

通用 I/O 契约放在 `interfaces/transport/`，具体实现放在 `adapters/network/`：

- Linux `epoll`：就绪通知模型。
- Windows `IOCP`：完成通知模型。
- BSD `kqueue`：事件通知；每个目标 BSD 都应独立验证。
- macOS `kqueue`：可选平台，单独测试。
- `io_uring`：未来可选 Linux 后端，不是基础必需项。

不得强迫 readiness 与 completion 后端采用完全相同的内部机制。统一契约必须定义操作 ID、缓冲区所有权、完成通知、取消请求、迟到完成、截止时间、背压和关闭语义。

## 5. GUI 目录

`gui/interface/` 只定义最小共享呈现契约。平台实现彼此分开：

- Windows：Win32。
- Linux/BSD：X11 和 Wayland 是两个独立后端。
- macOS：Cocoa，在支持并完成测试前保持可选。

第一阶段只实现原生窗口、事件循环、输入和最小绘制能力。在文字 shaping、IME、无障碍、高 DPI、剪贴板和字体许可策略明确前，不要急于实现完整控件工具包。GUI 对象只能在所属 UI 线程访问；网络完成事件通过线程安全队列转发。

## 6. 文档与语言策略

共享项目文档和规范默认以英文为基准文本，除非某份文档明确规定其他治理方式。中文翻译放在 `translations/zh-CN/`，并保持相对路径一致：

```text
docs/architecture/v0.14/en/Directory-Architecture.md
docs/architecture/v0.14/zh-CN/Directory-Architecture.md
translations/zh-CN/docs/architecture/v0.14/Directory-Architecture.md
```

前两份是语言版本的架构记录。`translations/` 下的副本用于兼容现有仓库约定，应由中文主文件生成或进行一致性检查，不应成为第三份独立编辑的文档。

仓库根目录只保留简短入口文档和稳定项目元数据。详细架构、API、平台和模块文档放在 `docs/`。不要将 `Goal.md`/`GOAL.md`、`Design.md`/`DESIGN.md`、`Implement.md`/`IMPLEMENTATION.md` 作为多份独立维护的文档。迁移期间，旧名称应作为兼容入口，或明确标记唯一规范版本。

## 7. 现有仓库到目标目录的映射

| 当前路径 | 目标位置 | 迁移动作 |
|---|---|---|
| `MANIFESTO.md`、`THOUGHT.md`、`GOAL.md` | `project/` | 更新引用后再移动；根 README 保留入口。 |
| `specifications/draft/` | `specifications/draft/` | 保留；以后增加 `stable/`、`deprecated/`、schema 和测试向量。 |
| `design/*.txt` | `docs/legacy-design/` 或 `docs/design-notes/` | 保留历史，不要静默改写为规范。 |
| `src/*`、`include/*` | `src/legacy/` 或明确命名的 `legacy/` 子目录 | 先记录归属，再分析依赖后拆分。 |
| `prototype/*` | `prototypes/*` | 更新所有构建脚本和链接后再改名。 |
| `docs/architecture/v0.12/` | `docs/architecture/v0.12/` | 作为历史架构记录保留。 |
| `docs/architecture/v0.14/` | `docs/architecture/v0.14/` | 新增本目录架构提案。 |
| `translations/zh-CN/*` | `translations/zh-CN/*` | 保留既有翻译镜像，并检查一致性。 |
| `build/` | `build/` | 生成目录，必须忽略，不提交。 |

现有 C 网络代码在 `src/NodeTcp.h` 中使用 libuv（`uv.h`），因此它并不是原生 epoll/IOCP/kqueue 实现。在替代后端完成并通过测试前，应将其视为现有旧式/可移植实现。不能仅因其负责网络通信就将其移动到某个原生平台后端目录。

## 8. 命名约定

- 实现目录和模块名使用小写 `snake_case`。
- 文件名应稳定、可读；现有规范编号应保留。
- 公共头文件放在 `include/elf/...`，私有头文件放在实现文件附近。
- 平台代码通过平台/后端目录区分，不必给每个文件添加平台后缀。
- 小模块单元测试可与模块相邻；跨模块测试放在顶层 `tests/`。
- 不提交生成构建产物、缓存、二进制文件和临时文件。

## 9. 迁移计划

1. **清点：** 记录现有源文件、构建目标、依赖、测试和 include 关系。
2. **仅更新文档：** 加入本提案并更新 README 导航，不移动源码。
3. **原型目录命名：** 可将 `prototype/` 机械改名为 `prototypes/`，同时更新所有链接和构建路径。
4. **隔离旧代码：** 验证 Makefile 路径和外部使用者后，将现有 C 文件整体移至 `legacy/c/`。
5. **提取接口：** 定义 transport、storage 和 crypto 契约，不要过早搬动业务逻辑。
6. **拆分 Core/Services：** 只有在模块归属和依赖方向经过构建与依赖检查证明后才移动代码。
7. **平台适配器：** 分别增加 epoll、IOCP、kqueue，并提供后端专项测试。
8. **GUI：** 逐步增加原生后端，先完成一个受支持平台。

每次移动都应是独立、可审查的变更，并同步更新构建脚本、文档链接和测试。对外部使用者可能依赖的旧 include 路径，应提供兼容层。

## 10. 验收清单

- [ ] 每个目录都有明确的职责和维护归属。
- [ ] Core 不依赖 GUI 或 OS 后端。
- [ ] Services 不依赖 GUI Toolkit。
- [ ] 平台头文件不泄漏到 Core/Services 公共接口。
- [ ] 每个后端都有独立构建和集成测试。
- [ ] 原型明确标记为实验性。
- [ ] 规范保持实现无关。
- [ ] 英文/中文文档路径及翻译一致性有检查机制。
- [ ] 旧路径和迁移状态有记录。
- [ ] 未实现的目录不会被描述成已完成子系统。
