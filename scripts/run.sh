#!/usr/bin/env sh
set -eu

BUILD_DIR="${BUILD_DIR:-build}"

if [ ! -f "$BUILD_DIR/CMakeCache.txt" ]; then
    "$(dirname "$0")/configure.sh"
fi

"$(dirname "$0")/build.sh"
"$BUILD_DIR/device-manager-client"
