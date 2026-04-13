$ErrorActionPreference = "Stop"

$dir = Split-Path -Parent $MyInvocation.MyCommand.Path
$files = Get-ChildItem $dir -Filter "*.cpp" | Sort-Object Name

foreach ($file in $files) {
    $exe = Join-Path $dir ($file.BaseName + ".exe")
    Write-Host "== build $($file.Name) =="
    g++ -std=c++17 -Wall -Wextra -pedantic $file.FullName -o $exe
    if ($LASTEXITCODE -ne 0) {
        throw "build failed: $($file.Name)"
    }
    Write-Host "== run $($file.BaseName) =="
    & $exe
    if ($LASTEXITCODE -ne 0) {
        throw "run failed: $($file.Name)"
    }
    Write-Host ""
}
