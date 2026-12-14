#!/bin/bash
# uso: trace.sh nome [input]
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
cd "$HERE/tr"
gcc -std=c89 -pedantic -Wall -g -O0 -include "$HERE/nobuf.h" -o $1.bin $1.c
if [ -n "$2" ]; then printf '%s\n' "$2" > $1.in; export TR_IN=$PWD/$1.in; else export TR_IN=/dev/null; fi
TR_SRC=$PWD/$1.c TR_OUT=$PWD/$1.json gdb -q -batch -x "$HERE/gdbtrace.py" ./$1.bin > /dev/null 2>&1
python3 -c "import json;d=json.load(open('$1.json'));print('$1', len(d['steps']),'passi; output:',repr(d['steps'][-1]['out']))"
