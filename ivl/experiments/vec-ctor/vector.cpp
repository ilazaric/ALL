#include <vector>

int main()
{ 
  std::vector v1{64, '@'};
  std::vector v2{'@', 64};  

  static_assert(std::same_as<decltype(v1), std::vector<char>>);
  static_assert(std::same_as<decltype(v2), std::vector<int>>);
}
