#!/usr/bin/env bash
set -e  # Stop immediately if any compilation error happens

CXX=g++
CXXFLAGS="-std=c++20 -Wall -Wextra -O2 -Iinclude"

mkdir -p build

echo "Compiling minicv..."
$CXX $CXXFLAGS main.cpp src/*.cpp -o build/app

echo "Build complete! Run with: ./build/app"
