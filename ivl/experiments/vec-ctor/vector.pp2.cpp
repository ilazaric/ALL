#define _IVL_MURDER_VECTOR_BOOL_SPECIALIZATION

#include <bits/requires_hosted.h>

#include <bits/allocator.h>
#include <bits/stl_algobase.h>
#include <bits/stl_construct.h>
#include <bits/stl_uninitialized.h>

#include <bits/concept_check.h>
#include <bits/stdexcept_throw.h>
#include <bits/stl_iterator_base_funcs.h>
#if __cplusplus >= 201103L
#include <initializer_list>
#endif
#if __cplusplus >= 202002L
#include <compare>
#endif
#if __glibcxx_concepts
#include <bits/ranges_base.h>
#endif
#if __glibcxx_containers_ranges
#include <bits/ranges_algobase.h>
#include <bits/ranges_util.h>
#endif

#include <debug/assertions.h>

#if _GLIBCXX_SANITIZE_STD_ALLOCATOR && _GLIBCXX_SANITIZE_VECTOR
extern "C" void __sanitizer_annotate_contiguous_container(const void*, const void*, const void*, const void*);
#endif

namespace std _GLIBCXX_VISIBILITY(default) {
_GLIBCXX_BEGIN_NAMESPACE_VERSION
_GLIBCXX_BEGIN_NAMESPACE_CONTAINER

template<typename _Tp, typename _Alloc>
struct _Vector_base {
  typedef typename __gnu_cxx::__alloc_traits<_Alloc>::template rebind<_Tp>::other _Tp_alloc_type;
  typedef typename __gnu_cxx::__alloc_traits<_Tp_alloc_type>::pointer pointer;

  struct _Vector_impl_data {
    pointer _M_start;
    pointer _M_finish;
    pointer _M_end_of_storage;

    _GLIBCXX20_CONSTEXPR
    _Vector_impl_data() _GLIBCXX_NOEXCEPT : _M_start(), _M_finish(), _M_end_of_storage() {}

#if __cplusplus >= 201103L
    _GLIBCXX20_CONSTEXPR
    _Vector_impl_data(_Vector_impl_data&& __x) noexcept
        : _M_start(__x._M_start), _M_finish(__x._M_finish), _M_end_of_storage(__x._M_end_of_storage) {
      __x._M_start = __x._M_finish = __x._M_end_of_storage = pointer();
    }
#endif

    _GLIBCXX20_CONSTEXPR
    void _M_copy_data(_Vector_impl_data const& __x) _GLIBCXX_NOEXCEPT {
      _M_start = __x._M_start;
      _M_finish = __x._M_finish;
      _M_end_of_storage = __x._M_end_of_storage;
    }

    _GLIBCXX20_CONSTEXPR
    void _M_swap_data(_Vector_impl_data& __x) _GLIBCXX_NOEXCEPT {
      _Vector_impl_data __tmp;
      __tmp._M_copy_data(*this);
      _M_copy_data(__x);
      __x._M_copy_data(__tmp);
    }
  };

  struct _Vector_impl : public _Tp_alloc_type, public _Vector_impl_data {
    _GLIBCXX20_CONSTEXPR
    _Vector_impl() _GLIBCXX_NOEXCEPT_IF(is_nothrow_default_constructible<_Tp_alloc_type>::value)
#if __cpp_lib_concepts
      requires is_default_constructible_v<_Tp_alloc_type>
#endif
        : _Tp_alloc_type() {
    }

    _GLIBCXX20_CONSTEXPR
    _Vector_impl(_Tp_alloc_type const& __a) _GLIBCXX_NOEXCEPT : _Tp_alloc_type(__a) {}

#if __cplusplus >= 201103L

    _GLIBCXX20_CONSTEXPR
    _Vector_impl(_Vector_impl&& __x) noexcept : _Tp_alloc_type(std::move(__x)), _Vector_impl_data(std::move(__x)) {}

    _GLIBCXX20_CONSTEXPR
    _Vector_impl(_Tp_alloc_type&& __a) noexcept : _Tp_alloc_type(std::move(__a)) {}

    _GLIBCXX20_CONSTEXPR
    _Vector_impl(_Tp_alloc_type&& __a, _Vector_impl&& __rv) noexcept
        : _Tp_alloc_type(std::move(__a)), _Vector_impl_data(std::move(__rv)) {}
#endif

#if _GLIBCXX_SANITIZE_STD_ALLOCATOR && _GLIBCXX_SANITIZE_VECTOR
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++11-extensions"
    template<typename = _Tp_alloc_type>
    struct _Asan {
      typedef typename __gnu_cxx::__alloc_traits<_Tp_alloc_type>::size_type size_type;

      static _GLIBCXX20_CONSTEXPR void _S_shrink(_Vector_impl&, size_type) {}
      static _GLIBCXX20_CONSTEXPR void _S_on_dealloc(_Vector_impl&) {}

      typedef _Vector_impl& _Reinit;

      struct _Grow {
        _GLIBCXX20_CONSTEXPR _Grow(_Vector_impl&, size_type) {}
        _GLIBCXX20_CONSTEXPR void _M_grew(size_type) {}
      };
    };

    template<typename _Up>
    struct _Asan<allocator<_Up>> {
      typedef typename __gnu_cxx::__alloc_traits<_Tp_alloc_type>::size_type size_type;

      static _GLIBCXX20_CONSTEXPR void _S_adjust(_Vector_impl& __impl, pointer __prev, pointer __curr) {
#if __cpp_lib_is_constant_evaluated
        if (std::is_constant_evaluated()) return;
#endif
        __sanitizer_annotate_contiguous_container(__impl._M_start, __impl._M_end_of_storage, __prev, __curr);
      }

