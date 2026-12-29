# ELF Documentation Language Policy

## 1. Maintained languages

- English (`en`): reference text for current drafts and normative-intent documents.
- Simplified Chinese (`zh`): maintained translation for reading, discussion, review, and contribution.

Additional maintained languages, if introduced, belong under `doc/<language-tag>/` and must not overwrite either existing language tree.

## 2. Directory mapping

All maintained documentation lives under `doc/<language-tag>/`. English files under `doc/en/` have corresponding Simplified Chinese files under `doc/zh/` with the same relative path. Versioned architecture records use `Architecture/<version>/` in both trees. Topic directories such as `Design/`, `Specification/`, and `Prototypes/` are also mirrored where translations exist.

## 3. Authority and synchronization

1. `MANIFESTO.md` is protected original text. Do not edit, polish, shorten, or rewrite it without explicit authorization.
2. English is the reference text for current drafts. Chinese must preserve requirement strength, status, unresolved questions, and technical meaning.
3. Substantive changes in either language require review and synchronization of the other language in the same release.
4. Record translation ambiguities instead of silently guessing.
5. Preserve historical notes faithfully and do not present historical proposals as accepted specifications.
6. If a source file is empty, say so in its translation; do not infer content from its filename.
7. New documents must ship in both maintained languages, or record the reason and completion plan.

## 4. Terminology and filenames

Technical terms may include the English term on first use. Protocol states, identifiers, code symbols, field names, and filenames remain unchanged across languages. Document filenames should match across `doc/en/` and `doc/zh/`, even when the Chinese title differs.

## 5. Status

This policy is a documentation-maintenance rule. Translation review and automated consistency checks may be expanded as project governance matures.
