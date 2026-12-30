# 设计

## 数据模型

输入记录保留 `token_id`、`language_tag`、`unit_type` 和原始 `text`，其余字段也完整保留。Token ID 继续使用 `elf-token-id-v1`。搜索键采用 NFKC、Unicode casefold 和首尾空白清理；本实现标记为 `NFKC-casefold/1`。规范化只用于查找，不改变 Token ID 的计算和存储文本。

## 索引结构

- 哈希表：Token ID → 记录。
- 分域文本表：`(language_tag, unit_type, normalized_text)` → Token ID。
- 前缀表：`(language_tag, unit_type, normalized_prefix)` → Token ID 集合。
- Trie：按 `(language_tag, unit_type)` 分域的字符 Trie，终止节点保存 Token ID。

所有查询都必须指定语言和单元类型。前缀结果按规范化文本、Token ID 排序，保证确定性。最长匹配沿 Trie 遍历并返回最深终止节点。`start` 是规范化输入中的字符偏移，消费长度也按规范化字符计数。

## 持久化与完整性

JSON 索引保存 schema、记录数量、排序后的记录，以及对其余字段规范 JSON 计算的 SHA-256。写入先写同目录临时文件，再原子替换目标文件。加载时验证 schema、数量和校验和，然后重建运行时索引。校验和用于检测意外损坏，不是身份认证签名。

## 增量行为

相同记录重复添加是幂等操作；冲突 ID 或规范化后重复的词条会被拒绝。删除会更新哈希表、文本表和前缀表，并只重建受影响语言/单元类型的 Trie。这是内存增量 API，不是支持多进程事务的数据库。
