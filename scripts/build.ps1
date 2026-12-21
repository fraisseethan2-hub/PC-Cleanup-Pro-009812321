# Build script for PC Cleanup Pro (local Windows development)
param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Release",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot

Write-Host "=== PC Cleanup Pro Build ===" -ForegroundColor Cyan
Write-Host "Configuration: $Configuration"

if ($Clean -and (Test-Path "$Root\build")) {
    Write-Host "Cleaning build directory..."
    Remove-Item -Recurse -Force "$Root\build"
}

$BuildDir = "$Root\build\$($Configuration.ToLower())"

cmake -B $BuildDir -S $Root `
    -G "Visual Studio 17 2022" `
    -A x64 `
    -DCMAKE_BUILD_TYPE=$Configuration `
    -DPCCLEANUP_BUILD_TESTS=ON

if ($LASTEXITCODE -ne 0) { throw "CMake configure failed" }

cmake --build $BuildDir --config $Configuration --parallel

if ($LASTEXITCODE -ne 0) { throw "Build failed" }

Write-Host "Build succeeded." -ForegroundColor Green
Write-Host "Executable should be in: $BuildDir\bin\$Configuration\PCCleanupPro.exe"
