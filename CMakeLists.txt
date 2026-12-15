cmake_minimum_required(VERSION 3.21)

project(Sigmos VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SIGMOS_BUILD_GUI   "Build the Qt6 desktop workbench" ON)
option(SIGMOS_BUILD_TESTS "Build the dependency-free unit tests" ON)
option(SIGMOS_BUILD_CLI   "Build the Qt-free command line runner" ON)

# ------------------------------------------------------------------
# Build identity (same pattern as PHY104: version + commit captured at configure time)
# ------------------------------------------------------------------
set(SIGMOS_GIT_COMMIT "unknown")
find_program(SIGMOS_GIT_EXECUTABLE NAMES git)
if(SIGMOS_GIT_EXECUTABLE AND EXISTS "${CMAKE_SOURCE_DIR}/.git")
    execute_process(
        COMMAND "${SIGMOS_GIT_EXECUTABLE}" rev-parse --short=12 HEAD
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        RESULT_VARIABLE SIGMOS_GIT_RESULT
        OUTPUT_VARIABLE SIGMOS_GIT_OUTPUT
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(SIGMOS_GIT_RESULT EQUAL 0 AND SIGMOS_GIT_OUTPUT MATCHES "^[0-9a-f]+$")
        set(SIGMOS_GIT_COMMIT "${SIGMOS_GIT_OUTPUT}")
    endif()
endif()
string(TIMESTAMP SIGMOS_BUILD_DATE "%Y-%m-%d" UTC)

configure_file(${CMAKE_SOURCE_DIR}/src/core/version.h.in
               ${CMAKE_BINARY_DIR}/src/core/version.h
               @ONLY)

# Warnings are applied per target: the production layers carry the stricter set.
function(sigmos_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /W4)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra)
        if("${ARGV1}" STREQUAL "STRICT")
            target_compile_options(${target} PRIVATE -Wshadow -Wconversion)
        endif()
    endif()
endfunction()

# Vendored SQLite amalgamation (third_party/sqlite): the persistence layer links it.
add_subdirectory(third_party/sqlite)

# Business layer: pure C++20, no Qt -> fast tests without a GUI toolkit.
add_subdirectory(src/core)

# Persistence layer: session files on disk, still Qt-free (so the store is unit tested).
add_subdirectory(src/data)

if(SIGMOS_BUILD_CLI)
    add_subdirectory(tools)
endif()

# Qt 6 is optional at configure time: a machine without it still builds core + tests.
if(SIGMOS_BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Widgets PrintSupport)
    if(Qt6_FOUND)
        add_subdirectory(src/ui)
    else()
        message(WARNING
            "Qt6 Widgets was not found: building the core engine, CLI and tests only.\n"
            "Install qt6-base-dev (Debian/Ubuntu), qt6-base (Arch) or Qt 6 via the online installer,\n"
            "or configure with -DSIGMOS_BUILD_GUI=OFF to silence this message.")
        set(SIGMOS_BUILD_GUI OFF)
    endif()
endif()

# Helper/verification tools are Lua (standard library only); they are optional at build time.
find_program(SIGMOS_LUA_EXECUTABLE NAMES lua lua5.4 lua5.3 luajit)
if(SIGMOS_LUA_EXECUTABLE)
    message(STATUS "  Lua:      ${SIGMOS_LUA_EXECUTABLE} (tools/*.lua run as ctest checks)")
else()
    message(STATUS "  Lua:      not found (tools/*.lua are skipped; install lua5.4 to run them)")
endif()

if(SIGMOS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

message(STATUS "Sigmos ${PROJECT_VERSION} (commit ${SIGMOS_GIT_COMMIT})")
if(SIGMOS_BUILD_GUI)
    message(STATUS "  GUI:      Qt 6 workbench")
else()
    message(STATUS "  GUI:      disabled")
endif()
message(STATUS "  Tests:    ${SIGMOS_BUILD_TESTS}")
message(STATUS "  CLI:      ${SIGMOS_BUILD_CLI}")

# ------------------------------------------------------------------
# Packaging, second stage: `cpack -G DEB` builds an installable .deb
# ------------------------------------------------------------------
if(SIGMOS_BUILD_GUI)
    set(CPACK_GENERATOR "DEB")
    set(CPACK_PACKAGE_NAME "sigmos")
    set(CPACK_PACKAGE_VENDOR "Sigmos")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Statistics workbench for the MATH105 course")
    set(CPACK_PACKAGE_DESCRIPTION
        "Sigmos reads a dataset or a set of summary values and carries it through the MATH105
 course: descriptive statistics, sampling distributions, estimation, hypothesis tests, ANOVA,
 regression and nine distribution families, with an offline study hub built from the textbook
 chapters.")
    set(CPACK_DEBIAN_PACKAGE_DESCRIPTION "${CPACK_PACKAGE_DESCRIPTION}")
    set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/movdy2/Sigmos")
    set(CPACK_PACKAGE_CONTACT "Sigmos project <sigmos@users.noreply.github.com>")
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_SOURCE_DIR}/LICENSE")
    set(CPACK_PACKAGE_CHECKSUM "SHA256")
    set(CPACK_STRIP_FILES ON)
    set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
    set(CPACK_DEBIAN_PACKAGE_SECTION "education")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "${CPACK_PACKAGE_CONTACT}")
    # The workbench links Qt 6 Widgets and PrintSupport; the icon is an SVG, so the image plugin
    # has to be installed with it.
    set(CPACK_DEBIAN_PACKAGE_DEPENDS
        "libc6, libstdc++6, libqt6core6, libqt6gui6, libqt6widgets6, libqt6printsupport6, libqt6svg6")
    include(CPack)
    message(STATUS "  Package:  cpack -G DEB -> sigmos_${PROJECT_VERSION}_<arch>.deb")
endif()
