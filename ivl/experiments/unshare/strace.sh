#!/usr/bin/bash

set -euo pipefail

# ./strace.sh ./root.sh /usr/bin/id -u:
# 81  strace.log
# 17  close
# 15  openat
# 10  read
# 6   pread64
# 4   write
# 3   lseek
# 3   getppid
# 3   getpid
# 3   geteuid
# 3   fcntl
# 3   execve
# 2   ioctl
# 2   getegid
# 1   unshare
# 1   getuid
# 1   getpgrp
# 1   getgid
# 1   exit_group
# 1   dup2

IGNORED_SYSCALLS=(
    getrandom
    mmap
    munmap
    mprotect
    brk
    rt_sigaction
    rt_sigprocmask
    set_robust_list
    get_robust_list
    set_tid_address
    rseq
    prlimit64
    uname
    arch_prctl
    futex
    # hmm
    fstat
    newfstatat
    access
    statfs
)

IGNORED_SYSCALLS_EXPR="!$(printf '%q,' "${IGNORED_SYSCALLS[@]}")"

echo > strace.log
/usr/bin/strace -e "$IGNORED_SYSCALLS_EXPR" -f -s 4096 -v -o strace.log "$@"
cat strace.log
