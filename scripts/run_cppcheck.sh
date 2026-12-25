#!/usr/bin/bash

SCRIPT=$(realpath "$0")
SCRIPTPATH=$(dirname "$SCRIPT")
ROOT_PATH=$(dirname "${SCRIPTPATH}")
ROOT_PATH=$(realpath "${ROOT_PATH}")
echo "Root path: ${ROOT_PATH}"

cppcheck src \
    -Isrc \
    -Ithird_party/pcap_iface_mgr/include \
    -I/usr/include \
    -I/usr/include/x86_64-linux-gnu \
    -I/usr/include/c++/12 \
    -I/usr/include/linux \
    --relative-paths=${ROOT_PATH} \
    -DVERSION=1.0 \
    -D__linux__ \
    -q \
    --check-level=exhaustive \
    --enable=style,performance,warning,portability,missingInclude \
    -i ${SCRIPTPATH}/../src/tinyxml2.cpp \
    --suppressions-list=${SCRIPTPATH}/cppcheck_suppress.txt \
    --template=gcc \
    --error-exitcode=2
