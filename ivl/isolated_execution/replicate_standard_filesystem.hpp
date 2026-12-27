#pragma once

#include <ivl/linux/throwing_syscalls>
#include <filesystem>

namespace ivl::isolated_execution {
// Replicate most of what processes would expect exists on a standard linux,
// for the purposes of pivot_root-ing into the directory.
//
// Relevant: https://refspecs.linuxfoundation.org/FHS_3.0/fhs/index.html
// Noting we doesn't follow FHS identically, specifically /dev/tty is not exposed.
//
// Requires ability to `mount()`, likely from unshared user & mount namespaces.
void replicate_standard_filesystem(const std::filesystem::path& directory) {
  namespace sys = linux::throwing_syscalls;
  // linux mount syscall is not really const correct, this is killing warnings
  static constexpr auto mnt =
    [](const char* dev_name, const char* dir_name, const char* type, unsigned long flags, void* data) {
      return sys::mount((char*)dev_name, (char*)dir_name, (char*)type, flags, data);
    };
  auto create_mount = [](const std::filesystem::path& directory, umode_t mode, const char* type) {
    sys::mkdir(directory.c_str(), mode);
    mnt(type, directory.c_str(), type, 0, nullptr);
  };
  auto bind_mount = [](const std::filesystem::path& file, const std::filesystem::path& orig, umode_t mode) {
    sys::creat(file.c_str(), mode);
    mnt(orig.c_str(), file.c_str(), "none", MS_BIND, nullptr);
  };
  mnt("tmpfs", directory.c_str(), "tmpfs", 0, nullptr);
  create_mount(directory / "tmp", 0o777, "tmpfs");
  // TODO: needs fork
  // create_mount(directory / "proc", 0o707, "proc");
  create_mount(directory / "sys", 0o707, "sysfs");
  mnt("cgroup2", (directory / "sys/fs/cgroup").c_str(), "cgroup2", 0, nullptr);
  sys::mkdir((directory / "dev").c_str(), 0o755);
  bind_mount(directory / "dev/null", "/dev/null", 0o770);
  bind_mount(directory / "dev/zero", "/dev/zero", 0o770);
  bind_mount(directory / "dev/random", "/dev/random", 0o770);
  bind_mount(directory / "dev/urandom", "/dev/urandom", 0o770);
  sys::symlink("/proc/self/fd/0", (directory / "dev/stdin").c_str());
  sys::symlink("/proc/self/fd/1", (directory / "dev/stdout").c_str());
  sys::symlink("/proc/self/fd/2", (directory / "dev/stderr").c_str());
}
} // namespace ivl::isolated_execution
