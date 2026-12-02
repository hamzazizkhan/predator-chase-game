#!/bin/zsh

set -e

cd "$(dirname "$0")"

mkdir -p build

clang++ -std=c++17 -g \
    -Iinclude \
    -I/usr/local/include \
    -L/usr/local/lib \
    src/*.cpp \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system \
    -o build/out
