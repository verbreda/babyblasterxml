#!/usr/bin/bash

SCRIPT=$(realpath "$0")
SCRIPTPATH=$(dirname "$SCRIPT")

#rm -rf ${SCRIPTPATH}/build
mkdir -p ${SCRIPTPATH}/build
mkdir -p ${SCRIPTPATH}/build/debug
mkdir -p ${SCRIPTPATH}/build/release


cd ${SCRIPTPATH}/build/debug
cmake -DCMAKE_BUILD_TYPE=Debug ../..
make babysharkxml

cd ${SCRIPTPATH}/build/release
cmake -DCMAKE_BUILD_TYPE=Release ../..
make babysharkxml
make package

cd ${SCRIPTPATH}
