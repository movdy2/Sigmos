# SQLite 3.38.2 amalgamation, vendored so the build needs no system package.
# Upstream: https://sqlite.org (public domain). One C file, compiled once.
add_library(sigmos_sqlite3 STATIC sqlite3.c)

target_include_directories(sigmos_sqlite3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_definitions(sigmos_sqlite3 PRIVATE
    SQLITE_THREADSAFE=1
    SQLITE_OMIT_LOAD_EXTENSION
    SQLITE_DQS=0
    SQLITE_DEFAULT_FOREIGN_KEYS=1
    SQLITE_ENABLE_COLUMN_METADATA=0
)

set_target_properties(sigmos_sqlite3 PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
)

# Third-party code keeps upstream's warnings: the project's warning set belongs to our sources.
if(MSVC)
    target_compile_options(sigmos_sqlite3 PRIVATE /w)
else()
    target_compile_options(sigmos_sqlite3 PRIVATE -w)
endif()
