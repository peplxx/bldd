#!/bin/bash
set -e

cd /workspace/bldd

cmake -B build \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON \
    -DBUILD_E2E=ON

cmake --build build

ctest --test-dir \
    build \
    --output-on-failure \
    -j \
    4
