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

## Current development

- `feature/native-overlay-effect` is the known-good native effect baseline, verified on Fedora KDE Plasma 6.8.4 / KWin 6.8.4 Wayland. The effect loads and its Meta+Ctrl+M overlay opens and closes.
- `feature/window-overview` builds on that baseline with a first functional window overview: it enumerates eligible windows on the current desktop, shows their titles and application identities, and supports keyboard selection and activation.

The overview is intentionally a metadata-based first pass. It does not yet render live window thumbnails, and mouse-card activation is not implemented. Build and test the branch against the exact KWin development headers installed on the target machine.

See [Native effect and window overview](docs/NATIVE_EFFECT.md).

## Development principles

- Target Fedora KDE Plasma and Wayland first.
- Keep animations interruptible and responsive.
- Preserve full-size windows as the default; no forced tiling.
- Measure input responsiveness and compositor overhead.
- Avoid expensive blur or per-frame work unless it provides measurable value.
- Keep this project independent from KDE Scaling.

## Roadmap

1. Complete the real window overview with live previews and reliable mouse/keyboard focus handling.
2. Add spatial navigation between window groups without requiring virtual desktops.
3. Prototype contextual panels and hover-triggered collections.
4. Add configuration, accessibility support, performance tests, and packaging.

No feature is complete until it has a reproducible test procedure on the target desktop.
