#!/usr/bin/env bash

set -euo pipefail

unshare -Urmp --mount-proc --fork ./init.sh
