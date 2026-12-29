# ELF 惰性词典原型

独立的 C++17 本地原型，用于验证部分词典物化和聊天 token 的惰性解析。

## 构建与测试

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/lazy_dictionary_simulator
```

API 契约与安全边界见 `../../specifications/draft/13-LAZY-DICTIONARY-ENGINE.md`；测试覆盖与后续故障注入场景见 `../../specifications/draft/14-LAZY-DICTIONARY-TEST-PLAN.md`。

**重要：** 模拟器传入 `externally_verified=true` 只是代表未来安全适配器的验证结果，并不执行密码学验证。不得将该原型用作网络协议或生产级安全消息实现。
