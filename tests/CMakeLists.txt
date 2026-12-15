file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}" SIGMOS_SOURCE_PATH)

function(sigmos_add_test name)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE sigmos_core ${ARGN})
    sigmos_enable_warnings(${name})
    target_compile_definitions(${name} PRIVATE SIGMOS_SOURCE_DIR="${SIGMOS_SOURCE_PATH}")
    add_test(NAME ${name} COMMAND ${name})
endfunction()

sigmos_add_test(test_statistics)
sigmos_add_test(test_csv)
sigmos_add_test(test_curve)
sigmos_add_test(test_distributions)
sigmos_add_test(test_inference)
sigmos_add_test(test_estimation)
sigmos_add_test(test_sampling)
sigmos_add_test(test_boundaries)
sigmos_add_test(test_calculator)
sigmos_add_test(test_latex)
sigmos_add_test(test_session)
sigmos_add_test(test_xls)
sigmos_add_test(test_formulas)
sigmos_add_test(test_study_content)
sigmos_add_test(test_localization)
sigmos_add_test(test_session_store sigmos_data)
sigmos_add_test(test_database sigmos_data)
sigmos_add_test(test_layering)

# The Linux assembly and release-note contracts run without a Qt deployment or external tools.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_program(SIGMOS_BASH_EXECUTABLE NAMES bash)
    if(SIGMOS_BASH_EXECUTABLE)
        add_test(NAME packaging_appimage
                 COMMAND ${SIGMOS_BASH_EXECUTABLE}
                         ${CMAKE_SOURCE_DIR}/packaging/test-appimage.sh ${CMAKE_SOURCE_DIR})
        set_tests_properties(packaging_appimage PROPERTIES LABELS packaging TIMEOUT 30)
        find_program(SIGMOS_DPKG_DEB_EXECUTABLE NAMES dpkg-deb)
        find_program(SIGMOS_TAR_EXECUTABLE NAMES tar)
        if(SIGMOS_DPKG_DEB_EXECUTABLE AND SIGMOS_TAR_EXECUTABLE)
            add_test(NAME packaging_deb
                     COMMAND ${SIGMOS_BASH_EXECUTABLE}
                             ${CMAKE_SOURCE_DIR}/packaging/test-deb.sh ${CMAKE_SOURCE_DIR})
            set_tests_properties(packaging_deb PROPERTIES LABELS packaging TIMEOUT 60)
        endif()
    endif()
endif()

