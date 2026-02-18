#!/bin/bash

# 采用绝对路径，任何路径调用该脚本都有效
SCRIPT_DIR=$(cd $(dirname ${BASH_SOURCE[0]}); pwd)
BUILD_DIR=$SCRIPT_DIR/build

if [ ! -d "$BUILD_DIR" ]; then
    mkdir $BUILD_DIR
fi

cd $BUILD_DIR

cmake -DCMAKE_BUILD_TYPE=Debug $SCRIPT_DIR && make -j4