#!/usr/bin/bash

set -euo pipefail

# 45 newfstatat
# 36 mmap
# 28 execve
# 20 close
# 18 rt_sigaction
# 16 openat
# 14 fstat
# 13 mprotect
# 12 brk
# 10 read
#  8 pread64
#  8 access
#  7 geteuid
#  6 prlimit64
#  6 getegid
#  5 getuid
#  5 getgid
#  4 write
#  4 set_tid_address
#  4 set_robust_list
#  4 rseq
#  4 munmap
#  4 lseek
#  4 getrandom
#  4 arch_prctl
#  3 rt_sigprocmask
#  3 getppid
#  3 getpid
#  3 fcntl
#  2 socket
#  2 ioctl
#  2 connect
#  1 unshare
#  1 uname
#  1 getpgrp
#  1 exit_group
#  1 dup2
#  1 +++


echo > strace.log
/usr/bin/strace -e '!mmap,rt_sigaction,mprotect,brk,munmap,getrandom' -f -s 4096 -v -o strace.log "$@"
cat strace.log
