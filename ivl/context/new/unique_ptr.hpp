#pragma once

#include "unique_ptr_base"

namespace ivl::context {
template<typename T, typename Alloc>
struct unique_ptr {
  using pointer = std::allocator_traits<Alloc>::pointer;

  unique_ptr_base<T, Alloc> base;
  [[no_unique_address]] Alloc alloc;

  // * constructors
  constexpr unique_ptr() noexcept : base{}, alloc{} {}
  constexpr unique_ptr(std::nullptr_t) noexcept : base{}, alloc{} {}

  constexpr explicit unique_ptr(pointer p) noexcept : base(p), alloc{} {}

  constexpr unique_ptr(pointer p, const Alloc& alloc) noexcept : base(p), alloc(alloc) {}

  constexpr unique_ptr(unique_ptr&& u) noexcept : base(std::move(u.base)), alloc(u.alloc) {}

  unique_ptr(const unique_ptr&) = delete;

  // * destructor
  constexpr ~unique_ptr() { base.destroy(alloc); }

  // * assignment
  unique_ptr& operator=(unique_ptr&& r) noexcept {
    base.assign(alloc, r.base);
    alloc = r.alloc;
    return *this;
  }

  unique_ptr& operator=(std::nullptr_t) noexcept {
    base.assign(alloc, nullptr);
    return *this;
  }

  unique_ptr& operator=(const unique_ptr&) = delete;

  // * release
  constexpr pointer release() noexcept { return base.release(); }

  // * reset
  constexpr void reset(Alloc& alloc, pointer ptr = pointer()) noexcept { return base.reset(alloc, ptr); }

  // * swap
  constexpr void swap(unique_ptr& other) noexcept {
    using std::swap;
    swap(base, other.base);
    swap(alloc, other.alloc);
  }

  // * get
  constexpr pointer get() const noexcept { return base.get(); }

  // * get_deleter
  Alloc& get_allocator() noexcept { return alloc; }
  const Alloc& get_allocator() const noexcept { return alloc; }

  // * operator bool
  constexpr explicit operator bool() const noexcept { return (bool)base; }

  // * operator*
  constexpr T& operator*() const noexcept(noexcept(*base)) { return *base; }

  // * operator->
  constexpr pointer operator->() const noexcept { return base.get(); }
};

// * make_unique
template<typename T, typename Alloc, typename... Args>
constexpr unique_ptr<T, Alloc> make_unique(Alloc& alloc, Args&&... args) {
  auto ptr = alloc.allocate(1);
  try {
    alloc.construct(ptr, static_cast<Args&&>(args)...);
  } catch (...) {
    alloc.deallocate(ptr, 1);
    throw;
  }
  return unique_ptr<T, Alloc>(ptr, alloc);
}

// * make_unique_for_overwrite
template<typename T, typename Alloc>
constexpr unique_ptr<T, Alloc> make_unique_for_overwrite(Alloc& alloc) {
  return make_unique(alloc);
}

// * comparison operators -- TODO

// * operator<< -- TODO
} // namespace ivl::context

// * std::swap
namespace std {
template<typename T, typename Alloc>
constexpr void swap(ivl::context::unique_ptr<T, Alloc>& lhs, ivl::context::unique_ptr<T, Alloc>& rhs) noexcept {
  lhs.swap(rhs);
}
} // namespace std

// * std::hash
namespace std {
template<typename T, typename Alloc>
struct hash<::ivl::context::unique_ptr<T, Alloc>> {
  static size_t operator()(const ::ivl::context::unique_ptr<T, Alloc>& p) {
    return hash<typename ::ivl::context::unique_ptr<T, Alloc>::pointer>()(p.get());
  }
};
} // namespace std
