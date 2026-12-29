#pragma once

#include <ivl/linux/raw_syscalls>
#include <ivl/utility>
#include <limits>

namespace ivl::linux {

/*
  All raw syscalls return a 64bit number, which we intepret as signed.
  An error is iff it is a negative value.
  Only possible errors are in [-4095 == MAX_ERRNO, -1] range.
  (if anything else shows up it's a kernel bug)
 */

// TODO: MAX_ERRNO not exposed in anything on system, figure out something via submodule
// static_assert(MAX_ERRNO >= std::numeric_limits<int16_t>::min());

// Assumes a valid T will have non-negative last char.
template<typename T>
struct [[nodiscard]] or_syscall_error {
  static constexpr auto padding = (int64_t)sizeof(T) - (int64_t)sizeof(int16_t);

  union {
    struct {
      char ep[padding > 0 ? padding : 0];
      int16_t error;
    };
    struct {
      char sp[padding < 0 ? -padding : 0];
      T success;
    };
  };

  explicit or_syscall_error(long value) pre(value >= std::numeric_limits<int16_t>::min()) {
    if (value < 0) std::construct_at(&error, value);
    else std::construct_at(&success, value);
  }

  explicit or_syscall_error(T&& o)
    requires(!std::same_as<T, long>)
      : success(std::move(o)) {}
  explicit or_syscall_error(const T&& o)
    requires(!std::same_as<T, long>)
      : success(std::move(o)) {}
  explicit or_syscall_error(T& o)
    requires(!std::same_as<T, long>)
      : success(o) {}
  explicit or_syscall_error(const T& o)
    requires(!std::same_as<T, long>)
      : success(o) {}

  or_syscall_error() = delete;

  signed char detector() const noexcept {
    return reinterpret_cast<const signed char*>(this)[padding > 0 ? padding + 1 : 1];
  }

  bool is_error() const noexcept { return detector() < 0; }
  bool is_success() const noexcept { return detector() >= 0; }

  // unwrap, TODO understand unwinding

  auto&& unwrap_or_terminate(this auto&& self) {
    if (self.is_error()) {
      ivl::linux::raw_syscalls::exit_group(1);
      std::unreachable();
    }
    return FWD(self).success;
  }

  decltype(auto) with(this auto&& self, auto&& callable) {
    return self.is_success() ? FWD(callable)(FWD(self).success) : FWD(callable)(FWD(self).error);
  }

  void with_success(this auto&& self, auto&& callable) {
    if (self.is_success()) FWD(callable)(FWD(self).success);
  }

  ~or_syscall_error() noexcept(noexcept(success.~T())) {
    if (is_success()) {
      success.~T();
    }
  }
};

} // namespace ivl::linux
