<p align="center">
  <img src="screenshots/globe-31102026.png" alt="Globe">
</p>

<h1 align="center">Globe</h1>

<p align="center">
  <img src="https://img.shields.io/badge/version-v0.68-f5a623" alt="Version v0.68">
  <img src="https://img.shields.io/badge/platform-Haiku-ffcc00" alt="Platform: Haiku">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599c" alt="C++17">
</p>

Globe is a Haiku-native editor for web files. This repository is a careful
modernisation of the original BeOS-era Globe editor, whose source is preserved
in [`Globe-Original`](Globe-Original/).

The current development version provides a small, dependable editor core:

- native Haiku document windows;
- new, open, save, and save-as workflows;
- SFTP Remote Load and Remote Save workflows backed by a private local working
  copy, plus Save as Local to detach a remote document from its server;
- Tracker file drops onto the document window, reusing an empty window or
  opening another window when the current document is occupied;
- multiple documents in separate windows;
- standard editing commands and shortcuts;
- protection against accidentally closing an unsaved document;
- line numbers that remain aligned while editing and scrolling;
- a live line, column, file-type, and modification-status display;
- theme-aware HTML, PHP, Markdown, C/C++ header and source, Makefile, and Haiku
  resource-definition syntax highlighting while editing, including distinct
  HTML delimiter, tag, attribute, string, entity, and comment colours and
  distinct C/C++ colours for preprocessors, types, functions, keywords,
  constants, strings, numbers, and comments;
- previewing in Haiku's preferred browser or the Tororu document viewer,
  including rendered Markdown previews in Tororu;
- an About window preserving Globe's original credits, artwork, and licence;
- Globe's original large and mini application icons for Haiku's Deskbar and
  Tracker;
- and a compact Material Symbols toolbar for new, open, save, browser and
  Tororu previews, and HTML tag insertion, plus a keyboard-driven searchable
  tag launcher after typing `<` that also supports reusable code snippets.

### Tag and snippet launcher

