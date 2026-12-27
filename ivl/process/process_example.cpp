#include <ivl/process>

// IVL execution_test('"$self" && [ -f evidence ]')

int main() {
  ivl::process_config cfg;
  cfg.pathname = "/bin/touch";
  cfg.argv     = {"/bin/touch", "evidence"};
  auto proc    = cfg.clone_and_exec();
}
