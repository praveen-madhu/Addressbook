#!/usr/bin/env bash
# build.sh — convenience script to configure and build the address book
# Usage: ./build.sh [debug|release]   (default: release)
set -euo pipefail

CONFIG="${1:-release}"
BUILD_DIR="build-${CONFIG}"

echo "==> Configuration: ${CONFIG}"
echo "==> Build directory: ${BUILD_DIR}"

mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

qmake "../addressbook.pro" "CONFIG+=${CONFIG}"
make -j"$(nproc)"

echo ""
echo "==> Build complete."
echo "    App binary : ${BUILD_DIR}/app/addressbook"
echo "    Test binary: ${BUILD_DIR}/tests/addressbook_tests"
echo ""
echo "To run the app  : ./${BUILD_DIR}/app/addressbook"
echo "To run tests    : ./${BUILD_DIR}/tests/addressbook_tests -v2"
