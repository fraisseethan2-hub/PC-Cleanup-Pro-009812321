# CompilerOptions.cmake - Compiler flags and warnings for PC Cleanup Pro

if(MSVC)
    # High warning level, treat some as errors
    add_compile_options(
        /W4
        /permissive-
        /Zc:__cplusplus
        /Zc:preprocessor
        /utf-8
        /MP          # Multi-processor compilation
        /EHsc
    )

    # Disable specific noisy warnings
    add_compile_options(
        /wd4100      # unreferenced formal parameter (common in COM interfaces)
        /wd4189      # local variable is initialized but not referenced
    )

    # Security & modern C++
    add_compile_definitions(
        _CRT_SECURE_NO_WARNINGS
        _SCL_SECURE_NO_WARNINGS
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        UNICODE
        _UNICODE
    )

    # Release optimizations
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /Ob2 /Oi /Ot /GL")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /LTCG /OPT:REF /OPT:ICF")

    # Debug
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi /RTC1")
else()
    message(WARNING "PC Cleanup Pro is primarily designed for MSVC on Windows")
endif()
