#!/bin/bash

# Setup verification script for C++ Chess Game

set -e

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}================================================${NC}"
echo -e "${BLUE}🎮 C++ Chess & Checkers - Setup Verification${NC}"
echo -e "${BLUE}================================================${NC}"
echo ""

# Check Node.js version
echo -e "${YELLOW}[1/8] Checking Node.js...${NC}"
if command -v node &> /dev/null; then
    NODE_VERSION=$(node -v)
    echo -e "${GREEN}✓ Node.js ${NODE_VERSION} installed${NC}"
    
    # Check if Node version >= 16
    NODE_MAJOR=$(echo $NODE_VERSION | cut -d'v' -f2 | cut -d'.' -f1)
    if [ "$NODE_MAJOR" -lt 16 ]; then
        echo -e "${RED}✗ Node.js 16+ required (current: $NODE_VERSION)${NC}"
        exit 1
    fi
else
    echo -e "${RED}✗ Node.js not installed${NC}"
    exit 1
fi
echo ""

# Check npm
echo -e "${YELLOW}[2/8] Checking npm...${NC}"
if command -v npm &> /dev/null; then
    NPM_VERSION=$(npm -v)
    echo -e "${GREEN}✓ npm ${NPM_VERSION} installed${NC}"
else
    echo -e "${RED}✗ npm not installed${NC}"
    exit 1
fi
echo ""

# Check essential files
echo -e "${YELLOW}[3/8] Checking project files...${NC}"
REQUIRED_FILES=("package.json" "index.html" "game.js" "styles.css" "vite.config.js")
MISSING_FILES=0

for file in "${REQUIRED_FILES[@]}"; do
    if [ -f "$file" ]; then
        echo -e "${GREEN}✓ $file present${NC}"
    else
        echo -e "${RED}✗ $file missing${NC}"
        MISSING_FILES=$((MISSING_FILES + 1))
    fi
done

if [ $MISSING_FILES -gt 0 ]; then
    echo -e "${RED}✗ Missing $MISSING_FILES required files${NC}"
    exit 1
fi
echo ""

# Check node_modules
echo -e "${YELLOW}[4/8] Checking dependencies...${NC}"
if [ -d "node_modules" ]; then
    echo -e "${GREEN}✓ node_modules present${NC}"
else
    echo -e "${YELLOW}⚠ Installing dependencies (first time setup)...${NC}"
    npm ci
fi
echo ""

# Check build
echo -e "${YELLOW}[5/8] Building project...${NC}"
if npm run build > /dev/null 2>&1; then
    echo -e "${GREEN}✓ Build successful${NC}"
    if [ -d "dist" ] && [ -f "dist/index.html" ]; then
        BUILD_SIZE=$(du -sh dist/ | cut -f1)
        echo -e "${GREEN}  Build size: $BUILD_SIZE${NC}"
    fi
else
    echo -e "${RED}✗ Build failed${NC}"
    exit 1
fi
echo ""

# Check deployment files
echo -e "${YELLOW}[6/8] Checking deployment configs...${NC}"
DEPLOY_FILES=("vercel.json" "Dockerfile" "docker-compose.yml" ".env.example")
MISSING_DEPLOY=0

for file in "${DEPLOY_FILES[@]}"; do
    if [ -f "$file" ]; then
        echo -e "${GREEN}✓ $file present${NC}"
    else
        echo -e "${YELLOW}⚠ $file missing (optional)${NC}"
        MISSING_DEPLOY=$((MISSING_DEPLOY + 1))
    fi
done
echo ""

# Check Docker if available
echo -e "${YELLOW}[7/8] Checking Docker...${NC}"
if command -v docker &> /dev/null; then
    DOCKER_VERSION=$(docker --version)
    echo -e "${GREEN}✓ $DOCKER_VERSION installed${NC}"
    
    # Try building Docker image
    if docker build -t cpp-chess:test . > /dev/null 2>&1; then
        echo -e "${GREEN}✓ Docker image builds successfully${NC}"
    else
        echo -e "${YELLOW}⚠ Docker build test failed (may be expected)${NC}"
    fi
else
    echo -e "${YELLOW}⚠ Docker not installed (optional for local dev)${NC}"
fi
echo ""

# Check security
echo -e "${YELLOW}[8/8] Security audit...${NC}"
if npm audit --audit-level=moderate > /dev/null 2>&1; then
    echo -e "${GREEN}✓ No moderate security vulnerabilities${NC}"
else
    echo -e "${YELLOW}⚠ Security vulnerabilities found (run: npm audit)${NC}"
fi
echo ""

# Summary
echo -e "${BLUE}================================================${NC}"
echo -e "${GREEN}✓ Setup verification complete!${NC}"
echo -e "${BLUE}================================================${NC}"
echo ""
echo -e "${BLUE}Next steps:${NC}"
echo -e "  1. Run: ${YELLOW}npm run dev${NC}"
echo -e "  2. Open: ${YELLOW}http://localhost:5173${NC}"
echo -e "  3. Play the game!"
echo ""
echo -e "${BLUE}For deployment:${NC}"
echo -e "  - Vercel: Push to GitHub"
echo -e "  - Docker: ${YELLOW}docker-compose up${NC}"
echo -e "  - Check: ${YELLOW}DEPLOYMENT.md${NC}"
echo ""
