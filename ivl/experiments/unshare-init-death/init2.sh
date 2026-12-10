#!/usr/bin/env bash

set -euo pipefail

echo "init2:"
ps aux
echo

sleep inf &
CHILD="$!"

echo "init2:"
ps aux
echo

# kill "$CHILD"
# wait

# echo "init2:"
# ps aux
# echo
