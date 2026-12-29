# License Policy — Public Domain / CC0 Goals
> Language: English (baseline) | Version: v0.12 | Status: Draft design

## 1. Goal and boundaries

ELF may choose CC0-1.0 for project-owned source and documentation to express broad reuse intent. The legal status of the complete distribution also depends on third-party components, SDK terms, assets, and contribution provenance.

Using Win32, epoll, kqueue, X11, or Wayland APIs does not automatically make code CC0 and does not remove third-party license obligations.

## 2. Dependency classification

For each dependency, record its name, version, source URL, SPDX identifier where known, static/dynamic/runtime use, modifications, binary/header/library redistribution, notices and obligations, and applicable platforms/build options.

## 3. Native APIs

Calling a public operating-system API is different from copying and redistributing SDK files. Do not assume SDK headers, import libraries, or other files may be redistributed without checking applicable terms.

## 4. No framework does not mean no dependencies

Even without Qt, GTK, or Electron, ELF may depend on X11/Wayland client libraries and protocol tools, fonts and text shaping, image/audio libraries, TLS/cryptography, databases, compression, system SDKs, compiler runtimes, and build tools. Review each dependency.

## 5. Assets and content

Record provenance for fonts, icons, images, sounds, test data, example code, and documentation excerpts. Prefer original assets or assets with clear terms that permit the intended distribution. Never label unknown-provenance assets CC0.

## 6. Contributors and provenance

Record the source and license of external code; do not copy incompatible or unknown-origin code; document contributor authorization and project licensing; review historical code before making a final release statement.

## 7. Suggested files

```text
licenses/
├── LICENSE-CC0-1.0.txt
├── THIRD-PARTY-NOTICES.md
├── DEPENDENCIES.md
├── ASSET-SOURCES.md
└── CONTRIBUTOR-NOTICE.md
```

This is an engineering compliance policy, not legal advice. Obtain jurisdiction- and dependency-specific review before formal release.
