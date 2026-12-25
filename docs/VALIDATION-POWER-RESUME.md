# Validation: Windows power-resume recovery

Validated December 25, 2026 on the merged pull-request head before merge.

## Change

The fullscreen native screensaver no longer stops on `PBT_APMSUSPEND`. Critical, suspend, and automatic resume broadcasts reset the input-dismiss grace baseline and schedule the existing debounced full topology/renderer rebuild. Preview mode is excluded. Existing complete monitor enumeration, bounded transient retry, renderer cap, graceful child shutdown, job-object cleanup, and session handling remain in place.

The Windows lifecycle harness now verifies that a synthetic suspend retains the fullscreen controller and renderer, automatic resume replaces the renderer without terminating the controller, and session lock still cleans up the resumed renderer.

## Exact-head CI evidence

All listed workflows completed successfully for commit `3ef7b28d5b1d4a7b73854952c579529e33649d3d`:

- [Camera Linux/Windows source and native regressions](https://github.com/nortja/Living-earth-3d/actions/runs/51621219669) — both jobs passed.
- [DPI recovery, native build, installed Windows desktop and screensaver validation](https://github.com/nortja/Living-earth-3d/actions/runs/51621219655) — build, desktop, and Windows jobs passed. Windows included MSVC policy tests, PowerShell 5.1 updater/signature checks, installer checks, actual Screen Saver Settings selection, embedded preview, and saver lifecycle.
- [Native screensaver lifecycle validation](https://github.com/nortja/Living-earth-3d/actions/runs/51621219673) — build, desktop, and Windows jobs passed, including MSVC policy tests and installed Windows preview/lifecycle.

These are disposable CI/software-rendering results. They do not establish physical Windows sleep/wake behavior, Dell U4919DW GPU/DPI behavior, mixed-DPI movement, monitor hot-plug, or overnight reliability.

No installer, update manifest, detached signature, pinned updater trust key, preferences, or saved scenes changed. No release was published.
