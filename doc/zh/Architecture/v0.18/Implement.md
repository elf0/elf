# 实现

1. 增加 `dic/en_phrase/en_phrase.1.txt`，包含 41 条英文短语。
2. 增加 `dic/zh_phrase/zh_phrase.1.txt`，包含 51 条简体中文短语。
3. 为两份数据建立 `manifest.json`，包含计数、来源状态和 SHA-256。
4. 将 `tools/validate_dictionaries.py` 改为自动发现 `dic/*/manifest.json`。
5. 校验所有四份词典，并构建 Lazy Dictionary C++17 原型。

## 当前未实现

- 语料采集、可复现的频率统计和排名。
- 短语分词、规范化及多语言边界处理。
- 将短语词典接入聊天运行时和 Lazy Dictionary Engine。
- Peer/Session 动态词典的网络同步实现。
