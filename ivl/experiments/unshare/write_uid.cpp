#include <ivl/linux/throwing_syscalls>

int ivl_main() {
  namespace sys = ivl::linux::throwing_syscalls;
  sys::unshare(CLONE_NEWUSER);
  auto fd = sys::openat(AT_FDCWD, "/proc/self/uid_map", O_WRONLY|O_CREAT|O_TRUNC, 0o666);
  sys::write(fd, "0 1000 1", 8);
  return 0;
}
