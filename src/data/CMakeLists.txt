add_library(sigmos_data STATIC
    SessionStore.cpp
)
target_include_directories(sigmos_data PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(sigmos_data PUBLIC sigmos_core)
sigmos_enable_warnings(sigmos_data STRICT)
