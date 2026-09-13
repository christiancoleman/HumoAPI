# Examples: .\build.ps1 64 Debug; .\build.ps1 Both Release -Package
[CmdletBinding()]
param(
    [Parameter(Position = 0)][ValidateSet('32', '64', 'Both')][string]$Arch = 'Both',
    [Parameter(Position = 1)][ValidateSet('Debug', 'Release', 'RelWithDebInfo')][string]$Config = 'Release',
    [ValidateSet('Auto', '2022', '2026')][string]$VisualStudioVersion = 'Auto',
    [string]$CMakePath,
    [string[]]$CMakeOptions = @(),
    [switch]$Package
)

$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/PandorasBox/build.ps1"
$build = Build-Project -Target HumoAPI -SourceDirectory $PSScriptRoot -Arch $Arch -Config $Config `
    -VisualStudioVersion $VisualStudioVersion -CMakePath $CMakePath -CMakeOptions $CMakeOptions

if ($Package) {
    # A fresh staging directory prevents DLLs from an earlier build entering the archive.
    $packageName = "HumoAPI-vs$($build.VisualStudioMajor)-$Arch-$Config"
    $packageDirectory = Join-Path $PSScriptRoot "build/packages/$packageName-$([guid]::NewGuid().ToString('N'))"
    New-Item -ItemType Directory -Path $packageDirectory | Out-Null
    foreach ($output in $build.OutputDirectories) {
        $dllName = if ($output.Arch -eq '32') { 'steam_api.dll' } else { 'steam_api64.dll' }
        Copy-Item -LiteralPath (Join-Path $output.Path $dllName) -Destination $packageDirectory
    }
    Copy-Item -LiteralPath "$PSScriptRoot/res/HumoAPI.config.json", "$PSScriptRoot/README.adoc" -Destination $packageDirectory
    $archive = Join-Path $PSScriptRoot "build/packages/$packageName.zip"
    Compress-Archive -Path "$packageDirectory/*" -DestinationPath $archive -Force
    Write-Host "Package: $archive"
}
