using size_t = unsigned long int;

namespace std {
template<typename>
struct tuple_size;

template<size_t, typename>
struct tuple_element {
  using type = const int&;
};
} // namespace std

struct S {
  int s;
};

template<>
struct std::tuple_size<S> {
  static constexpr size_t value = 1;
};

template<>
struct std::tuple_size<const S> {
  static constexpr size_t value = 1;
};

template<size_t>
constexpr const int& get(const S&& s) {
  return s.s;
}

void foo() {
  constexpr auto a = S{1};
  constexpr auto [b] = a;
  constexpr auto [i] = S{1};
}
