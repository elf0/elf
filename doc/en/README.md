# ELF Documentation (English)

English is the reference language for project documentation. The Simplified Chinese translation mirrors this tree under `doc/zh/`.

## Start here

1. [Manifesto](MANIFESTO.md)
2. [Goal](GOAL.md)
3. [Thoughts and principles](THOUGHT.md)
4. [Overall design](DESIGN.md)
5. [Implementation status](IMPLEMENTATION.md)
6. [Draft specifications](Specification/draft/00-README.md)
7. [Architecture history](Architecture/)

## Documentation organization

- Root-level documents describe project-wide goals, design, and implementation status.
- `Architecture/` records versioned architectural decisions and migrations.
- `Design/` preserves the original topic-oriented design notes.
- `Specification/` contains normative-intent drafts and open technical questions. Drafts are not finalized standards.

All document categories are kept together under this language directory rather than split across top-level `design/`, `specifications/`, and `docs/` directories.

## Latest architecture record

- [v0.17 Initial English and Chinese Dictionaries](Architecture/v0.17/README.md) — records the two bootstrap dictionary resources, manifests, integrity validation, and provenance limitations.

- [v0.16 directory layout migration](Architecture/v0.16/Directory-Layout-Migration.md) — documents the physical move to `doc/en/`, `doc/zh/`, and the responsibility-based `src/` tree.