      static _GLIBCXX20_CONSTEXPR void _S_grow(_Vector_impl& __impl, size_type __n) {
        _S_adjust(__impl, __impl._M_finish, __impl._M_finish + __n);
      }

      static _GLIBCXX20_CONSTEXPR void _S_shrink(_Vector_impl& __impl, size_type __n) {
        _S_adjust(__impl, __impl._M_finish + __n, __impl._M_finish);
      }

      static _GLIBCXX20_CONSTEXPR void _S_on_dealloc(_Vector_impl& __impl) {
        if (__impl._M_start) _S_adjust(__impl, __impl._M_finish, __impl._M_end_of_storage);
      }

      struct _Reinit {
        explicit _GLIBCXX20_CONSTEXPR _Reinit(_Vector_impl& __impl) : _M_impl(__impl) { _S_on_dealloc(_M_impl); }

        _GLIBCXX20_CONSTEXPR
        ~_Reinit() {
          if (_M_impl._M_start) _S_adjust(_M_impl, _M_impl._M_end_of_storage, _M_impl._M_finish);
        }

        _Vector_impl& _M_impl;

        _Reinit(const _Reinit&) = delete;
        _Reinit& operator=(const _Reinit&) = delete;
      };

      struct _Grow {
        _GLIBCXX20_CONSTEXPR
        _Grow(_Vector_impl& __impl, size_type __n) : _M_impl(__impl), _M_n(__n) { _S_grow(_M_impl, __n); }

        _GLIBCXX20_CONSTEXPR
        ~_Grow() {
          if (_M_n) _S_shrink(_M_impl, _M_n);
        }

        _GLIBCXX20_CONSTEXPR
        void _M_grew(size_type __n) { _M_n -= __n; }

        _Grow(const _Grow&) = delete;
        _Grow& operator=(const _Grow&) = delete;

      private:
        _Vector_impl& _M_impl;
        size_type _M_n;
      };
    };
#pragma GCC diagnostic pop

#define _GLIBCXX_ASAN_ANNOTATE_REINIT                                                                                  \
  typename _Base::_Vector_impl::template _Asan<>::_Reinit const                                                        \
    __attribute__((__unused__)) __reinit_guard(this->_M_impl)
#define _GLIBCXX_ASAN_ANNOTATE_GROW(n)                                                                                 \
  typename _Base::_Vector_impl::template _Asan<>::_Grow __attribute__((__unused__)) __grow_guard(this->_M_impl, (n))
#define _GLIBCXX_ASAN_ANNOTATE_GREW(n) __grow_guard._M_grew(n)
#define _GLIBCXX_ASAN_ANNOTATE_SHRINK(n) _Base::_Vector_impl::template _Asan<>::_S_shrink(this->_M_impl, n)
#define _GLIBCXX_ASAN_ANNOTATE_BEFORE_DEALLOC _Base::_Vector_impl::template _Asan<>::_S_on_dealloc(this->_M_impl)
#else
#define _GLIBCXX_ASAN_ANNOTATE_REINIT
#define _GLIBCXX_ASAN_ANNOTATE_GROW(n)
#define _GLIBCXX_ASAN_ANNOTATE_GREW(n)
#define _GLIBCXX_ASAN_ANNOTATE_SHRINK(n)
#define _GLIBCXX_ASAN_ANNOTATE_BEFORE_DEALLOC
#endif
  };

public:
  typedef _Alloc allocator_type;

  _GLIBCXX20_CONSTEXPR
  _Tp_alloc_type& _M_get_Tp_allocator() _GLIBCXX_NOEXCEPT { return this->_M_impl; }

  _GLIBCXX20_CONSTEXPR
  const _Tp_alloc_type& _M_get_Tp_allocator() const _GLIBCXX_NOEXCEPT { return this->_M_impl; }

  _GLIBCXX20_CONSTEXPR
  allocator_type get_allocator() const _GLIBCXX_NOEXCEPT { return allocator_type(_M_get_Tp_allocator()); }

  static _GLIBCXX20_CONSTEXPR size_t _S_max_size(const _Tp_alloc_type& __a) _GLIBCXX_NOEXCEPT {
    const size_t __diffmax = __gnu_cxx::__numeric_traits<ptrdiff_t>::__max / sizeof(_Tp);
    const size_t __allocmax = __gnu_cxx::__alloc_traits<_Alloc>::max_size(__a);
    return (std::min)(__diffmax, __allocmax);
  }

#if __cplusplus >= 201103L
  _Vector_base() = default;
#else
  _Vector_base() {}
#endif

  _GLIBCXX20_CONSTEXPR
  _Vector_base(const allocator_type& __a) _GLIBCXX_NOEXCEPT : _M_impl(__a) {}

#if !_GLIBCXX_INLINE_VERSION
  _GLIBCXX20_CONSTEXPR
  _Vector_base(size_t __n) : _M_impl() { _M_create_storage(__n); }
#endif

  _GLIBCXX20_CONSTEXPR
  _Vector_base(size_t __n, const allocator_type& __a) : _M_impl(__a) { _M_create_storage(__n); }

#if __cplusplus >= 201103L
  _Vector_base(_Vector_base&&) = default;

#if !_GLIBCXX_INLINE_VERSION
  _GLIBCXX20_CONSTEXPR
  _Vector_base(_Tp_alloc_type&& __a) noexcept : _M_impl(std::move(__a)) {}

  _GLIBCXX20_CONSTEXPR
  _Vector_base(_Vector_base&& __x, const allocator_type& __a) : _M_impl(__a) {
    if (__x.get_allocator() == __a) this->_M_impl._M_swap_data(__x._M_impl);
    else {
      size_t __n = __x._M_impl._M_finish - __x._M_impl._M_start;
      _M_create_storage(__n);
    }
  }
#endif

