@echo off
REM Setup verification script for Windows

setlocal enabledelayedexpansion

color 0B
cls

echo ================================================
echo 🎮 C++ Chess ^& Checkers - Setup Verification
echo ================================================
echo.

REM Check Node.js
echo [1/7] Checking Node.js...
where node >nul 2>nul
if errorlevel 1 (
    echo ✗ Node.js not installed
    echo Download from: https://nodejs.org/ 
    pause
    exit /b 1
)

for /f "tokens=*" %%i in ('node -v') do set NODE_VERSION=%%i
echo ✓ Node.js %NODE_VERSION% installed
echo.

REM Check npm
echo [2/7] Checking npm...
where npm >nul 2>nul
if errorlevel 1 (
    echo ✗ npm not installed
    pause
    exit /b 1
)

for /f "tokens=*" %%i in ('npm -v') do set NPM_VERSION=%%i
echo ✓ npm %NPM_VERSION% installed
echo.

REM Check essential files
echo [3/7] Checking project files...
set MISSING=0
for %%f in (package.json index.html game.js styles.css vite.config.js) do (
    if exist %%f (
        echo ✓ %%f present
    ) else (
        echo ✗ %%f missing
        set /a MISSING=!MISSING!+1
    )
)

if !MISSING! gtr 0 (
    echo ✗ Missing !MISSING! required files
    pause
    exit /b 1
)
echo.

REM Check node_modules
echo [4/7] Checking dependencies...
if exist node_modules (
    echo ✓ node_modules present
) else (
    echo ⚠ Installing dependencies (first time setup)...
    call npm ci
)
echo.

REM Check build
echo [5/7] Building project...
call npm run build >nul 2>&1
if errorlevel 1 (
    echo ✗ Build failed
    pause
    exit /b 1
)

echo ✓ Build successful
if exist dist\index.html (
    dir /-C dist | find "bytes" >nul
    echo ✓ Build output verified
)
echo.

REM Check deployment files
echo [6/7] Checking deployment configs...
for %%f in (vercel.json Dockerfile docker-compose.yml .env.example) do (
    if exist %%f (
        echo ✓ %%f present
    ) else (
        echo ⚠ %%f missing (optional)
    )
)
echo.

REM Check Docker if available
echo [7/7] Checking Docker...
where docker >nul 2>nul
if errorlevel 1 (
    echo ⚠ Docker not installed (optional for local dev)
) else (
    for /f "tokens=*" %%i in ('docker --version') do set DOCKER_VERSION=%%i
    echo ✓ !DOCKER_VERSION! installed
)
echo.

REM Summary
echo ================================================
echo ✓ Setup verification complete!
echo ================================================
echo.

echo Next steps:
echo   1. Run: npm run dev
echo   2. Open: http://localhost:5173
echo   3. Play the game!
echo.

echo For deployment:
echo   - Vercel: Push to GitHub
echo   - Docker: docker-compose up
echo   - Check: DEPLOYMENT.md
echo.

pause
