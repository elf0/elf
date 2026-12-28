# ELF Documentation Language Policy

## 1. Maintained languages

The currently maintained documentation languages are:

- English: the baseline language for current drafts and normative documents.
- Simplified Chinese (`zh-CN`): a corresponding translation for reading, discussion, review, and contribution.

Additional languages should use independent language directories such as `translations/<language-tag>/`. They must not overwrite the English originals or Simplified Chinese translations.

## 2. Directory mapping

English documents remain in their existing repository locations. Simplified Chinese translations mirror their relative paths under `translations/zh-CN/`:

- root `GOAL.md` maps to `translations/zh-CN/GOAL.md`;
- `specifications/draft/NAME.md` maps to `translations/zh-CN/specifications/draft/NAME.md`;
- `design/NAME.txt` maps to `translations/zh-CN/design/NAME.txt`.

## 3. Authority and synchronization

1. `MANIFESTO.md` is protected original text. It must not be edited, polished, shortened, or rewritten without the user's explicit authorization.
2. English is the baseline normative text for current drafts. A Chinese translation must not independently change requirement strength, status, unresolved questions, or technical meaning.
3. A substantive change in either language requires review and synchronization of the other language.
4. If a translation is ambiguous, record the issue and request review instead of silently guessing.
5. Historical design-note translations should faithfully preserve their source content. A separate note may explain their historical status; historical proposals must not be presented as accepted specifications.
6. If a source file is empty, its translation should say that the source is empty. Do not invent content from the filename.
7. Every new document should include all currently maintained language versions in the same change, or explicitly record why a translation is missing and how it will be completed.

## 4. Terminology

For technical terms, include the English term on first use where useful, for example “locator（定位符）”. Protocol states, identifiers, filenames, field names, and code symbols must remain unchanged across languages.

## 5. Status

This policy is a documentation-maintenance proposal. Translation review, version markers, and automated consistency checks may be specified further as the project's governance process matures.
