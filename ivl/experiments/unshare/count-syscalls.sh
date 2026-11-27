#!/usr/bin/bash

set -euo pipefail

cat strace.log | tr '(' ' ' | cut -d ' ' -f 2 | sort | uniq -c | sort -rn | grep -v '+++'
