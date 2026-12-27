#include <ivl/linux/file_descriptor>
#include <ivl/linux/raw_syscalls>
// #include <ivl/linux/rich_syscalls>
#include <ivl/linux/throwing_syscalls>
#include <ivl/linux/typed_syscalls>
#include <ivl/process>
#include <cassert>
#include <fcntl.h>
#include <iostream>
#include <sys/stat.h>

// IVL add_compiler_flags("-static -flto")

// IVL execution_test('"$self" | grep "Hello world"')

ivl::linux::owned_file_descriptor compile_cxx(std::string_view code) {
  ivl::linux::owned_file_descriptor in_fd{ivl::linux::throwing_syscalls::open("/dev/shm", O_TMPFILE | O_RDWR, 0o777)};
  ivl::linux::owned_file_descriptor out_fd{ivl::linux::throwing_syscalls::open("/dev/shm", O_TMPFILE | O_RDWR, 0o777)};

  while (!code.empty())
    code.remove_prefix(ivl::linux::throwing_syscalls::write(in_fd.get(), code.data(), code.size()));

  ivl::process_config cfg;
  cfg.pathname = "/usr/bin/g++";
  cfg.argv = {"/usr/bin/g++", "-xc++", "-std=c++23", "-O3", "-static", "-o", "/dev/stdout", "-"};
  // needs PATH to find linker
  cfg.envp = {{"PATH", "/usr/bin"}};
  cfg.pre_exec_setup = [&] {
    assert(ivl::linux::raw_syscalls::dup2(in_fd.get(), 0) >= 0);
    // wouldnt be necessary had i used pwrite
    assert(ivl::linux::raw_syscalls::lseek(0, 0, SEEK_SET) >= 0);
    assert(ivl::linux::raw_syscalls::dup2(out_fd.get(), 1) >= 0);
  };

  auto proc = cfg.clone_and_exec().unwrap_or_terminate();
  auto w = proc.wait();
  assert(w.is_success());
  std::cout << "w: " << w.unwrap_or_terminate() << std::endl;
  assert(w.unwrap_or_terminate() == 0);

  char link[64];
  snprintf(link, sizeof(link), "/proc/self/fd/%d", out_fd.get());
  out_fd = ivl::linux::owned_file_descriptor{ivl::linux::throwing_syscalls::open(link, O_RDONLY, 0)};

  return out_fd;
}

int main() {
  auto out_fd = compile_cxx(R"CXX(
#include <iostream>
int main(){
  std::cout << "Hello world" << std::endl;
}
)CXX");

  auto ret = ivl::linux::raw_syscalls::execveat(out_fd.get(), "", nullptr, nullptr, AT_EMPTY_PATH);
  std::cout << "unexpected ret: " << ret << std::endl;
  asm volatile("ud2" ::: "memory");

  // ivl::linux::raw_syscalls::fat_clone3();

  // if (fd.is_error()){
  //   std::cout << "ERROR: " << fd.error.get().value << std::endl;
  //   return 1;
  // }

  return 0;
}
