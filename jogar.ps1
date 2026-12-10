$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$runtime = Join-Path $env:LOCALAPPDATA 'Pong-Cygwin'
$bash = Join-Path $runtime 'bin\bash.exe'
if (!(Test-Path "$runtime\bin\gcc.exe") -or !(Test-Path "$runtime\lib\libncursesw.dll.a") -or !(Test-Path $bash)) {
    Write-Host 'Primeira partida: baixando o compilador C e a ncurses para sua conta...'
    $cache = Join-Path $env:LOCALAPPDATA 'Pong-Cygwin-cache'
    New-Item -ItemType Directory -Force $cache | Out-Null
    $setup = Join-Path $cache 'setup-x86_64.exe'
    Invoke-WebRequest 'https://cygwin.com/setup-x86_64.exe' -OutFile $setup -UseBasicParsing
    $options = "--quiet-mode --no-admin --no-desktop --no-startmenu --no-shortcuts --root `"$runtime`" --local-package-dir `"$cache`" --site https://mirrors.kernel.org/sourceware/cygwin/ --packages gcc-core,libncurses-devel"
    $install = Start-Process -FilePath $setup -ArgumentList $options -WindowStyle Hidden -Wait -PassThru
    if ($install.ExitCode -ne 0) { throw "Falha ao instalar Cygwin (codigo $($install.ExitCode))." }
}
$env:PATH = "$runtime\bin;$env:PATH"
$env:LANG = 'C.UTF-8'
$env:TERM = 'xterm-256color'
& $bash -c 'export PATH=/usr/bin:$PATH; gcc t04_pong.c bibtela.c -o pong.exe -lncursesw && exec ./pong.exe'
exit $LASTEXITCODE
