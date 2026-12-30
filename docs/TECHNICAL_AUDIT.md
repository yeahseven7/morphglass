# Technical audit: MorphGlass

**Audit date:** 2026-12-31  
**Target:** Fedora KDE Plasma 6 / KWin 6, Wayland  
**Repository status at audit:** documentation-only baseline

## Findings

### 1. A QML KWin effect is the right first prototype

KWin's documented Quick Effect API exposes `SceneEffect`, screen-edge handlers, shortcut handlers, and gesture handlers. It is sufficient to validate an always-on-demand desktop overlay without introducing a separate daemon or replacing the window manager.

The official KWin quick-effect example uses a KPackage with `package/metadata.json`, `package/contents/ui/main.qml`, and a CMake install rule based on `kpackage_install_package(... effects kwin)`.

### 2. Avoid depending on WindowHeap initially

KDE's developer documentation describes `WindowHeap` in `org.kde.kwin.private.effects` as private and not yet a stable API. It may be useful for a later experiment, but MorphGlass should not make it a core dependency. The first prototype should use documented public effect APIs and explicitly test which window metadata and interactions are available.

### 3. Keep the effect transient and user-controlled

The first prototype should be opt-in through a global shortcut and remain disabled by default. It should not alter window placement, force tiling, or reserve permanent screen area. The interaction model can be validated before implementing complex previews or file/window drag interactions.

## Initial implementation decision

Start with a minimal QML Quick Effect package. The first milestone is successful installation, effect discovery in System Settings, shortcut activation, and clean dismissal. Only after that works on the target KWin build should we implement a real window overview.

## Risks and constraints

- QML effect API availability and behavior must be verified against the installed KWin 6.8.4, not assumed from the latest KWin development branch.
- Private KWin APIs may change without compatibility guarantees.
- Window thumbnails, focus changes, input routing, and multi-screen behavior need explicit tests.
- Blur and translucent surfaces are optional visual treatments; text contrast and frame-time cost take priority.

## References

- [KWin Quick Effects developer guide](https://develop.kde.org/docs/plasma/kwineffect/)
- [KWin effects API reference](https://api.kde.org/kwin-effects.html)
- [Official KWin quick-effect example](https://github.com/KDE/kwin/tree/master/examples/quick-effect)
