# VAMP — Built for the moment.
**Version 0.2.0 · Live Readiness development candidate**

Native desktop DAW fork of Sonora 0.2.0
(upstream commit `0a4ab8c0be5b9e936fa8c419f3914dac54c0ca32`).
Upstream source: https://github.com/lordillusions/sonora
Original author: Wellington Chaves (Lordillusions) and Sonora contributors.

## Scope
This is the complete supplied Sonora source snapshot with targeted source edits, not
a browser imitation or a rewritten engine. VAMP defaults to graphite/crimson while
retaining the original light theme and imported themes. It uses a custom V mark,
native splash/About wordmark, primary controls and app icon. The app identity is
VAMP, version 0.2.0, bundle ID org.vamp.daw, separate VAMP user settings and VAMP
Projects folder. Existing project and plug-in identifiers, engine, devices, disabled
menu commands and source files are preserved. Standalone Sonora plug-in names
and version 0.2.0 remain upstream. Some upstream names may remain in device labels,
tools and documentation. Phase 02 adds scene timing, home, performance layout and audio metadata improvements. See PHASE-02.md.

## Build on macOS (13+, ARM64 or experimental Intel)
Install Xcode Command Line Tools and Homebrew if not already installed. From this
source directory:
```sh
bash scripts/bootstrap.sh
cmake -S . -B build-vamp -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DSONORA_APP_VERSION=0.2.0 -DSONORA_BUILD_TESTS=ON \
  -DSONORA_UPDATE_FEED_URL= -DSONORA_UPDATE_PUBLIC_KEY=
cmake --build build-vamp --target Sonora sonora_tests --parallel 3
ctest --test-dir build-vamp --output-on-failure
```
The internal build target remains `Sonora`; expected output is
`build-vamp/src/Sonora_artefacts/Release/VAMP.app`.
Dependency bootstrap downloads pinned JUCE, Skia and other upstream libraries.
The source ZIP does not include downloaded dependencies.

## GitHub Actions
Upload the contents of this folder to a repository you control, then open
**Actions → VAMP macOS development build → Run workflow**. It is manually triggerable and also runs when its workflow file changes on main; ordinary source commits do not trigger a build automatically. It builds ARM64 and x86_64 separately, bootstraps dependencies,
builds the app and native tests, checks bundle metadata and packages an ad-hoc
signed development DMG. Download the artifact if the workflow succeeds.
The original upstream workflows are preserved in `ci/upstream-workflows/` as
reference, not active, because they package and publish Sonora rather than VAMP.
The app updater is deliberately configured with no feed/key: it must not replace
VAMP with upstream Sonora. The update controls remain present; no VAMP release feed
exists. Developer ID signing and Apple notarization are not included.
Phase 01 ARM64 passed hosted native tests and packaging. Phase 02 requires fresh CI and actual Mac testing; the Intel archive exists but the port remains unverified.

## Verification
See BUILD-STATUS.md for Phase 01 and PHASE-02.md for the current candidate. The CI artifacts are separate from source. Do not rely on this unverified development snapshot for a live service.

## License and attribution
AGPL-3.0-or-later, as in Sonora. See LICENSE and AGPL-3.0.txt. This package includes
the original source, project documentation, third-party notices and upstream
assets supplied by the user. Upstream branding, site and distribution documentation
are retained for reference; no claim is made to upstream trademarks or media.
VAMP is an independent fork, not endorsed by Sonora or Ableton.
