#!/usr/bin/bash

set -euo pipefail

exec /usr/bin/unshare -U /usr/bin/bash -c 'echo -n "0 1000 1" > /proc/self/uid_map && /usr/bin/id -u'
