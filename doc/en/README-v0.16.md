# ELF v0.16 — Directory Layout Migration

The complete project archive reorganizes documentation into `doc/en/` and `doc/zh/`, moves the historical C implementation into `src/legacy/`, renames `prototype/` to `prototypes/`, and restores `Connection.c` / `Connection.h` from the original Git history. `NodeUdp.h` was not found in that history and is not fabricated.

See `doc/en/Architecture/v0.16/` and `doc/zh/Architecture/v0.16/` for the bilingual migration record.
