# Configure only
param([string]$Configuration = "Release")
$Root = Split-Path -Parent $PSScriptRoot
$BuildDir = "$Root\build\$($Configuration.ToLower())"
cmake -B $BuildDir -S $Root -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=$Configuration
