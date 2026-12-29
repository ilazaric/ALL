#include <ivl/logger>
#include "fileview"

// IVL execution_test('echo -n 123 > data; "$self" |& grep "=150"')

int main() {
  ivl::fs::FileView fv("data");
  int64_t sum = 0;
  for (auto b : fv.get_remaining()) sum += (char)b;
  LOG(sum);
}
