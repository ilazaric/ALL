#!/usr/bin/bash

set -euo pipefail

{
    wc -l strace.log ;
    cat strace.log | tr '(' ' ' | cut -d ' ' -f 2 | sort | uniq -c | sort -rn | grep -v '+++' ;
} | column -t
