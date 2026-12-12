# Run on a trusted Windows machine with VS and plugin-sdk preinstalled.
# Does NOT deploy to GTA SA. PowerShell 5.1 and 7 supported.
[CmdletBinding()]
param(
    [string]$PluginSdkDir = 'C:\GTA-Modding\plugin-sdk'
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$project = Join-Path $root 'project_files\sky-ui.vcxproj'
$asi = Join-Path $root 'output\asi\SkyUI.asi'
$lib = Join-Path $PluginSdkDir 'output\lib\plugin.lib'
$safety = Join-Path $PluginSdkDir 'safetyhook\safetyhook.hpp'
foreach ($required in @($project, $lib, $safety)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) {
        throw "Missing prerequisite: $required. Ensure plugin-sdk is installed and built on this runner."
    }
}
$env:PLUGIN_SDK_DIR = $PluginSdkDir
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path -LiteralPath $vswhere)) { throw "vswhere not found: $vswhere" }
$msbuild = & $vswhere -latest -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'MSBuild not found.' }
$projectXml = [System.IO.File]::ReadAllText($project)
if ($projectXml -notmatch 'ReleaseSA\|Win32') { throw 'ReleaseSA|Win32 configuration not found in project.' }
$toolset = [regex]::Match($projectXml, '<PlatformToolset>(v\d+)</PlatformToolset>').Groups[1].Value
Write-Host "Project toolset: $toolset (must be installed on runner)"
$out = Join-Path $root 'output\asi'
New-Item -ItemType Directory -Force -Path $out | Out-Null
# A failed build must never upload a stale ASI.
if (Test-Path -LiteralPath $asi) { Remove-Item -LiteralPath $asi -Force }
$flags = @('/p:Configuration=ReleaseSA', '/p:Platform=Win32',
    "/p:OutDir=$($out.Replace('\','/'))/", '/p:PostBuildEventUseInBuild=false',
    '/m:1', '/v:minimal', '/nologo')
Write-Host 'Clean ReleaseSA Win32'
& $msbuild $project '/t:Clean' @flags
if ($LASTEXITCODE -ne 0) { throw "Clean failed ($LASTEXITCODE)" }
Write-Host 'Rebuild ReleaseSA Win32'
& $msbuild $project '/t:Rebuild' @flags
if ($LASTEXITCODE -ne 0) { throw "Rebuild failed ($LASTEXITCODE)" }
if (-not (Test-Path -LiteralPath $asi -PathType Leaf)) { throw "ASI missing: $asi" }
$hash = (Get-FileHash -LiteralPath $asi -Algorithm SHA256).Hash
$marker = Join-Path $root 'LATEST_BUILD.txt'
"ReleaseSA Win32 | $(Get-Date -Format s) | $asi | SHA256=$hash" | Set-Content -LiteralPath $marker -Encoding ASCII
Write-Host "BUILD SUCCESSFUL: $asi"
Write-Host "SHA256: $hash"