# The Qt workbench builds the whole window offscreen: a broken form or a renamed widget fails here
# instead of shipping. Only when the GUI is part of the build.
if(SIGMOS_BUILD_GUI AND TARGET Sigmos)
    add_test(NAME gui_smoke COMMAND Sigmos --smoke)

    # The formula sheet and its reading pane, without a window: the only dialog added since the
    # design forms, and the only one no other test opens.
    add_test(NAME gui_formula_sheet COMMAND Sigmos --check-formula-sheet)

    # --smoke opens the pages; this presses their buttons with the values the forms start with, so the
    # handlers a student uses in the first minute are covered rather than only compiled.
    add_test(NAME gui_exercise COMMAND Sigmos --exercise)

    # Screenshot regression: the baselines are PNGs a person reviews and commits, so the check
    # turns itself on the moment they are there. `Sigmos --screenshots <dir>` writes the candidates.
    # They were rendered by the Linux Qt (`tools/screenshots.yml`, `build.yml`): another platform's
    # text stack moves glyph edges, so a comparison there would report a difference that is not a
    # defect. The Qt 6.5 job takes the same view and renders against itself instead.
    if(EXISTS ${CMAKE_SOURCE_DIR}/tests/screenshots/baseline AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
        add_test(NAME gui_screenshots
                 COMMAND Sigmos --check-screenshots ${CMAKE_SOURCE_DIR}/tests/screenshots/baseline)
        set_tests_properties(gui_screenshots PROPERTIES
            ENVIRONMENT
                "QT_QPA_PLATFORM=offscreen;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/smoke-data;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/smoke-config"
            TIMEOUT 180)
    endif()
    # The design screens have baselines of their own: same renderer, same tolerance, but a change to a
    # form has to move a pixel only when someone changes the form.
    if(EXISTS ${CMAKE_SOURCE_DIR}/tests/screenshots/design AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
        add_test(NAME gui_design_screenshots
                 COMMAND Sigmos --check-design-screenshots ${CMAKE_SOURCE_DIR}/tests/screenshots/design)
        set_tests_properties(gui_design_screenshots PROPERTIES
            ENVIRONMENT
                "QT_QPA_PLATFORM=offscreen;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/smoke-data;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/smoke-config"
            TIMEOUT 180)
    endif()

    # The forms converted from the Figma exports are compiled in, so they are built here as well:
    # each one has to come up with the name and the size the design states.
    add_test(NAME gui_design_forms COMMAND Sigmos --check-design-forms)

    set_tests_properties(gui_smoke gui_design_forms gui_formula_sheet gui_exercise PROPERTIES
        ENVIRONMENT
            "QT_QPA_PLATFORM=offscreen;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/smoke-data;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/smoke-config"
        TIMEOUT 120)
endif()

# The Lua helper tools double as checks: the same reference values the C++ tests use, plus the
# architecture guards (no Qt in core/data, no HTML reports, no Python build scripts).
if(SIGMOS_LUA_EXECUTABLE)
    add_test(NAME lua_release_notes
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/release_notes.lua --self-test)
    add_test(NAME lua_release_notes_current
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/release_notes.lua
                     v${PROJECT_VERSION} ${CMAKE_SOURCE_DIR}/CHANGELOG.md)
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND SIGMOS_BASH_EXECUTABLE)
        add_test(NAME packaging_release_notes
                 COMMAND ${SIGMOS_BASH_EXECUTABLE}
                         ${CMAKE_SOURCE_DIR}/packaging/test-release-notes.sh
                         ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR})
        set_tests_properties(packaging_release_notes PROPERTIES LABELS packaging TIMEOUT 30)
    endif()
    # The helpers read data/lab04_scores.csv by relative path, so they run from the source tree.
    add_test(NAME lua_reference_values
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/reference_values.lua --check
             WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
    # The warning annotator parses build logs; its self-test pins that parser.
    add_test(NAME lua_annotation_tool
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/annotate_warnings.lua --self-test)

    add_test(NAME lua_session_fixture
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/session_fixture.lua --check
             WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

    # The guard walks the source list CMake already knows: no Lua file-system module needed.
    file(GLOB_RECURSE SIGMOS_GUARD_FILES
         ${CMAKE_SOURCE_DIR}/src/*.cpp
         ${CMAKE_SOURCE_DIR}/src/*.h
         ${CMAKE_SOURCE_DIR}/src/*.ui
         ${CMAKE_SOURCE_DIR}/tools/*.lua)
    # The Arabic table must cover every form label, and no entry may be dead.
    file(GLOB_RECURSE SIGMOS_TRANSLATION_FILES
         ${CMAKE_SOURCE_DIR}/src/*.cpp
         ${CMAKE_SOURCE_DIR}/src/*.h
         ${CMAKE_SOURCE_DIR}/src/*.ui)
    # The forms converted from the Figma exports are reference screens: the text in them is the
    # design's own, not interface copy the catalogue has to cover.
    list(FILTER SIGMOS_TRANSLATION_FILES EXCLUDE REGEX "/design/")
    add_test(NAME lua_translation_guard
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/check_translations.lua
                     --root ${CMAKE_SOURCE_DIR} ${SIGMOS_TRANSLATION_FILES})

    # Every chapter says which textbook section it follows, and the book has to be one of the
    # bibliography's.
    add_test(NAME lua_citation_guard
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/check_citations.lua
                     --root ${CMAKE_SOURCE_DIR})

    # Every picture a design form paints has to be in the bundle: a missing one renders an empty box
    # and says nothing.
    file(GLOB SIGMOS_DESIGN_FORM_FILES ${CMAKE_SOURCE_DIR}/src/ui/design/*.ui)
    add_test(NAME lua_design_assets
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/check_design_assets.lua
                     --root ${CMAKE_SOURCE_DIR} ${SIGMOS_DESIGN_FORM_FILES})

    add_test(NAME lua_versions_guard
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/check_versions.lua
                     --root ${CMAKE_SOURCE_DIR})

    add_test(NAME lua_layering_guard
             COMMAND ${SIGMOS_LUA_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/check_layering.lua
                     --root ${CMAKE_SOURCE_DIR} ${SIGMOS_GUARD_FILES})
endif()
