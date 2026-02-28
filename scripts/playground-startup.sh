#!/bin/bash
set -e

cd /workspace/sources

make -j$(nproc)

cd /workspace


exec /bin/bash
