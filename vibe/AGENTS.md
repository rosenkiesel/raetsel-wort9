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

## 2. Driving directions (development phases)

Development proceeds in three phases; each phase is driven by the human, with
agents executing and feeding back consequences.

1. **Requirements.** Requirements are developed together with direct feedback
   from generated MWEs (minimal working examples). An agent may create tests
   if that helps it, but this is entirely optional — the only goal is that the
   developer can experience the consequences and impacts of their requirements.
2. **UI sketch.** Between requirements and architecture, the UI is sketched
   (mockups, state diagrams, interaction flows — e.g. `UI.md`), so the
   interaction model is pinned down before the architecture is discussed.
3. **Architecture.** Once the requirements are stable enough, the work moves to
   architecture discussion and documentation. Again and again, agents re-trace
   the implementation to make its consequences visible (interface complexity,
   code size, memory consumption, latency, ...). Tests are optional here too,
   as in phase 1.
4. **Interfaces.** Once the architecture is mature enough, the interfaces are
   defined. Step by step, individual interfaces come under human control, i.e.
   the agents' design freedom in the implementation is iteratively restricted.

## 3. Language of artifacts

- All repository artifacts are in **English**, regardless of the language used
  in the conversation between user and developer: code, comments, docs, commit
  messages, PR/issue descriptions.
- The chat with the user may be in the user's language (e.g. German), but anything
  that lands in the repo is English.

## 4. Markdown rendering

- Markdown files are rendered to HTML locally via the Makefile
  (e.g. `make docs`), so they can be previewed in a browser.
- The generated HTML files are build output: they are listed in `.gitignore`
  and are **not** committed. Only the `.md` sources are versioned.

## 5. Numbered tables and diagrams

- Tables and diagrams carry a number and caption (e.g. "Table 1", "Figure 2")
  so they can be referenced unambiguously from the text
  (e.g. "see Table 3" instead of "the table above").
- Numbering is per document, in order of appearance.
