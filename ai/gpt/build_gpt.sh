#!/bin/bash

set -e

echo "Loading OpenFOAM"

source $WM_PROJECT_DIR/etc/bashrc

cd $(dirname "$0")

echo "Cleaning"

wclean libso

echo "Building"

wmake libso

echo "Done"
