#!/bin/bash
# build_overset.sh - Build the ported overset library for OpenFOAM 2506

echo "=== Porting and Building foam-extend Overset for OpenFOAM 2506 ==="

# Source OpenFOAM env (adjust if needed)
. /opt/OpenFOAM/OpenFOAM-v2506/etc/bashrc

echo "Creating directories..."
mkdir -p /home/workdir/ported_overset/src/overset/cellCellStencils/foamExtendStencil/Make

# Copy templates or ported files (in practice, expand with full foam-extend src)
cp -r templates/* /home/workdir/ported_overset/src/overset/cellCellStencils/foamExtendStencil/ 2>/dev/null || echo "Using manual files"

echo "Building..."
cd /home/workdir/ported_overset && make

echo "Library built: $FOAM_USER_LIBBIN/libfoamExtendOverset.so"
echo "To use: set cellCellStencil foamExtend; in constant/oversetDict"