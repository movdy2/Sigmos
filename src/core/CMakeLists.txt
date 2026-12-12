add_library(math105_core STATIC
    Format.cpp
    Stats.cpp
    CsvData.cpp
    CurvePlot.cpp
    Report.cpp
)
target_include_directories(math105_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR})
math105_enable_warnings(math105_core STRICT)
