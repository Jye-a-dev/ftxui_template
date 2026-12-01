$ErrorActionPreference = "Stop"
$prefix = Join-Path $env:USERPROFILE ".local"
cmake --preset default
cmake --build --preset default
cmake --install build --prefix $prefix
$binDir = Join-Path $prefix "bin"
$userPath = [System.Environment]::GetEnvironmentVariable("Path", "User")
if ($userPath -notlike "*$binDir*") {
  [System.Environment]::SetEnvironmentVariable("Path", "$userPath;$binDir", "User")
  $env:Path = "$env:Path;$binDir"
}
Write-Host "Installed ftxuicli to $binDir"
