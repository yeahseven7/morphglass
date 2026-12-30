# Native KWin effect and window overview

MorphGlass is implemented as a native KWin effect plugin with a QML interface rendered through KWin's `OffscreenQuickScene`. It does not replace the desktop scene.

## Verified baseline

The `feature/native-overlay-effect` branch was built and installed on Fedora KDE Plasma 6.8.4 / KWin 6.8.4 under Wayland. The plugin was discovered by KWin, loaded successfully through the Effects D-Bus interface, and the Meta+Ctrl+M overlay was observed opening and closing. No MorphGlass-specific startup or load errors were found in the journal.

## Window overview branch

The `feature/window-overview` branch adds the first functional window-switching interface:

- Reads the KWin stacking order and filters to managed, focusable normal windows and dialogs on the current desktop (including windows on all desktops).
- Displays each eligible window's title, application class, minimized state, and active state.
- Starts keyboard navigation from the currently active window when it is present in the overview.
- Uses arrow keys to change selection, Enter to activate the selected window, and Escape or Meta+Ctrl+M to close the overview.
- Unminimizes a selected minimized window before activating it.
- Uses guarded window references so a window closing while the overview is open does not leave a raw pointer in the selection list.

This is a metadata overview, not a live-thumbnail switcher yet. The application letter tile is only a visual placeholder. Mouse-card activation and real window previews remain future work.

## Build dependencies

On Fedora, install the KDE development packages matching the installed Plasma/KWin version. Required components include KWin, ECM, Qt 6 Quick/QML, KF6 CoreAddons, and KF6 GlobalAccel.

## Build and install

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$HOME/.local" \\
    -DKDE_INSTALL_PLUGINDIR=lib64/qt6/plugins
cmake --build build --parallel
cmake --install build
```

The effect is installed under the user-local Qt 6 KWin effects plugin directory. Keep the plugin disabled by default in packaged configurations; use KWin's Effects interface to load it for development.

## Test procedure

1. Build against the exact KWin development headers installed on the target system.
2. Install the plugin and log out/in so the running compositor discovers it.
3. Confirm `qdbus-qt6 org.kde.KWin /Effects org.kde.kwin.Effects.isEffectSupported morphglass` returns `true`.
4. Load it for the session with `qdbus-qt6 org.kde.KWin /Effects org.kde.kwin.Effects.loadEffect morphglass`.
5. Open several ordinary windows on the current desktop.
6. Press Meta+Ctrl+M. Confirm the overview lists the expected windows.
7. Navigate with arrow keys and press Enter. Confirm the selected window becomes active.
8. Reopen the overview and press Escape. Confirm it closes without changing window geometry.
9. Repeat with a minimized window and with a window closed while the overview is open.

## Compatibility and limitations

The source targets the KWin 6.8 effect API. Build against the exact KWin development headers on the target system; do not reuse the binary across KWin versions without rebuilding. The window overview currently has no live thumbnails, mouse selection, animations, or virtual-desktop grouping. It does not move or resize windows.
