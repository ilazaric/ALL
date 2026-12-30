#pragma once

#include "enum"
#include "forward"
#include <array>
#include <ranges>

namespace ivl {
template<typename E, typename V>
struct enum_array {
  std::array<V, enumerators<E>().size()> data;

  static size_t compress(checked_enum<E> e) {
    size_t i = 0;
    template for (constexpr auto c : enumerators<E>()) {
      if (e == checked_enum<E>(c)) return i;
      ++i;
    }
    contract_assert(false);
    std::unreachable();
  }

  auto&& operator[](this auto&& self, checked_enum<E> e) { return FWD(self).data[compress(e)]; }
};

template<typename E, typename V>
  requires(!std::is_enum_v<E>)
struct enum_array<E, V> : enum_array<typename E::underlying, V> {};
} // namespace ivl
