@echo off
setlocal EnableExtensions
chcp 65001 >nul
title RRS Launcher - Static Single EXE Build

rem Adjust these paths if your Qt/MinGW/Ninja installation differs.
set "QT_STATIC=C:\Qt\6.12.0\mingw_64_static"
set "MINGW=C:\Qt\Tools\mingw1510_64\bin"
set "NINJA=C:\Qt\Tools\Ninja"
for %%I in ("%~dp0.") do set "ROOT=%%~fI"
if not exist "%ROOT%\CMakeLists.txt" (
 echo ERROR: CMakeLists.txt was not found next to this BAT file.
 goto failed
)
set "BUILD=%ROOT%\build-static-release"
set "OUTPUT=%ROOT%\single-exe"

rem Remove stale build products so the updated .ico is always embedded into the EXE.
if exist "%BUILD%" rmdir /s /q "%BUILD%"
if exist "%OUTPUT%\RRS Launcher.exe" del /f /q "%OUTPUT%\RRS Launcher.exe"

echo ==========================================
echo   RRS Launcher - Static Single EXE Build
echo ==========================================
echo.
if not exist "%QT_STATIC%\lib\cmake\Qt6\Qt6Config.cmake" (
 echo ERROR: Static Qt installation not found: %QT_STATIC%
 goto failed
)
if not exist "%MINGW%\g++.exe" (
 echo ERROR: MinGW compiler not found: %MINGW%\g++.exe
 goto failed
)
if not exist "%NINJA%\ninja.exe" (
 echo ERROR: Ninja not found: %NINJA%\ninja.exe
 goto failed
)
where cmake >nul 2>nul
if errorlevel 1 (
 echo ERROR: CMake was not found in PATH.
 goto failed
)
set "PATH=%MINGW%;%NINJA%;%QT_STATIC%\bin;%PATH%"
echo [1/2] Clean configure: embed the current Windows icon resource...
if not exist "%BUILD%" mkdir "%BUILD%"
pushd "%BUILD%"
cmake -G Ninja ^
 -DCMAKE_BUILD_TYPE=Release ^
 -DCMAKE_PREFIX_PATH="%QT_STATIC%" ^
 -DCMAKE_CXX_COMPILER="%MINGW%\g++.exe" ^
 -DCMAKE_MAKE_PROGRAM="%NINJA%\ninja.exe" ^
 "%ROOT%"
if errorlevel 1 (
 popd
 goto failed
)

echo.
echo [2/2] Build single executable...
cmake --build . --parallel 8
if errorlevel 1 (
 popd
 goto failed
)
popd
if not exist "%OUTPUT%" mkdir "%OUTPUT%"
if not exist "%BUILD%\single-exe\RRS Launcher.exe" (
 echo ERROR: RRS Launcher.exe was not created.
 goto failed
)
copy /y "%BUILD%\single-exe\RRS Launcher.exe" "%OUTPUT%\RRS Launcher.exe" >nul
if errorlevel 1 goto failed
for %%F in ("%OUTPUT%\RRS Launcher.exe") do echo EXE size: %%~zF bytes
echo.
echo BUILD COMPLETE: %OUTPUT%\RRS Launcher.exe
echo The build directory is recreated on every run to prevent stale EXE icons.
echo Add-on archive extraction still requires 7z.exe from PATH or configured locations.
pause
exit /b 0

:failed
echo.
echo BUILD FAILED. Save the complete console output.
pause
exit /b 1
