cmake_minimum_required(VERSION 3.21)

project(Math105Stats VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MATH105_BUILD_GUI   "Build the Qt6 desktop workbench" ON)
option(MATH105_BUILD_TESTS "Build the dependency-free unit tests" ON)
option(MATH105_BUILD_CLI   "Build the Qt-free command line runner" ON)

# ------------------------------------------------------------------
# Build identity (same pattern as PHY104: version + commit captured at configure time)
# ------------------------------------------------------------------
set(MATH105_GIT_COMMIT "unknown")
find_program(MATH105_GIT_EXECUTABLE NAMES git)
if(MATH105_GIT_EXECUTABLE AND EXISTS "${CMAKE_SOURCE_DIR}/.git")
    execute_process(
        COMMAND "${MATH105_GIT_EXECUTABLE}" rev-parse --short=12 HEAD
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        RESULT_VARIABLE MATH105_GIT_RESULT
        OUTPUT_VARIABLE MATH105_GIT_OUTPUT
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(MATH105_GIT_RESULT EQUAL 0 AND MATH105_GIT_OUTPUT MATCHES "^[0-9a-f]+$")
        set(MATH105_GIT_COMMIT "${MATH105_GIT_OUTPUT}")
    endif()
endif()
string(TIMESTAMP MATH105_BUILD_DATE "%Y-%m-%d" UTC)

configure_file(${CMAKE_SOURCE_DIR}/src/core/version.h.in
               ${CMAKE_BINARY_DIR}/src/core/version.h
               @ONLY)

# Warnings are applied per target: the production layers carry the stricter set.
function(math105_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /W4)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra)
        if("${ARGV1}" STREQUAL "STRICT")
            target_compile_options(${target} PRIVATE -Wshadow -Wconversion)
        endif()
    endif()
endfunction()

# Business layer: pure C++20, no Qt -> fast tests without a GUI toolkit.
add_subdirectory(src/core)

if(MATH105_BUILD_CLI)
    add_subdirectory(tools)
endif()

# Qt 6 is optional at configure time: a machine without it still builds core + tests.
if(MATH105_BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Widgets)
    if(Qt6_FOUND)
        add_subdirectory(src/ui)
    else()
        message(WARNING
            "Qt6 Widgets was not found: building the core engine, CLI and tests only.\n"
            "Install qt6-base-dev (Debian/Ubuntu), qt6-base (Arch) or Qt 6 via the online installer,\n"
            "or configure with -DMATH105_BUILD_GUI=OFF to silence this message.")
        set(MATH105_BUILD_GUI OFF)
    endif()
endif()

if(MATH105_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

message(STATUS "MATH 105 Stats ${PROJECT_VERSION} (commit ${MATH105_GIT_COMMIT})")
if(MATH105_BUILD_GUI)
    message(STATUS "  GUI:      Qt 6 workbench")
else()
    message(STATUS "  GUI:      disabled")
endif()
message(STATUS "  Tests:    ${MATH105_BUILD_TESTS}")
message(STATUS "  CLI:      ${MATH105_BUILD_CLI}")
