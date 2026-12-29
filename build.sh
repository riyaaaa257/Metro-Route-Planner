#!/bin/sh
# Needs clang and lld. Builds index.html from the C, C++ and HTML sources.
set -e
F="--target=wasm32 -O2 -nostdlib -ffreestanding -fvisibility=hidden"
clang $F -c heap.c -o heap.o
clang++ $F -fno-exceptions -fno-rtti -c metro.cpp -o metro.o
wasm-ld --no-entry --export-dynamic heap.o metro.o -o metro.wasm
python3 -c "import base64;open('index.html','w').write(open('template.html').read().replace('__WASM__',base64.b64encode(open('metro.wasm','rb').read()).decode()))"
rm heap.o metro.o metro.wasm
