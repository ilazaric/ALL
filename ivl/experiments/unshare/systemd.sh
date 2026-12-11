#!/usr/bin/env bash

set -euo pipefail

exec \
    unshare -Urn \
    unshare -U --map-user=$(id -u) --map-group=$(id -g) \
    systemd-run --user --scope -p OOMPolicy=kill \
    "$@"
