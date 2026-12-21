# Tests for PC Cleanup Pro

if(NOT TARGET gtest)
    message(STATUS "Google Test not available - skipping unit tests")
    return()
endif()

add_executable(PCCleanupPro_UnitTests
    UnitTests/LoggerTest.cpp
    UnitTests/SystemInfoTest.cpp
)

target_include_directories(PCCleanupPro_UnitTests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(PCCleanupPro_UnitTests PRIVATE
    gtest
    gtest_main
)

add_test(NAME UnitTests COMMAND PCCleanupPro_UnitTests)
