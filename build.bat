@echo off
setlocal
cd /d "%~dp0"

set "SLN="
for %%f in ("%~dp0*.sln") do set "SLN=%%f"
if not defined SLN (
    echo [ERROR] No .sln file found next to this script.
    exit /b 1
)

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [ERROR] vswhere.exe not found. Is Visual Studio installed?
    exit /b 1
)

set "MSBUILD="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
if not defined MSBUILD (
    echo [ERROR] MSBuild not found. Install the "Desktop development with C++" workload.
    exit /b 1
)

echo Using MSBuild: %MSBUILD%
echo Building Release ^| x64 ...
"%MSBUILD%" "%SLN%" /p:Configuration=Release /p:Platform=x64 /m /nologo /v:minimal
if errorlevel 1 (
    echo.
    echo [FAILED] Build failed.
    exit /b 1
)

echo.
echo [OK] Output: bin\x64\Release\
dir /b "bin\x64\Release\*.exe"
exit /b 0
