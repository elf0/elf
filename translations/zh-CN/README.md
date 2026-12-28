# ELF 基础文档

**LIGHT. PROPAGATE. FOREVER.**

本资料包保留 ELF 的思想基础，并增加一个实验性本地原型；该原型不因此成为唯一或规范实现。

## 阅读顺序
1. `MANIFESTO.md` — 宣言与邀请。
2. `GOAL.md` — ELF 希望实现的目标。
3. `THOUGHT.md` — 原则、价值观、自由与边界。
4. `DESIGN.md` — 将思想转化为与实现无关的开放规范。
5. `IMPLEMENTATION.md` — 构建独立且可互操作的实现。
6. `specifications/draft/00-README.md` — 当前技术草案集合，包括聊天词典惰性同步。
7. `prototype/lazy_dictionary/` — 实验性 C++17 本地引擎和确定性测试；不是最终协议或生产级安全实现。
8. `prototype/peer_context/` — 实验性 C++17 本地对端/会话上下文评估组件，详见 `IMPLEMENTATION-PEER-CONTEXT.md`。

英文是本初始草案的规范参考文本。简体中文译文位于本目录。技术草案对应译文位于 `translations/zh-CN/specifications/draft/`，历史设计笔记对应译文位于 `translations/zh-CN/design/`。多语言维护规则见 `translations/zh-CN/DOCUMENTATION-LANGUAGES.md`。

规范仍处于公开评审草案阶段，不是最终技术标准。实验性原型不规定独立 ELF 实现必须采用的语言或架构，也没有最终确定协议或密码套件。

**人类不需要阅读源代码，就能够理解 ELF。AI 可以依据公开规范实现 ELF，而不必询问原始创建者。独立开发者可以在不依赖原始实现的情况下构建兼容实现。**
