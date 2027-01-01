# Windows field observations

Current preview: 0.19.0. Automated Windows software-rendered gates cover installation/rollback, actual settings/dropdown, native preview/lifecycle, installed resources/backup callbacks, five-minute reporting and exact framebuffer sizes through 5K. They do not establish physical Dell GPU, mixed DPI/monitors, sleep/power, audible playback or overnight behavior.

## Dell U4919DW field protocol

Use this checklist on the actual Windows machine; record the installed application version and Windows build with the observations. Do not infer hardware success from CI framebuffer tests.

1. **Baseline and display inventory**
   - Open Settings → Performance & support and record the reported GPU, driver, refresh rate, active display, monitor pixel dimensions, physical positions, DPI/scale and refresh.
   - Confirm the Dell reports its expected 3840×1080 desktop mode and note any other attached displays and their scale percentages.
   - Start an opt-in five-minute performance report during ordinary use. Keep the generated JSON local; it is not uploaded.

2. **Fullscreen coverage and interaction**
   - Select Living Earth 3D in Windows Screen Saver Settings and start the actual fullscreen saver.
   - Confirm the Earth remains animated and every attached monitor is covered without a black strip, clipped edge or unintended window.
   - Move the pointer and press a key to confirm normal dismissal. Repeat once with the optional Moon visible and once with it hidden.

3. **Sleep, lock and resume**
   - Start the fullscreen saver, lock the session, then use the machine's normal sleep/wake path.
   - After wake, note whether the saver resumes, whether the Earth is visible on every monitor, and whether wake-related pointer movement dismisses it prematurely.
   - Record any freeze, black frame, flashing, repeated reconstruction, unexpected exit or orphaned renderer process. Include approximate elapsed time; do not describe simulated CI notifications as a physical sleep/wake pass.

4. **Monitor and DPI changes**
   - With the saver running, connect/disconnect the secondary display if available, and move the primary display between supported Windows scale settings only when practical.
   - Check that monitor coverage and window geometry recover, and that normal input dismissal still works.
   - Record the before/after monitor geometry, scale percentage and whether recovery was immediate, delayed or required restarting the saver.

5. **Extended operation and thermal behavior**
   - Leave the saver running for an ordinary extended session. Note visible stalls, fan/heat changes, power behavior and whether animation remains smooth.
   - Do not assign a hardware score from subjective observations or treat a frame cap as a performance guarantee.

Use the same sequence after a driver update or application update when practical. Attach only sanitized local performance-report excerpts to a bug report; exclude usernames, paths, bookmarks and camera images.

## Local performance report

Settings → Performance & support identifies the actual GPU, viewport/monitor pixels, DPI, refresh, active screen and all attached monitor geometry/scale. Optionally record five active minutes while using the app normally and save its local JSON. Configuration segments retain quality/cap/viewport/scale/window changes; screen index comes from the latest display poll and can lag by about one active second. During an opt-in recording, `recording.topology_events` also captures a baseline and monitor changes (active screen, pixel geometry, position, DPI, scale and refresh) about once per active second, up to 32 events; brief changes between polls may be missed. The current `display.monitors` inventory remains a snapshot.

Nothing is uploaded. The report excludes usernames, file paths, bookmarks and camera images. Release engine-memory counters are unavailable/null and are not complete process/GPU-memory measurements. Recording pauses in saver preview/minimized state and excludes sleep-sized gaps. No hardware score is inferred.

## Feature observations

- Sunlight explorer: open from Live Earth or a selected destination, scrub time and inspect UTC/phase. Finish or enter screensaver preview; the previous lighting and dated satellite view should return. This geometric simulation does not predict visible sunrise through terrain or weather.
- Discover: visit a wonder, inspect its story/photo and source/license credit, then return with Escape.
- Cameras: search/filter, open a periodic image and use a different-source Camera Wall. Retrieval/recheck time is not verified camera capture time; unchanged images can be delayed.
- Weather globe: explicitly load the 32-place model sample, filter a city/country, select it and inspect model time/units. It is a point sample, not continuous observations/global clouds.
- Recent days from orbit: choose one of the previous seven UTC days, press Load, inspect its observation date/real gaps and return to Offline Earth. Date selection alone makes no request.
- Saved places: choose a backup file/location, save another place, then import the backup. Existing entries should remain and duplicate/capacity counts should be clear. Actual OS chooser interaction remains a physical field observation beyond callback fixtures.
- History: inspect the sourced era context while remembering the globe/photos remain modern imagery.

## Future decisions

Camera regions/themes, licensed continuous video versus current cloud refresh, future commercial/advertising distribution, project code license and eventual publisher identity remain planning topics. No paid service/certificate, telemetry or private-key upload was introduced by this sprint.
