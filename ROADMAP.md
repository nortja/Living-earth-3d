Additional validated follow-up, December 31, 2026: extended the selected camera viewer's Last-Modified IMF-fixdate regression coverage with valid dates at the Gregorian 400-year boundaries 2800 and 4000 and the maximum supported year 9999, plus weekday-mismatch rejection cases at the year boundaries. This is test-only; camera parsing, request headers, ETag priority, 304 gating, freshness semantics, updater, installer, preferences and saved scenes are unchanged. [PR #33](https://github.com/nortja/Living-earth-3d/pull/33) merged as [commit 58298fc](https://github.com/nortja/Living-earth-3d/commit/58298fc6915015802bc683ff7f494b60308f2b41). Exact-head pinned Godot camera workflow [52793686831](https://github.com/nortja/Living-earth-3d/actions/runs/52793686831) passed Linux and Windows jobs; no-publication native screensaver lifecycle workflow [52793686781](https://github.com/nortja/Living-earth-3d/actions/runs/52793686781) passed build, Windows and desktop jobs, including MSVC policy tests, Windows PowerShell 5.1 updater/signature and installer-update checks, Screen Saver Settings, embedded preview, saver lifecycle and installed desktop validation. No new installer or authenticated update was published. Production remains 0.25.1; physical Dell GPU/DPI, real sleep/wake, mixed-DPI movement, monitor hot-plug and overnight behavior remain field checks.\n\n# Living Earth 3D — current roadmap
Additional validated follow-up, November 28, 2026: native Windows screensaver startup and topology rebuilds now retry transient `EnumDisplayMonitors` API failures and empty inventories up to three total attempts, with 50 ms and 100 ms waits. Callback failures (invalid monitor geometry or host creation) abort immediately; partial unstarted host windows are destroyed before retry; no renderer or session notification starts until a complete, non-empty inventory is accepted; exhausted retries remain fail-closed. The four-renderer cap, 350 ms display debounce, job-object cleanup, preferences and updater are unchanged. [PR #24](https://github.com/nortja/Living-earth-3d/pull/24) merged as [commit 5892a7c](https://github.com/nortja/Living-earth-3d/commit/5892a7ca36118f72522e71f22dfce9b76226f7e3). No-publication Linux/Windows workflow [46051895392](https://github.com/nortja/Living-earth-3d/actions/runs/46051895392) passed all build, desktop and Windows jobs: 26 Godot 4.6.3 source suites; fresh Windows application, embedded-pack, native `.scr` and test-installer builds; native Linux exploration/camera/screensaver render and preview/fullscreen budget suites; native policy tests compiled/run with GCC and MSVC; Windows PowerShell 5.1/PowerShell 7 updater checks, installation/rollback and upgrade from 0.24.0, actual Screen Saver Settings selection, embedded preview and ten-minute software-rendered saver lifecycle; and the seven-size installed desktop framebuffer matrix including 3840×1080, plus monitor-query-cost checks. Software-rendered CI is not physical Dell GPU/DPI or hot-plug validation. No installer, update manifest/signature, pinned trust key, preferences or saved scenes changed; production remains 0.25.1. Physical Dell GPU/DPI, mixed-DPI movement, monitor hot-plug, real sleep/wake and overnight operation remain field checks. [Validation](docs/VALIDATION-MONITOR-ENUMERATION-RETRY.md).


Updated 2026-11-28. Latest released baseline: 0.25.1 (synchronized Moon zoom and personal cinematic Scene Library, with pointer-out clean view, optional Moon, offline 4K Milky Way, lunar calendar, tours, regional infrared and explicit Windows idle setup). One Windows installer, then authenticated automatic updates; the base Earth remains useful offline.

Additional validated follow-up, November 25, 2026: the selected camera viewer now requires a Last-Modified IMF-fixdate weekday to agree with the parsed Gregorian date before using it as an `If-Modified-Since` validator. This supplements the existing fixed-width, time, year and calendar-day checks; ETag priority, one-validator-only behavior, the allowlist, 304 gating and image/freshness semantics are unchanged. Regression coverage includes 1601-01-01, the 2000 century leap day, and mismatched weekday/date pairs. [PR #22](https://github.com/nortja/Living-earth-3d/pull/22) merged as [commit f96152c](https://github.com/nortja/Living-earth-3d/commit/f96152c736f63a80c7f31433be2f583a0e9097b0). Pinned Godot 4.6.3 Linux/Windows workflow [45676870010](https://github.com/nortja/Living-earth-3d/actions/runs/45676870010) passed 414 camera assertions per OS (57 viewer, 253 revalidation, 26 expansion, 78 wall) and native camera-age renders on both platforms. Linux used virtual-desktop renders at 870×612, 2496×1664 and 3840×1080; Windows used checksum-pinned test-only software OpenGL at 870×612. No installer, update manifest/signature, pinned trust key, preferences or saved scenes changed; production remains 0.25.1. Physical Dell GPU/DPI, mixed-monitor movement, provider freshness and sleep/wake remain separate field checks. [Validation](docs/VALIDATION-CAMERA-WEEKDAY.md).

Additional validated follow-up, November 26, 2026: corrected the camera Last-Modified weekday calculation so Gregorian leap years include February 29 in month offsets for dates after February, not only for February inputs. Added March 1 regression cases for leap years 2024 and 2000 and non-leap century 1900. [PR #23](https://github.com/nortja/Living-earth-3d/pull/23) merged as [commit 8b4b3c3](https://github.com/nortja/Living-earth-3d/commit/8b4b3c30ed1e73aa0b69b7b9503f54b6f03f7c25). Pinned Godot 4.6.3 Linux/Windows workflow [45879310762](https://github.com/nortja/Living-earth-3d/actions/runs/45879310762) passed 417 camera assertions per OS (57 viewer, 256 revalidation, 26 expansion, 78 wall) and native camera-age rendering on both platforms. An independent Gregorian cross-check covered all 3,067,671 dates from 1601-01-01 through 9999-12-31 and matched Python's calendar weekday for every date. A broader no-publication screensaver/installer workflow [45879310922](https://github.com/nortja/Living-earth-3d/actions/runs/45879310922) was still in progress at this documentation update and is not counted as passed. No installer, update manifest/signature, pinned updater trust key, preferences or saved scenes changed; production remains 0.25.1. Physical Dell GPU/DPI, mixed-monitor movement, provider freshness and sleep/wake remain separate field checks. [Validation](docs/VALIDATION-CAMERA-WEEKDAY.md).

## Validated source awaiting release

Additional validated follow-up, November 24, 2026: the selected periodic-image camera viewer now falls back to `If-Modified-Since` when a validated cached image has no valid ETag and the provider's Last-Modified value passes fixed-width IMF-fixdate and calendar checks. ETag remains preferred; only one conditional validator is sent. A 304 is accepted only when the current request actually carried a valid validator, and it retains the original texture/retrieval time while reporting the check separately and preserving monotonic unchanged-image age. Display-only provider strings remain display-only; capture time is still explicitly unverified. [PR #21](https://github.com/nortja/Living-earth-3d/pull/21) merged as [commit 1aff5a6](https://github.com/nortja/Living-earth-3d/commit/1aff5a61f7853363a38a21b45526e860e086eff2). Targeted pinned-Godot Linux/Windows workflow [45465869474](https://github.com/nortja/Living-earth-3d/actions/runs/45465869474) passed 410 camera assertions per OS (57 viewer, 249 revalidation, 26 expansion, 78 wall) and native camera-age viewer renders on both platforms. Windows used 870×612 test-only software OpenGL; Linux rendered 870×612, 2496×1664 and 3840×1080 in a virtual desktop. No installer, update manifest/signature, pinned updater trust key, preferences or saved scenes changed; production remains 0.25.1. Physical hardware and release-delivery gates remain separate. [Validation](docs/VALIDATION-CAMERA-LAST-MODIFIED.md).


Additional validated follow-up, November 23, 2026: a failed DPI-only `WM_DPICHANGED` host update now schedules the existing 350 ms debounced full-topology rebuild instead of immediately terminating the saver. Monitor lookup, monitor-info, physical-bounds and host-reposition failures share this fallback; the rebuild still requires complete, non-empty monitor enumeration and remains fail-closed on partial coverage. The current host/renderer remain until the bounded fallback begins. [PR #20](https://github.com/nortja/Living-earth-3d/pull/20) merged as [commit 2671cf3](https://github.com/nortja/Living-earth-3d/commit/2671cf3cfd37b4c2cbe9bac584f22d82e0c6f4d3). No-publication workflow [45054381856](https://github.com/nortja/Living-earth-3d/actions/runs/45054381856) passed: 74 GCC C++17 screensaver policy assertions; 26 Godot source suites; MinGW-w64 Windows `.scr` cross-build; Linux native display/camera/screensaver renders; Windows PowerShell 5.1 updater checks (211 status, 16 security), installer upgrades/rollback with user-data preservation, actual Screen Saver Settings selection, embedded Earth preview, 605-second software-rendered saver soak, synthetic successful DPI/topology/suspend/lock/session-end tests, and seven installed Windows framebuffer sizes including 3840×1080 on llvmpipe. The Windows job did not inject failures into the Win32 DPI lookup/reposition APIs to exercise the new fallback end-to-end; those failure decisions are covered by the native policy assertions. Physical Dell U4919DW GPU/DPI, real mixed-DPI movement/hot-plug, sleep/wake and overnight behavior remain field checks. No installer, signature or authenticated feed changed. [Validation](docs/VALIDATION-DPI-RECOVERY-FALLBACK.md).

Development candidate, November 22, 2026: a failed DPI-only `WM_DPICHANGED` host update now schedules the existing 350 ms debounced full-topology rebuild rather than immediately terminating the saver. Monitor lookup, physical-bounds validation and `SetWindowPos` failures share this fallback; the rebuild still requires a complete non-empty monitor inventory and remains fail-closed on partial enumeration. Existing renderers stay alive until the fallback begins, and no extra process, network access, preference, installer or updater behavior is introduced. Deterministic native policy tests and the full no-publication Linux/Windows screensaver pipeline are pending. Physical Dell GPU/DPI, real mixed-DPI movement/hot-plug, sleep/wake and overnight behavior remain field checks.

Additional validated follow-up, November 21, 2026: the opt-in local display recording now reports actual monitor-topology sample count, maximum active-time gap, and gaps longer than 1.5 seconds alongside the nominal one-second cadence. This makes sampling interruptions visible without claiming that changes occurring entirely between polls can be recovered. The schema-1 addition is local-only and does not change preferences, network behavior, release version or updater trust material. [PR #19](https://github.com/nortja/Living-earth-3d/pull/19) merged as [commit 204fefb](https://github.com/nortja/Living-earth-3d/commit/204fefb37a4ea0e7896e30b1adbed9ef05696a4b). The dedicated Linux/Windows source/native workflow [44935590020](https://github.com/nortja/Living-earth-3d/actions/runs/44935590020) passed: 66 performance assertions per OS, six Linux native display sizes through 5120×2880 and a Windows 870×612 software-rendered native report. Camera regressions passed on both OSes in [44935594818](https://github.com/nortja/Living-earth-3d/actions/runs/44935594818): 393 assertions per OS plus native camera-age rendering. The first candidate attempt exposed a stale assertion against the prior limit wording; it was corrected and the final workflow passed. Physical Dell U4919DW GPU/DPI, real mixed-DPI movement/hot-plug, Windows sleep/wake and overnight behavior remain field checks. No installer, signature or authenticated feed was changed. [Validation](docs/VALIDATION-MONITOR-SAMPLING.md).

Additional validated follow-up, November 20, 2026: the native Windows screensaver now checks the `EnumDisplayMonitors` return value during startup and `WM_DISPLAYCHANGE` rebuilds, rejecting empty or partial monitor inventories before any renderer starts and using the existing controlled cleanup path. [PR #18](https://github.com/nortja/Living-earth-3d/pull/18) merged as [commit a7afa20](https://github.com/nortja/Living-earth-3d/commit/a7afa207bda7b1853fcdf55238473c1177fd2df2). Full no-publication workflow [44587850218](https://github.com/nortja/Living-earth-3d/actions/runs/44587850218) passed: 26 Godot source suites, 69 native policy assertions on Linux and Windows MSVC, fresh application/native .scr/test-installer builds, Linux native render suites, Windows PowerShell 5.1 updater-status/security tests, install/rollback with user-data preservation, Screen Saver Settings, embedded preview and ten-minute software-rendered saver soak, plus the installed desktop framebuffer matrix and monitor-query-cost checks. Camera regressions passed separately in [run 44588063036](https://github.com/nortja/Living-earth-3d/actions/runs/44588063036). The synthetic policy tests do not force the real Windows API to fail. Physical Dell U4919DW GPU/DPI, real mixed-DPI movement/hot-plug, machine sleep/wake and overnight operation remain field checks. No production installer, signature or authenticated feed was changed. [Validation](docs/VALIDATION-MONITOR-ENUMERATION.md).

Additional validated follow-up, November 18, 2026: native screensaver startup, WM_DISPLAYCHANGE rebuilds, and DPI-only WM_DPICHANGED now share an overflow-safe monitor extent helper. It rejects zero, reversed, and greater-than-INT_MAX rectangles before conversion, handles negative origins without signed overflow on LLP64/LP64, and leaves both output dimensions zero on failure. The no-publication Linux/native and installed Windows workflow passed: 59 screensaver argument/geometry assertions, fresh Godot 4.6.3 application and native .scr build, native saver renders, Windows install/rollback and user-data preservation, Screen Saver Settings, actual embedded preview and ten-minute software-rendered soak, synthetic DPI/topology/suspend/lock/session-end tests, and seven software-rendered framebuffer sizes including 3840×1080. [Validation](docs/VALIDATION-MONITOR-EXTENTS.md) and [run 44373688324](https://github.com/nortja/Living-earth-3d/actions/runs/44373688324). This does not establish physical Dell GPU/DPI, mixed-DPI movement, hot-plug, machine sleep/wake, or overnight behavior. No installer, authenticated feed, trust key, preferences, or saved scenes changed.

Additional test-only follow-up, November 18, 2026: monitor extent tests now cover the exact accepted INT_MAX width/height boundary, reject INT_MAX+1 on both axes, and assert that failed conversions leave both output dimensions zero. The full screensaver argument suite passed locally on LP64 with strict C++17 warnings and again with UBSan/signed-overflow instrumentation: 63 assertions, zero failures. Merged in [PR #17](https://github.com/nortja/Living-earth-3d/pull/17) / [commit 200eff4](https://github.com/nortja/Living-earth-3d/commit/200eff4a6be4ae809f370f62fec3203ee3338b22). No second Windows workflow was run for these four test-only additions; the unchanged runtime helper and installed screensaver remain covered by [run 44373688324](https://github.com/nortja/Living-earth-3d/actions/runs/44373688324). No runtime behavior, installer, or authenticated feed changed.

Additional validated follow-up, November 15, 2026: the native Windows screensaver host now explicitly allows `WM_QUERYENDSESSION` and waits for `WM_ENDSESSION` with a committed end-session flag before stopping. A canceled query/end-session leaves the saver and renderer running; a committed logoff/shutdown enters the existing graceful renderer-close and job-object cleanup path. Cross-platform C++ policy assertions and the installed Windows software-rendered lifecycle harness cover query, cancellation and committed shutdown. This does not simulate an actual user logoff or prove physical sleep/wake behavior. No installer or authenticated update feed changed. [Validation](docs/VALIDATION-SCREENSAVER-ENDSESSION.md).


Additional validated follow-up, November 14, 2026: Camera Wall now treats a 30-second-or-longer frame gap as a possible sleep/renderer interruption. It cancels in-flight requests and rejects late callbacks, retains validated images and freshness/failure context, then re-arms overdue sources with deterministic two-second spacing while preserving each current retry interval and the two-request cap. Sources that were not yet due retain their remaining interval. Linux and Windows each passed 391 targeted camera assertions (57 viewer, 232 revalidation, 26 expansion, 76 wall) plus native camera viewer rendering in [run 43626827474](https://github.com/nortja/Living-earth-3d/actions/runs/43626827474). Linux rendered 870×612, 2496×1664 and 3840×1080; Windows rendered 870×612 with checksum-pinned test-only software OpenGL. This is a frame-gap heuristic, not proof of a physical Windows sleep/wake event. No installer or authenticated update feed changed; physical Dell, monitor, sleep/wake and overnight checks remain field work. [Validation](docs/VALIDATION-CAMERA-RESUME-GAP.md).


Additional validated follow-up, November 13, 2026: Camera Wall now staggers initial and resumed automatic image requests in deterministic two-second intervals, while retaining the global two-request cap and unchanged manual-refresh behavior. This avoids making every allowlisted source due in the same frame when the wall opens or returns from focus/offscreen suspension. Linux and Windows each passed 384 camera assertions (57 viewer, 232 revalidation, 26 expansion, 69 wall) plus native viewer rendering in [run 43480222929](https://github.com/nortja/Living-earth-3d/actions/runs/43480222929). Linux rendered 870×612, 2496×1664 and 3840×1080; Windows rendered 870×612 with checksum-pinned test-only software OpenGL. This is source/native validation only; no installer or authenticated update feed changed. [Validation](docs/VALIDATION-CAMERA-WALL-STAGGER.md).

Unreleased validated follow-up: camera unchanged-image age uses monotonic elapsed time, so UTC clock corrections do not alter delay warnings; the warning also remains visible when a refresh fails and the last good image is retained. Targeted Linux/Windows source and native viewer checks passed in [run 42497968977](https://github.com/nortja/Living-earth-3d/actions/runs/42497968977). A fresh versioned installer and full delivery gates are still required. [Validation](docs/VALIDATION-CAMERA-AGE.md).

Additional validated follow-up: camera refresh failures now identify network errors, HTTP status codes, invalid first-response 304s, empty/oversized bodies and unsupported or undecodable JPEGs. A previously validated image, its retrieval timestamp and unchanged-age warning remain visible; a successful 200 or valid 304 clears the failure reason. Linux and Windows each passed 362 targeted camera assertions and the native viewer render passed in [run 42879035400](https://github.com/nortja/Living-earth-3d/actions/runs/42879035400). This is source/native validation only; a new installer and all documented delivery gates remain required. [Validation](docs/VALIDATION-CAMERA-FAILURE-STATES.md).

Additional validated follow-up: the selected camera viewer now detects the native window's minimized state, cancels any in-flight refresh, invalidates late callbacks, and resumes on restore. The last-good image, retrieval time, failure reason and monotonic unchanged-age warning remain visible; suspended error messaging no longer promises background retries. Linux and Windows each passed 369 targeted camera source assertions plus native viewer transition renders in [run 43077965673](https://github.com/nortja/Living-earth-3d/actions/runs/43077965673). This is targeted source/native validation only; a new installer and all documented delivery gates remain required. [Validation](docs/VALIDATION-CAMERA-MINIMIZE.md).

Additional validated follow-up: selected-camera viewing and Camera Wall now cancel in-flight requests when the application window loses focus, reject late callbacks, preserve last-good images and retrieval/age/failure context, and resume the existing bounded refresh schedule on focus return. Focus and minimize states combine so neither can accidentally resume background work; Camera Wall remains capped at two simultaneous requests. Linux and Windows each passed 380 camera assertions and native viewer rendering in [run 43279715216](https://github.com/nortja/Living-earth-3d/actions/runs/43279715216). Linux rendered 870×612, 2496×1664 and 3840×1080; Windows rendered 870×612 using checksum-pinned test-only software OpenGL. This is source/native validation only; a new installer and full delivery gates remain required. [Validation](docs/VALIDATION-CAMERA-FOCUS.md).

## Release 0.25.1 — interruption reliability

- Manual Scene Library Next now obeys modal/minimize/screensaver interruption while playback is paused. The separately versioned candidate passed fresh 2,521 source assertions, seventeen native suites, legacy/current 0.25.0 upgrades, preservation after rollback, seven Windows framebuffers and a 605-second saver soak in run 41870662412.
- Exact public installer and pinned-key signed metadata verified before authenticated feed promotion. Production Windows updater roundtrip [42062505671](https://github.com/nortja/Living-earth-3d/actions/runs/42062505671) passed. [Validation](docs/VALIDATION-0.25.1.md).

## Completed

- [x] Single double-clickable, per-user Windows installer with desktop/Start menu shortcuts and uninstall support. No ZIP, terminal or separate Godot runtime for users.
- [x] User confirmed 0.5.3 installed and automatic updates enabled.
- [x] Authenticated updates: pinned release signature, bounded download, installer/file hashes, background checks, pause/resume, apply on normal exit and an Update and restart now action. Production-feed download/cancellation/normal-exit install passed Windows CI; handled-install failures restore previous files and version metadata. Private signing key stays outside git/CI.
- [x] Animated Earth introduction, slow startup rotation, drag inertia, wheel/double-click zoom, reset and fullscreen.
- [x] Genuine 2K/4K Earth imagery, night lights, atmosphere, independent artistic clouds, optional artistic stars and Moon.
- [x] Native-resolution proportional Earth and responsive controls. Saved Automatic/100–200% interface sizes, safe resizing, GPU/display reporting and 30/60 FPS caps. Physical Dell DPI/performance testing remains separate.
- [x] Optional original offline ambient sound, saved volume and smooth fades; off by default. Screensaver stays silent.
- [x] Offline atlas, coordinates, six curated destinations, favorites, surprise destinations and timed journeys.
- [x] On-request worldwide place search and USGS earthquakes, with retrieval/cache/error states. These are periodic/requested data, not a continuous live feed.
- [x] Six screensaver styles and returnable fullscreen preview. Native Windows preview and per-monitor hosts are implemented in 0.8.0; physical mixed-DPI coverage remains a field test.

## Previous release — 0.5.4

- [x] Replace app/installer/uninstaller artwork with a cleaner Earth icon and seven native icon sizes. Shortcuts use a versioned ICO path; installation notifies Windows that icons changed. Existing pinned taskbar icons may require field verification.
- [x] Fix camera selection: three NPS image cameras open an actual in-app viewer, rather than only moving the globe. Five video/seasonal entries visibly open official websites.
- [x] Add loading/error feedback, refresh, optional once-per-minute refresh while open, provider attribution, retrieval/source timestamp labels, retained-image warning and unchanged-frame warning.
- [x] Cancel requests on close/selection change/screensaver preview; prevent old responses from appearing under a different camera name. Keep network access opt-in through camera selection.
- [x] Publish the Windows-tested installer and signed 0.5.4 feed.
- [x] User reported the update installed nicely and Camera Wall/cameras work on Windows (2026-10-20).

## Previous release — 0.6.1

- [x] Failed-camera polling: 1/2/4/8-minute retries, recovery to one minute, correct manual/automatic state messages.
- [x] Camera Wall: 1/2/4/6/9-view responsive layouts, aspect-preserving tiles, focused viewer, eight saved collections, shared duplicate-source downloads and at most two concurrent requests. Three unique image sources currently available; no embedded video.
- [x] Stop offscreen, minimized, focused-away, closed and screensaver-hidden wall downloads.
- [x] Optional current UTC sunlight and seasonal day/night boundary. Offline approximate NOAA calculation; saved setting; geometric orientation remains correct during cinematic rotation. Device clock must be correct.
- [x] 400 headless behavior/layout checks, 16 update-security checks, native Linux wall/globe/intro renders, three real NPS image retrievals and Windows icon-resource verification.
- [x] Windows installation/rollback and updater-security checks passed; public installer verified and signed feed promoted. Production signed-feed staging, cancellation, normal-exit installation and file verification also passed on Windows; see release validation.

## Previous release — 0.7.0

- [x] Reuse the development-track wonder/history prototypes while preserving main's authenticated updater and working cameras.
- [x] Discover/Search/History/Saved sections, twelve sourced daily wonders, fifty local saved places and visible save feedback.
- [x] Historical-era site filtering for Giza/Rome/Tikal with persistent modern-imagery disclosure.
- [x] On-request Open-Meteo point-model weather, units, model/retrieval timestamps, bounded cache/expiry, retained-data context and request cancellation.
- [x] Six screensaver styles; expanded wonder journeys and saved-sunlight restoration.
- [x] Giant Forest in-app image camera; north-oriented polar navigation; readable favorite actions.
- [x] 464 local checks, 16 update-security checks, real weather/four-camera retrievals and native layouts through 5K.
- [x] Windows upgrades/rollback from 0.5.2 and 0.6.1, public installer verification and signed-feed promotion. Production-feed staging, cancellation, normal-exit installation and payload verification also passed on Windows.

## Previous release — 0.9.0

- [x] Discovery, curated, saved and search journeys automatically show a named destination card, story/context, approximate coordinates, arrival confirmation and clear next actions.
- [x] Camera journeys and saved known camera destinations open their viewer; closing it retains destination context. External camera pages report launch status and offer an official-source retry.
- [x] 488 behavior/layout checks and six native arrival render sizes; fresh application export, Windows upgrade/rollback from 0.5.2 and 0.8.0 and native screensaver lifecycle gates.
- [x] Published verified installer and authenticated update; production staging, cancellation, normal-exit installation and installed-file verification passed on Windows.

## Previous release — 0.8.0

- [x] Native screensaver launcher, strict preview argument handling, embedded-mode budget and per-monitor host implementation.
- [x] Actual Windows embedded preview/render/lifecycle tests and upgrade/rollback from 0.5.2 and 0.7.0.
- [x] Published verified installer and authenticated update. Production signed-feed staging, cancellation, normal-exit installation and payload verification passed on Windows.

## Previous release — 0.12.2

- [x] Eight verified in-app periodic-image feeds and four official external venues; searchable camera catalog, image-only filter and different-camera wall fill.
- [x] Provider-specific refresh/backoff, slower-feed unchanged warnings and bounded wall textures.
- [x] Twelve licensed offline discovery photographs with visible creator/license/source credit and full viewer; ten sourced historical teaching contexts on modern imagery.
- [x] Optional sixteen-place Open-Meteo model layer, dated clickable points, units, cache validation and stale/offline states. Manual requests only; no device location or native-saver service.
- [x] Local five-active-minute performance recording and JSON display report; unavailable release engine-memory counters explicitly represented as null.
- [x] Interrupted-journey status and Full Earth destination cleanup. Existing destination and camera handoffs preserved.
- [x] Fresh export/native/Windows package gates, authenticated 0.12.2 feed promotion and production staging/cancellation/normal-exit update roundtrip (successful second attempt; initial filesystem deferral retained as open evidence).

## Previous release — 0.12.3

- [x] Actual Windows settings action, explicit per-user Earth selection, native dropdown name, visible failure states, fullscreen handoff and Start menu shortcut.
- [x] Ownership-aware screensaver unregister on uninstall; saved wait time/resume-password preferences retained.
- [x] Atomic updater status replacement, bounded reader-lock retries and advisory failure handling; 211 status checks and 16 security checks pass on each Windows PowerShell runtime.
- [x] Fresh source/native/build gates, actual Windows settings/dropdown and upgrade/rollback checks, installed desktop validation and ten-minute native preview/lifecycle soak.
- [x] Verified public installer and authenticated feed promotion. Production signed-feed download/staging, cancellation and normal-exit installation also passed; see [validation](docs/VALIDATION-0.12.3.md).

## Development follow-up — 2026-10-31

- Local display-report export now includes all attached monitors (pixel size, desktop position, DPI, scale and refresh), plus the active screen index. This is additive diagnostic evidence for mixed-DPI and monitor moves, not a hardware pass/fail result.
- Godot 4.6.3 import and 315 headless checks passed: performance (25), interface (47), explorer (56), UI scale (187). Native monitor-inventory assertions were added to the existing render harness but have not run in this environment. Windows/native packaging and release checks subsequently passed for 0.12.4; see its validation document.
- A daily continuation run is configured for around 8 AM America/Los_Angeles. It must skip overlapping work and promote updates only after the existing release gates.

## Previous release — 0.12.4

- [x] Reuse validated unchanged camera textures without changing retrieval, source-time, failure recovery or delayed-image warnings.
- [x] Refresh monitor details/frame budget after changes on the same monitor; handle non-finite and fractional refresh values safely.
- [x] Export attached-monitor geometry, DPI, scale, refresh and active screen index in the optional local report.
- [x] Fresh 757 source checks, native layouts through 5K, Windows upgrades/rollback/settings, actual installed desktop and a 605-second preview/lifecycle soak passed. Public installer downloaded and verified; exact manifest signed with the existing trust key. Production signed-feed staging/cancellation/normal-exit roundtrip also passed on Windows.
- [x] Continued into 0.13.1; 0.13.0 was superseded before feed promotion.

## This release — 0.19.0

- [x] Temporary offline ±12-hour UTC sunlight simulation in fifteen-minute steps, with Now/Finish, selected-place geometric Sun height and daylight/twilight labels.
- [x] Preserve lighting preferences and retained satellite texture/date; restore on close/navigation and clear simulated time before screensaver preview. No feature-triggered provider requests, clock changes or preference writes.
- [x] 1168 source checks, seven strict native sunlight layouts through 5K, full Windows upgrade/rollback/settings/installed-desktop/framebuffer gates and 605.2-second native preview/lifecycle soak passed in run 41326613347.
- [x] Independent public verification run 41328300602 passed; exact installer and four-file metadata checked locally, signature independently verified against pinned key, authenticated source/feed promoted atomically.
- [x] Final production Windows updater roundtrip 41328629723 passed authenticated staging, cancellation, normal-exit installation and installed-file verification; see [validation](docs/VALIDATION-0.19.0.md).

## Previous release — 0.18.2

- [x] Loaded weather filter/picker fully visible at small sizes; compact primary actions preserve source/status, toggle, units and all request rules.
- [x] Reproduced the old 800×600 clipping, then passed all 1118 source checks, seven native layouts and actual installed Windows visibility checks.
- [x] Full source/security/export/native, Windows upgrades/rollback/settings, five-minute installed recording, exact 1080p/ultrawide/4K/5K framebuffers and 605.2-second native preview/lifecycle passed in run 41232467353.
- [x] Public installer/source provenance and pinned-key signature verified; authenticated source/feed promoted after successful 0.18.1 production update. 0.18.2 production Windows updater roundtrip passed; see release validation.
- [x] Supplemental one-hour frozen 0.16.0 and 0.18.0 native Linux runs completed with zero failures; current 0.18.2 thirty-minute run also completed with zero failures.

## Previous release — 0.18.1

- [x] First offline search result fully visible, compact first/middle-page controls and explicit input/fixture consistency.
- [x] Recording monitor index sampled at the report poll, with one-active-second latency stated; quality/cap/viewport/scale/window fields remain per-frame. No speedup claim is inferred from VM comparisons.
- [x] 1117 source checks; complete Windows upgrade/rollback/settings, installed resources/recording and exact 1080p/ultrawide/4K/5K framebuffer matrix; 605.1-second preview/lifecycle passed in run 41231442929.
- [x] Public installer/source provenance and pinned-key signature verified; authenticated source/feed promoted after successful 0.18.0 production update. 0.18.1 production Windows updater roundtrip passed; see release validation.
- [x] Compact weather patch 0.18.2 passed fresh loaded-place visibility and full release gates.

## Previous release — 0.18.0

- [x] Explicit chosen-file JSON backup and non-replacing merge of saved places, with duplicate/capacity feedback, strict validation and 50-place bound.
- [x] Failed imports preserve preferences; flushed temporary exports precede rename; no automatic import/upload/provider request; chooser released for preview.
- [x] 1115 source checks, native backup layouts and full Windows upgrades/rollback/settings, compiled chosen-file callbacks/actual file merge, five-minute recording and 605-second preview/lifecycle passed in run41229309398.
- [x] Public provenance/bytes and pinned-key signature verified; authenticated source/feed promoted after successful 0.17.0 production update. 0.18.0 production Windows updater roundtrip passed; see release validation.
- [x] Follow-up 0.18.1 passed fresh first-result, monitor-sampling and current-package Windows framebuffer gates.

## Previous release — 0.17.0

- [x] Natural Earth 243-city reference dataset merged with original atlas; original coordinates retained, matching aliases merged and nearby landmarks kept distinct.
- [x] Local country/code/diacritic terms, ranked results, complete eight-result paging and separate coordinate/online search. Public-domain source, pinned hash and reproducible conversion recorded.
- [x] 1079 source checks, seven native layouts through 5K and full Windows upgrades/rollback/settings, installed resources/paging/recording and 605.1-second native preview/lifecycle passed in run 41228250585.
- [x] Public source/bytes and pinned-key signature verified; authenticated source/feed promoted after successful 0.16.0 production roundtrip. 0.17.0 production Windows updater roundtrip passed; see release validation.
- [x] Supplementary frozen 0.16.0 actual Windows framebuffer matrix passed at 1080p, ultrawide, 4K and 5K using explicit post-start resizing on a small virtual desktop; physical monitor/DPI checks remain separate.

## Previous release — 0.16.0

- [x] Bounded local recording contexts for quality, cap, viewport, UI scale, screen and window mode; exact frame/time totals and explicitly mixed overflow.
- [x] Readable Record/Save controls at small sizes; no upload, personal content or native-saver sampling.
- [x] 1058 source checks, six native layouts, Windows upgrades/rollback/settings, installed desktop/real five-minute export and 605.1-second native preview/lifecycle passed in run 41227593377.
- [x] Public bytes/source provenance and pinned-key signature verified; authenticated source/feed promoted after 0.15.0 production update passed. 0.16.0 production Windows updater roundtrip passed; see release validation.

## Previous release — 0.15.0

- [x] Previous seven UTC satellite days, yesterday by default, local selection until explicit Load and retained observation identity on failed/cancelled requests.
- [x] Readable, visible Offline Earth beside Load at small sizes; one-image memory bound and no automatic/native-saver requests.
- [x] 1049 source checks, actual October24 retrieval and four native layouts through 5K. Final Windows upgrade/rollback/settings, installed desktop and 605.1-second preview/lifecycle gates passed in run 41227218923.
- [x] Public installer provenance/bytes verified and pinned-key signed metadata promoted atomically. Production Windows updater roundtrip passed; see release validation.

## Previous release — 0.14.0

- [x] Expanded explicit Open-Meteo model sample to 32 sourced public places, local city/country filtering and correct navigation after filtering/omitted rows.
- [x] Ten-minute manual cooldown, fixed dataset/cache validation, no startup/native-saver downloads and preservation of preferences/bookmarks.
- [x] 1036 source checks, actual 32-place retrieval and seven native layouts through 5K. Final Windows upgrade/rollback/settings, installed desktop and 605.1-second native preview/lifecycle gates passed in run 41226878053.
- [x] Verified public installer/source provenance and pinned-key signed metadata promoted atomically; Production Windows updater roundtrip passed; see release validation.

## Previous release — 0.13.1

- [x] Optional requested previous-day NASA GIBS NOAA-20 / VIIRS surface, dated header/status, true no-data gaps, unshaded rendering, immediate offline return and native-saver exclusion.
- [x] Camera ETag/304 revalidation with original retrieval time, separate check time, retained source metadata and delay warnings; pre-decode bounded JPEG dimensions.
- [x] Initial satellite Load action visible in narrow windows, with source/native/installed-Windows assertions.
- [x] Native graphics preflight waits for a real frame plus a visible window, keeps its close deadline and retains failure logs. It runs only with an explicit validation flag.
- [x] Maintainer release-provenance/download verification with ten failure-path tests; no private key or installer execution in the verifier.
- [x] Local sixteen-suite coverage: 807 behavior/layout cases plus 200 malformed-image inputs. Actual eight-camera retrieval, conditional provider 304 and NOAA-20 retrieval/rendering passed.
- [x] Final complete Windows/native pipeline 41224574684 passed, public installer provenance/bytes verified and authenticated metadata promoted. Production Windows updater roundtrip passed; see release validation.

## Current continuation — 2026-11-01

User confirmed the download and automatic update worked and authorized further roadmap work and surprise additions. This is installed-delivery feedback; it does not establish mixed-DPI, sleep/resume or overnight behavior.

Released 0.19.0 adds **Sunlight explorer**: a temporary offline ±12-hour UTC lighting slider, geometric Sun height and selected-place daylight/twilight context. It restores the saved lighting choice and loaded satellite identity on close/navigation and excludes simulated time from screensaver preview. All release gates and independent public verification passed; the signed 0.19.0 feed is promoted. Production Windows updater roundtrip 41328629723 also passed.

| Stage | Deliverable | Completion condition |
| --- | --- | --- |
| Released | Sunlight explorer and clear simulation/return controls | Source/native/Windows/framebuffer/lifecycle gates, public bytes/signature and production updater passed |
| Next | Authorized continuous in-app video prototype | One documented-permission feed, supported Windows playback, bounded resources, pause/close/saver cleanup and network failure recovery |
| Released 0.22.0 | Requested regional NOAA infrared | Provenance and permitted redistribution, actual observation time/coverage, bounded opt-in retrieval, stale/offline fallback and GPU budget |
| Reliability alongside features | Physical Dell and mixed-display field checks; longer screensaver observation | Record actual scaling/monitor-move/sleep evidence without inferring hardware results from VM rendering |
| Later | Astronomical accuracy, verified higher-detail textures and distribution hardening | Documented accuracy/licenses, ordinary-PC targets, publisher signing and update-key migration plan |

See the bounded [video pilot](docs/VIDEO_PILOT.md) and [cloud imagery pilot](docs/CLOUD_IMAGERY_PILOT.md) for implementation and acceptance gates.

## Previous release — 0.21.0

- [x] Journey studio, Windows idle timer/secure-resume setup and removal of desktop keep-screen-on inhibition, NASA 4K lunar rendering and north-up Moon viewer, dated lunar cycles, traditional Hebrew festivals with sunset-date semantics and Israel/Diaspora schemes, and sourced celestial calendar. [Coverage/limits](docs/LUNAR_OBSERVATORY.md).
- [x] All 1,689 source checks and fourteen native render suites passed. Fresh Windows source/security/export, upgrades/rollback/settings, ten-minute/secure-resume readback, installed lunar/tour/calendar resources, five-minute recording, exact five-size framebuffer matrix and native preview/lifecycle soak passed in run 41333845054. Physical Dell/DPI/sleep/sign-in behavior remains field work.
- [x] Independent public delivery run 41335986912 and a separate local download/provenance/helper/checksum verification passed. Exact metadata signed outside git/CI and independently checked against the pinned key before atomic source/feed promotion. Production Windows updater roundtrip 41336561468 passed on its first attempt. [Validation](docs/VALIDATION-0.21.0.md).
- Initial automatic-approval publication block was explicitly resolved by the user's approval of this exact public repository and validated updater rollout. The source-only 0.20.0 draft was superseded, never feed-promoted.

## Next priorities


1. **Field validation:** user confirmed the download and automatic update worked on 2026-11-01; next observe new screensaver behavior, new desktop/taskbar icon, all camera states, visible-window restart, physical Dell scaling, frame times, memory, fullscreen, sleep/resume and monitor moves.
2. **Continuous video:** add authorized in-app streaming playback. Current NPS views are periodically refreshed camera images; other streams open the provider website. No continuous embedded video is delivered yet.
3. **Camera Wall:** eight image sources and bounded textures are implemented; prioritize authorized continuous-video playback and optimize further after actual Dell measurement.
4. **Living planet:** UTC sunlight is released; requested point-model weather is released in 0.7.0. Sixteen-place model weather points are released in 0.12.2. A requested, dated previous-day NASA satellite mosaic is implemented in 0.13.1. Expanded to 32 model points in 0.14.0. Next: licensed current cloud refresh and coverage guided by actual use. Default clouds/Moon/stars remain cinematic; the satellite view shows observed imagery only for its stated date.
5. **Screensaver integration:** Native /p preview and per-monitor hosts are released. Next: physical /s mixed-DPI/monitor checks, lock/sleep/resume, performance and overnight hardware tests. One-hour Linux renderer and Windows preview foundation tests supplement the current-package gates; they do not establish physical hardware behavior.

## Updater resilience follow-up

- [ ] Reproduce the intermittent production-roundtrip staging filesystem deferral from run 39536745077 attempt 1. Attempt 2 passed unchanged. Investigate transient file contention and bounded atomic status-write replacement without weakening signature/hash checks or active-app protection.
- Released in 0.12.3: atomic status replacement, bounded I/O retries and advisory failure handling. 205 local status checks and 211 Windows status checks per runtime pass, alongside 16 security checks. Windows reader-contention, package and release gates passed; see [status resilience](docs/UPDATER_STATUS_RESILIENCE.md). Original production deferral cause remains unconfirmed.

## Later / dependent work

- [ ] Actual satellite orbits and accurate astronomical positions, with timestamps and accuracy limits.
- [ ] Source-verified 8K imagery, documented distribution rights and integrated-GPU performance targets. No upscaling marketed as new detail.
- [ ] Terrain/scattering improvements without compromising ordinary PCs.
- [ ] Extend the ten sourced historical contexts and twelve photographed discoveries with further documented sources and explicit uncertainty.
- [ ] Windows publisher Authenticode certificate, signed stable channel and signing-key rotation/migration plan. Preview release authentication is implemented; the installer still lacks Windows publisher signing.
- [ ] Stronger power-loss/crash recovery and recovery launcher. Current handled-failure rollback is not a power-loss guarantee.
- [ ] Move recurring binary delivery from Git branches to release assets/hosting while preserving update trust and compatibility.

## Release rules

Build/test first, publish installer, verify its download, sign the exact release metadata, then atomically promote discovery feed and signature. Preserve preferences and the pinned trust key. Keep the old failing automatic Windows workflow disabled. Separate source/headless/native renders, Windows installation tests, and real hardware observations; never label periodic imagery as continuous live video or a retrieval timestamp as capture time.

## Previous release — 0.22.0

- [x] Two explicitly requested NOAA/NASA regional infrared products with exact scan/age/source identity, native-text temperature legend, retained observation on failure, immediate Return and preview isolation.
- [x] Main Live Earth actions appear first and fit small/laptop windows.
- [x] Fresh source/native/packed-resource checks and full Windows pipeline 41338329092 passed. Upgrades from 0.5.2 and 0.21.0, rollback, timer/settings, installed controls, seven exact framebuffers and the 605-second lifecycle soak passed.
- [x] Public delivery verifier 41340562973 and a separate local public download/provenance/helper/hash check passed. Exact signed discovery files verified against the pinned key before atomic source/feed promotion.
- [x] Separate production Windows updater roundtrip 41340742001 passed: authenticated staging, cancellation without replacement, normal-exit install and four installed-file hashes; no unwanted restart.

Global/Asia clouds, continuous video, Authenticode publisher signing and physical Dell/mixed-DPI/sleep tests remain open. [Validation](docs/VALIDATION-0.22.0.md) and [product scope](docs/CLOUD_IMAGERY_PILOT.md).

## This release — 0.23.0

- [x] Pointer-out clean scene, preserved UI values, manual H recovery, saved opt-out, modal handling and paused hidden camera work.
- [x] Optional Moon respected in all six styles; real licensed 4K/2K Milky Way, brightness/orientation, scene presets and visible credit.
- [x] Native-resolution chosen-file PNG postcards with clean controls and state restoration.
- [x] Source/native/packed-resource checks and full Windows pipeline 41347708600 passed: current 0.22.0 and legacy 0.5.2 upgrades, rollback, timer/settings, actual OS pointer exit/return, PNG, seven exact framebuffers and 605-second saver soak.
- [x] Independent public verifier 41349696038 and separate local exact-URL/source/helper/hash verification passed; pinned-key detached signature verified before atomic source/discovery promotion.
- [x] Separate production Windows updater roundtrip 41349982349 passed on its first attempt: signed staging, cancellation without replacement, normal-exit install, four file hashes and no unwanted restart.

Physical Dell/DPI/mixed-monitor/sleep tests, continuous video, global/Asia cloud coverage and Authenticode publisher signing remain separate work. [Validation](docs/VALIDATION-0.23.0.md).

## This release — 0.24.0

- [x] Moon apparent size and relative spacing follow Earth's actual camera zoom, including the final tween frame; optional visibility and default composition retained.
- [x] Eight persisted offline compositions, bounded clean thumbnails, Use/Remove/Undo and timed fading playback. Temporary visual defaults and competing-discovery ownership are tested; desktop only, no new native saver style or provider service.
- [x] All 1,885 source checks, seventeen native suites, actual installed Windows scene capture/transition/Moon zoom, seven exact framebuffers, upgrades/rollback/settings and ten-minute saver lifecycle passed in 41356762602.
- [x] Independent public provenance/download check 41358905420, separate local verifier and pinned-key signature verification passed before atomic source/feed promotion.
- [x] Final production Windows staging/cancellation/normal-exit updater roundtrip 41359112627 passed. See [validation](docs/VALIDATION-0.24.0.md).


## Release 0.25.0 — shuffled cinematic scenes

- Opt-in persisted shuffle with a bounded no-adjacent-repeat queue; original saved-order playback remains the default. Manual selection and list changes reset the queue safely; changing order pauses playback.
- 2,519 source assertions across 26 suites, seventeen native suites, actual installed Windows toggle/transitions, seven framebuffers, current/legacy upgrades, rollback/settings and 605-second saver lifecycle passed in 41364004217.
- Independent public download/provenance run 41366552874 and pinned-key signature checks passed before automatic-update promotion. Production Windows updater roundtrip 41366725051 passed staging/cancellation/normal-exit installation and four-file verification. [Validation](docs/VALIDATION-0.25.0.md).


## Current continuation — 2026-11-09

- Development candidate: the optional local performance recording now captures a baseline and bounded monitor-topology changes (active screen, per-monitor pixel geometry, desktop position, DPI, scale and refresh) at approximately one active-second intervals. This adds useful evidence for Dell ultrawide and mixed-display moves without enumerating monitors every frame. History is capped at 32 events and reports overflow; sub-second transitions may be missed. Headless output explicitly marks topology unavailable.
- Source/native and Windows validation passed in [run 42674713931](https://github.com/nortja/Living-earth-3d/actions/runs/42674713931): 61 headless assertions on each platform, six Linux native sizes through 5120×2880, and a Windows 870×612 native render. The first attempt exposed a missing test-artifact directory; the harness now creates it before capture. This is a diagnostics-only source change; no installer, version, user preference, updater trust key or release feed is changed. Physical Dell/mixed-DPI/sleep testing remains field work. [Validation record](docs/VALIDATION-MONITOR-TOPOLOGY.md).


## Validated follow-up — 2026-12-10

- [x] Windows resume-input regression now tests both sides of the intentional 1.2-second wake grace: an immediate keyboard event must be ignored, then ordinary keyboard input after the grace must dismiss both the native launcher and owned renderer. Cleanup assertions remain strict; no timeout or visibility requirement was relaxed.
- [x] No-publication source/native and installed-Windows workflow [48379693458](https://github.com/nortja/Living-earth-3d/actions/runs/48379693458) passed all three jobs: source/export and Linux native rendering; MSVC screensaver policy tests, Windows PowerShell 5.1 updater/security checks, actual Screen Saver Settings selection, embedded preview, display-change renderer rebuild, and the resume-grace test's immediate-ignore/post-grace-dismissal checks; and installed desktop framebuffer tests including 3840×1080, 5120×1440 and 5120×2880. This run did not validate the separate power-broadcast suspend/resume runtime change in unmerged PR #25. The workflow is validation-only and published no installer or update feed.
- [x] Test-only PR [#27](https://github.com/nortja/Living-earth-3d/pull/27) merged as [commit 0d0e440](https://github.com/nortja/Living-earth-3d/commit/0d0e440bf10d3185df5c05ee0452017b0be1b8cf). No application binaries, installer, version, preferences, updater trust key, signatures or release metadata changed. Production remains 0.25.1.
- Physical Dell GPU/DPI, real machine sleep/wake, mixed-DPI movement, monitor hot-plug and overnight operation remain field checks; CI lifecycle simulation does not replace them.

## Validated follow-up — 2026-12-19

- [x] Added six camera `Last-Modified` IMF-fixdate regression cases around the Gregorian 2000 leap-century boundary, the 2100 non-leap-century boundary, and the 2400 leap-century boundary. The expected weekdays were independently cross-checked against Python's Gregorian calendar. No production parser/request behavior, installer, updater, preferences, trust key, or release metadata changed.
- [x] Camera Linux and Windows source/native workflow [50341267691](https://github.com/nortja/Living-earth-3d/actions/runs/50341267691) passed both jobs. The no-publication screensaver/installer workflow [50341267674](https://github.com/nortja/Living-earth-3d/actions/runs/50341267674) passed all three jobs, including Godot source/export and Linux native suites, MSVC native policy tests, Windows PowerShell 5.1 updater signature/security and installer checks, actual Screen Saver Settings selection, embedded preview and saver lifecycle, and installed desktop framebuffer/performance validation. These broader checks validate the unchanged main-branch application alongside the test-only camera change; they do not validate the separate power-broadcast runtime implementation in PR #25.
- [x] Test-only PR [#29](https://github.com/nortja/Living-earth-3d/pull/29) merged as [commit c695c38](https://github.com/nortja/Living-earth-3d/commit/c695c382a90d4c7cce7c382b7ab59e4637483965). Production remains 0.25.1; no installer or authenticated update was published.
- Physical Dell GPU/DPI, mixed-DPI movement, monitor hot-plug, real machine sleep/wake and overnight operation remain field checks.



Additional validated follow-up, December 25, 2026: fullscreen Windows screensavers now remain alive on `PBT_APMSUSPEND`; critical, suspend and automatic resume broadcasts reset the wake-input grace baseline and schedule the existing debounced full monitor/renderer rebuild. Preview mode is excluded. The Windows lifecycle harness verifies suspend retention, automatic-resume renderer replacement under the retained controller, and session-lock cleanup. [PR #31](https://github.com/nortja/Living-earth-3d/pull/31) merged as [commit 92cc2f0](https://github.com/nortja/Living-earth-3d/commit/92cc2f07dae521c4184273afe8872b37adfd1288). Exact-head no-publication Linux/Windows source/native, installer, settings, embedded-preview and lifecycle workflows [51621219669](https://github.com/nortja/Living-earth-3d/actions/runs/51621219669), [51621219655](https://github.com/nortja/Living-earth-3d/actions/runs/51621219655), and [51621219673](https://github.com/nortja/Living-earth-3d/actions/runs/51621219673) passed all jobs. These simulate power messages; physical Windows sleep/wake, Dell U4919DW GPU/DPI, mixed-DPI movement, hot-plug and overnight operation remain field checks. No installer, update manifest/signature, pinned trust key, preferences or saved scenes changed; production remains 0.25.1. [Validation](docs/VALIDATION-POWER-RESUME.md).


## Validated follow-up — 2026-12-29

- [x] Extended the installed Windows screensaver lifecycle test to queue critical, suspend and automatic resume classifications in one message-loop turn. It verifies the existing 350 ms debounce causes exactly one renderer replacement and that the replacement remains stable after an additional 800 ms message pump. No production behavior changed.
- [x] Exact-head no-publication validation for PR [#32](https://github.com/nortja/Living-earth-3d/pull/32) passed: native screensaver lifecycle workflow [51975790763](https://github.com/nortja/Living-earth-3d/actions/runs/51975790763) passed build, Linux native, Windows MSVC, PowerShell 5.1 updater/signature and installer checks, actual Screen Saver Settings, embedded preview and installed saver lifecycle; camera Linux/Windows workflow [51975790740](https://github.com/nortja/Living-earth-3d/actions/runs/51975790740) passed both jobs; screensaver/installer workflow [51975790801](https://github.com/nortja/Living-earth-3d/actions/runs/51975790801) passed build, Windows and desktop jobs.
- [x] Test-only PR [#32](https://github.com/nortja/Living-earth-3d/pull/32) merged as [commit 20d1b68](https://github.com/nortja/Living-earth-3d/commit/20d1b68284c4b007095cc29a9eaab50a807754f3). Full evidence: [VALIDATION-RESUME-COALESCING.md](docs/VALIDATION-RESUME-COALESCING.md). Production remains 0.25.1; no installer or authenticated update was published.
- Physical Windows sleep/wake, Dell U4919DW GPU/DPI, mixed-DPI movement, monitor hot-plug and overnight operation remain field checks; simulated Windows power broadcasts and software-rendered CI do not replace them.
