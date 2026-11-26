#define _IVL_MURDER_VECTOR_BOOL_SPECIALIZATION
#include <bits/allocator.h>
#include <bits/concept_check.h>
#include <bits/requires_hosted.h>
#include <bits/stdexcept_throw.h>
#include <bits/stl_algobase.h>
#include <bits/stl_construct.h>
#include <bits/stl_iterator_base_funcs.h>
#include <bits/stl_uninitialized.h>

#include <initializer_list>

using namespace std;

template<typename _Tp, typename allocator_type = std::allocator<_Tp>>
class vector {
  typedef typename __gnu_cxx::__alloc_traits<allocator_type>::template rebind<_Tp>::other _Tp_alloc_type;
  typedef __gnu_cxx::__alloc_traits<_Tp_alloc_type> allocator_type_traits;

public:
  typedef _Tp value_type;
  typedef size_t size_type;

  vector() = default;
  explicit constexpr vector(const allocator_type& __a) noexcept;
  explicit constexpr vector(size_type __n, const allocator_type& __a = allocator_type());
  constexpr vector(size_type __n, const value_type& __value, const allocator_type& __a = allocator_type());
  constexpr vector(const vector& __x);

  vector(vector&&) noexcept = default;
  constexpr vector(const vector& __x, const __type_identity_t<allocator_type>& __a);

private:
  constexpr vector(vector&& __rv, const allocator_type& __m, true_type) noexcept;
  constexpr vector(vector&& __rv, const allocator_type& __m, false_type);

public:
  constexpr vector(vector&& __rv, const __type_identity_t<allocator_type>& __m) noexcept(noexcept(vector(
    std::declval<vector&&>(), std::declval<const allocator_type&>(),
    std::declval<typename allocator_type_traits::is_always_equal>()
  )));

  template<typename _InputIterator, typename = std::_RequireInputIter<_InputIterator>>
  constexpr vector(_InputIterator __first, _InputIterator __last, const allocator_type& __a = allocator_type());
  template<__detail::__container_compatible_range<_Tp> _Rg>
  constexpr vector(from_range_t, _Rg&& __rg, const allocator_type& __a = allocator_type());
  constexpr ~vector() noexcept;
  constexpr vector& operator=(const vector& __x);

  constexpr vector& operator=(vector&& __x) noexcept(allocator_type_traits::_S_nothrow_move());
  constexpr vector& operator=(initializer_list<value_type> __l);
};

int main() {
  vector v1{64, '@'};
  vector v2{'@', 64};
  static_assert(std::same_as<decltype(v1), vector<char>>);
  static_assert(std::same_as<decltype(v2), vector<int>>);
}
