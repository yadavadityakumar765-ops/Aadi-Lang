#!/usr/bin/env bash
set -eu
mkdir -p public
em++ ../src/main.cpp -I../include -std=c++20 -O1 -fexceptions \
  -sMODULARIZE -sEXPORT_NAME=createAadi -sSTACK_SIZE=4194304 \
  -sEXPORTED_RUNTIME_METHODS=FS,callMain -sALLOW_MEMORY_GROWTH \
  -sMAXIMUM_MEMORY=134217728 -sINVOKE_RUN=0 -o public/aadi.js
