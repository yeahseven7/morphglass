# MorphGlass for KDE Plasma

MorphGlass is an experimental KDE Plasma desktop interaction project inspired by the contextual, spatial interactions demonstrated by [MorphGlass](https://morphglass.app/).

The goal is to make window and workspace management feel fluid and spatial without replacing KWin, forcing a tiling workflow, or permanently consuming screen space.

## Design goals

- Keep ordinary full-size windows as the default.
- Make window and workspace previews large enough to be useful.
- Explore hover- and context-triggered window collections and transient panels.
- Support smooth, spatial transitions between workspaces and window groups.
- Investigate useful interactions between windows, files, and desktop surfaces.
- Use restrained translucent materials where they improve hierarchy; visual effects must not compromise readability.

## Architecture

MorphGlass is being developed as a native KWin effect with a QML-rendered interface and optional Plasma integration. It does not replace KWin or the desktop scene. Prefer supported KWin/Plasma extension points and isolate version-sensitive compositor integration.

## Current prototype

The `feature/native-overlay-effect` branch contains the first native C++ KWin effect prototype. It creates a small transient QML overlay using KWin's offscreen quick scene and binds **Meta+Ctrl+M** to toggle it. It does not yet inspect, preview, move, or group windows.

See [Native effect prototype build and validation](docs/NATIVE_EFFECT.md).

## Development principles

- Target Fedora KDE Plasma and Wayland first.
- Keep animations interruptible and responsive.
- Preserve full-size windows as the default; no forced tiling.
- Measure input responsiveness and compositor overhead.
- Avoid expensive blur or per-frame work unless it provides measurable value.
- Keep this project independent from KDE Scaling.

## Roadmap

1. Verify native effect installation and overlay rendering on KWin 6.8.4.
2. Implement a real window overview with large previews and reliable focus handling.
3. Add spatial navigation between window groups without requiring virtual desktops.
4. Prototype contextual panels and hover-triggered collections.
5. Add configuration, accessibility support, performance tests, and packaging.

No feature is complete until it has a reproducible test procedure on the target desktop.
