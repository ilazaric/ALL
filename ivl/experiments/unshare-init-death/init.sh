#!/usr/bin/env bash

set -euo pipefail

echo "init:"
ps aux
echo

unshare -Urmp --mount-proc --fork ./init2.sh

# sleep inf &
# CHILD="$!"

# ps aux
# echo

# kill "$CHILD"
# wait

echo "init:"
ps aux
echo
