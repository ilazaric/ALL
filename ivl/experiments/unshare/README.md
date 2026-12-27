
root:
```
openat(AT_FDCWD, "/proc/self/uid_map", O_WRONLY) = 3
write(3, "0 1000 1", 8)         = 8
```

vs manual:
```
openat(AT_FDCWD, "/proc/self/uid_map", O_WRONLY|O_CREAT|O_TRUNC, 0o666) = 3
fcntl(1, F_GETFD)               = 0
fcntl(1, F_DUPFD, 10)           = 10
fcntl(1, F_GETFD)               = 0
fcntl(10, F_SETFD, FD_CLOEXEC)  = 0
dup2(3, 1)                      = 1
close(3)                        = 0
write(1, "0 1000 1", 8)         = -1 EPERM (Operation not permitted)
```

seems writing to uid_map in child process doesnt work?
