find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_library(sigmos_ui STATIC
    Theme.cpp
    Components.cpp
    DistributionChart.cpp
    WorkbenchPage.cpp
    MainWindow.cpp
)
target_include_directories(sigmos_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(sigmos_ui PUBLIC sigmos_core Qt6::Widgets)
target_compile_definitions(sigmos_ui PRIVATE SIGMOS_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
sigmos_enable_warnings(sigmos_ui STRICT)

add_executable(Sigmos main.cpp ${CMAKE_SOURCE_DIR}/assets/assets.qrc)
target_link_libraries(Sigmos PRIVATE sigmos_ui)
sigmos_enable_warnings(Sigmos STRICT)

if(WIN32)
    set_target_properties(Sigmos PROPERTIES WIN32_EXECUTABLE ON)
endif()

install(TARGETS Sigmos RUNTIME DESTINATION bin)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/data DESTINATION bin)
install(FILES ${CMAKE_SOURCE_DIR}/assets/styles/sigmos.qss DESTINATION share/sigmos)

# Ship the sample dataset beside the binary so the CSV button works from a build tree.
add_custom_command(TARGET Sigmos POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:Sigmos>/data)
