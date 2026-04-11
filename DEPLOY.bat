@echo off
REM Build and deployment script for Windows

setlocal enabledelayedexpansion

echo 🎮 Building C++ Chess 6 Checkers...

REM Check if Node.js is installed
where node >nul 2>nul
if errorlevel 1 (
    echo ❌ Node.js is not installed. Please install Node.js 16 or higher.
    exit /b 1
)

REM Install dependencies
echo 📦 Installing dependencies...
call npm ci

REM Build the project
echo 🔨 Building the project...
call npm run build

REM Check build output
if exist "dist" (
    echo ✅ Build successful! Output in ./dist
    echo.
    for /f %%A in ('powershell -Command "Get-ChildItem -Path dist -Recurse | Measure-Object -Property Length -Sum | Select-Object -ExpandProperty Sum | Foreach {'{0:N0}' -f $_}"') do (
        set /a size=%%A
    )
    if !size! GTR 0 (
        echo 📊 Build size: !size! bytes
    )
) else (
    echo ❌ Build failed!
    exit /b 1
)

echo.
echo 🚀 To deploy:
echo.
echo   📍 Vercel: Connect to GitHub and push
echo   🐳 Docker:  docker-compose up
echo   🌐 Local:   npm run preview
