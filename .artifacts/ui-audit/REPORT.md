# Sigmos UI audit

## Executive summary

**Quick wins completed (desktop-only scope approved):**
1. Brightened secondary text colors to pass 4.5:1 contrast on the app's dark surfaces.
2. Elided long Study Hub chapter titles and added full-title tooltips; removed the horizontal list scrollbar.
3. Added a visible, non-selectable Session Files empty/error row and Arabic translations.

Mobile remains unsupported by the current native desktop layout (1280 px minimum width) and was not redesigned. Application changes for the three approved desktop fixes are in `assets/styles/sigmos.qss`, `src/ui/Theme.h`, `src/ui/StudyHubPage.cpp`, `src/ui/SessionPage.cpp`, `src/ui/SessionPage.h`, `src/ui/MainWindow.cpp`, and `src/core/Localization.cpp`. Existing user changes were preserved. The screenshots in this report are reference copies from before these fixes, not fresh captures.

## Repo and setup

- **Application:** native C++20 / Qt 6 Widgets desktop app; this is not a web app and has no routes, `package.json`, or browser UI.
- **Navigation:** six pages in `MainWindow`'s stacked widget: Study Hub, Hypothesis Test, Analysis, Probability Lab, Notes & Calculator, and Session & Export. Page setup and interactions are in `src/ui/MainWindow.cpp`; each page has a paired `.ui` form and C++ controller in `src/ui/`.
- **Other key files:** `src/core/` contains the Qt-free statistics/math engine; `src/data/` contains SQLite/session persistence; `assets/styles/sigmos.qss` and `src/ui/Theme.*` define the visual system; `tests/CMakeLists.txt` defines core, packaging, GUI smoke/exercise, form, and screenshot tests.
- **No environment variables or secrets are needed** for the documented local build. The application is offline-first. Its normal persistent data is under `$XDG_DATA_HOME/sigmos/`.

### Setup and test commands

On Debian/Ubuntu, the README's build prerequisites are CMake, Ninja, a C++20 compiler, Qt 6 Widgets/PrintSupport, and optionally Lua 5.4. The CI workflow also installs the Qt tools and SVG plugin:

```sh
sudo apt-get update
sudo apt-get install -y cmake ninja-build g++ qt6-base-dev qt6-base-dev-tools \
  libqt6svg6 libgl1-mesa-dev lua5.4
cmake --preset release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/src/ui/Sigmos
```

The repository also provides a fast Qt-free core preset:

```sh
cmake --preset core-only
cmake --build build-core --parallel
ctest --test-dir build-core --output-on-failure
```

The app has built-in GUI checks (`--smoke`, `--exercise`, and screenshot/form checks). To render its six main pages plus the seven design-preview forms to PNGs:

```sh
./build/src/ui/Sigmos --screenshots .artifacts/ui-audit/generated
```

That screenshot runner is headless/offscreen by itself and pins data/time for repeatability. It currently fixes the main-window capture at **1360×860** (`src/ui/MainWindow.cpp:116–118`); it does not accept a viewport-size argument. `ctest` also runs `gui_smoke`, `gui_exercise`, `gui_design_forms`, and screenshot comparisons when the GUI target is built and baselines are present.

### Checks performed here

- `git diff --check`: **PASS** after the UI fixes.
- Parsed all **14 Qt Designer `.ui` forms** as XML: **PASS**.
- Parsed Qt resource manifests and checked **241 resource targets** exist: **PASS**.
- Checked **169 quoted project includes** against source/include roots and generated UI inputs: **PASS**.
- Recomputed updated text contrast: `#b8a98f` is **6.40:1** on `#282828`, **5.70:1** on `#32302f`, and **5.03:1** on `#3c3836`; `#b4a58d` is **4.81:1** on `#3c3836`.
- Confirmed both new empty-state message keys occur once in the Arabic localization table.
- No package manifest, JS/TS build, lint configuration, or browser automation applies to this native Qt app.
- **Build, CTest, live UI launch, screenshot refresh, and visual confirmation after the fixes were not possible in this workspace.** `cmake`, `ninja`, `ctest`, Qt 6 development/runtime packages, Lua, `DISPLAY`, and Xvfb are absent. Thus no compiler/linter/test result is claimed, and interactive/loading/error states were not exercised locally. The host's allowed network access does not include Debian package mirrors, so I did not try to install system dependencies here.
- The existing GUI screenshot regression baselines were not regenerated; the QSS, Study Hub, and Session Files changes are expected to alter pixels. Run the screenshot command above in a Qt-enabled environment, review the new captures, and update `tests/screenshots/baseline/` before expecting `gui_screenshots` to pass.

## Screenshot inventory and provenance

The five screenshots attached to the request were copied into the audit folder as reference images. They are **user-provided captures**, not new captures from this checkout. They are 1920×1080; the application's built-in screenshot runner uses 1360×860. A Study Hub image and an error-state design-preview image were also copied from existing repository screenshot baselines; those two are clearly named as baselines, not fresh app runs.