Typing `<` opens Globe's launcher with HTML tags selected. Type to filter the
list, use the arrow keys to move, press Enter to insert, or Escape to cancel.
Pressing `` ` `` while the launcher is open toggles between tags and snippets.
Paired tags leave the caret between their opening and closing tags. HTML void
elements use XHTML-compatible forms such as `<br />` and leave the caret after
the tag.

Snippet mode reads every regular file in the automatically created
`Globe/snippets` directory inside Haiku's user settings directory. The filename
is the searchable launcher name and the complete file contents are inserted
verbatim, so snippets may contain any text.

## Building

Globe must be built on Haiku with the standard development tools installed:

```sh
make
```

Remote transfers use the `sftp` and `sshpass` commands. Both must be available
in `PATH`. Passwords are retained only in the document window's memory and are
passed to `sshpass` through a private pipe; they are never stored in Globe's
settings, local working files, batch files, or process arguments.

Choose **File → Remote Load…** to download a document into Globe's private
cache. While the document is attached, the title shows its server and ordinary
Save writes the working copy and uploads it to the same SFTP location. **Remote
Save…** uploads the current document and attaches it to the chosen destination.
**Save as Local…** writes a normal local copy and removes the remote attachment.

Install it for the current user with:

```sh
make install
```

The default destination is `/boot/home/config/non-packaged/bin`. Override it
with `make install INSTALL_DIR=/another/path` when needed.

Build an installable Haiku package with `make hpkg`. The package is written to
`dist/` and includes the Globe app, its embedded artwork and toolbar icons,
and a Deskbar Applications entry. Set `PACKAGE_REVISION=2` to build a new
revision when the default revision already exists.

The portable syntax-highlighter and tag-template tests can be run on Haiku or
another system with a C++17 compiler:

```sh
make test
```

## Scripting with `hey`

Globe's application signature is `application/x-vnd.hGlobe`, keeping it
distinct from the historical application while the application name remains
`Globe`. Scripts therefore address the running application as `Globe`. Each
document receives a stable ID for the lifetime of the application. Documents
may also be addressed by their zero-based index.

```sh
hey Globe create Document with Path="/path/file.cpp" ReadOnly=true Presentation=true
hey Globe get ID of Document 0
hey Globe get Path of Document id="document-1"
hey Globe get ScrollMaximum of Document id="document-1"
hey Globe get ScrollPosition of Document id="document-1"
hey Globe set ScrollPosition of Document id="document-1" to 120
hey Globe delete Document id="document-1"
```

The standard name form, `Document "document-1"`, is also accepted anywhere an
ID specifier is shown above.

`ReadOnly=true` disables editing. `Presentation=true` hides the menu, tag
toolbar, and status display. A create command may omit `Path` to create an
untitled document, and its reply contains the new document ID in `result`.
Closing uses `delete`, the standard `hey` verb for `B_DELETE_PROPERTY`; the
window still follows Globe's normal unsaved-changes safeguard.

### Native automation protocol

Native applications such as Showreel can use four public `BMessage` commands
from `Messages.h`:

- `kMessageAutomationOpen` (`'gaop'`) opens the `entry_ref` in `refs` and
  returns `status`, a unique non-zero `session`, and the window `target`.
- `kMessageAutomationGetScroll` (`'gags'`) returns `status`, `ready`, `session`,
  `minimum`, `maximum`, `value`, and `line_height`.
- `kMessageAutomationSetScroll` (`'gass'`) accepts the matching `session` and a
  requested float `value`, then returns the updated scroll state.
- `kMessageAutomationClose` (`'gacl'`) accepts the matching `session` and
  closes that automation document.

Automation documents are read-only and close without a save prompt. A set or
close request carrying a missing, zero, or mismatched session returns
`B_BAD_VALUE`; normal editor windows are unaffected. Automation windows are
created against the current screen frame with a 24-pixel inset, hide editor
chrome before layout, and calculate their scroll range at that final size. The
reported maximum comes from the document's measured text height and visible
editor height. Automation scrolls the text view directly, while keeping its
scrollbar synchronised, and stops with the final source line at the bottom.
Launching Globe with `--automation` suppresses the normal empty Untitled window
while a controller creates its presentation document. In a ShowReel-owned
presentation window, Escape sends a stop request back to ShowReel.
Automation clients may include a `font_size` float when opening a presentation;
it affects only that temporary read-only document and is clamped to 10–28 pt.

## Roadmap

Development is proceeding in small, testable milestones:

- [x] Add line numbers and a status bar showing the current line, column, file
  type, and modification state.
- [x] Add HTML, PHP, Markdown, C/C++, Makefile, and Haiku
  resource-definition syntax highlighting.
- [x] Add Preview commands for Haiku's preferred browser and Tororu.
- [x] Port the original tag toolbar and tag-completion menu.
- [ ] **Priority:** Add configurable syntax colours and editor display
  preferences, including font, size, word wrap, and line-number visibility.
- [x] Add the initial Haiku scripting suite for document creation, stable IDs,
  paths, read-only and presentation modes, scrolling, and closing.
- [ ] **Priority:** Expand `hey` scripting to cover selection, saving, and
  preview operations.
- [ ] Add session restoration and the remaining original resources.
- [x] Package Globe as an `.hpkg` with `make hpkg`.

### Markdown roadmap

Markdown work is split into independently testable stages. The first two
stages target core CommonMark-style editing; the third adds widely used
GitHub-flavoured extensions.

#### Stage 1 — Core block syntax

- [x] ATX headings, blockquotes, ordered and unordered list markers, fenced
  code blocks, and HTML comments.
- [x] Setext headings and thematic breaks.
- [x] Indented code blocks and correctly matched backtick or tilde fences.
- [x] Nested blockquotes and nested lists, including continuation lines.
- [x] Multi-line HTML comments and HTML blocks.

#### Stage 2 — Core inline syntax

- [x] Basic emphasis, strong emphasis, inline code, inline links, and images.
- [x] Correct delimiter rules for nested emphasis and strong emphasis.
- [x] Backslash escapes and Markdown entities.
- [x] Variable-length inline-code delimiters and embedded backticks.
- [x] Reference-style and collapsed links and images, including definitions.
- [x] Autolinks and inline HTML.

#### Stage 3 — GitHub-flavoured Markdown

- [ ] Strikethrough.
- [ ] Task-list checkboxes.
- [ ] Tables, including alignment markers.
- [ ] Bare URL recognition.
- [ ] Optional YAML front matter highlighting.

#### Stage 4 — Fenced-code languages

- [ ] Parse the fence information string and highlight recognised embedded
  languages using Globe's existing HTML, PHP, C/C++, Makefile, resource, and
  Markdown highlighters.
- [ ] Add plain fallback styling for unknown fence languages.
- [ ] Preserve responsive editing for large fenced blocks and incomplete
  documents.

#### Stage 5 — Editing and preview parity

- [ ] Add Markdown toolbar or launcher actions for headings, links, images,
  lists, quotes, code, and task items while preserving selected text.
- [ ] Keep Globe highlighting and Tororu rendering aligned through shared
  fixture documents covering every supported construct.
- [ ] Add regression fixtures for incomplete syntax, nesting, Unicode text,
  large documents, and cursor/scroll stability while highlighting.

## Project layout

- `src/` contains the modern Haiku application.
- `Globe-Original/` is the historical source used as the behavioural and
  design reference. Changes for the modern application should be made in
  `src/`, leaving that reference tree intact.

## Third-party artwork

The HTML toolbar uses selected 24 px Material Symbols Rounded icons by Google,
recoloured at runtime to follow Haiku's current control-text colour. Material
Symbols are distributed under the Apache License 2.0; the bundled licence is
in [`third_party/material-symbols/LICENSE`](third_party/material-symbols/LICENSE).

