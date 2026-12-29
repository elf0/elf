# Implement — 分阶段实施计划
> 语言：简体中文（对应英文基准版）｜版本：v0.12｜状态：设计草案

## 0. 实施规则

每个阶段必须：

1. 明确输入、输出和错误语义。
2. 保持 Core 不依赖 GUI Toolkit。
3. 提供单元测试和平台集成测试。
4. 提供构建/运行说明及平台前置条件。
5. 标记尚未实现的功能，不伪造完成状态。
6. 不因增加平台后端而复制业务逻辑。

## 1. 阶段 A：架构边界与接口

任务：
- 盘点现有 C/C++ 源码和原型模块。
- 标记 Core、Service、Adapter、App 的归属。
- 定义错误类型、异步任务、取消、事件订阅和对象生命周期。
- 定义依赖方向和构建目标。

验收：
- Core 可在无 GUI 依赖的环境中构建。
- CLI 可以调用至少一个业务服务。
- 架构依赖检查能够发现 GUI/Core 反向依赖。

## 2. 阶段 B：Transport API

任务：
- 定义 IoBackend、IoOperation、IoCompletion、IoBuffer、IoContext。
- 定义连接、接受、读取、写入、超时、取消和关闭语义。
- 定义背压、队列限制和错误映射。

验收：
- API 文档说明 readiness 与 completion 的差异。
- 操作所有权和缓冲区生命周期有明确规则。
- mock backend 测试通过。

## 3. 阶段 C：Linux epoll

先实现非阻塞 Socket 与水平触发模式。边缘触发作为后续优化。

测试：
- accept/read/write/half-close。
- 短读短写和 EAGAIN。
- EINTR。
- 连接重置、超时、取消和关闭竞态。
- 大量连接、队列上限和背压。

## 4. 阶段 D：Windows IOCP

任务：
- 关联 Socket 与 completion port。
- 使用 OVERLAPPED 操作。
- 管理操作和缓冲区生命周期。
- 处理取消后迟到的 completion。

测试：
- accept/connect/read/write。
- 取消和关闭竞态。
- 重复/迟到完成处理。
- 多线程 completion worker。
- 内存和操作队列上限。

## 5. 阶段 E：BSD kqueue

任务：
- 适配 EVFILT_READ / EVFILT_WRITE。
- 处理注册、更新、删除和文件描述符复用。
- 统一错误、超时和关闭语义。

测试：
- accept/read/write。
- 短读短写和阻塞边界。
- 注册/删除竞态。
- fd 关闭后复用。
- 多连接和背压。

macOS 如纳入支持矩阵，应独立进行 SDK 和行为验证，不应仅凭“也有 kqueue”就视为自动兼容。

## 6. 阶段 F：GUI Step-by-Step

### GUI-01 Native Window
- 创建/销毁窗口。
- 标题、尺寸、位置、显示/隐藏。
- 关闭请求和窗口状态。

### GUI-02 Event Loop
- 系统事件分发。
- 键盘、鼠标、焦点和窗口事件。
- 退出、唤醒和定时事件。

### GUI-03 Rendering
- 画布/绘制上下文。
- 矩形、线条、图像、文字和裁剪。
- DPI、缩放、重绘和资源生命周期。

### GUI-04 Basic Controls
- Button、Label、TextBox、CheckBox、List、Menu。
- 输入法、剪贴板和焦点管理。

### GUI-05 Layout
- Horizontal、Vertical、Grid、Dock、Scroll。
- 最小尺寸、布局约束和窗口缩放。

### GUI-06 ELF Desktop
- Chat。
- Message Board。
- Peer / Session。
- Dictionary。
- Settings / Diagnostics。

### GUI-07 Accessibility
- 键盘导航。
- 辅助技术名称、角色和状态。
- 高 DPI、字体缩放和可访问性测试。

每个 GUI Step 应先在一个主平台完成可运行版本，再移植到其他平台。平台优先级应根据目标用户和维护能力确定；不应把某个平台的实现结果直接视为其他平台已经完成。

## 7. 阶段 G：应用入口

- CLI：用于诊断、自动化和无头运行。
- Desktop：平台原生 GUI。
- Mobile：后续根据目标平台选择原生 API。
- Web：独立前端；Gateway 为可选部署组件。

## 8. 质量与验收

- 构建：每个支持平台有独立构建配置。
- 测试：公共行为测试 + 平台专项测试。
- 稳定性：长时间运行、断网恢复、资源耗尽和关闭竞态。
- 性能：连接数、吞吐、延迟、CPU 和内存基线。
- 安全：输入验证、权限检查、密钥边界、重放防护和日志脱敏。
- 可访问性：键盘操作和系统辅助技术支持。
- 许可证：每个外部依赖记录来源、版本、许可证和使用方式。

## 9. 不应提前宣称的事项

在实际实现与验证前，不得宣称：
- 所有平台均已支持。
- 所有 GUI 均为完全原生或无第三方依赖。
- epoll/IOCP/kqueue 具有完全相同的取消语义。
- Web 与 Native App 拥有完全相同的系统权限。
- 项目及所有依赖已经获得 CC0/Public Domain 状态。
