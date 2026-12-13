add_executable(sigmos_cli stats_cli.cpp)
target_link_libraries(sigmos_cli PRIVATE sigmos_core sigmos_data)
sigmos_enable_warnings(sigmos_cli)

# Lua helper tools are plain scripts: nothing to compile, they are listed so IDEs show them and
# so packaging can install them beside the app.
set(SIGMOS_LUA_TOOLS
    ${CMAKE_CURRENT_SOURCE_DIR}/reference_values.lua
    ${CMAKE_CURRENT_SOURCE_DIR}/check_layering.lua
    ${CMAKE_CURRENT_SOURCE_DIR}/session_fixture.lua
)
install(FILES ${SIGMOS_LUA_TOOLS} DESTINATION share/sigmos/tools)
