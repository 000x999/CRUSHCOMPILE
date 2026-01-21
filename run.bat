@echo off
setlocal

REM 
if not exist "build\CRUSHCOMPILE.exe" (
    echo [run_CRUSHCOMPILE] Error: build\CRUSHCOMPILE.exe not found.
    echo Build it first with: cmake --build --preset mingw-debug-build
    exit /b 1
)

echo [run_CRUSHCOMPILE] Running cppDL.exe...
"build\CRUSHCOMPILE.exe"

endlocal

