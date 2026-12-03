#!/usr/bin/env bash

set -euo pipefail
shopt -s varredir_close

cd "$(dirname "$(realpath "$0")")"

TAGS=()
function compile() {
    DIR="$1"
    shift
    rm -rf "$DIR"
    mkdir "$DIR"
    cp foo.cpp "$DIR"/foo.cpp
    cd "$DIR"
    g++ "$@" foo.cpp -o foo \
        -fdump-ipa-all-details \
        -save-temps
    cp foo ../foo-"$DIR"
    find . -type f -name 'foo.cpp.*' -exec sed -i -E 's|0x[[:xdigit:]]+|<PTR>|g' '{}' ';'
    find . -type f -name 'foo.cpp.*' -exec sed -i -E 's|/[[:digit:]]+|/<NUM>|g' '{}' ';'
    cd ..
    TAGS+=("$DIR")
}

echo "compiling ..."
compile O2   -O2
compile O3   -O3
compile O2pp -O2 -fipa-cp-clone
compile O1   -O1 -fipa-cp-clone -fipa-cp
compile O1pp -O1 -fipa-cp-clone -fipa-cp -fdevirtualize

echo "objdumping ..."
for TAG in "${TAGS[@]}"
do
    objdump --no-addresses --disassemble=main -j .text foo-"$TAG" | grep -A9999 '<main>' | tail -n +2 > main-"$TAG"
done

echo "checking ..."
{ diff main-O2 /dev/fd/$fd; } {fd}<<'EOF'
	31 c0                	xor    %eax,%eax
	c3                   	ret
EOF
{ diff main-O3 /dev/fd/$fd; } {fd}<<'EOF'
	0f 0b                	ud2
EOF
{ diff main-O2pp /dev/fd/$fd; } {fd}<<'EOF'
	0f 0b                	ud2
EOF
{ diff main-O1 /dev/fd/$fd; } {fd}<<'EOF'
	b8 00 00 00 00       	mov    $0x0,%eax
	c3                   	ret
EOF
{ diff main-O1pp /dev/fd/$fd; } {fd}<<'EOF'
	0f 0b                	ud2
EOF
