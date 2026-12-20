# nice_view_gem (vendored)

Copied from [M165437/nice-view-gem](https://github.com/M165437/nice-view-gem) at
`0a50fe209d929c916c5664c6affd0f4977c6b012` (MIT, see `LICENSE`) so the peripheral art can be changed.

Local changes:

- `assets/doge.c`: 30-frame doge spin, generated from `entry.gif` with `gif2nv.py`
  (1 bpp, ordered dither, 69x68 stored rotated 90° clockwise like `crystal.c`).
- `widgets/animation.c`: plays `doge_frames` when `CONFIG_NICE_VIEW_GEM_ART_DOGE=y` (default),
  rests `CONFIG_NICE_VIEW_GEM_ANIMATION_PAUSE_MS` between loops, and stops while the half is idle.
- `Kconfig.defconfig` / `CMakeLists.txt`: the two options above; crystal is still available with
  `CONFIG_NICE_VIEW_GEM_ART_DOGE=n`.