  _GLIBCXX20_CONSTEXPR
  _Vector_base(const allocator_type& __a, _Vector_base&& __x) : _M_impl(_Tp_alloc_type(__a), std::move(__x._M_impl)) {}
#endif

  _GLIBCXX20_CONSTEXPR
  ~_Vector_base() _GLIBCXX_NOEXCEPT {
    ptrdiff_t __n = _M_impl._M_end_of_storage - _M_impl._M_start;
    if (__n < 0) __builtin_unreachable();
    _M_deallocate(_M_impl._M_start, size_t(__n));
  }

public:
  _Vector_impl _M_impl;

  _GLIBCXX20_CONSTEXPR
  pointer _M_allocate(size_t __n) {
    typedef __gnu_cxx::__alloc_traits<_Tp_alloc_type> _Tr;
    return __n != 0 ? _Tr::allocate(_M_impl, __n) : pointer();
  }

  struct _Alloc_result {
    pointer __ptr;
    size_t __count;
  };

  _GLIBCXX20_CONSTEXPR
  _Alloc_result _M_allocate_at_least(size_t __n) {
    typedef __gnu_cxx::__alloc_traits<_Tp_alloc_type> _Tr;
    _Alloc_result __r;
    if (__builtin_expect(__n != 0, true)) {
#ifdef __glibcxx_allocate_at_least
      if constexpr (requires { _Tr::allocate_at_least(_M_impl, __n); }) {
        auto [__ptr, __count] = _Tr::allocate_at_least(_M_impl, __n);
        if (__count > __n) {
          size_t __max = _S_max_size(_M_get_Tp_allocator());
          if (__builtin_expect(__count > __max, false)) __count = __max;
        }
        __r = {__ptr, __count};
      } else
#endif
      {
        __r.__ptr = _Tr::allocate(_M_impl, __n);
        __r.__count = __n;
      }
    } else {
      __r.__ptr = pointer();
      __r.__count = 0;
    }
    return __r;
  }

  _GLIBCXX20_CONSTEXPR
  void _M_deallocate(pointer __p, size_t __n) {
    typedef __gnu_cxx::__alloc_traits<_Tp_alloc_type> _Tr;
    if (__p) _Tr::deallocate(_M_impl, __p, __n);
  }

protected:
  _GLIBCXX20_CONSTEXPR
  void _M_create_storage(size_t __n) {
    _Alloc_result __r = this->_M_allocate_at_least(__n);
    this->_M_impl._M_finish = this->_M_impl._M_start = __r.__ptr;
    this->_M_impl._M_end_of_storage = this->_M_impl._M_start + __r.__count;
  }

#if __glibcxx_containers_ranges

  template<ranges::input_range _Rg>
  constexpr void _M_append_range_to(_Rg&& __rg, pointer& __ptr) {
    __ptr = std::__uninitialized_copy_a(ranges::begin(__rg), ranges::end(__rg), __ptr, _M_get_Tp_allocator());
  }

  template<ranges::input_range _Rg>
  constexpr void _M_append_range(_Rg&& __rg) {
    _M_append_range_to(std::forward<_Rg>(__rg), _M_impl._M_finish);
  }
#endif
};

/**
 *  @brief A standard container which offers fixed time access to
 *  individual elements in any order.
 *
 *  @ingroup sequences
 *  @headerfile vector
 *  @since C++98
 *
 *  @tparam _Tp  Type of element.
 *  @tparam _Alloc  Allocator type, defaults to allocator<_Tp>.
 *
 *  Meets the requirements of a <a href="tables.html#65">container</a>, a
 *  <a href="tables.html#66">reversible container</a>, and a
 *  <a href="tables.html#67">sequence</a>, including the
 *  <a href="tables.html#68">optional sequence requirements</a> with the
 *  %exception of @c push_front and @c pop_front.
 *
 *  In some terminology a %vector can be described as a dynamic
 *  C-style array, it offers fast and efficient access to individual
 *  elements in any order and saves the user from worrying about
 *  memory and size allocation.  Subscripting ( @c [] ) access is
 *  also provided as with C-style arrays.
 */
template<typename _Tp, typename _Alloc = std::allocator<_Tp>>
class vector : protected _Vector_base<_Tp, _Alloc> {
#ifdef _GLIBCXX_CONCEPT_CHECKS

  typedef typename _Alloc::value_type _Alloc_value_type;
#if __cplusplus < 201103L
  __glibcxx_class_requires(_Tp, _SGIAssignableConcept)
#endif
    __glibcxx_class_requires2(_Tp, _Alloc_value_type, _SameTypeConcept)
#endif

#if __cplusplus >= 201103L
      static_assert(
        is_same<typename remove_cv<_Tp>::type, _Tp>::value, "std::vector must have a non-const, non-volatile value_type"
      );
#if __cplusplus > 201703L || defined __STRICT_ANSI__
  static_assert(
    is_same<typename _Alloc::value_type, _Tp>::value, "std::vector must have the same value_type as its allocator"
  );
#endif
#endif

  typedef _Vector_base<_Tp, _Alloc> _Base;
  typedef typename _Base::_Tp_alloc_type _Tp_alloc_type;
  typedef __gnu_cxx::__alloc_traits<_Tp_alloc_type> _Alloc_traits;
  typedef typename _Base::_Alloc_result _Alloc_result;

public:
  typedef _Tp value_type;
  typedef typename _Base::pointer pointer;
  typedef typename _Alloc_traits::const_pointer const_pointer;
  typedef typename _Alloc_traits::reference reference;
  typedef typename _Alloc_traits::const_reference const_reference;
  typedef __gnu_cxx::__normal_iterator<pointer, vector> iterator;
  typedef __gnu_cxx::__normal_iterator<const_pointer, vector> const_iterator;
  typedef std::reverse_iterator<const_iterator> const_reverse_iterator;
  typedef std::reverse_iterator<iterator> reverse_iterator;
  typedef size_t size_type;
  typedef ptrdiff_t difference_type;
  typedef _Alloc allocator_type;

private:
#if __cplusplus >= 201103L
  static constexpr bool _S_nothrow_relocate(true_type) {
    return noexcept(std::__relocate_a(
      std::declval<pointer>(), std::declval<pointer>(), std::declval<pointer>(), std::declval<_Tp_alloc_type&>()
    ));
  }

