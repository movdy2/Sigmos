find_package(Qt6 REQUIRED COMPONENTS Widgets PrintSupport)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Every screen is a Qt Designer form built by AUTOUIC from the .ui files below.
# The generated headers are never hand-written or listed as sources.
set(SIGMOS_FORMS
    MainWindow.ui
    StudyHubPage.ui
    HypothesisPage.ui
    AnalysisPage.ui
    ProbabilityLabPage.ui
    NotesPage.ui
    SessionPage.ui
)

# The screens exported from Figma, converted once to forms: the dialog shows them beside the
# workbench, and the text inside them is the design's own English. The pictures they paint live in
# assets/design with the fonts in assets/fonts, bundled by assets/design.qrc.
# Full paths: AUTOUIC resolves a relative form against the build directory, not the source one.
set(SIGMOS_DESIGN_FORMS
    ${CMAKE_CURRENT_SOURCE_DIR}/design/MainShell.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/StyleGuide.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/OneSampleTTest.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/TwoSampleTTest.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/OneSampleReady.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/OneSampleEdited.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/design/OneSampleInputError.ui
)

add_library(sigmos_ui STATIC
    Theme.cpp
    UiSupport.h
    DistributionChart.cpp
    ProbabilityChart.cpp
    LatexPreview.cpp
    XlsxImport.cpp
    third_party/miniz/miniz.c
    third_party/miniz/miniz_tdef.c
    third_party/miniz/miniz_tinfl.c
    third_party/miniz/miniz_zip.c
    I18n.cpp
    StudyHubPage.cpp
    HypothesisPage.cpp
    AnalysisPage.cpp
    ProbabilityLabPage.cpp
    NotesPage.cpp
    SessionPage.cpp
    MainWindow.cpp
    MainWindowDialogs.cpp
    ${SIGMOS_FORMS}
    # The preview sits beside the forms it builds: AUTOUIC looks for a form in the directory of the
    # source that includes its header.
    design/DesignPreview.cpp
    ${SIGMOS_DESIGN_FORMS}
)
target_include_directories(sigmos_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src/data
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/miniz)
target_compile_definitions(sigmos_ui PRIVATE MINIZ_EXPORT=)
target_link_libraries(sigmos_ui PUBLIC sigmos_core sigmos_data Qt6::Widgets Qt6::PrintSupport)
file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}" SIGMOS_SOURCE_PATH)
target_compile_definitions(sigmos_ui PRIVATE SIGMOS_SOURCE_DIR="${SIGMOS_SOURCE_PATH}")
sigmos_enable_warnings(sigmos_ui STRICT)

# The resource bundles ride on the executable: a static library's generated resource object is
# dropped by the linker unless something references it.
add_executable(Sigmos
    ${CMAKE_SOURCE_DIR}/src/main.cpp
    ${CMAKE_SOURCE_DIR}/assets/assets.qrc
    ${CMAKE_SOURCE_DIR}/assets/design.qrc)
target_link_libraries(Sigmos PRIVATE sigmos_ui)
sigmos_enable_warnings(Sigmos STRICT)

if(WIN32)
    set_target_properties(Sigmos PROPERTIES WIN32_EXECUTABLE ON)
endif()

include(GNUInstallDirs)

install(TARGETS Sigmos RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
# The CSV button reads `data/` beside the binary, so the folder stays where it was.
install(DIRECTORY ${CMAKE_SOURCE_DIR}/data DESTINATION bin)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/sources DESTINATION bin)
install(FILES ${CMAKE_SOURCE_DIR}/assets/styles/sigmos.qss
        DESTINATION ${CMAKE_INSTALL_DATADIR}/sigmos)
install(FILES ${CMAKE_SOURCE_DIR}/packaging/sigmos.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES ${CMAKE_SOURCE_DIR}/assets/icons/sigmos.svg
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)

# Ship the sample dataset beside the binary so the CSV button works from a build tree.
add_custom_command(TARGET Sigmos POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:Sigmos>/data
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/sources $<TARGET_FILE_DIR:Sigmos>/sources)

# Keep third-party and font notices with the installed package.
install(FILES ${CMAKE_SOURCE_DIR}/LICENSE ${CMAKE_SOURCE_DIR}/NOTICE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/sigmos)
install(FILES ${CMAKE_SOURCE_DIR}/assets/icons/nav/LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/sigmos RENAME Lucide-LICENSE)
install(FILES ${CMAKE_SOURCE_DIR}/assets/fonts/Inter-OFL.txt
              ${CMAKE_SOURCE_DIR}/assets/fonts/JetBrainsMono-OFL.txt
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/sigmos)
