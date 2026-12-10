Set-Location $PSScriptRoot
$env:Path = "$env:LOCALAPPDATA\Pong-Cygwin\bin;$env:Path"
$env:TERM = "xterm-256color"
$env:LANG = "C.UTF-8"

make
if ($LASTEXITCODE -eq 0) {
    .\pong.exe
}
