
```
$ ./start.sh 
init:
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
root           1  0.0  0.0   4336  3204 pts/5    S+   05:56   0:00 bash ./init.sh
root           2  0.0  0.0   7908  4240 pts/5    R+   05:56   0:00 ps aux

init2:
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
root           1  0.0  0.0   4336  3276 pts/5    S+   05:56   0:00 bash ./init2.sh
root           2  0.0  0.0   7908  4220 pts/5    R+   05:56   0:00 ps aux

init2:
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
root           1  0.0  0.0   4336  3276 pts/5    S+   05:56   0:00 bash ./init2.sh
root           3  0.0  0.0   2708  1504 pts/5    S+   05:56   0:00 sleep inf
root           4  0.0  0.0   7908  4248 pts/5    R+   05:56   0:00 ps aux

init:
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
root           1  0.0  0.0   4336  3208 pts/5    S+   05:56   0:00 bash ./init.sh
root           8  0.0  0.0   7908  4244 pts/5    R+   05:56   0:00 ps aux
```

seems in pid namespace death of init process kills all other processes 