  static constexpr bool _S_nothrow_relocate(false_type) { return false; }

  static constexpr bool _S_use_relocate() { return _S_nothrow_relocate(__is_move_insertable<_Tp_alloc_type>{}); }

  static _GLIBCXX20_CONSTEXPR pointer
  _S_relocate(pointer __first, pointer __last, pointer __result, _Tp_alloc_type& __alloc) noexcept {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++17-extensions"
    if constexpr (_S_use_relocate()) return std::__relocate_a(__first, __last, __result, __alloc);
    else return __result;
#pragma GCC diagnostic pop
  }
#endif

protected:
  using _Base::_M_allocate;
  using _Base::_M_allocate_at_least;
  using _Base::_M_deallocate;
  using _Base::_M_get_Tp_allocator;
  using _Base::_M_impl;

public:
  /**
   *  @brief  Creates a %vector with no elements.
   */
#if __cplusplus >= 201103L
  vector() = default;
#else
  vector() {}
#endif

  /**
   *  @brief  Creates a %vector with no elements.
   *  @param  __a  An allocator object.
   */
  explicit _GLIBCXX20_CONSTEXPR vector(const allocator_type& __a) _GLIBCXX_NOEXCEPT : _Base(__a) {}

#if __cplusplus >= 201103L
  /**
   *  @brief  Creates a %vector with default constructed elements.
   *  @param  __n  The number of elements to initially create.
   *  @param  __a  An allocator.
   *
   *  This constructor fills the %vector with @a __n default
   *  constructed elements.
   */
  explicit _GLIBCXX20_CONSTEXPR vector(size_type __n, const allocator_type& __a = allocator_type())
      : _Base(_S_check_init_len(__n, __a), __a) {
    _M_default_initialize(__n);
  }

  /**
   *  @brief  Creates a %vector with copies of an exemplar element.
   *  @param  __n  The number of elements to initially create.
   *  @param  __value  An element to copy.
   *  @param  __a  An allocator.
   *
   *  This constructor fills the %vector with @a __n copies of @a __value.
   */
  _GLIBCXX20_CONSTEXPR
  vector(size_type __n, const value_type& __value, const allocator_type& __a = allocator_type())
      : _Base(_S_check_init_len(__n, __a), __a) {
    _M_fill_initialize(__n, __value);
  }
#else
  /**
   *  @brief  Creates a %vector with copies of an exemplar element.
   *  @param  __n  The number of elements to initially create.
   *  @param  __value  An element to copy.
   *  @param  __a  An allocator.
   *
   *  This constructor fills the %vector with @a __n copies of @a __value.
   */
  explicit vector(size_type __n, const value_type& __value = value_type(), const allocator_type& __a = allocator_type())
      : _Base(_S_check_init_len(__n, __a), __a) {
    _M_fill_initialize(__n, __value);
  }
#endif

  /**
   *  @brief  %Vector copy constructor.
   *  @param  __x  A %vector of identical element and allocator types.
   *
   *  All the elements of @a __x are copied, but any unused capacity in
   *  @a __x  will not be copied
   *  (i.e. capacity() == size() in the new %vector).
   *
   *  The newly-created %vector uses a copy of the allocator object used
   *  by @a __x (unless the allocator traits dictate a different object).
   */
  _GLIBCXX20_CONSTEXPR
  vector(const vector& __x) : _Base(__x.size(), _Alloc_traits::_S_select_on_copy(__x._M_get_Tp_allocator())) {
    this->_M_impl._M_finish =
      std::__uninitialized_copy_a(__x.begin(), __x.end(), this->_M_impl._M_start, _M_get_Tp_allocator());
  }

#if __cplusplus >= 201103L
  /**
   *  @brief  %Vector move constructor.
   *
   *  The newly-created %vector contains the exact contents of the
   *  moved instance.
   *  The contents of the moved instance are a valid, but unspecified
   *  %vector.
   */
  vector(vector&&) noexcept = default;

  _GLIBCXX20_CONSTEXPR
  vector(const vector& __x, const __type_identity_t<allocator_type>& __a) : _Base(__x.size(), __a) {
    this->_M_impl._M_finish =
      std::__uninitialized_copy_a(__x.begin(), __x.end(), this->_M_impl._M_start, _M_get_Tp_allocator());
  }

private:
  _GLIBCXX20_CONSTEXPR
  vector(vector&& __rv, const allocator_type& __m, true_type) noexcept : _Base(__m, std::move(__rv)) {}

  _GLIBCXX20_CONSTEXPR
  vector(vector&& __rv, const allocator_type& __m, false_type) : _Base(__m) {
    if (__rv.get_allocator() == __m) this->_M_impl._M_swap_data(__rv._M_impl);
    else if (!__rv.empty()) {
      this->_M_create_storage(__rv.size());
      this->_M_impl._M_finish =
        std::__uninitialized_move_a(__rv.begin(), __rv.end(), this->_M_impl._M_start, _M_get_Tp_allocator());
      __rv.clear();
    }
  }

public:
  _GLIBCXX20_CONSTEXPR
  vector(vector&& __rv, const __type_identity_t<allocator_type>& __m) noexcept(noexcept(vector(
    std::declval<vector&&>(), std::declval<const allocator_type&>(),
    std::declval<typename _Alloc_traits::is_always_equal>()
  )))
      : vector(std::move(__rv), __m, typename _Alloc_traits::is_always_equal{}) {}

