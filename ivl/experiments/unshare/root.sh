#!/usr/bin/bash

set -euo pipefail

exec /usr/bin/unshare -Ur "$@"
