@echo off
rem Compile le jeu avec MSVC dans le dossier build\
rem Fonctionne avec Visual Studio ou avec "Build Tools for Visual Studio" (compilateur seul).
setlocal
cd /d "%~dp0.."

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo Compilateur MSVC introuvable : installez "Build Tools for Visual Studio"
  echo avec la charge de travail "Developpement Desktop en C++".
  exit /b 1
)

set "VSINSTALL="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%i"
if not defined VSINSTALL (
  echo Aucune installation avec le compilateur C++ trouvee.
  echo Installez la charge de travail "Developpement Desktop en C++".
  exit /b 1
)

set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
call "%VSINSTALL%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo || exit /b 1

if not exist build mkdir build

cl.exe /nologo /utf-8 /std:c++20 /EHsc /MDd /Zi /Od /W3 /D_DEBUG /D_CONSOLE ^
  /Fo:build\ /Fd:build\ /Fe:build\TextAdventure.exe ^
  main.cpp affichage.cpp deplacements.cpp global.cpp parler.cpp prendre.cpp utiliser.cpp
exit /b %ERRORLEVEL%
