# AGENTS.md — Repository Conventions (vibe-base)

Draft for discussion. Applies to all work in this repository.

## 1. Branching strategy

- `main` is the integration branch; it is never pushed to directly.
- Base preferences and shared conventions live on `vibe-base-<name>` branches.
- Actual work happens on short-lived task branches `vibe/<short-slug>-<id>`.
- Delivery is via push of the task branch plus a pull request into `main`
  (draft PRs are fine while iterating).
- Never force-push shared branches; never delete a branch that backs an open PR.
- **Rebasing when `main` evolves:** each `vibe-<name>` branch is rebased onto the
  new `main`. This is driven by `<name>` together with their agents — it is not
  done by anyone else.
- **Rebasing when `vibe-<name>` evolves:** the running session branches
  (`vibe-session-<name>-<date>`) are rebased onto the updated `vibe-<name>`,
  again in dialog between `<name>` and their agents, not by others.

## 2. Language of artifacts

- All repository artifacts are in **English**, regardless of the language used
  in the conversation between user and developer: code, comments, docs, commit
  messages, PR/issue descriptions.
- The chat with the user may be in the user's language (e.g. German), but anything
  that lands in the repo is English.

## 3. Markdown rendering

- Markdown files are rendered to HTML locally via the Makefile
  (e.g. `make docs`), so they can be previewed in a browser.
- The generated HTML files are build output: they are listed in `.gitignore`
  and are **not** committed. Only the `.md` sources are versioned.

## 4. Numbered tables and diagrams

- Tables and diagrams carry a number and caption (e.g. "Table 1", "Figure 2")
  so they can be referenced unambiguously from the text
  (e.g. "see Table 3" instead of "the table above").
- Numbering is per document, in order of appearance.