  /**
   *  @brief  Builds a %vector from an initializer list.
   *  @param  __l  An initializer_list.
   *  @param  __a  An allocator.
   *
   *  Create a %vector consisting of copies of the elements in the
   *  initializer_list @a __l.
   *
   *  This will call the element type's copy constructor N times
   *  (where N is @a __l.size()) and do no memory reallocation.
   */
  _GLIBCXX20_CONSTEXPR
  vector(initializer_list<value_type> __l, const allocator_type& __a = allocator_type()) : _Base(__a) {
    _M_range_initialize_n(__l.begin(), __l.end(), __l.size());
  }
#endif

  template<typename _InputIterator, typename = std::_RequireInputIter<_InputIterator>>
  _GLIBCXX20_CONSTEXPR
  vector(_InputIterator __first, _InputIterator __last, const allocator_type& __a = allocator_type());

  template<__detail::__container_compatible_range<_Tp> _Rg>
  constexpr vector(from_range_t, _Rg&& __rg, const _Alloc& __a = _Alloc());
  
  /**
   *  The dtor only erases the elements, and note that if the
   *  elements themselves are pointers, the pointed-to memory is
   *  not touched in any way.  Managing the pointer is the user's
   *  responsibility.
   */
  _GLIBCXX20_CONSTEXPR
  ~vector() _GLIBCXX_NOEXCEPT {
    std::_Destroy(this->_M_impl._M_start, this->_M_impl._M_finish, _M_get_Tp_allocator());
    _GLIBCXX_ASAN_ANNOTATE_BEFORE_DEALLOC;
  }

  /**
   *  @brief  %Vector assignment operator.
   *  @param  __x  A %vector of identical element and allocator types.
   *
   *  All the elements of @a __x are copied, but any unused capacity in
   *  @a __x will not be copied.
   *
   *  Whether the allocator is copied depends on the allocator traits.
   */
  _GLIBCXX20_CONSTEXPR
  vector& operator=(const vector& __x);

#if __cplusplus >= 201103L
  /**
   *  @brief  %Vector move assignment operator.
   *  @param  __x  A %vector of identical element and allocator types.
   *
   *  The contents of @a __x are moved into this %vector (without copying,
   *  if the allocators permit it).
   *  Afterwards @a __x is a valid, but unspecified %vector.
   *
   *  Whether the allocator is moved depends on the allocator traits.
   */
  _GLIBCXX20_CONSTEXPR
  vector& operator=(vector&& __x) noexcept(_Alloc_traits::_S_nothrow_move()) {
    constexpr bool __move_storage = _Alloc_traits::_S_propagate_on_move_assign() || _Alloc_traits::_S_always_equal();
    _M_move_assign(std::move(__x), __bool_constant<__move_storage>());
    return *this;
  }

  /**
   *  @brief  %Vector list assignment operator.
   *  @param  __l  An initializer_list.
   *
   *  This function fills a %vector with copies of the elements in the
   *  initializer list @a __l.
   *
   *  Note that the assignment completely changes the %vector and
   *  that the resulting %vector's size is the same as the number
   *  of elements assigned.
   */
  _GLIBCXX20_CONSTEXPR
  vector& operator=(initializer_list<value_type> __l) {
    this->_M_assign_aux(__l.begin(), __l.end(), random_access_iterator_tag());
    return *this;
  }
#endif

  /**
   *  @brief  Assigns a given value to a %vector.
   *  @param  __n  Number of elements to be assigned.
   *  @param  __val  Value to be assigned.
   *
   *  This function fills a %vector with @a __n copies of the given
   *  value.  Note that the assignment completely changes the
   *  %vector and that the resulting %vector's size is the same as
   *  the number of elements assigned.
   */
  _GLIBCXX20_CONSTEXPR
  void assign(size_type __n, const value_type& __val) { _M_fill_assign(__n, __val); }

  /**
   *  @brief  Assigns a range to a %vector.
   *  @param  __first  An input iterator.
   *  @param  __last   An input iterator.
   *
   *  This function fills a %vector with copies of the elements in the
   *  range [__first,__last).
   *
   *  Note that the assignment completely changes the %vector and
   *  that the resulting %vector's size is the same as the number
   *  of elements assigned.
   */
#if __cplusplus >= 201103L
  template<typename _InputIterator, typename = std::_RequireInputIter<_InputIterator>>
  _GLIBCXX20_CONSTEXPR void assign(_InputIterator __first, _InputIterator __last) {
    _M_assign_aux(__first, __last, std::__iterator_category(__first));
  }
#else
  template<typename _InputIterator>
  void assign(_InputIterator __first, _InputIterator __last) {
    typedef typename std::__is_integer<_InputIterator>::__type _Integral;
    _M_assign_dispatch(__first, __last, _Integral());
  }
#endif

  using _Base::get_allocator;