- `.artifacts/ui-audit/screenshots/session-export.png` — attached Session & Export screen.
- `.artifacts/ui-audit/screenshots/notes-calculator.png` — attached Notes & Calculator screen.
- `.artifacts/ui-audit/screenshots/probability-lab.png` — attached Probability Lab screen.
- `.artifacts/ui-audit/screenshots/analysis-chi-square.png` — attached Analysis / goodness-of-fit screen.
- `.artifacts/ui-audit/screenshots/hypothesis-test.png` — attached one-sample hypothesis test screen.
- `.artifacts/ui-audit/screenshots/study-hub-existing-baseline.png` — copied from `tests/screenshots/baseline/00_en.png` (existing 1360×860 screenshot regression baseline).
- `.artifacts/ui-audit/screenshots/design-input-error-existing-baseline.png` — copied from `tests/screenshots/design/design_OneSampleInputError.png` (existing Figma-derived design-preview form baseline; **not** a live app error-state capture).

No 1440×900 or 390×844 fresh screenshot was produced. The repository’s fixed capture size does not match 1440×900, and the main window minimum size prevents a 390 px-wide layout.

## Visual review

### Critical

- **None found in the material inspected.**

### Major

1. **Addressed: secondary-text contrast.**
   - **Locations changed:** `assets/styles/sigmos.qss` secondary text declarations and `src/ui/Theme.h:22–23` shared dim/muted palette tokens.
   - **Before:** `#665c54` on `#282828` = **2.26:1**; `#928374` on `#32302f` = **3.58:1**; `#a89984` on `#3c3836` = **4.17:1**.
   - **After (calculated from new tokens):** `#b8a98f` on `#282828` = **6.40:1**, on `#32302f` = **5.70:1**, and on `#3c3836` = **5.03:1**. The `dim` token `#b4a58d` on `#3c3836` = **4.81:1**.
   - **Verification limitation:** no Qt-rendered capture is available here, so the brighter secondary text has not been visually reviewed in the live application. The source-level contrast targets pass.

2. **The requested mobile viewport is not supported by the current window/layout constraints.**
   - **Locations:** `src/ui/MainWindow.ui:5–13` hard-codes a **1280×760 minimum window**; the sidebar is fixed at 218 px (`:49–51`). The Hypothesis page fixes its data panel at 244 px and Probability Lab fixes its readout panel at 308 px in their respective `.ui` forms.
   - **Evidence:** the main-window minimum alone is over three times the requested 390 px width, before page content. Resizing cannot exercise a genuine 390×844 layout.
   - **Reproduction:** attempt to resize the app below 1280 px width or use the requested 390×844 viewport.
   - **Concrete fix / scope decision:** if phone-size support is a product requirement, add a compact navigation mode and switch page columns to a vertically stacked/scrollable layout with a lower min size. If this is desktop-only by design, document mobile as unsupported and keep this as a test-scope limitation rather than a desktop defect.

### Minor

3. **Addressed: long Study Hub chapter names.**
   - **Locations changed:** `src/ui/StudyHubPage.cpp` sets `Qt::ElideRight`, disables the horizontal scrollbar, and attaches a full-title tooltip to each chapter row.
   - **Before:** the repository baseline shows long titles cut off at the list edge with a horizontal scrollbar.
   - **Reproduction after the change:** open Study Hub → Chapters and hover a truncated title to read the full text. Live verification is pending a Qt-enabled run.

4. **Addressed: Session Files empty/error affordance.**
   - **Locations changed:** `src/ui/SessionPage.cpp` now inserts a disabled, non-selectable inline row when there are no saved sessions or when listing returns an error; `src/ui/SessionPage.h` and `src/ui/MainWindow.cpp` refresh the empty-state language on locale changes; English/Arabic copy is in `src/core/Localization.cpp`.
   - **Reproduction after the change:** start with a clean session directory and visit Session & Export. The list should show a hint to save a session; a listing failure should instead show an error explanation.
   - **Verification limitation:** the behavior is only statically inspected; the Qt runtime and Arabic toggle could not be exercised here.

## Screen-by-screen notes

- **Session & Export:** table and report preview are aligned, columns/readout fit the supplied desktop screenshot, and no broken icon is apparent. The new inline empty/error row is implemented but not visually runtime-verified.
- **Notes & Calculator:** the calculator controls form a clear grid and the formula preview is legible at desktop scale. The saved-equations area remains an opportunity for a stronger empty state.
- **Probability Lab:** the distribution plot is the visual focus and the query marker/curve fit the chart. Secondary text was brightened in the stylesheet; no obvious clipping appears in the supplied reference.
- **Analysis / chi-square:** the input controls and result header are distinct and values fit, but much of the result panel remains unused for this text-only result. This remains a visual density opportunity, not a confirmed defect.
- **Hypothesis Test:** three-column layout keeps inputs, plot, and readout visible at supplied desktop size. The lower summary/interpretation blocks are dense; secondary text has been brightened. No obvious chart overflow.
- **Study Hub:** the existing baseline showed clipped chapter titles. Elision, tooltips, and horizontal-scrollbar removal are implemented but need a new screenshot review.
- **Error state:** a design-preview mock exists in the repository, but it is not evidence of the live app's runtime error presentation. The live error flow remains untested here.

## Fix status

The three approved desktop quick wins were implemented. Mobile remains unchanged because the native app currently has a hard 1280 px minimum width and a narrow-layout redesign was not selected. Existing user changes to changelog/source/screenshots were preserved. The only new audit artifacts are under `.artifacts/ui-audit/`.

**Before relying on the changes:** build and run the GUI suite in a Qt-enabled environment, regenerate and inspect screenshots (the visual changes will affect current baselines), then update the screenshot baselines deliberately. This workspace could not run those checks.
