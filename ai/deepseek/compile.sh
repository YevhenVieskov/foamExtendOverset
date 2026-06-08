#!/bin/bash
# compile.sh – Builds the foamExtendOverset library

# Source OpenFOAM environment
. /opt/OpenFOAM/OpenFOAM-2506/etc/bashrc  # adapt to your installation

# Go to library root
cd "$(dirname "$0")"

# Clean previous build
wclean

# Compile with wmake
wmake libso

# Check success
if [ $? -eq 0 ]; then
    echo "Library built successfully: $FOAM_USER_LIBBIN/libfoamExtendOverset.so"
else
    echo "Build failed."
    exit 1
fi
