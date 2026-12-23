<#
    build game:
        ./build.ps1 -Debug
        ./build.ps1 -Release
        ./build.ps1 -Debug -Clean
        ./build.ps1 -Release -Clean
#>

param(
    [switch]$Debug,
    [switch]$Release
)

# root directory
$RootDir = Resolve-Path (Get-Item "$PSScriptRoot\..").FullName

# cmake build directories
$BuildDir = Join-path $RootDir "build"
$InstallDir = Join-path $RootDir "install"

if ($Debug) {
    Write-Host "Creating debug build with CMake"
    
    Set-Location $RootDir; cmake --preset x64-windows-msvc-debug
    Set-Location $RootDir; cmake --build --preset x64-windows-msvc-debug     
    
    Write-Host "Done."
}
elseif ($Release) {
    Write-Host "Creating release build with CMake..."

    Set-Location $RootDir; cmake --preset x64-windows-msvc-release
    Set-Location $RootDir; cmake --build --preset x64-windows-msvc-release     

    Write-Host "Done."
}
else {
    Write-Host "Build type not specified."
    Write-Host "Creating release build with CMake..."

    Set-Location $RootDir; cmake --preset x64-windows-msvc-release
    Set-Location $RootDir; cmake --build --preset x64-windows-msvc-release

    Write-Host "Done."
}