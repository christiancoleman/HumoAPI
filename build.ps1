# Usage:
# PS ..\HumoAPI> .\build.ps1 64 Debug

Set-Location (Get-Item $PSScriptRoot)

. ./KoalaBox/build.ps1 HumoAPI @args

Build-Project
