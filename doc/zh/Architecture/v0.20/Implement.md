# 实现说明

## 命令行

```sh
python3 tools/frequency_engine.py corpus.txt --language en --corpus-id my-corpus-v1 --unit word --unit phrase --unit sentence --output build/frequency.json
```

使用 `--language zh-CN` 可启用明确的中文字符级基础策略。省略 `--unit` 时，统计词/字符、短语和句子（词/字符类型由语言模式决定）。

## 验证

```sh
python3 -m unittest discover -s tests/frequency_engine -v
python3 -m unittest discover -s tests/dictionary_model -v
python3 tools/validate_dictionaries.py
```

## 限制

目前没有语料来源注册表或签名语料清单。没有声称支持中文、日文、泰文等语言的专业词法分词。句子切分和 n-gram 长度上限属于基础启发式规则。当前输出为原始出现次数，不是每百万词频率。
