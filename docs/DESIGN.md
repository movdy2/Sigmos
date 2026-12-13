# Design screens

The `figma/` directory is the interface design as it was exported: one QML file per screen, the
images those screens draw, and the four fonts they are set in. The workbench itself is built from Qt
Designer forms, so the design was converted rather than linked: `tools/qml_to_ui.lua` reads the
exports and writes the forms that ship.

## What the export contained, and what was kept

The export was a whole project, not only screens: it carried its own copy of the sources, the tests,
the build files, the packaging scripts and the documentation — 181 files, 108 of which were
byte-identical to files already in the repository (verified by SHA-256, not by name). Those were
deleted, along with the export's `.gitignore` and its duplicate `assets.qrc`. What remains is the
part that exists nowhere else:

| Kept | Count | Role |
|---|---|---|
| screen QML files | 7 | the design itself |
| `Untitled.qmlproject` | 1 | lists the screens; the converter reads it instead of globbing |
| images (`figma/assets/…`) | 48 | bitmaps and vectors the screens draw |
| fonts (`figma/fonts/…`) | 4 | Inter Regular/SemiBold, JetBrains Mono Regular/Medium |
| generated shapes (`figma/assets/shapes/…`) | 182 | one SVG per `Shape` item, written by the converter |
| `figma/design.qrc` | 1 | resource bundle compiled into the application |

`figma/assets/styles/sigmos.qss` and the five `*@2x.png` bitmaps are not referenced by any screen;
they are kept as they came, since they are not duplicates of anything else.

## Conversion

The converter is a Lua 5.4 script with no dependencies (`tools/qml_to_ui.lua`, run it directly or
through any Lua host). It parses the QML subset the export uses and emits one `.ui` per screen.

| QML | Form |
|---|---|
| `Rectangle` | `QFrame`, `frameShape` off, `background-color` / `border` / `border-radius` in a stylesheet |
| `Text` | `QLabel` with `font-family`, `font-size`, `font-weight`, `color`, alignment, `wordWrap` |
| `Image` | `QFrame` whose stylesheet paints the image, so widgets drawn on top keep a parent; anchored images take their size from the asset (SVG `width`/`height`, PNG header) like Qt Quick does |
| `Shape` + `ShapePath` + `PathSvg` | an SVG in `figma/assets/shapes/` painted with `border-image`, so it scales with the frame |
| `anchors.left` / `anchors.top` (+ margins) with `width` / `height` | absolute geometry, with `parent.width * k` expressions evaluated |

Forms store child geometry relative to the parent, so the converter keeps the absolute position for
recursion and writes the relative one. The result passes `pyside6-uic`, `uic` and `QUiLoader`, and
every child lands inside its parent.

| Screen class | Form | Widgets | Size |
|---|---|---|---|
| `MATH_105_Probability_Statistics_Assistant` | `MainShell.ui` | 304 | 1280×800 |
| `Blue_Gruvbox_Component_Style_Guide` | `StyleGuide.ui` | 251 | 1280×1213 |
| `Hypothesis_Testing_One_Sample_t_Test` | `OneSampleTTest.ui` | 311 | 1280×800 |
| `Hypothesis_Testing_Two_Sample_t_Test` | `TwoSampleTTest.ui` | 327 | 1280×800 |
| `One_Sample_t_Test_Ready` | `OneSampleReady.ui` | 300 | 1280×800 |
| `One_Sample_t_Test_Edited` | `OneSampleEdited.ui` | 300 | 1280×800 |
| `One_Sample_t_Test_Input_Error` | `OneSampleInputError.ui` | 301 | 1280×800 |

2094 widgets in total: 1093 frames (every drawn box, plus the image parents), 994 labels and 7 roots.

## How they are used

The forms are listed in `src/ui/CMakeLists.txt` (`SIGMOS_DESIGN_FORMS`) and compiled by AUTOUIC;
`figma/design.qrc` is compiled by AUTORCC, so no image or font has to be found at run time.
`src/ui/design/DesignPreview.cpp` (Help → Design preview…) builds each form with its generated `Ui::`
class and shows it in a scroll area, with the screen's size beside the selector and the design's fonts
registered. It sits beside the forms because AUTOUIC looks for a form in the directory of the source
that includes its header.

The screens are reference forms, not the running interface: they carry the design's own English
text, so they are excluded from the Arabic translation guard, and they hold no logic.

## Regenerating

```bash
lua tools/qml_to_ui.lua           # rewrite src/ui/design/*.ui, figma/assets/shapes/, figma/design.qrc
lua tools/qml_to_ui.lua --check   # fail if any generated file is out of date (ctest: lua_design_forms)
```

`ctest -R lua_design_forms` runs the check when a Lua interpreter is configured, so a change to a
screen export cannot silently drift away from the forms the application compiles. `ctest -R
gui_design_forms` runs `Sigmos --check-design-forms`, which builds all seven forms offscreen and
compares each root with the name and the size above — the screens are proven at run time, not only
by the compiler.

`Sigmos --screenshots <dir>` writes the twelve page renders and, beside them, `design_<root>.png` for
each screen, so the artifact the workflow keeps shows both the workbench and the design it came from.

## Known differences

- Stylesheet values are the QML colours and radii written as CSS; the export uses no gradients or
  shadow effects, and `clip` is dropped because no child leaves its parent.
- Font weights become the numbers Qt Designer takes (Medium 500, DemiBold 600, Bold 700) rather than
  the words `normal` and `bold`, which would render DemiBold a step too heavy. The export's 32
  `letterSpacing` values have no stylesheet equivalent and are dropped.
- Text metrics differ from Qt Quick's until the design's fonts are loaded, which happens when the
  preview dialog opens.
- The design's 1:1 layout is fixed: widgets keep their absolute geometry and do not reflow, which is
  what makes the forms an exact reproduction of the export.
