# 设计 — v0.19 分层词典记录模型

## 记录字段

每条记录包含 `schema`、`token_id`、`language_tag`、`unit_type`、`text`、`frequency_count`、`frequency_status` 和 `source_id`。

`unit_type` 支持 `word`、`phrase`、`sentence`、`character`，并兼容旧清单中的 `lexical_unit`（编译时映射为 `word`）。只有 `frequency_status` 为 `verified` 时，`frequency_count` 才允许为整数；其他状态必须为 `null`。`source_id` 指向来源清单。

## 稳定标识

`token_id` 使用 SHA-256 对带版本标记、以 NUL 分隔的语言标签、词条类型和原始 UTF-8 文本计算。它是确定性标识，不是秘密值，不得用作加密密钥或授权令牌。文本或规范化策略改变时会产生不同 ID。编译过程会检查 ID 冲突。

## 频率语义

未知频率必须保留为 null。若要标记为已验证，必须记录语料身份、预处理方式、计数单位和可复现统计过程。不同语料或分词策略得到的计数不能直接比较。

## 分层

Word、Phrase、Sentence 是逻辑层级。本版本只定义记录契约，不实现分词、重叠匹配决策或句子资源。运行时 Peer/Session 词典仍与共享初始资源分离。
