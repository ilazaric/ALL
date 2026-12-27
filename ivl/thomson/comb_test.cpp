#include <ivl/logger>
#include "comb"
#include <map>
#include <meta>
#include <ivl/format>

void gen_combs_r(
  size_t n, size_t m, size_t idx, std::vector<size_t>& curr,
  std::vector<std::vector<size_t>>& ret
) {
  if (idx == m) {
    ret.push_back(curr);
    return;
  }
  for (size_t i = idx ? curr[idx - 1] : 0; i <= n; ++i) {
    curr[idx] = i;
    gen_combs_r(n, m, idx + 1, curr, ret);
  }
}

std::vector<std::vector<size_t>> gen_combs(size_t n, size_t m) {
  std::vector<std::vector<size_t>> ret;
  std::vector<size_t> curr(m, 0);
  gen_combs_r(n, m, 0, curr, ret);
  return ret;
}

size_t comb_count_stupid(size_t n, size_t m) { return gen_combs(n, m).size(); }

size_t concat(size_t n, size_t m1, size_t enc1, size_t m2, size_t enc2) {
  contract_assert(enc1 < comb_count_smart(n, m1));
  contract_assert(enc2 < comb_count_smart(n, m2));
  auto dec = decode_first(n, m1, enc1);
  dec.insert_range(dec.end(), decode_first(n, m2, enc2));
  return encode_weird2(n, m1 + m2, dec);
}

size_t generic_concat(size_t n, size_t enc1, size_t enc2) {
  auto dec = generic_decode_weird5(n, enc1);
  dec.insert_range(dec.end(), generic_decode_weird5(n, enc2));
  return generic_encode_weird5(n, dec);
}

