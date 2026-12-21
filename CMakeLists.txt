cmake_minimum_required(VERSION 3.21)
project(PCCleanupPro VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(PCCLEANUP_BUILD_TESTS "Build unit and integration tests" ON)
option(PCCLEANUP_ENABLE_LOGGING "Enable detailed logging" ON)

# Include custom CMake modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(Version)
include(CompilerOptions)
include(Dependencies)

# Version info
set(PCCLEANUP_VERSION_MAJOR 1)
set(PCCLEANUP_VERSION_MINOR 0)
set(PCCLEANUP_VERSION_PATCH 0)
set(PCCLEANUP_VERSION "${PCCLEANUP_VERSION_MAJOR}.${PCCLEANUP_VERSION_MINOR}.${PCCLEANUP_VERSION_PATCH}")

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Source groups
set(APP_SOURCES
    src/main.cpp
    src/Application/Application.cpp
    src/Application/ApplicationContext.cpp
)

set(CORE_SOURCES
    src/Core/Logger/Logger.cpp
    src/Core/Configuration/ConfigurationManager.cpp
    src/Core/Database/Database.cpp
    src/Core/Database/Schema.cpp
    src/Core/System/SystemInfo.cpp
    src/Core/System/DiskInfo.cpp
    src/Core/System/ProcessInfo.cpp
    src/Core/Security/PrivilegeManager.cpp
    src/Core/Utilities/StringUtils.cpp
    src/Core/Utilities/PathUtils.cpp
    src/Core/Utilities/FileUtils.cpp
    src/Core/Utilities/HashUtils.cpp
    src/Core/Utilities/JsonUtils.cpp
)

set(UI_SOURCES
    src/UI/Window/MainWindow.cpp
    src/UI/Window/WindowBase.cpp
    src/UI/Navigation/NavigationManager.cpp
    src/UI/Navigation/Sidebar.cpp
    src/UI/Controls/Button.cpp
    src/UI/Controls/Card.cpp
    src/UI/Controls/ProgressBar.cpp
    src/UI/Controls/ListView.cpp
    src/UI/Controls/TabControl.cpp
    src/UI/Components/HeaderBar.cpp
    src/UI/Components/StatusBar.cpp
    src/UI/Controls/ChartControl.cpp
    src/UI/Dialogs/ConfirmDialog.cpp
    src/UI/Dialogs/ProgressDialog.cpp
    src/UI/Themes/ThemeManager.cpp
    src/UI/Themes/DarkTheme.cpp
    src/UI/Themes/LightTheme.cpp
    src/UI/Pages/Dashboard/DashboardPage.cpp
    src/UI/Pages/Analysis/AnalysisPage.cpp
    src/UI/Pages/Cleanup/CleanupPage.cpp
    src/UI/Pages/WindowsCleanup/WindowsCleanupPage.cpp
    src/UI/Pages/SystemMaintenance/SystemMaintenancePage.cpp
    src/UI/Pages/StorageAnalysis/StorageAnalysisPage.cpp
    src/UI/Pages/Applications/ApplicationsPage.cpp
    src/UI/Pages/Reports/ReportsPage.cpp
    src/UI/Pages/Settings/SettingsPage.cpp
)

set(SERVICE_SOURCES
    src/Services/SystemMonitoring/SystemMonitor.cpp
    src/Services/SystemMonitoring/CpuMonitor.cpp
    src/Services/SystemMonitoring/MemoryMonitor.cpp
    src/Services/SystemMonitoring/DiskMonitor.cpp
    src/Services/Storage/StorageAnalyzer.cpp
    src/Services/Storage/DriveEnumerator.cpp
    src/Services/Analysis/AnalysisEngine.cpp
    src/Services/Analysis/TempFileScanner.cpp
    src/Services/Analysis/CacheScanner.cpp
    src/Services/Analysis/LargeFileScanner.cpp
    src/Services/Analysis/DuplicateScanner.cpp
    src/Services/Analysis/OldFileScanner.cpp
    src/Services/Cleanup/CleanupEngine.cpp
    src/Services/Cleanup/SafeFileDeleter.cpp
    src/Services/Cleanup/CleanupProfile.cpp
    src/Services/WindowsMaintenance/WinSxSAnalyzer.cpp
    src/Services/WindowsMaintenance/ReservedStorageInfo.cpp
    src/Services/WindowsMaintenance/DismHelper.cpp
    src/Services/Applications/AppEnumerator.cpp
    src/Services/Applications/AppCacheScanner.cpp
    src/Services/Reporting/ReportGenerator.cpp
    src/Services/Reporting/HistoryManager.cpp
    src/Services/Notifications/NotificationService.cpp
)

set(MODEL_SOURCES
    src/Models/System/SystemMetrics.cpp
    src/Models/Storage/DriveInfo.cpp
    src/Models/Storage/FileEntry.cpp
    src/Models/Analysis/ScanResult.cpp
    src/Models/Analysis/ScanCategory.cpp
    src/Models/Cleanup/CleanupItem.cpp
    src/Models/Cleanup/CleanupResult.cpp
    src/Models/Reports/Report.cpp
)

# Resource file (Windows)
if(WIN32)
    set(RESOURCE_SOURCES src/Resources/Resources.rc)
endif()

# Main executable
add_executable(PCCleanupPro WIN32
    ${APP_SOURCES}
    ${CORE_SOURCES}
    ${UI_SOURCES}
    ${SERVICE_SOURCES}
    ${MODEL_SOURCES}
    ${RESOURCE_SOURCES}
)

# Include directories
target_include_directories(PCCleanupPro PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Resources
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Ensure the resource compiler can find Icons\app.ico and resource.h
set(CMAKE_RC_FLAGS "${CMAKE_RC_FLAGS} /I\"${CMAKE_CURRENT_SOURCE_DIR}/src/Resources\"")


# Link libraries
target_link_libraries(PCCleanupPro PRIVATE
    d2d1
    dwrite
    dxgi
    windowscodecs
    ole32
    oleaut32
    uuid
    shell32
    shlwapi
    advapi32
    user32
    gdi32
    comctl32
    comdlg32
    winhttp
    sqlite3
)

# Compiler definitions
target_compile_definitions(PCCleanupPro PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
    PCCLEANUP_VERSION="${PCCLEANUP_VERSION}"
    $<$<BOOL:${PCCLEANUP_ENABLE_LOGGING}>:PCCLEANUP_ENABLE_LOGGING>
)

# MSVC specific
if(MSVC)
    target_compile_options(PCCleanupPro PRIVATE /W4 /permissive- /Zc:__cplusplus /utf-8)
    target_link_options(PCCleanupPro PRIVATE /SUBSYSTEM:WINDOWS)
endif()

# Tests
if(PCCLEANUP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Install rules (for packaging reference)
install(TARGETS PCCleanupPro RUNTIME DESTINATION bin)
install(DIRECTORY src/Resources/ DESTINATION share/PCCleanupPro/Resources
        PATTERN "*.rc" EXCLUDE)

# Generate version header
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/Version.h
    @ONLY
)

message(STATUS "PC Cleanup Pro v${PCCLEANUP_VERSION} configured")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build tests: ${PCCLEANUP_BUILD_TESTS}")
