param()

$env:PATH = "C:\msys64\mingw64\bin;C:\msys64\usr\bin;$env:PATH"
Set-Location $PSScriptRoot
.\spotify_catalogue.exe
