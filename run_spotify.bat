@echo off
setlocal
set PATH=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%
cd /d "%~dp0"
spotify_catalogue.exe
