# Windows resume-broadcast coalescing validation

Validated December 29, 2026.

The installed Windows screensaver lifecycle test now queues the critical, suspend, and automatic resume classifications in one message-loop turn. It verifies that the existing 350 ms debounce performs one renderer reconstruction, that the pre-suspend renderer exits, and that the replacement remains the same process after an additional 800 ms pump. The fullscreen controller remains alive; the test continues to check session-lock cleanup.

Test-only change: `tests/windows_screensaver_test.ps1`. No production behavior, installer, updater, preferences, saved scenes, trust material, or release metadata changed.

Exact-head no-publication validation for commit `e8853b15ab6d97a8b72002748f870858c7da8227` passed:

- [Native screensaver lifecycle workflow 51975790763](https://github.com/nortja/Living-earth-3d/actions/runs/51975790763): build, Linux native, Windows MSVC, PowerShell 5.1 updater/signature and installer checks, actual Screen Saver Settings, embedded preview, and installed saver lifecycle all passed.
- [Camera Linux/Windows workflow 51975790740](https://github.com/nortja/Living-earth-3d/actions/runs/51975790740): both platform jobs passed.
- [Screensaver/installer workflow 51975790801](https://github.com/nortja/Living-earth-3d/actions/runs/51975790801): build, Windows, and desktop jobs passed.

These are software-rendered CI and simulated power-message checks. They do not establish physical Windows sleep/wake, Dell U4919DW GPU/DPI, mixed-DPI movement, monitor hot-plug, or overnight operation.

PR [#32](https://github.com/nortja/Living-earth-3d/pull/32) merged as [commit 20d1b68](https://github.com/nortja/Living-earth-3d/commit/20d1b68284c4b007095cc29a9eaab50a807754f3). Production remains 0.25.1. No installer, update manifest/signature, pinned updater trust key, preferences, or saved scenes changed; no release was published.
