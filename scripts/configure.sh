#!/usr/bin/env sh
set -eu

BUILD_TYPE="${1:-Debug}"
BUILD_DIR="${BUILD_DIR:-build}"

echo "Configuring in '$BUILD_DIR' with type '$BUILD_TYPE'"
cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE" -DBUILD_TESTING=ON