  /**
   *  Returns a read/write iterator that points to the first
   *  element in the %vector.  Iteration is done in ordinary
   *  element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR iterator begin() _GLIBCXX_NOEXCEPT {
    return iterator(this->_M_impl._M_start);
  }

  /**
   *  Returns a read-only (constant) iterator that points to the
   *  first element in the %vector.  Iteration is done in ordinary
   *  element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR const_iterator begin() const _GLIBCXX_NOEXCEPT {
    return const_iterator(this->_M_impl._M_start);
  }

  /**
   *  Returns a read/write iterator that points one past the last
   *  element in the %vector.  Iteration is done in ordinary
   *  element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR iterator end() _GLIBCXX_NOEXCEPT { return iterator(this->_M_impl._M_finish); }

  /**
   *  Returns a read-only (constant) iterator that points one past
   *  the last element in the %vector.  Iteration is done in
   *  ordinary element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR const_iterator end() const _GLIBCXX_NOEXCEPT {
    return const_iterator(this->_M_impl._M_finish);
  }

  /**
   *  Returns a read/write reverse iterator that points to the
   *  last element in the %vector.  Iteration is done in reverse
   *  element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR reverse_iterator rbegin() _GLIBCXX_NOEXCEPT {
    return reverse_iterator(end());
  }

  /**
   *  Returns a read-only (constant) reverse iterator that points
   *  to the last element in the %vector.  Iteration is done in
   *  reverse element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR const_reverse_iterator rbegin() const _GLIBCXX_NOEXCEPT {
    return const_reverse_iterator(end());
  }

  /**
   *  Returns a read/write reverse iterator that points to one
   *  before the first element in the %vector.  Iteration is done
   *  in reverse element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR reverse_iterator rend() _GLIBCXX_NOEXCEPT {
    return reverse_iterator(begin());
  }

  /**
   *  Returns a read-only (constant) reverse iterator that points
   *  to one before the first element in the %vector.  Iteration
   *  is done in reverse element order.
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR const_reverse_iterator rend() const _GLIBCXX_NOEXCEPT {
    return const_reverse_iterator(begin());
  }

#if __cplusplus >= 201103L
  /**
   *  Returns a read-only (constant) iterator that points to the
   *  first element in the %vector.  Iteration is done in ordinary
   *  element order.
   */
  [[__nodiscard__]] _GLIBCXX20_CONSTEXPR const_iterator cbegin() const noexcept {
    return const_iterator(this->_M_impl._M_start);
  }

  /**
   *  Returns a read-only (constant) iterator that points one past
   *  the last element in the %vector.  Iteration is done in
   *  ordinary element order.
   */
  [[__nodiscard__]] _GLIBCXX20_CONSTEXPR const_iterator cend() const noexcept {
    return const_iterator(this->_M_impl._M_finish);
  }

  /**
   *  Returns a read-only (constant) reverse iterator that points
   *  to the last element in the %vector.  Iteration is done in
   *  reverse element order.
   */
  [[__nodiscard__]] _GLIBCXX20_CONSTEXPR const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator(end());
  }

  /**
   *  Returns a read-only (constant) reverse iterator that points
   *  to one before the first element in the %vector.  Iteration
   *  is done in reverse element order.
   */
  [[__nodiscard__]] _GLIBCXX20_CONSTEXPR const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator(begin());
  }
#endif

  /**  Returns the number of elements in the %vector.  */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR size_type size() const _GLIBCXX_NOEXCEPT {
    ptrdiff_t __dif = this->_M_impl._M_finish - this->_M_impl._M_start;
    if (__dif < 0) __builtin_unreachable();
    return size_type(__dif);
  }

  /**  Returns the size() of the largest possible %vector.  */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR size_type max_size() const _GLIBCXX_NOEXCEPT {
    return _Base::_S_max_size(_M_get_Tp_allocator());
  }

  /**
   *  Returns true if the %vector is empty.  (Thus begin() would
   *  equal end().)
   */
  _GLIBCXX_NODISCARD _GLIBCXX20_CONSTEXPR bool empty() const _GLIBCXX_NOEXCEPT { return begin() == end(); }

  _GLIBCXX20_CONSTEXPR
  void reserve(size_type __n);

protected:
  _GLIBCXX20_CONSTEXPR
  void _M_range_check(size_type __n) const {
    if (__n >= this->size())
      __throw_out_of_range_fmt(
        __N(
          "vector::_M_range_check: __n "
          "(which is %zu) >= this->size() "
          "(which is %zu)"
        ),
        __n, this->size()
      );
  }

public:
private:
  struct _Guard_alloc {
    pointer _M_storage;
    size_type _M_len;
    _Base& _M_vect;

    _GLIBCXX20_CONSTEXPR
    _Guard_alloc(pointer __s, size_type __l, _Base& __vect) : _M_storage(__s), _M_len(__l), _M_vect(__vect) {}

    _GLIBCXX20_CONSTEXPR
    ~_Guard_alloc() {
      if (_M_storage) _M_vect._M_deallocate(_M_storage, _M_len);
    }

    _GLIBCXX20_CONSTEXPR
    pointer _M_release() {
      pointer __res = _M_storage;
      _M_storage = pointer();
      return __res;
    }

  private:
    _Guard_alloc(const _Guard_alloc&);
  };

protected:
  /**
   *  Memory expansion handler.  Uses the member allocation function to
   *  obtain at least `n` objects worth of memory, copies `[first,last)`
   *  into it, reports what was actually allocated.
   */
  template<typename _ForwardIterator>
  _GLIBCXX20_CONSTEXPR _Alloc_result
  _M_allocate_and_copy(size_type __n, _ForwardIterator __first, _ForwardIterator __last) {
    _Alloc_result __r = this->_M_allocate_at_least(__n);
    _Guard_alloc __guard(__r.__ptr, __r.__count, *this);
    std::__uninitialized_copy_a(__first, __last, __guard._M_storage, _M_get_Tp_allocator());
    (void)__guard._M_release();
    return __r;
  }

  _GLIBCXX20_CONSTEXPR void _M_replace_storage(pointer __start, pointer __end, size_type __cap) {
    _GLIBCXX_ASAN_ANNOTATE_REINIT;
    _M_deallocate(this->_M_impl._M_start, this->_M_impl._M_end_of_storage - this->_M_impl._M_start);
    this->_M_impl._M_start = __start;
    this->_M_impl._M_finish = __end;
    this->_M_impl._M_end_of_storage = __start + __cap;
  }

  template<typename _ForwardIterator>
  _GLIBCXX20_CONSTEXPR void _M_replace_with(size_type __n, _ForwardIterator __first, _ForwardIterator __last) {
    _Alloc_result __r = _M_allocate_and_copy(__n, __first, __last);
    std::_Destroy(this->_M_impl._M_start, this->_M_impl._M_finish, _M_get_Tp_allocator());
    _M_replace_storage(__r.__ptr, __r.__ptr + __n, __r.__count);
  }

