#include <ivl/linux/throwing_syscalls>

int ivl_main() {
  namespace sys = ivl::linux::throwing_syscalls;
  size_t len = 4096;
  auto page = sys::mmap(0, len, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
  auto ptr = reinterpret_cast<int*>(page);
  ptr[1] = 42;
  sys::mseal(page, len, 0);
  sys::mprotect(page, len, PROT_READ); // now this should fail
  ptr[2] = 101; // should fail
  return 0;
  // unsigned long start;
  // size_t len;
  // unsigned long flags;
  // sys::mseal(start, len, flags);
}
