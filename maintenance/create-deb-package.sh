#!/usr/bin/env bash
#
# This script builds PMP and creates a Debian package.
#
# Supported arguments:
#    -clean                      Clean up from previous runs first
#    -release                    For official releases
#    -suffix <name_of_suffix>    Add version suffix; e.g. "dev" or "beta2"
#    -prerelease                 Mark as prerelease; for Debian package version ordering
#
# Specifying -prerelease will require specifying a version suffix. It will use "~" in the
# package version for Debian, so prerelease versions are sorted before real releases.
#

set -euo pipefail

# Determine absolute paths
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PMP_SOURCE_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"

# Default settings
release_build=OFF
version_suffix=
prerelease=OFF
clean_build=0

# Parse command-line arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        -clean)
            clean_build=1
            shift
            ;;
        -release)
            release_build=ON
            shift
            ;;
        -prerelease)
            prerelease=ON
            shift
            ;;
        -suffix)
            if [[ $# -lt 2 || -z "$2" || "$2" == -* ]]; then
                echo "ERROR: Missing or invalid suffix after -suffix."
                exit 1
            fi
            version_suffix="$2"
            shift 2
            ;;
        *)
            echo "ERROR: Unknown argument: $1"
            exit 1
            ;;
    esac
done

if [[ "$prerelease" == "ON" && -z "$version_suffix" ]]; then
    echo "ERROR: -prerelease requires -suffix with a non-empty value."
    exit 1
fi

# Set default suffix
if [[ -z "$version_suffix" && "$release_build" == "OFF" ]]; then
    version_suffix=dev
fi

# Build settings
BUILD_DIR="$PMP_SOURCE_DIR/bin-deb"
BUILD_JOBS="${JOBS:-4}"

# Check required tools
for tool in cmake cpack dpkg-shlibdeps; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "ERROR: Required tool not found: $tool"
        echo "Install the Debian packaging tools with:"
        echo "  sudo apt install dpkg-dev"
        exit 1
    fi
done

echo
echo "==================================="
echo "       PMP Debian package"
echo "==================================="
echo
echo "PMP source directory: $PMP_SOURCE_DIR"
echo "Build directory:      $BUILD_DIR"
echo "Parallel jobs:        $BUILD_JOBS"
echo

if [[ "$clean_build" -eq 1 ]]; then
    echo "Removing previous build directory..."
    rm -rf -- "$BUILD_DIR"
fi

# Configure CMake
echo
echo "Configuring CMake..."

cmake -S "$PMP_SOURCE_DIR" -B "$BUILD_DIR" \
    -DPMP_BUILD_DEB_PACKAGE=ON \
    -DPMP_RELEASE_BUILD="$release_build" \
    -DPMP_VERSION_SUFFIX="$version_suffix" \
    -DPMP_DEBIAN_PRERELEASE="$prerelease" \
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
