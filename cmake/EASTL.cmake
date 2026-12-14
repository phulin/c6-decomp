include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# Both Electronic Arts projects use BSD-3-Clause (LICENSE in each archive).
# EABase is the revision selected by EASTL 3.27.01. For offline builds set
# FETCHCONTENT_SOURCE_DIR_EASTL and FETCHCONTENT_SOURCE_DIR_EABASE to the
# unpacked source roots. Populate only, as upstream sets its own C++17 flags.
FetchContent_Declare(EABase
    URL https://codeload.github.com/electronicarts/EABase/tar.gz/0699a15efdfd20b6cecf02153bfa5663decb653c
    URL_HASH SHA256=d33041d12765412080473568fec1e7cc17cde7255b6eb914085ccdf3c00911ad
    SOURCE_SUBDIR include)
FetchContent_Declare(EASTL
    URL https://codeload.github.com/electronicarts/EASTL/tar.gz/refs/tags/3.27.01
    URL_HASH SHA256=fce43bf443f5569b00a8deae735394ea0b16f6c3f96867a17ded50775ffcdd12
    SOURCE_SUBDIR source)
FetchContent_MakeAvailable(EABase EASTL)

file(GLOB eastl_sources "${eastl_SOURCE_DIR}/source/*.cpp")
add_library(EASTL STATIC ${eastl_sources})
target_compile_features(EASTL PUBLIC cxx_std_20)
target_include_directories(EASTL SYSTEM PUBLIC
    "${eastl_SOURCE_DIR}/include" "${eabase_SOURCE_DIR}/include/Common")
# On Linux EASTL_DLL selects EASTL's own aligned new[]/delete[] implementation
# in allocator.h, avoiding a dependency on EA's custom global new[] overloads.
target_compile_definitions(EASTL PUBLIC EASTL_OPENSOURCE=1 EASTL_DLL=1)

# Standalone GCC and Clang probes compile simulator headers outside CMake.
# Emit one argument per line so paths with spaces remain a single argument.
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/eastl-probe-flags.txt" CONTENT
"-isystem
$<JOIN:$<TARGET_PROPERTY:EASTL,INTERFACE_SYSTEM_INCLUDE_DIRECTORIES>,\n-isystem\n>
-D$<JOIN:$<TARGET_PROPERTY:EASTL,INTERFACE_COMPILE_DEFINITIONS>,\n-D>
")
