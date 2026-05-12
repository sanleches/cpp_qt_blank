#!/usr/bin/env sh
set -eu

BUILD_DIR="${BUILD_DIR:-build}"

rm -rf "$BUILD_DIR" CMakeFiles CMakeCache.txt cmake_install.cmake Testing
echo "Removed generated build artifacts."
