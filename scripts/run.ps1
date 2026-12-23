
param(
    [switch]$Debug,
    [switch]$Release
)

# root directory
$RootDir = Resolve-Path (Get-Item "$PSScriptRoot\..").FullName

# exe name
$ExeName = "Lacaille.exe"

# exe paths
$DebugPath = Join-Path $RootDir "build\x64-windows-msvc-debug\Debug\$ExeName"
$ReleasePath = Join-Path $RootDir "build\x64-windows-msvc-release\Release\$ExeName"

if ($Debug) {
    if (!(Test-Path $DebugPath)) {
        Write-Error "Could not find $DebugPath"
        exit 1
    }    

    & $DebugPath
}
elseif ($Release) {
    if (!(Test-Path $ReleasePath)) {
        Write-Error "Could not find $ReleasePath"
        exit 1
    }

    & $ReleasePath
}
else {
    if (!(Test-Path $ReleasePath)) {
        Write-Error "Could not find $ReleasePath"
        exit 1
    }    

    & $ReleasePath
}
