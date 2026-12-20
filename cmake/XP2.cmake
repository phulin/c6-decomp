# Keep the recovered ABI on its own pinned compiler. The host tools, CLI and
# simulator share the existing CMake configuration in target/cpp.
set(C6_XP2_JOBS 3 CACHE STRING "Parallel Clang 6 jobs in the XP2 archive build")
set(xp2_tools "${CMAKE_CURRENT_SOURCE_DIR}/tools/reconstruction")
set(xp2_build python3 -B "${xp2_tools}/check.py" --build "${CMAKE_BINARY_DIR}" -j "${C6_XP2_JOBS}")
add_custom_target(xp2
    COMMAND ${xp2_build}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Build the native C++17 XP2 archive and verify its symbol manifest"
    VERBATIM USES_TERMINAL)
if(C6_CHECKS)
    add_custom_target(check_xp2
        COMMAND ${xp2_build} --tests
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Build and run the native XP2 checks"
        VERBATIM USES_TERMINAL)
endif()
