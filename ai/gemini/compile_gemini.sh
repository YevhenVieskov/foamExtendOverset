#!/bin/bash

# Ensure OpenFOAM environment is sourced
if [ -z "$WM_PROJECT_VERSION" ]; then
    echo "Error: OpenFOAM environment is not sourced. Please source your OpenFOAM bashrc first."
    exit 1
fi

echo "Cleaning previous build..."
wclean

echo "Compiling foamExtendStencil library..."
wmake

# Verify successful compilation
if [ -f "$FOAM_USER_LIBBIN/libfoamExtendStencil.so" ]; then
    echo "Success: libfoamExtendStencil.so created in $FOAM_USER_LIBBIN"
else
    echo "Compilation Failed. Check the error log above."
    exit 1
fi
