function Build-Project {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][string]$Target,
        [Parameter(Mandatory)][string]$SourceDirectory,
        [ValidateSet('32', '64', 'Both')][string]$Arch = 'Both',
        [ValidateSet('Debug', 'Release', 'RelWithDebInfo')][string]$Config = 'Release',
        [ValidateSet('Auto', '2022', '2026')][string]$VisualStudioVersion = 'Auto',
        [string]$CMakePath,
        [string[]]$CMakeOptions = @()
    )

    $ErrorActionPreference = 'Stop'
    function Invoke-CMake([string[]]$Arguments, [string]$Stage) {
        # Windows PowerShell 5.1 can turn redirected native stderr warnings
        # into terminating errors. CMake's exit code determines success.
        $ErrorActionPreference = 'Continue'
        & $cmake @Arguments | Out-Host
        if ($LASTEXITCODE -ne 0) {
            throw "CMake $Stage failed (exit $LASTEXITCODE)."
        }
    }
    $SourceDirectory = (Resolve-Path -LiteralPath $SourceDirectory).Path
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    if (!(Test-Path -LiteralPath $vswhere)) {
        throw 'Visual Studio Installer was not found. Install Visual Studio 2022 or 2026 with Desktop development with C++ and a Windows SDK.'
    }
    $instances = & $vswhere -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -format json | ConvertFrom-Json
    if ($LASTEXITCODE -ne 0) { throw 'Visual Studio discovery failed.' }
    $instances = @($instances | Where-Object {
        $major = ([version]$_.installationVersion).Major
        $_.isComplete -and ($major -in 17, 18) -and
        ($VisualStudioVersion -eq 'Auto' -or $major -eq @{ '2022' = 17; '2026' = 18 }[$VisualStudioVersion])
    } | Sort-Object { [version]$_.installationVersion } -Descending)
    if (!$instances.Count) {
        throw "No matching Visual Studio ($VisualStudioVersion) C++ installation found. Install Desktop development with C++ and a Windows SDK."
    }
    $instance = $instances[0]
    $major = ([version]$instance.installationVersion).Major
    $year = @{ 17 = '2022'; 18 = '2026' }[$major]
    $generator = "Visual Studio $major $year"

    # Prefer the selected VS installation's CMake; PATH may contain an incompatible tool.
    $candidates = @()
    if ($CMakePath) {
        $candidates += (Get-Command $CMakePath -CommandType Application -ErrorAction Stop).Source
    } else {
        $candidates += Join-Path $instance.installationPath 'Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe'
        $candidates += @(Get-Command cmake -CommandType Application -All -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source)
    }
    $cmake = $null
    foreach ($candidate in ($candidates | Select-Object -Unique)) {
        if (!(Test-Path -LiteralPath $candidate)) { continue }
        try {
            $capabilities = & $candidate -E capabilities | ConvertFrom-Json
            if ($LASTEXITCODE -eq 0 -and
                [version]"$($capabilities.version.major).$($capabilities.version.minor).$($capabilities.version.patch)" -ge [version]'3.24' -and
                $generator -in $capabilities.generators.name) {
                $cmake = $candidate
                break
            }
        } catch {
            Write-Verbose "Unable to read CMake capabilities from ${candidate}: $_"
        }
    }
    if (!$cmake) {
        throw "No compatible CMake found for $generator. Install the Visual Studio C++ CMake tools (VS 2026 needs CMake 4.2+), or supply -CMakePath."
    }
    if ($env:CMAKE_OPTIONS) {
        # Retain the old single-option environment setting without evaluating shell code.
        $CMakeOptions = @($env:CMAKE_OPTIONS) + $CMakeOptions
    }
    foreach ($option in $CMakeOptions) {
        if ($option -notmatch '^(-D|-U)' -or $option -match '^-[DU]CMAKE_(GENERATOR|HOME_DIRECTORY|BUILD_TYPE|TOOLCHAIN_FILE|C_COMPILER|CXX_COMPILER)') {
            throw "Unsupported CMake option '$option'. Use -D/-U cache options; the script manages the source, build directory and Visual Studio toolchain."
        }
    }
    Write-Host "Visual Studio: $($instance.displayName) ($($instance.installationPath))"
    Write-Host "CMake: $cmake"
    $architectures = if ($Arch -eq 'Both') { @('32', '64') } else { @($Arch) }
    $outputs = @()
    foreach ($architecture in $architectures) {
        $platform = if ($architecture -eq '32') { 'Win32' } else { 'x64' }
        $buildDirectory = Join-Path $SourceDirectory "build/vs$major/$($instance.instanceId)/$architecture"
        $configureArgs = @('-S', $SourceDirectory, '-B', $buildDirectory, '-G', $generator, '-A', $platform,
            "-DCMAKE_GENERATOR_INSTANCE=$($instance.installationPath)") + $CMakeOptions
        Invoke-CMake -Arguments $configureArgs -Stage "configure for $architecture-bit"
        Invoke-CMake -Arguments @('--build', $buildDirectory, '--target', $Target, '--config', $Config, '--parallel') -Stage "build for $architecture-bit"
        $outputDirectory = Join-Path $buildDirectory $Config
        Write-Host "Built ${architecture}-bit: $outputDirectory"
        $outputs += [pscustomobject]@{ Arch = $architecture; Path = $outputDirectory }
    }
    [pscustomobject]@{ VisualStudioMajor = $major; OutputDirectories = $outputs }
}
