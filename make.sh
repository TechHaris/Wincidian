#!/bin/sh

NAME="Wincidian"
SRC_DIR="src"
BUILD_DIR="build"
BIN_DIR="bin"
INCLUDE_DIR="include"
LIB_DIR="lib"
TESTS_DIR="tests"

CFLAGS="-Wall -Werror -Wextra -pedantic -g"
LINKS=""

gcc $CFLAGS -o $BIN_DIR/main $SRC_DIR/main.c %LINKS
