

i might need a `[[ends_lifetime]]` ?

```
template<typename T, typename Alloc>
struct unique_ptr_base {
  ~unique_ptr_base() = delete; // can't be implicitly destroyed, have to call some lifetime ender
  [[ends_lifetime]] void destroy(Alloc& alloc);
};
```
