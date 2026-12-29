#include <ivl/format>
#include "utility"

// IVL execution_test('touch foobar; "$self" . | grep -v barfoo')
// IVL execution_test('touch foobar; "$self" . | grep foobar')
// IVL execution_test('mkdir top; touch top/entry; "$self" top | grep entry')

int ivl_main(const std::filesystem::path& dir) {
  ivl::fmt::println("{}", ivl::linux::directory_entries(dir));
  return 0;
}
