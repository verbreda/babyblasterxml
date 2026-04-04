#!/usr/bin/bash

SCRIPT=$(realpath "$0")
SCRIPTPATH=$(dirname "$SCRIPT")

cppcheck ${SCRIPTPATH}/../src \
    -I/usr/include \
    -I/usr/include/x86_64-linux-gnu \
    -I/usr/include/c++/12 \
    -I/usr/include/linux \
    --enable=style,performance,warning,portability,missingInclude \
    -i ${SCRIPTPATH}/../src/tinyxml2.cpp \
    --suppressions-list=${SCRIPTPATH}/cppcheck_suppress.txt \
    --template=gcc \
    --error-exitcode=2
