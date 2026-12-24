include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# XP2 uses the EASTL revision installed by tools/reconstruction/eastl_flags.py.
# Supply the matching build definitions and EABase headers (BSD-3-Clause).
# Set FETCHCONTENT_SOURCE_DIR_EABASE to an unpacked source tree for offline use.
FetchContent_Declare(EABase
    URL https://codeload.github.com/electronicarts/EABase/tar.gz/0699a15efdfd20b6cecf02153bfa5663decb653c
    URL_HASH SHA256=d33041d12765412080473568fec1e7cc17cde7255b6eb914085ccdf3c00911ad
    SOURCE_SUBDIR include)
FetchContent_MakeAvailable(EABase)

# One argument per line keeps paths with spaces intact.
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/eastl-probe-flags.txt" CONTENT
"-isystem
${eabase_SOURCE_DIR}/include/Common
-DEASTL_OPENSOURCE=1
-DEASTL_DLL=1
")
