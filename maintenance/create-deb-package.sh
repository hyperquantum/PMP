#!/usr/bin/env bash

set -euo pipefail

# Determine absolute paths
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PMP_SOURCE_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"

# Build settings
BUILD_DIR="$PMP_SOURCE_DIR/bin-deb"
BUILD_JOBS="${JOBS:-4}"

echo
echo "==================================="
echo "       PMP Debian package"
echo "==================================="
echo
echo "PMP source directory: $PMP_SOURCE_DIR"
echo "Build directory:      $BUILD_DIR"
echo "Parallel jobs:        $BUILD_JOBS"
echo

# Check required tools
for tool in cmake cpack dpkg-shlibdeps; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "ERROR: Required tool not found: $tool"
        echo "Install the Debian packaging tools with:"
        echo "  sudo apt install dpkg-dev"
        exit 1
    fi
done

# Configure CMake
echo "Configuring CMake..."

cmake -S "$PMP_SOURCE_DIR" -B "$BUILD_DIR" \
    -DPMP_BUILD_DEB_PACKAGE=ON \
    -DCMAKE_BUILD_TYPE=Release

# Build PMP
echo
echo "Building PMP..."

cmake --build "$BUILD_DIR" --parallel "$BUILD_JOBS"

# Create Debian package
echo
echo "Creating Debian package..."

(
    cd "$BUILD_DIR"
    cpack -G DEB
)

# Display resulting package
echo
echo "==================================="
echo "Finished successfully."
echo "==================================="
echo

find "$BUILD_DIR" -maxdepth 1 -type f -name '*.deb' -printf '%f\n'
