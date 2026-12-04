@echo off
cd /d "%~dp0"
rem use py launcher first (avoids the Microsoft Store python stub)
where py >nul 2>nul
if %errorlevel%==0 (
    py -3 server.py --build --open
    goto end
)
python --version >nul 2>nul
if %errorlevel%==0 (
    python server.py --build --open
    goto end
)
echo.
echo [!] Python not found. Install from https://www.python.org/downloads/ (check "Add python.exe to PATH")
:end
pause
