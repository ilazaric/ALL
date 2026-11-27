#!/usr/bin/bash

set -euo pipefail

# ./strace.sh ./root.sh whoami:
# 18 close
# 15 execve
# 14 openat
# 13 newfstatat
# 12 fstat
#  9 read
#  6 pread64
#  5 prlimit64
#  4 write
#  4 lseek
#  3 set_tid_address
#  3 rseq
#  3 getppid
#  3 getpid
#  3 geteuid
#  3 fcntl
#  3 arch_prctl
#  3 access
#  2 socket
#  2 ioctl
#  2 getegid
#  2 connect
#  1 unshare
#  1 uname
#  1 getuid
#  1 getpgrp
#  1 getgid
#  1 exit_group
#  1 dup2

echo > strace.log
/usr/bin/strace -e '!mmap,rt_sigaction,rt_sigprocmask,mprotect,brk,munmap,getrandom,set_robust_list,get_robust_list' -f -s 4096 -v -o strace.log "$@"
cat strace.log
