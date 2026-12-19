include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# The Linux Civ6 executable statically links SQLite 3.18.0. Its embedded
# sqlite3_sourceid() string is
#   2017-03-28 18:48:43 424a0d380332858ee55bdebc4af3789f74e70a2b3ba1cf29d84b9b4bcf3e2e37
# and matches this amalgamation's SQLITE_SOURCE_ID. Rows from queries without
# ORDER BY follow the query planner, which differs between SQLite releases, so
# the simulator must not use the system library. SQLite is public domain.
# For offline builds set FETCHCONTENT_SOURCE_DIR_SQLITE3 to the unpacked
# sqlite-amalgamation-3180000 directory.
FetchContent_Declare(SQLite3
    URL https://www.sqlite.org/2017/sqlite-amalgamation-3180000.zip
    URL_HASH SHA256=1cfb91106650a12840e107db29f2ec4afe3d7f9dc5936770ef53bc3eb6387b6e)
FetchContent_MakeAvailable(SQLite3)

file(STRINGS "${sqlite3_SOURCE_DIR}/sqlite3.h" c6_sqlite_source_id
    REGEX "^#define SQLITE_SOURCE_ID")
if(NOT c6_sqlite_source_id MATCHES
        "\"2017-03-28 18:48:43 424a0d380332858ee55bdebc4af3789f74e70a2b3ba1cf29d84b9b4bcf3e2e37\"")
    message(FATAL_ERROR "SQLite source does not match Linux Civ6: ${c6_sqlite_source_id}")
endif()

enable_language(C)
find_package(Threads REQUIRED)
add_library(c6_sqlite3 STATIC "${sqlite3_SOURCE_DIR}/sqlite3.c")
target_include_directories(c6_sqlite3 SYSTEM PUBLIC "${sqlite3_SOURCE_DIR}")
# Options from the executable's sqlite3_compileoption_get() table, except
# OMIT_AUTOINIT. Without automatic initialization every sqlite3_open*() call
# would first need sqlite3_initialize(); initialization does not affect
# queries. COMPILER=clang-6.0.0 is informational.
target_compile_definitions(c6_sqlite3 PRIVATE
    SQLITE_DEFAULT_SYNCHRONOUS=2
    SQLITE_DEFAULT_WAL_SYNCHRONOUS=2
    SQLITE_ENABLE_FTS5
    SQLITE_ENABLE_JSON1
    SQLITE_HAVE_ISNAN
    SQLITE_OMIT_AUTHORIZATION
    SQLITE_OMIT_DEPRECATED
    SQLITE_OMIT_PROGRESS_CALLBACK
    SQLITE_OMIT_TCL_VARIABLE
    SQLITE_SYSTEM_MALLOC
    SQLITE_TEMP_STORE=2
    SQLITE_THREADSAFE=1)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(c6_sqlite3 PRIVATE -w -fno-fast-math -ffp-contract=off)
endif()
target_link_libraries(c6_sqlite3 PUBLIC Threads::Threads ${CMAKE_DL_LIBS} m)