int ivl_main() {
  contract_assert(choose(4, 2) == 6);
  contract_assert(choose(6, 2) == 15);
  contract_assert(choose(6, 3) == 20);
  for (size_t n = 0; n <= 4; ++n)
    for (size_t m = 0; m <= 6; ++m) contract_assert(comb_count_stupid(n, m) == comb_count_smart(n, m));

  {
    size_t n = 5;
    size_t m = 8;
    auto combs = gen_combs(n, m);
    LOG(combs.size());
    template for (constexpr auto refl : define_static_array(members_of(^^::, std::meta::access_context::unchecked()))) {
      if constexpr (has_identifier(refl) && identifier_of(refl).starts_with("encode_")) {
        std::cerr << "validating " << identifier_of(refl) << " ...\n";
        for (size_t i = 0; i < combs.size(); ++i) {
          0; // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=125904
          contract_assert(i == [:refl:](n, m, combs[i]));
        }
      }
      if constexpr (has_identifier(refl) && identifier_of(refl).starts_with("decode_")) {
        std::cerr << "validating " << identifier_of(refl) << " ...\n";
        for (size_t i = 0; i < combs.size(); ++i) {
          0; // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=125904
          contract_assert(combs[i] == [:refl:](n, m, i));
        }
      }
    }
    std::cerr << "validating generic_encode_weird5 ...\n";
    for (size_t i = 0; i < combs.size(); ++i) {
      0; // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=125904
      contract_assert(i == generic_encode_weird5(n, combs[i]));
    }
    std::cerr << "validating generic_decode_weird5 ...\n";
    for (size_t i = 0; i < combs.size(); ++i) {
      0; // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=125904
      auto vec = combs[i];
      while (!vec.empty() && vec.front() == 0) vec.erase(vec.begin());
      // LOG(i);
      // LOG(ivl::fmt::format("{}", combs[i]));
      // LOG(ivl::fmt::format("{}", vec));
      // LOG(ivl::fmt::format("{}", generic_decode_weird5(n, i)));
      contract_assert(vec == generic_decode_weird5(n, i));
    }
    std::cerr << "validating count ...\n";
    for (size_t i = 0; i < combs.size(); ++i) {
      for (size_t d = 1; d <= n; ++d) {
        0; // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=125904
        contract_assert(count(n, i, d) == std::ranges::count(combs[i], d));
      }
    }
  }

  if (1) {
    size_t n = 4;
    size_t m1 = 3;
    size_t m2 = 4;
    LOG(n, m1, comb_count_smart(n, m1));
    LOG(n, m2, comb_count_smart(n, m2));
    LOG(n, m1 + m2, comb_count_smart(n, m1 + m2));
    std::string sep;
    ivl::fmt::print(" \\ ");
    sep += "---";
    for (size_t e1 = 0; e1 < comb_count_smart(n, m1); ++e1) {
      ivl::fmt::print(" | {: ^3}", e1);
      sep += "-+----";
    }
    ivl::fmt::println("");
    for (size_t e2 = 0; e2 < comb_count_smart(n, m2); ++e2) {
      ivl::fmt::println("{}", sep);
      ivl::fmt::print("{: ^3}", e2);
      for (size_t e1 = 0; e1 < comb_count_smart(n, m1); ++e1) {
        ivl::fmt::print(" | {: ^3}", concat(n, m1, e1, m2, e2));
        contract_assert(concat(n, m1, e1, m2, e2) == generic_concat(n, e1, e2));
      }
      ivl::fmt::println("");
    }
  }

  if (1) {
    size_t n = 5;
    size_t m1 = 8;
    size_t m2 = 8;
    LOG(n, m1, comb_count_smart(n, m1));
    LOG(n, m2, comb_count_smart(n, m2));
    LOG(n, m1 + m2, comb_count_smart(n, m1 + m2));
    std::map<size_t, size_t> counts;
    for (size_t e2 = 0; e2 < comb_count_smart(n, m2); ++e2) {
      for (size_t e1 = 0; e1 < comb_count_smart(n, m1); ++e1) {
        if (e1) ++counts[concat(n, m1, e1, m2, e2) - concat(n, m1, e1 - 1, m2, e2)];
        if (e2) ++counts[concat(n, m1, e1, m2, e2) - concat(n, m1, e1, m2, e2 - 1)];
        contract_assert(concat(n, m1, e1, m2, e2) == generic_concat(n, e1, e2));
      }
    }
    // for (auto&& [k, v] : counts) LOG(k, v);
  }

  {
    size_t n = 4;
    size_t m1 = 3;
    size_t m2 = 4;
    LOG(n, m1, comb_count_smart(n, m1));
    LOG(n, m2, comb_count_smart(n, m2));
    LOG(n, m1 + m2, comb_count_smart(n, m1 + m2));
    std::string nines;
    for (size_t e2 = 0; e2 < comb_count_smart(n, m2); ++e2) {
      for (size_t e1 = 0; e1 < comb_count_smart(n, m1); ++e1) {
        if (e1) {
          size_t delta = concat(n, m1, e1, m2, e2) - concat(n, m1, e1 - 1, m2, e2);
          if (delta == 9)
            ivl::fmt::format_to(
              std::back_inserter(nines), "{}+{}:{} -- {}+{}:{}\n", e1, e2, concat(n, m1, e1, m2, e2), e1 - 1, e2,
              concat(n, m1, e1 - 1, m2, e2)
            );
        }
        if (e2) {
          size_t delta = concat(n, m1, e1, m2, e2) - concat(n, m1, e1, m2, e2 - 1);
          if (delta == 9)
            ivl::fmt::format_to(
              std::back_inserter(nines), "{}+{}:{} -- {}+{}:{}\n", e1, e2, concat(n, m1, e1, m2, e2), e1, e2 - 1,
              concat(n, m1, e1, m2, e2 - 1)
            );
        }
      }
    }
    ivl::fmt::println("nines:\n{}", nines);
  }

  if (0) {
    size_t n = 4;
    size_t m1 = 3;
    size_t m2 = 4;
    LOG(n, m1, comb_count_smart(n, m1));
    LOG(n, m2, comb_count_smart(n, m2));
    LOG(n, m1 + m2, comb_count_smart(n, m1 + m2));
    size_t e1 = 1;
    LOG(e1);
    ivl::fmt::println("e2  | mix | delta");
    size_t last = e1;
    std::map<size_t, size_t> counts;
    for (size_t e2 = 0; e2 < comb_count_smart(n, m2); ++e2) {
      size_t curr = concat(n, m1, e1, m2, e2);
      ivl::fmt::println("{: ^3} | {: ^3} | {: ^3}", e2, curr, curr - last);
      if (e2) ++counts[curr - last];
      last = curr;
    }
    for (auto&& [k, v] : counts) LOG(k, v);
  }

  if (1) {
    size_t n = 4;
    size_t m1 = 3;
    size_t m2 = 4;
    LOG(n, m1, comb_count_smart(n, m1));
    LOG(n, m2, comb_count_smart(n, m2));
    LOG(n, m1 + m2, comb_count_smart(n, m1 + m2));
    size_t e1 = 2;
    LOG(e1);
    ivl::fmt::println("e2  | mix | delta");
    for (size_t e2 = 0; e2 < comb_count_smart(n, m2); ++e2) {
      size_t curr = concat(n, m1, e1, m2, e2);
      ivl::fmt::println("{: ^3} | {: ^3} | {: ^3}", e2, curr, curr - e2);
    }
  }

  {
    size_t n = 4;
    size_t m = 6;
    state s{n};
    auto combs = gen_combs(n, m);
    for (auto&& el : combs) {
      0;
      size_t e = generic_encode_weird5(n, el);
      contract_assert(s.width(e) == generic_decode_weird5(n, e).size());
    }
  }

  return 0;
}
