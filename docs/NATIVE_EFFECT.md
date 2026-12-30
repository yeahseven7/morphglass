# Native overlay effect prototype

This branch replaces the experimental QML `SceneEffect` with a native KWin effect plugin. The effect uses KWin's `OffscreenQuickScene` to render a small QML surface into the compositor scene; it does not replace the desktop scene.

## Build dependencies

On Fedora, install the KDE development packages matching the installed Plasma/KWin version. Package names can vary by Fedora release; the required development components are KWin, ECM, Qt 6 Quick/QML, KF6 CoreAddons, and KF6 GlobalAccel.

## Build and install

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --parallel
cmake --install build
```

The effect is installed under the user-local KWin effects plugin directory. It is disabled by default. Enable **MorphGlass** in System Settings → Window Management → Desktop Effects, then use **Meta+Ctrl+M** to toggle the prototype overlay.

## Current scope

- Native C++ `KWin::Effect` plugin entry point.
- QML overlay rendered through KWin's offscreen quick scene.
- Global shortcut to show and dismiss the overlay.
- No window movement, resizing, focus changes, tiling, or virtual-desktop changes.
- No blur or backdrop sampling yet; this first milestone validates safe compositor integration.

## Compatibility

The source is written against the KWin 6.8 effect API. Build against the exact KWin development headers installed on the target system. The API is version-sensitive; do not copy the resulting binary across KWin minor versions without rebuilding.

## Known validation still required

This branch has not yet been built on the target Fedora machine. Verify compilation and plugin loading there before enabling it. If the effect fails to load, collect the CMake/build output and the relevant KWin journal entries.
