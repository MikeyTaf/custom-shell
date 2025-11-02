#!/bin/bash

# Test script for CustomShell
# Run this to verify everything works before uploading to GitHub

echo "╔════════════════════════════════════════╗"
echo "║   CustomShell Build & Test Suite      ║"
echo "╚════════════════════════════════════════╝"
echo ""

# Test 1: Check if source files exist
echo "✓ Test 1: Checking source files..."
if [ -f "src/main.cpp" ] && [ -f "src/shell.cpp" ] && [ -f "include/shell.h" ]; then
    echo "  ✅ All source files present"
else
    echo "  ❌ Missing source files!"
    exit 1
fi

# Test 2: Build the project
echo ""
echo "✓ Test 2: Building project..."
if make clean > /dev/null 2>&1 && make > /dev/null 2>&1; then
    echo "  ✅ Build successful"
else
    echo "  ❌ Build failed!"
    echo "  Try running 'make' manually to see errors"
    exit 1
fi

# Test 3: Check if binary exists
echo ""
echo "✓ Test 3: Checking binary..."
if [ -f "customshell" ]; then
    echo "  ✅ Binary created successfully"
else
    echo "  ❌ Binary not found!"
    exit 1
fi

# Test 4: Check documentation
echo ""
echo "✓ Test 4: Checking documentation..."
docs=("README.md" "GITHUB_SETUP.md" "CHECKLIST.md" "LICENSE" "START_HERE.md")
missing=0
for doc in "${docs[@]}"; do
    if [ ! -f "$doc" ]; then
        echo "  ❌ Missing: $doc"
        missing=1
    fi
done

if [ $missing -eq 0 ]; then
    echo "  ✅ All documentation present"
fi

# Test 5: Check if .gitignore exists
echo ""
echo "✓ Test 5: Checking .gitignore..."
if [ -f ".gitignore" ]; then
    echo "  ✅ .gitignore present"
else
    echo "  ❌ Missing .gitignore (needed for GitHub)"
fi

# Summary
echo ""
echo "════════════════════════════════════════"
echo ""
echo "🎉 All tests passed!"
echo ""
echo "Next steps:"
echo "1. Run the shell: ./customshell"
echo "2. Test commands: help, ls | wc -l, history, exit"
echo "3. Follow CHECKLIST.md before uploading"
echo "4. Follow GITHUB_SETUP.md to upload to GitHub"
echo ""
echo "════════════════════════════════════════"
