#!/usr/bin/env bash

set -euo pipefail
shopt -s varredir_close

echo "compiling ..."
g++ -O2 foo.cpp -o foo-O2
g++ -O3 foo.cpp -o foo-O3

echo "objdumping ..."
objdump --no-addresses --disassemble=main -j .text foo-O2 | grep -A9999 '<main>' > main-O2
objdump --no-addresses --disassemble=main -j .text foo-O3 | grep -A9999 '<main>' > main-O3

echo "checking ..."
{ diff main-O2 /dev/fd/$fd; } {fd}<<EOF
<main>:
	31 c0                	xor    %eax,%eax
	c3                   	ret
EOF
{ diff main-O3 /dev/fd/$fd; } {fd}<<EOF
<main>:
	0f 0b                	ud2
EOF
