#!/bin/bash
# Build PokePlusUi on a Mac.
#   ./build-mac.sh          build the library and the tests, run the tests
#   ./build-mac.sh --demo   also build the demo window and open it
#   ./build-mac.sh --grab   also build the demo and save light / dark PNGs to build/grab
#   ./build-mac.sh --clean  start again from an empty build folder (can be combined)
set -euo pipefail
cd "$(dirname "$0")"

DEMO=OFF
RUN=""
for arg in "$@"; do
    case "$arg" in
        --demo) DEMO=ON; RUN=open ;;
        --grab) DEMO=ON; RUN=grab ;;
        --clean) rm -rf build ;;
        *) echo "Unknown option: $arg (use --demo, --grab or --clean)"; exit 1 ;;
    esac
done

command -v brew >/dev/null || { echo "Homebrew is missing: install it from https://brew.sh, then run this again."; exit 1; }
brew list --versions qt >/dev/null || brew install qt
command -v cmake >/dev/null || brew install cmake
command -v ninja >/dev/null || brew install ninja
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DPOKEPLUSUI_DEMO=$DEMO \
    -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" -DCMAKE_OSX_ARCHITECTURES="$(uname -m)"
cmake --build build
ctest --test-dir build --output-on-failure
case "$RUN" in
    open) build/demo/PokePlusUiDemo ;;
    grab) QT_QPA_PLATFORM=offscreen build/demo/PokePlusUiDemo --grab build/grab && echo "PNGs in build/grab" ;;
esac
