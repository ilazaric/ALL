#pragma once

#include <memory>

namespace ivl::context {
template<typename T, typename Alloc>
struct unique_ptr_base {
  using pointer = std::allocator_traits<Alloc>::pointer;

  pointer data;

  // * constructors
  constexpr unique_ptr_base() noexcept : data{} {}
  constexpr unique_ptr_base(std::nullptr_t) noexcept : data{} {}

  constexpr explicit unique_ptr_base(pointer p) noexcept : data(p) {}

  constexpr unique_ptr_base(unique_ptr_base&& u) noexcept : data(std::move(u.data)) { u.data = nullptr; }

  unique_ptr_base(const unique_ptr_base&) = delete;

  // * destructor
  constexpr ~unique_ptr_base() { contract_assert(data == nullptr); }

  void destroy(Alloc& alloc) noexcept { reset(alloc); }

  // * assignment
  // unique_ptr_base& operator=(unique_ptr_base&& r) noexcept;
  void assign(Alloc& alloc, unique_ptr_base&& r) noexcept { reset(alloc, r.release()); }

  // unique_ptr_base& operator=(std::nullptr_t) noexcept;
  void assign(Alloc& alloc, std::nullptr_t) noexcept { reset(alloc); }

  unique_ptr_base& operator=(const unique_ptr_base&) = delete;

  // * release
  constexpr pointer release() noexcept {
    pointer ret = data;
    data = nullptr;
    return ret;
  }

  // * reset
  constexpr void reset(Alloc& alloc, pointer ptr = pointer()) noexcept {
    auto old = data;
    data = ptr;
    if (old != nullptr) {
      alloc.destroy(old);
      alloc.deallocate(old, 1);
    }
  }

  // * swap
  constexpr void swap(unique_ptr_base& other) noexcept {
    using std::swap;
    swap(data, other.data);
  }

  // * get
  constexpr pointer get() const noexcept { return data; }

  // * get_deleter -- no

  // * operator bool
  constexpr explicit operator bool() const noexcept { return data != nullptr; }

  // * operator*
  constexpr T& operator*() const noexcept(noexcept(*data)) { return *data; }

  // * operator->
  constexpr pointer operator->() const noexcept { return data; }
};

// * make_unique
template<typename T, typename Alloc, typename... Args>
constexpr unique_ptr_base<T, Alloc> make_unique_base(Alloc& alloc, Args&&... args) {
  auto ptr = alloc.allocate(1);
  try {
    alloc.construct(ptr, static_cast<Args&&>(args)...);
  } catch (...) {
    alloc.deallocate(ptr, 1);
    throw;
  }
  return unique_ptr_base<T, Alloc>(ptr);
}

// * make_unique_for_overwrite
template<typename T, typename Alloc>
constexpr unique_ptr_base<T, Alloc> make_unique_base_for_overwrite(Alloc& alloc) {
  return make_unique(alloc);
}

// * comparison operators -- TODO

// * operator<< -- TODO
} // namespace ivl::context

// * std::swap
namespace std {
template<typename T, typename Alloc>
constexpr void
swap(ivl::context::unique_ptr_base<T, Alloc>& lhs, ivl::context::unique_ptr_base<T, Alloc>& rhs) noexcept {
  lhs.swap(rhs);
}
} // namespace std

// * std::hash
namespace std {
template<typename T, typename Alloc>
struct hash<ivl::context::unique_ptr_base<T, Alloc>> {
  static size_t operator()(const ivl::context::unique_ptr_base<T, Alloc>& p) {
    return hash<typename ivl::context::unique_ptr_base<T, Alloc>::pointer>()(p.get());
  }
};
} // namespace std
