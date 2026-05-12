#!/usr/bin/env sh
set -eu

# Dependency installer for cpp_qt_blank on Linux (Debian/Ubuntu-based distros)
# Usage: ./scripts/install_deps.sh

REQUIRED_CMDS="cmake g++ make"
REQUIRED_PKGS="cmake g++ make qt6-base-dev libqt6widgets6 libgl1-mesa-dev"

echo "=== Dependency Check ==="

# Detect package manager
if command -v apt-get > /dev/null 2>&1; then
    PKG_MANAGER="apt-get"
elif command -v apt > /dev/null 2>&1; then
    PKG_MANAGER="apt"
else
    echo "ERROR: This script only supports Debian/Ubuntu-based distros (apt)."
    echo "Please manually install: cmake, g++, make, Qt6 Widgets, Qt6 Test"
    exit 1
fi

MISSING_PKGS=""

# Check cmake
if ! command -v cmake > /dev/null 2>&1; then
    echo "  [MISSING] cmake"
    MISSING_PKGS="$MISSING_PKGS cmake"
else
    echo "  [OK]      cmake ($(cmake --version | head -1))"
fi

# Check g++
if ! command -v g++ > /dev/null 2>&1; then
    echo "  [MISSING] g++"
    MISSING_PKGS="$MISSING_PKGS g++"
else
    echo "  [OK]      g++ ($(g++ --version | head -1))"
fi

# Check make
if ! command -v make > /dev/null 2>&1; then
    echo "  [MISSING] make"
    MISSING_PKGS="$MISSING_PKGS make"
else
    echo "  [OK]      make ($(make --version | head -1))"
fi

# Check Qt6 Widgets headers
if ! find /usr/include -name "QApplication" 2>/dev/null | grep -q qt6; then
    echo "  [MISSING] Qt6 Widgets development headers"
    MISSING_PKGS="$MISSING_PKGS qt6-base-dev libgl1-mesa-dev"
else
    echo "  [OK]      Qt6 Widgets headers"
fi

# Check Qt6 Test headers
if ! find /usr/include -name "QTest" 2>/dev/null | grep -q qt6; then
    echo "  [MISSING] Qt6 Test development headers"
    MISSING_PKGS="$MISSING_PKGS qt6-base-dev"
else
    echo "  [OK]      Qt6 Test headers"
fi

echo ""

if [ -z "$MISSING_PKGS" ]; then
    echo "All dependencies are already installed."
    exit 0
fi

echo "=== Installing Missing Dependencies ==="
echo "Packages to install:$MISSING_PKGS"
echo ""

# Deduplicate package list
MISSING_PKGS=$(echo "$MISSING_PKGS" | tr ' ' '\n' | sort -u | tr '\n' ' ')

sudo "$PKG_MANAGER" update
sudo "$PKG_MANAGER" install -y $MISSING_PKGS

echo ""
echo "=== Done. All dependencies installed. ==="
echo "You can now run: ./scripts/configure.sh Debug && ./scripts/build.sh"
