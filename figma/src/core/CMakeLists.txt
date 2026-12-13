add_library(sigmos_core STATIC
    Format.cpp
    Stats.cpp
    Estimation.cpp
    Sampling.cpp
    Inference.cpp
    CsvData.cpp
    CurvePlot.cpp
    Report.cpp
    Distributions.cpp
    Calculator.cpp
    Latex.cpp
    Session.cpp
    FormulaSheet.cpp
    StudyContent.cpp
    Localization.cpp
    XlsWriter.cpp
)
target_include_directories(sigmos_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR})
sigmos_enable_warnings(sigmos_core STRICT)
