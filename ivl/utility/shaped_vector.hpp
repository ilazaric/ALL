#pragma once

#include <mdspan>
#include <vector>

namespace ivl {
template<typename T, size_t N>
struct shaped_vector {
  std::vector<T> data;
  std::mdspan<T, std::dims<N>> shape;

  shaped_vector() = default;

  template<typename... Is>
    requires((std::is_convertible_v<Is, size_t> && ...) && sizeof...(Is) == N)
  explicit shaped_vector(Is... is) : data((1UZ * ... * (size_t)is)), shape(data.data(), is...) {}

  template<typename U, typename... Is>
    requires((std::is_convertible_v<Is, size_t> && ...) && sizeof...(Is) == N)
  explicit shaped_vector(const U& u, Is... is) : data((1UZ * ... * (size_t)is), u), shape(data.data(), is...) {}

  void clear() {
    data.clear();
    shape = {};
  }

  template<typename... Is>
    requires((std::is_convertible_v<Is, size_t> && ...) && sizeof...(Is) == N)
  void reshape(Is... is) {
    data.resize((1UZ * ... * (size_t)is));
    shape = std::mdspan<T, std::dims<N>>(data.data(), is...);
  }

  template<typename U, typename... Is>
    requires((std::is_convertible_v<Is, size_t> && ...) && sizeof...(Is) == N)
  void reshape(const U& u, Is... is) {
    data.resize((1UZ * ... * (size_t)is), u);
    shape = std::mdspan<T, std::dims<N>>(data.data(), is...);
  }

  std::mdspan<T, std::dims<N>> to_mdspan() { return shape; }
  std::mdspan<const T, std::dims<N>> to_mdspan() const { return shape; }

  operator std::mdspan<T, std::dims<N>>() { return to_mdspan(); }
  operator std::mdspan<const T, std::dims<N>>() const { return to_mdspan(); }

  template<typename Self, typename... Is>
    requires((std::is_convertible_v<Is, size_t> && ...) && sizeof...(Is) == N)
  auto&& operator[](this Self&& self, Is... is) {
    return std::forward_like<Self>(self.shape[is...]);
  }

  template<typename Self, typename I>
    requires(!std::is_convertible_v<I, size_t>)
  auto&& operator[](this Self&& self, I i) {
    auto&& [... is] = i;
    static_assert(sizeof...(is) == N);
    return std::forward_like<Self>(self.shape[is...]);
  }
};
} // namespace ivl
