find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_library(math105_ui STATIC
    Theme.cpp
    Components.cpp
    DistributionChart.cpp
    WorkbenchPage.cpp
    MainWindow.cpp
)
target_include_directories(math105_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(math105_ui PUBLIC math105_core Qt6::Widgets)
target_compile_definitions(math105_ui PRIVATE MATH105_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
math105_enable_warnings(math105_ui STRICT)

add_executable(MATH105Stats main.cpp ${CMAKE_SOURCE_DIR}/assets/assets.qrc)
target_link_libraries(MATH105Stats PRIVATE math105_ui)
math105_enable_warnings(MATH105Stats STRICT)

if(WIN32)
    set_target_properties(MATH105Stats PROPERTIES WIN32_EXECUTABLE ON)
endif()

install(TARGETS MATH105Stats RUNTIME DESTINATION bin)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/data DESTINATION bin)
install(FILES ${CMAKE_SOURCE_DIR}/assets/styles/math105.qss DESTINATION share/math105)

# Ship the sample dataset beside the binary so the CSV button works from a build tree.
add_custom_command(TARGET MATH105Stats POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:MATH105Stats>/data)
