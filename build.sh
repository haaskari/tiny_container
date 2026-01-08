#!/bin/bash

DIRS=/rootfs/{bin,sbin,etc,proc,usr/bin}

# Remove directories if they exist
sudo rm -rf $DIRS

# Recreate directories
sudo mkdir -p $DIRS

cmake -S . -B build
cmake --build build
sudo ./bin/tiny_container /rootfs

echo "Done."

