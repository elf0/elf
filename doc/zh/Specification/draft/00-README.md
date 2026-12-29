# ELF 草案规范

**状态：** 公开评审工作草案  
**基准：** 仓库快照 `798a441760a26d5943d4b5652a755dc0cc8a05c2`  
**规范基准语言：** 英文；本目录为对应简体中文译本

## 阅读顺序

1. `01-SYSTEM-MODEL.md` — 术语、参与者、身份、端点、对象、消息与信任边界。
2. `02-CORE-REQUIREMENTS.md` — 带稳定标识的可测试需求。
3. `03-MESSAGE-LIFECYCLE.md` — 投递状态与确认语义。
4. `04-OPEN-DECISIONS.md` — 冻结线缆格式前必须解决的决策。
5. `05-IMPLEMENTATION-BASELINE.md` — 当前原型与设计方向的差距审计。
6. `06-NODE-IDENTITY.md` — 节点身份生命周期、配置边界和威胁模型。
7. `07-NODE-DESCRIPTION-AND-DISCOVERY.md` — 节点描述符、发现方式、服务发现和端点安全。
8. `08-OBJECT-MODEL.md` — 对象身份、不可变/可变修订、规范表示、分块、完整性、授权、复制和删除。
9. `09-LANGUAGE-FREQUENCY-DICTIONARIES.md` — 字符、词、短语、句型和句子的多语言频率资源。
10. `10-CHAT-DYNAMIC-DICTIONARIES.md` — Peer/会话词典隔离、动态学习、版本化更新、后加入同步和隐私边界。
11. `11-CHAT-ENCRYPTED-ID-SEQUENCES.md` — 带类型的词典 ID 序列、上下文绑定、认证加密、字面回退、重放处理和侧信道限制。
12. `12-CHAT-LAZY-DICTIONARY-SYNC.md` — 元数据优先引导、按需获取条目、批量请求、代次固定、部分物化、缓存策略和离线恢复。
13. `13-LAZY-DICTIONARY-ENGINE.md` — 可执行的本地 C++17 原型契约、API 行为、资源上限和明确的安全边界。
14. `14-LAZY-DICTIONARY-TEST-PLAN.md` — 确定性一致性场景以及后续故障注入/安全测试范围。
15. `15-RELIABLE-LAZY-SYNC.md` — 逐条结果、部分响应、有界重试、过期和离线截止时间暂停。
16. `16-DURABLE-DICTIONARY-STATE.md` — 版本化本地快照、原子替换、恢复及崩溃一致性限制。
17. `17-CHAT-PEER-SESSION-SECURITY-CONTEXT.md` — 可选对端/会话密码、隐私友好的对端上下文、元数据局限和用户控制的验证提示。

## 状态与权威性

这些文档均为提案，只有经过明确评审和接受后才成为规范。英文文件是规范基准；本目录译文必须与英文同步，不得擅自改变未决事项或规范状态。原始根目录文档和历史设计笔记不被这些增量草案替代。

根目录 `MANIFESTO.md` 保持逐字节不变，其 SHA-256 记录在 `MANIFESTO-SHA256.txt`。

18. [18-INITIAL-LANGUAGE-DICTIONARIES.md](18-INITIAL-LANGUAGE-DICTIONARIES.md) — 说明随项目发布的英文词汇单元与简体中文单字初始数据集、清单、来源限制和校验方法。
