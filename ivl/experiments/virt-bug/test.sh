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

# -fno-inline-functions-called-once
echo "compiling ..."
compile O2   -O2
compile O3   -O3
compile O2pp -O2 -fipa-cp-clone
compile O1   -O1 -fipa-cp-clone -fipa-cp
compile O1pp -O1 -fipa-cp-clone -fipa-cp -fdevirtualize
compile O1qq -O1 -fipa-cp-clone -fipa-cp -fdevirtualize -fno-inline-functions-called-once
compile O1mm -O1 -fipa-cp-clone -fipa-cp -fdevirtualize \
        -fno-branch-count-reg -fno-dse -fno-if-conversion -fno-if-conversion2 -fno-ipa-modref -fno-move-loop-invariants -fno-move-loop-stores -fno-ssa-phiopt -fno-tree-bit-ccp -fno-tree-dse -fno-tree-pta -fno-tree-sra -funreachable-traps
compile Og   -Og -fipa-cp-clone -fipa-cp

echo "objdumping ..."
for TAG in "${TAGS[@]}"
do
    objdump --no-addresses --disassemble=main -j .text foo-"$TAG" | grep -A9999 '<main>' | tail -n +2 > main-"$TAG"
done

function check() {
    diff main-"$1" /dev/stdin || { echo "-- fail on $1"; return 1; }
}

function bad() {
    check "$1" <<'EOF'
	0f 0b                	ud2
EOF
}

ulimit -c 0

echo "checking ..."
check O2<<'EOF'
	31 c0                	xor    %eax,%eax
	c3                   	ret
EOF
bad O3
bad O2pp
check O1 <<'EOF'
	b8 00 00 00 00       	mov    $0x0,%eax
	c3                   	ret
EOF
bad O1pp
# ! ./foo-O1qq
bad O1mm
! ./foo-Og
