# Design screens

Reference material for the visual side of the workbench. For what the running app does, see the
[User guide](USER_GUIDE.md); for how the UI is composed and wired to the engine, see
[Architecture](ARCHITECTURE.md#ui-composition-figma-lab_04math105); for the full
[documentation index](README.md), start here. The design forms are a frozen reproduction of the
export, not the running interface.

The interface was drawn in Figma and exported as seven screen QML files with the pictures and the
four fonts they set. The workbench itself is built from Qt Designer forms, so the export was
converted once into forms and then deleted: `src/ui/design/*.ui` and the pictures under `assets/` are
the source of truth now, and nothing at build time depends on a QML file.

## Where the pieces live

| Path | Count | Role |
|---|---|---|
| `src/ui/design/*.ui` | 7 | the screens, as Qt Designer forms |
| `src/ui/design/DesignPreview.{h,cpp}` | 1 | the dialog that builds and shows them |
| `assets/design/*.png`, `*.svg` | 47 | the pictures the screens paint |
| `assets/design/shapes/*.svg` | 182 | one diagram per `Shape` item of the export |
| `assets/fonts/*.ttf` | 4 | Inter Regular/SemiBold, JetBrains Mono Regular/Medium |
| `assets/design.qrc` | 233 entries | resource bundle, prefix `/design` |

The bundle is `/design`: `:/design/<picture>`, `:/design/shapes/<diagram>` and `:/design/fonts/<font>`.

## The screens

| Screen (as exported) | Form | Widgets | Size |
|---|---|---|---|
| `MATH_105_Probability_Statistics_Assistant` | `MainShell.ui` | 304 | 1280×800 |
| `Blue_Gruvbox_Component_Style_Guide` | `StyleGuide.ui` | 251 | 1280×1213 |
| `Hypothesis_Testing_One_Sample_t_Test` | `OneSampleTTest.ui` | 311 | 1280×800 |
| `Hypothesis_Testing_Two_Sample_t_Test` | `TwoSampleTTest.ui` | 327 | 1280×800 |
| `One_Sample_t_Test_Ready` | `OneSampleReady.ui` | 300 | 1280×800 |
| `One_Sample_t_Test_Edited` | `OneSampleEdited.ui` | 300 | 1280×800 |
| `One_Sample_t_Test_Input_Error` | `OneSampleInputError.ui` | 301 | 1280×800 |

2094 widgets in total: 1093 frames (every drawn box, plus the image parents), 994 labels and 7 roots.

## How the export became forms

The exporter produced QML, and the conversion mapped it item by item:

| QML | Form |
|---|---|
| `Rectangle` | `QFrame`, `frameShape` off, `background-color` / `border` / `border-radius` in a stylesheet |
| `Text` | `QLabel` with `font-family`, `font-size`, numeric weight, `color`, alignment, `wordWrap` |
| `Image` | `QFrame` whose stylesheet paints the picture, so widgets drawn on top keep a parent; an anchored image takes its size from the asset (SVG `width`/`height`, PNG header), as Qt Quick does |
| `Shape` + `ShapePath` + `PathSvg` | an SVG in `assets/design/shapes/`, painted with `border-image` |
| `anchors.left` / `anchors.top` (+ margins) with `width` / `height` | absolute geometry, with `parent.width * k` expressions evaluated |

A form stores child geometry relative to the parent, so the conversion kept the absolute position for
recursion and wrote the relative one. Every child lands inside its parent, and all seven forms pass
`uic`, `pyside6-uic` and `QUiLoader`.

The script that did this (`tools/qml_to_ui.lua`, Lua 5.4, no dependencies) was removed when the
export was: `git log --diff-filter=D -- tools/qml_to_ui.lua` finds it if another export ever needs
the same treatment.

## How they are used

The forms are listed in `src/ui/CMakeLists.txt` (`SIGMOS_DESIGN_FORMS`) and compiled by AUTOUIC;
`assets/design.qrc` is compiled by AUTORCC on the executable, so no picture or font has to be found
at run time. `src/ui/design/DesignPreview.cpp` (Help → Design preview…) builds each form with its
generated `Ui::` class and shows it in a scroll area, with the screen's size beside the selector and
the design's fonts registered. It sits beside the forms because AUTOUIC looks for a form in the
directory of the source that includes its header.

The screens are reference forms, not the running interface: they carry the design's own English text,
so they are excluded from the Arabic translation guard, and they hold no logic. The dialog around them
is interface: its title and its one label go through the same translation table as the window and
mirror for Arabic, which `--check-design-forms` asserts by building the dialog in Arabic and comparing
its title.

## Guards

- `ctest -R gui_design_forms` runs `Sigmos --check-design-forms`, which builds all seven forms
  offscreen and compares each root with the name and the size above — the screens are proven at run
  time, not only by the compiler.
- `Sigmos --screenshots <dir>` writes the twelve page renders and, beside them, `design_<root>.png` for
  each screen, so the artifact the workflow keeps shows both the workbench and the design it came from.

## Known differences

- Stylesheet values are the export's colours and radii written as CSS; it used no gradients or shadow
  effects, and `clip` is dropped because no child leaves its parent.
- Font weights are the numbers Qt Designer takes (Medium 500, DemiBold 600, Bold 700) rather than the
  words `normal` and `bold`, which would render DemiBold a step too heavy. The export's 32
  `letterSpacing` values have no stylesheet equivalent and are dropped.
- Text metrics differ from Qt Quick's until the design's fonts are loaded, which happens when the
  preview dialog opens and when the screens are rendered.
- The design's 1:1 layout is fixed: widgets keep their absolute geometry and do not reflow, which is
  what makes the forms an exact reproduction of the export.
