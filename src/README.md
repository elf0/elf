# Source tree

This directory is organized by architectural responsibility. The only recovered implementation currently lives in `legacy/`. Other directories define intended ownership boundaries and will receive code only through reviewed migrations.

Dependency direction: `apps -> services -> core`; services and apps consume stable interfaces; adapters implement interfaces against OS/transport APIs; core must not depend on GUI, libuv, or platform APIs. No production module may depend on `legacy/` or `prototypes/`.
