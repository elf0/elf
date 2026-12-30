# ELF v0.18 — 短语词典层

## 范围

v0.18 在既有英文词汇单元词典和简体中文单字词典之外，增加两份共享初始短语资源：

| 词典标识 | 路径 | 语言 | 单位 | 数量 |
|---|---|---|---|---:|
| `elf.lang.en.phrase.bootstrap` | `dic/en_phrase/en_phrase.1.txt` | 英文 | phrase（短语） | 41 |
| `elf.lang.zh-Hans.phrase.bootstrap` | `dic/zh_phrase/zh_phrase.1.txt` | 简体中文 | phrase（短语） | 51 |

短语为人工整理的初始条目，用于资源格式和集成工作；不是从语料统计得出，也不具有频率排名。

## 资源约定

每个词典目录包含 UTF-8 编码、每行一条的词条文件，以及 `manifest.json`。清单记录语言、文字系统、词条类型、不可变数据集版本、词条数量、来源状态和 SHA-256。校验工具自动发现所有 `dic/*/manifest.json`，新增词典不再需要修改硬编码目录列表。

执行：

```sh
python3 tools/validate_dictionaries.py
```

## 边界

这些资源是共享基础词典，不是 Peer/Session 专属动态词典。动态词典必须继续按 Peer 和 Session 隔离，并通过经过认证的 Lazy Sync 协议同步。短语查找或 Token 替换不等于加密，不得因此暴露私有词典内容。由于尚未确定可复现的语料输入和计数规则，基于频率的排序仍未实现。

## 校验范围

本版本校验器检查清单结构、必需字段、数据解码、空行、重复词条、声明数量和 SHA-256。它不能证明语言质量、来源许可、频率准确性或密码学真实性。
