# Legacy C/libuv implementation

This directory preserves the historical C implementation. `Connection.c` and `Connection.h` were restored byte-for-byte from original Git commit `7eb3be9` (`Split connection code`). `NodeUdp.h` is absent from the inspected Git history and is intentionally not fabricated. Do not define `NODE_UDP` unless that source is recovered or a replacement is formally reviewed.

Client, server, and `elf.c` are separate programs because each has its own `main`. This legacy code is not the canonical target architecture and must not become a dependency of new Core or Services code.
