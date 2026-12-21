# Dependencies.cmake - External dependencies for PC Cleanup Pro

include(FetchContent)

# ---------------------------------------------------------------------------
# SQLite amalgamation
# Prefer the copy downloaded by CI into external/sqlite, otherwise fetch it.
# ---------------------------------------------------------------------------
set(SQLITE_AMALGAMATION_DIR "")

if(EXISTS "${CMAKE_SOURCE_DIR}/external/sqlite/sqlite3.c")
    set(SQLITE_AMALGAMATION_DIR "${CMAKE_SOURCE_DIR}/external/sqlite")
    message(STATUS "Using SQLite amalgamation from: ${SQLITE_AMALGAMATION_DIR}")
elseif(EXISTS "${CMAKE_SOURCE_DIR}/external/sqlite/sqlite-amalgamation-3460100/sqlite3.c")
    set(SQLITE_AMALGAMATION_DIR "${CMAKE_SOURCE_DIR}/external/sqlite/sqlite-amalgamation-3460100")
    message(STATUS "Using SQLite amalgamation from: ${SQLITE_AMALGAMATION_DIR}")
else()
    message(STATUS "SQLite amalgamation not found locally, fetching...")
    FetchContent_Declare(
        sqlite_amalgamation
        URL https://www.sqlite.org/2024/sqlite-amalgamation-3460100.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(sqlite_amalgamation)
    set(SQLITE_AMALGAMATION_DIR "${sqlite_amalgamation_SOURCE_DIR}")
endif()

if(NOT EXISTS "${SQLITE_AMALGAMATION_DIR}/sqlite3.c")
    message(FATAL_ERROR "sqlite3.c not found in ${SQLITE_AMALGAMATION_DIR}")
endif()

# Build SQLite as a static library
add_library(sqlite3 STATIC
    "${SQLITE_AMALGAMATION_DIR}/sqlite3.c"
)
target_include_directories(sqlite3 PUBLIC "${SQLITE_AMALGAMATION_DIR}")
target_compile_definitions(sqlite3 PRIVATE
    SQLITE_ENABLE_FTS5
    SQLITE_ENABLE_JSON1
    SQLITE_THREADSAFE=1
    SQLITE_DEFAULT_MEMSTATUS=0
    SQLITE_OMIT_DEPRECATED
)
# SQLite is C, silence some MSVC noise
if(MSVC)
    target_compile_options(sqlite3 PRIVATE /W0)
endif()

message(STATUS "SQLite amalgamation: ${SQLITE_AMALGAMATION_DIR}")

# ---------------------------------------------------------------------------
# Google Test (optional)
# ---------------------------------------------------------------------------
if(PCCLEANUP_BUILD_TESTS)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

message(STATUS "Dependencies configured")
