#!/bin/sh
#
# This script is used to compile your program on CodeCrafters
#
# This runs before .codecrafters/run.sh
#
# Learn more: https://codecrafters.io/program-interface

set -e # Exit on failure

# The vcpkg toolchain is only needed when the project has vcpkg-managed
# dependencies. Local machines may not have vcpkg installed (VCPKG_ROOT
# unset), so configure plainly in that case. CodeCrafters' builders set
# VCPKG_ROOT, keeping this compatible with the platform.
if [ -n "$VCPKG_ROOT" ] && [ -f "$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" ]; then
    cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
else
    cmake -B build -S .
fi
cmake --build ./build
