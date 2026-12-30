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

## Likely architecture

The project will be evaluated as a KWin effect plus optional Plasma integration, rather than a replacement window manager. The exact split between KWin scripting, a native KWin effect, and Plasma components will be decided after inspecting the target Plasma/KWin APIs and building a minimal prototype.

## Development principles

- Target Fedora KDE Plasma and Wayland first, while avoiding unnecessary platform-specific assumptions.
- Prefer supported KWin and Plasma extension points over private implementation hooks.
- Keep animations interruptible, low-latency, and respectful of reduced-motion/accessibility settings.
- Measure input responsiveness and compositor overhead; avoid expensive blur or per-frame work when it is not needed.
- Keep this project independent from the KDE Scaling research.

## Initial milestones

1. **API and feasibility audit** — inspect the installed KWin/Plasma version, extension APIs, relevant upstream examples, and MorphGlass interaction references.
2. **Interaction prototype** — implement one reliable overview/preview interaction with keyboard and pointer control.
3. **Spatial navigation** — add workspace/window-group navigation with interruptible transitions.
4. **Contextual surfaces** — prototype transient panels and hover-triggered collections.
5. **Polish and validation** — accessibility, performance, configuration, packaging, and Fedora testing.

No feature is considered complete until it has a reproducible test procedure on the target desktop.
