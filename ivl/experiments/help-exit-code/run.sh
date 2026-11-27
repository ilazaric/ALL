#!/usr/bin/env bash

set -euo pipefail

for PROG in /bin/* /usr/bin/*
do
    echo "testing $PROG ..." > /dev/stderr
    if ! [ -f "$PROG" ]
    then
        echo "skipping $PROG because it is not a file ..." > /dev/stderr
        continue
    fi
    if ! [ -x "$PROG" ]
    then
        echo "skipping $PROG because it is not executable ..." > /dev/stderr
        continue
    fi
    timeout -k 10s 5s "$PROG" --help &> /dev/null && EC=$? || EC=$?
    echo "$PROG $EC"
done