#if __cplusplus < 201103L

  template<typename _Integer>
  void _M_initialize_dispatch(_Integer __int_n, _Integer __value, __true_type) {
    const size_type __n = static_cast<size_type>(__int_n);

    pointer __start = _M_allocate(_S_check_init_len(__n, _M_get_Tp_allocator()));
    this->_M_impl._M_start = __start;
    this->_M_impl._M_end_of_storage = __start + __n;
    _M_fill_initialize(__n, __value);
  }

  template<typename _InputIterator>
  void _M_initialize_dispatch(_InputIterator __first, _InputIterator __last, __false_type) {
    _M_range_initialize(__first, __last, std::__iterator_category(__first));
  }
#endif

  template<typename _InputIterator>
  _GLIBCXX20_CONSTEXPR void
  _M_range_initialize(_InputIterator __first, _InputIterator __last, std::input_iterator_tag) {
    __try {
      for (; __first != __last; ++__first)
#if __cplusplus >= 201103L
        emplace_back(*__first);
#else
        push_back(*__first);
#endif
    }
    __catch(...) { __throw_exception_again; }
  }

  template<typename _ForwardIterator>
  _GLIBCXX20_CONSTEXPR void
  _M_range_initialize(_ForwardIterator __first, _ForwardIterator __last, std::forward_iterator_tag) {
    _M_range_initialize_n(__first, __last, std::distance(__first, __last));
  }

  template<typename _Iterator, typename _Sentinel>
  _GLIBCXX20_CONSTEXPR void _M_range_initialize_n(_Iterator __first, _Sentinel __last, size_type __n) {
    _Alloc_result __r = this->_M_allocate_at_least(_S_check_init_len(__n, _M_get_Tp_allocator()));
    pointer __start = __r.__ptr;
    this->_M_impl._M_start = this->_M_impl._M_finish = __start;
    this->_M_impl._M_end_of_storage = __start + __r.__count;
    this->_M_impl._M_finish =
      std::__uninitialized_copy_a(_GLIBCXX_MOVE(__first), __last, __start, _M_get_Tp_allocator());
  }

  _GLIBCXX20_CONSTEXPR
  void _M_fill_initialize(size_type __n, const value_type& __value) {
    this->_M_impl._M_finish =
      std::__uninitialized_fill_n_a(this->_M_impl._M_start, __n, __value, _M_get_Tp_allocator());
  }

#if __cplusplus >= 201103L

  _GLIBCXX20_CONSTEXPR
  void _M_default_initialize(size_type __n) {
    this->_M_impl._M_finish = std::__uninitialized_default_n_a(this->_M_impl._M_start, __n, _M_get_Tp_allocator());
  }
#endif

  template<typename _Integer>
  _GLIBCXX20_CONSTEXPR void _M_assign_dispatch(_Integer __n, _Integer __val, __true_type) {
    _M_fill_assign(__n, __val);
  }

  template<typename _InputIterator>
  _GLIBCXX20_CONSTEXPR void _M_assign_dispatch(_InputIterator __first, _InputIterator __last, __false_type) {
    _M_assign_aux(__first, __last, std::__iterator_category(__first));
  }

  template<typename _InputIterator>
  _GLIBCXX20_CONSTEXPR void _M_assign_aux(_InputIterator __first, _InputIterator __last, std::input_iterator_tag);

  template<typename _ForwardIterator>
  _GLIBCXX20_CONSTEXPR void _M_assign_aux(_ForwardIterator __first, _ForwardIterator __last, std::forward_iterator_tag);

  _GLIBCXX20_CONSTEXPR
  void _M_fill_assign(size_type __n, const value_type& __val);

  template<typename _Integer>
  _GLIBCXX20_CONSTEXPR void _M_insert_dispatch(iterator __pos, _Integer __n, _Integer __val, __true_type) {
    _M_fill_insert(__pos, __n, __val);
  }

  template<typename _InputIterator>
  _GLIBCXX20_CONSTEXPR void
  _M_insert_dispatch(iterator __pos, _InputIterator __first, _InputIterator __last, __false_type) {
    _M_range_insert(__pos, __first, __last, std::__iterator_category(__first));
  }

  template<typename _InputIterator>
  _GLIBCXX20_CONSTEXPR void
  _M_range_insert(iterator __pos, _InputIterator __first, _InputIterator __last, std::input_iterator_tag);

  template<typename _ForwardIterator>
  _GLIBCXX20_CONSTEXPR void
  _M_range_insert(iterator __pos, _ForwardIterator __first, _ForwardIterator __last, std::forward_iterator_tag);

  _GLIBCXX20_CONSTEXPR
  void _M_fill_insert(iterator __pos, size_type __n, const value_type& __x);

  _GLIBCXX20_CONSTEXPR
  void _M_fill_append(size_type __n, const value_type& __x);

#if __cplusplus >= 201103L

  _GLIBCXX20_CONSTEXPR
  void _M_default_append(size_type __n);

  _GLIBCXX20_CONSTEXPR
  bool _M_shrink_to_fit();
#endif

#if __cplusplus < 201103L

  void _M_insert_aux(iterator __position, const value_type& __x);

  void _M_realloc_insert(iterator __position, const value_type& __x);

  void _M_realloc_append(const value_type& __x);
