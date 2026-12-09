# PokePlusUi

The shared look of Vict0rious7's Poke*Plus apps ([PokeFinderPlus](https://github.com/Vict0rious7/PokeFinderPlus),
[PokeTimerPlus](https://github.com/Vict0rious7/PokeTimerPlus), [PokeGiftPlus](https://github.com/Vict0rious7/PokeGiftPlus)):
a small Qt 6 Widgets library (C++20) with the Ember palette in light and dark, the window frame and a few components.
No app logic.

## What's in it

| Piece | Header | What it does |
|---|---|---|
| `Palette`, `applyTheme("auto" / "dark" / "light")` | `Palette.hpp` | Colour tokens (light + dark); sets the color scheme hint, resolves Automatic, sets the palette roles, follows the system in Automatic, refreshes stylesheets and links. `okColor()` / `warnColor()` / `failColor()` for state text. |
| `Style` | `Style.hpp` | Fusion, with field and check box outlines that stay visible in dark. `applyTheme()` installs it. |
| `Frame` | `Frame.hpp` | Header row (icon, title, one grey line, Guide ↗) that follows the selected tab; tabs with a 2 px accent line; status bar with status text and "Settings…" (⌘, too) emitting `settingsRequested()`. |
| `PrimaryButton`, `Card`, `Pill`, `Details`, `DropZone` | `Widgets.hpp` | The components. `Details` opens by itself on a problem. |
| `addHeader`, `paragraph`, `note`, `line`, `link`, `guideLink`, `copyRow` | `Widgets.hpp` | Text helpers. |
| `SettingsDialog` | `SettingsDialog.hpp` | Theme row first, the app's rows, Open data folder last, OK / Cancel. |

## Use it in an app

```sh
git submodule add https://github.com/Vict0rious7/PokePlusUi External/PokePlusUi
```

```cmake
add_subdirectory(External/PokePlusUi)
target_link_libraries(MyAppForm PRIVATE PokePlusUi)
```

```cpp
#include <PokePlusUi/PokePlusUi.hpp>

PokePlus::applyTheme(settings.value("theme", "auto").toString()); // after QApplication, before the window
auto *frame = new PokePlus::Frame;
frame->setIcon(QIcon(":/icon.png"));
frame->addPage(eventsPage, tr("Events"), tr("Events"), tr("Pick a game, a language and an event."), guideUrl);
frame->setStatus({ tr("Server on"), ip });
connect(frame, &PokePlus::Frame::settingsRequested, this, &MainWindow::openSettings);
setCentralWidget(frame);
menuBar()->addMenu(tr("File"))->addAction(frame->settingsAction()); // macOS app menu "Settings…"
```

CI: check out submodules (`actions/checkout` with `submodules: recursive`). Strings are translated in the context
`PokePlus` (`QCoreApplication::translate`), so an app's `.ts` file can carry them.

## Build and test

```sh
./build-mac.sh          # library + tests, runs the tests
./build-mac.sh --demo   # opens the demo window (every component; Settings… switches the theme)
./build-mac.sh --grab   # PNGs of the demo in light and dark in build/grab
```

The look follows the Poke*Plus design spec (palette A · Ember). Licence: GPL-3.0, like the apps.
