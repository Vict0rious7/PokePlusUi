# PokePlusUi — notes for Claude

The shared Qt 6 Widgets library behind the Poke*Plus look (palette, frame, components, Settings dialog). Each app adds it
as a git submodule at `External/PokePlusUi`, pinned per app. Build and use: `README.md` (`./build-mac.sh`). Read this
before changing anything.

## Code

- The spec is `Pokemon/Docs/Design/DESIGN-SPEC.md` (tokens §2, text §3, frame §4, components §5, Settings §6). A rule
  changes there first, then here; a token changes in `Palette.cpp` and in `Test/PokePlusUiTest.cpp` (`spec_tokens`).
- No app logic, no `XYTid`. Only what two apps or more use.
- Colours come from `Palette::current()` or the palette roles, never fixed in an app. Components restyle on
  `themeNotifier()->changed()`; rich-text labels need `reparseLabel()` (QLabel fixes link colours when it parses).
- Every token pair the spec relies on stays ≥ 4.5:1 (`contrast` test). Brand orange `#F15A24` is for icons only.
- `clang-format -i` with the repo's `.clang-format` on every file you touch. Tests: Qt Test, offscreen.
- Look at the demo in light and dark after a visual change: `./build-mac.sh --grab`, then the PNGs in `build/grab`.

## Links to other tools

Every app depends on it (`Pokemon/Docs/MAP.md`, L13). A change here reaches an app only when the app moves its submodule
pin: then rebuild that app, look at it in light and dark, and check the labels the PokeGuidePlus guides quote
("Settings…", "Guide ↗", "Open data folder"). Push only on Victor's word.
