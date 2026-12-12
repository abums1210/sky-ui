$ErrorActionPreference = 'Stop'
$root = 'F:\GTA SA FOLDER\MODS\DEV MODS\sky ui test\sky-ui'
$mod = 'F:\GTA SA FOLDER\Grand Theft Auto San Andreas\modloader\SA\scripts\Sky UI Bugs Fixed 1.2 & 1.3 Features Merged for Improvements\SkyUI 1.4'
$package = Split-Path -Parent $MyInvocation.MyCommand.Path
$src = Join-Path $root 'source'
$dest = Join-Path $mod 'SkyUI\text'
$allowedMainHashes = @(
    '54B395BE1C7704CC7B4FFE2740EDC1628A2C93985178FF799BD0CD21C67A4A49', # original uploaded Main.cpp
    'AEDC13A2311015286E98625D8D922F64421609543CB876F99E78A185336061C8'  # already patched Main.cpp
)
if (!(Test-Path -LiteralPath (Join-Path $src 'Main.cpp'))) { throw 'Main.cpp missing' }
if (!(Test-Path -LiteralPath (Join-Path $src 'PrivateText.h'))) { throw 'PrivateText.h missing' }
if (!(Test-Path -LiteralPath $dest)) { throw 'Deployed SkyUI/text directory missing' }
$actual = (Get-FileHash -LiteralPath (Join-Path $src 'Main.cpp') -Algorithm SHA256).Hash
if ($actual -notin $allowedMainHashes) { throw 'Main.cpp is neither the verified original nor the verified patched version. No changes made.' }
if ($actual -eq $allowedMainHashes[1]) { Write-Host 'Already patched Main.cpp detected; safely continuing.' -ForegroundColor Cyan }
foreach ($name in @('american','french','german','italian','spanish')) {
    if (!(Test-Path -LiteralPath (Join-Path $package "SkyUI\text\$name.gxt"))) { throw "Package missing $name.gxt" }
}
$backup = Join-Path $root ('backups\gxt-only-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path (Join-Path $backup 'source') -Force | Out-Null
New-Item -ItemType Directory -Path (Join-Path $backup 'text') -Force | Out-Null
foreach ($name in @('Main.cpp','PrivateText.h')) {
    Copy-Item -LiteralPath (Join-Path $src $name) -Destination (Join-Path $backup 'source')
}
foreach ($lang in @('american','french','german','italian','spanish')) {
    foreach ($ext in @('gxt','txt')) {
        $old = Join-Path $dest "$lang.$ext"
        if (Test-Path -LiteralPath $old) { Copy-Item -LiteralPath $old -Destination (Join-Path $backup 'text') }
    }
}
foreach ($name in @('Main.cpp','PrivateText.h')) {
    $sourceFile = Join-Path $package "source\$name"
    $targetFile = Join-Path $root "source\$name"
    if ([IO.Path]::GetFullPath($sourceFile) -ine [IO.Path]::GetFullPath($targetFile)) {
        Copy-Item -LiteralPath (Join-Path $package "source\$name") -Destination (Join-Path $src $name) -Force
    }
}
foreach ($lang in @('american','french','german','italian','spanish')) {
    Copy-Item -LiteralPath (Join-Path $package "SkyUI\text\$lang.gxt") -Destination (Join-Path $dest "$lang.gxt") -Force
}
Write-Host "Patch staged. Backup: $backup" -ForegroundColor Green
Write-Host 'Now rebuild ReleaseSA|Win32. Keep old TXT files until after in-game verification.' -ForegroundColor Cyan