#else

  struct _Temporary_value {
    template<typename... _Args>
    _GLIBCXX20_CONSTEXPR explicit _Temporary_value(vector* __vec, _Args&&... __args) : _M_this(__vec) {
      _Alloc_traits::construct(_M_this->_M_impl, _M_ptr(), std::forward<_Args>(__args)...);
    }

    _GLIBCXX20_CONSTEXPR
    ~_Temporary_value() { _Alloc_traits::destroy(_M_this->_M_impl, _M_ptr()); }

    _GLIBCXX20_CONSTEXPR value_type& _M_val() noexcept { return _M_storage._M_val; }

  private:
    _GLIBCXX20_CONSTEXPR _Tp* _M_ptr() noexcept { return std::__addressof(_M_storage._M_val); }

    union _Storage {
      constexpr _Storage() : _M_byte() {}
      _GLIBCXX20_CONSTEXPR ~_Storage() {}
      _Storage& operator=(const _Storage&) = delete;
      unsigned char _M_byte;
      _Tp _M_val;
    };

    vector* _M_this;
    _Storage _M_storage;
  };

  template<typename _Arg>
  _GLIBCXX20_CONSTEXPR void _M_insert_aux(iterator __position, _Arg&& __arg);

  template<typename... _Args>
  _GLIBCXX20_CONSTEXPR void _M_realloc_insert(iterator __position, _Args&&... __args);

  template<typename... _Args>
  _GLIBCXX20_CONSTEXPR void _M_realloc_append(_Args&&... __args);

  _GLIBCXX20_CONSTEXPR
  iterator _M_insert_rval(const_iterator __position, value_type&& __v);

  template<typename... _Args>
  _GLIBCXX20_CONSTEXPR iterator _M_emplace_aux(const_iterator __position, _Args&&... __args);

  _GLIBCXX20_CONSTEXPR
  iterator _M_emplace_aux(const_iterator __position, value_type&& __v) {
    return _M_insert_rval(__position, std::move(__v));
  }
#endif

  _GLIBCXX20_CONSTEXPR
  size_type _M_check_len(size_type __n, const char* __s) const {
    const size_type __room = max_size() - size();
    if (__room < __n) __throw_length_error(__N(__s));

    if (__n < size()) __n = size();
    if (__n > __room) __n = __room;
    return size() + __n;
  }

  static _GLIBCXX20_CONSTEXPR size_type _S_check_init_len(size_type __n, const allocator_type& __a) {
    if (__n > _Base::_S_max_size(_Tp_alloc_type(__a)))
      __throw_length_error(__N("cannot create std::vector larger than max_size()"));
    return __n;
  }

  _GLIBCXX20_CONSTEXPR
  void _M_erase_at_end(pointer __pos) _GLIBCXX_NOEXCEPT {
    if (size_type __n = this->_M_impl._M_finish - __pos) {
      std::_Destroy(__pos, this->_M_impl._M_finish, _M_get_Tp_allocator());
      this->_M_impl._M_finish = __pos;
      _GLIBCXX_ASAN_ANNOTATE_SHRINK(__n);
    }
  }

  _GLIBCXX20_CONSTEXPR
  iterator _M_erase(iterator __position);

  _GLIBCXX20_CONSTEXPR
  iterator _M_erase(iterator __first, iterator __last);

#if __cplusplus >= 201103L
private:
  _GLIBCXX20_CONSTEXPR
  void _M_move_assign(vector&& __x, true_type) noexcept {
    vector __tmp(get_allocator());
    this->_M_impl._M_swap_data(__x._M_impl);
    __tmp._M_impl._M_swap_data(__x._M_impl);
    std::__alloc_on_move(_M_get_Tp_allocator(), __x._M_get_Tp_allocator());
  }

  _GLIBCXX20_CONSTEXPR
  void _M_move_assign(vector&& __x, false_type) {
    if (__x._M_get_Tp_allocator() == this->_M_get_Tp_allocator()) _M_move_assign(std::move(__x), true_type());
    else {
      this->_M_assign_aux(
        std::make_move_iterator(__x.begin()), std::make_move_iterator(__x.end()), std::random_access_iterator_tag()
      );
      __x.clear();
    }
  }
#endif

  template<typename _Up>
  _GLIBCXX20_CONSTEXPR _Up* _M_data_ptr(_Up* __ptr) const _GLIBCXX_NOEXCEPT {
    return __ptr;
  }

#if __cplusplus >= 201103L
  template<typename _Ptr>
  _GLIBCXX20_CONSTEXPR typename std::pointer_traits<_Ptr>::element_type* _M_data_ptr(_Ptr __ptr) const {
    return empty() ? nullptr : std::__to_address(__ptr);
  }
#else
  template<typename _Ptr>
  value_type* _M_data_ptr(_Ptr __ptr) const {
    return empty() ? (value_type*)0 : __ptr.operator->();
  }
#endif
};

#if __cpp_deduction_guides >= 201606
template<
  typename _InputIterator, typename _ValT = typename iterator_traits<_InputIterator>::value_type,
  typename _Allocator = allocator<_ValT>, typename = _RequireInputIter<_InputIterator>,
  typename = _RequireAllocator<_Allocator>>
vector(_InputIterator, _InputIterator, _Allocator = _Allocator()) -> vector<_ValT, _Allocator>;

#if __glibcxx_containers_ranges
template<ranges::input_range _Rg, __allocator_like _Alloc = allocator<ranges::range_value_t<_Rg>>>
vector(from_range_t, _Rg&&, _Alloc = _Alloc()) -> vector<ranges::range_value_t<_Rg>, _Alloc>;
#endif
#endif

_GLIBCXX_END_NAMESPACE_CONTAINER
_GLIBCXX_END_NAMESPACE_VERSION
} // namespace std _GLIBCXX_VISIBILITY(default)

int main() {
  std::vector v1{64, '@'};
  std::vector v2{'@', 64};

  static_assert(std::same_as<decltype(v1), std::vector<char>>);
  static_assert(std::same_as<decltype(v2), std::vector<int>>);
}
