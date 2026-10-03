@echo off
setlocal
if "%UE_ROOT%"=="" (
  echo Set UE_ROOT to your Unreal Engine 5.8 installation, for example:
  echo   set UE_ROOT=C:\Program Files\Epic Games\UE_5.8
  exit /b 1
)
"%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe" "%~dp0..\ReinoDigitalP0.uproject" /Engine/Maps/Entry?listen -game -log
