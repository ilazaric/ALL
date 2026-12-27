#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>
#include <span>

#include "choose"

size_t encode_stupid(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = 0;
  size_t last = 0;
  for (size_t i = 0; i < m; ++i) {
    for (size_t j = last; j < data[i]; ++j) ret += choose(m - i - 1 + n - j, m - i - 1);
    last = data[i];
  }
  return ret;
}

size_t encode_smart(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = 0;
  size_t last = 0;
  for (size_t i = 0; i < m; ++i) {
    ret += choose(m - i + n - last, m - i);
    ret -= choose(m - i + n - data[i], m - i);
    last = data[i];
  }
  return ret;
}

size_t encode_smart2(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = 0;
  ret += choose(m + n, m);
  for (size_t i = 1; i < m; ++i) {
    ret += choose(m - i + n - data[i - 1], m - i);
  }
  for (size_t i = 0; i < m; ++i) {
    ret -= choose(m - i + n - data[i], m - i);
  }
  return ret;
}

size_t encode_smart3(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = choose(m + n, m) - choose(m + n - data[0], m);
  for (size_t i = 0; i + 1 < m; ++i) {
    ret += choose(m - i - 1 + n - data[i], m - i - 1);
  }
  for (size_t i = 1; i < m; ++i) {
    ret -= choose(m - i + n - data[i], m - i);
  }
  return ret;
}

size_t encode_smart4(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = choose(m + n, m);
  for (size_t i = 0; i < m; ++i) {
    ret += choose(m - i - 1 + n - data[i], m - i - 1);
  }
  ret -= choose(m - (m - 1) - 1 + n - data[m - 1], m - (m - 1) - 1);
  for (size_t i = 0; i < m; ++i) {
    ret -= choose(m - i + n - data[i], m - i);
  }
  return ret;
}

size_t encode_smart5(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = choose(m + n, m);
  ret -= choose(n - data[m - 1], 0);
  for (size_t i = 0; i < m; ++i) {
    ret += choose(m - i - 1 + n - data[i], m - i - 1);
    ret -= choose(m - i + n - data[i], m - i);
  }
  return ret;
}

size_t encode_smart6(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  size_t ret = choose(m + n, m) - 1;
  for (size_t i = 0; i < m; ++i) {
    ret -= choose(m - i + n - data[i] - 1, m - i);
  }
  return ret;
}

size_t comb_count_smart(size_t n, size_t m) { return m == (size_t)-1 ? 0 : choose(n + m, n); }

size_t encode_weird(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[el];
  for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i <= n; ++i) {
    if (counts[i] == m) break;
    ret += comb_count_smart(n - i, m - counts[i] - 1);
  }
  return ret;
}

size_t encode_weird2(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[el];
  for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i < n; ++i) {
    ret += choose(n - i + m - 1 - counts[i], n - i);
  }
  return ret;
}

size_t encode_weird3(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[el];
  for (size_t i = n; i; --i) counts[i - 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i < n; ++i) {
    ret += choose(n - i - 1 + counts[i + 1], n - i);
  }
  return ret;
}

size_t encode_weird4(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[n - el];
  for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i < n; ++i) {
    ret += choose(n - i - 1 + counts[n - i - 1], n - i);
  }
  return ret;
}

size_t encode_weird5(size_t n, size_t m, std::vector<size_t> data) {
  contract_assert(data.size() == m);
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[n - el];
  for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i < n; ++i) {
    ret += choose(i + counts[i], i + 1);
  }
  return ret;
}

std::vector<size_t> decode_first(size_t n, size_t m, size_t enc) {
  contract_assert(enc < comb_count_smart(n, m));
  size_t last = 0;
  std::vector<size_t> ret(m);
  for (size_t i = 0; i < m; ++i) {
    while (last < n) {
      auto foo = comb_count_smart(n - last, m - i - 1);
      if (enc < foo) break;
      enc -= foo;
      ++last;
    }
    ret[i] = last;
  }
  return ret;
}

size_t generic_encode_weird5(size_t n, std::vector<size_t> data) {
  std::ranges::sort(data);
  contract_assert(data.empty() || data.back() <= n);
  std::vector<size_t> counts(n + 1, 0);
  for (auto el : data) ++counts[n - el];
  for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
  size_t ret = 0;
  for (size_t i = 0; i < n; ++i) {
    ret += choose(i + counts[i], i + 1);
  }
  return ret;
}

std::vector<size_t> generic_decode_weird5(size_t n, size_t enc) {
  contract_assert(n != 0);
  std::vector<size_t> counts(n + 1, 0);
  std::vector<size_t> ret;
  for (size_t i = n - 1; i + 1; --i) {
    while (enc >= choose(i + 1 + counts[i], i + 1)) ++counts[i];
    enc -= choose(i + counts[i], i + 1);
    // for (size_t j = counts[i + 1]; j < counts[i]; ++j) ret.push_back(n - i);
    // LOG(i, counts[i]);
  }
  for (size_t i = n - 1; i + 1; --i) {
    size_t cnt = counts[i] - (i ? counts[i - 1] : 0);
    for (size_t j = 0; j < cnt; ++j) ret.push_back(n - i);
  }
  contract_assert(enc == 0);
  return ret;
}

size_t width(size_t n, size_t x) {
  size_t m = 0;
  while (choose(n + m, n) <= x) ++m;
  return m;
}

size_t count(size_t n, size_t enc, size_t digit) {
  contract_assert(digit <= n);
  contract_assert(digit != 0);
  size_t bigw = 0;
  while (digit) {
    bigw = width(n, enc);
    enc -= comb_count_smart(n, bigw - 1);
    --n;
    --digit;
  }
  return bigw - width(n, enc);
}

struct state {
  size_t n;

  size_t width(size_t x) const {
    size_t m = 0;
    while (choose(n + m, n) <= x) ++m;
    return m;
  }

  size_t encode(std::span<const size_t> dec) const {
    std::vector<size_t> counts(n + 1, 0);
    for (auto el : dec) {
      contract_assert(el <= n);
      ++counts[n - el];
    }
    for (size_t i = 0; i < n; ++i) counts[i + 1] += counts[i];
    size_t ret = 0;
    for (size_t i = 0; i < n; ++i) {
      ret += choose(i + counts[i], i + 1);
    }
    return ret;
  }

  std::vector<size_t> decode(size_t enc) const {
    contract_assert(n != 0);
    std::vector<size_t> counts(n + 1, 0);
    std::vector<size_t> ret;
    for (size_t i = n - 1; i + 1; --i) {
      while (enc >= choose(i + 1 + counts[i], i + 1)) ++counts[i];
      enc -= choose(i + counts[i], i + 1);
      // for (size_t j = counts[i + 1]; j < counts[i]; ++j) ret.push_back(n - i);
      // LOG(i, counts[i]);
    }
    for (size_t i = n - 1; i + 1; --i) {
      size_t cnt = counts[i] - (i ? counts[i - 1] : 0);
      for (size_t j = 0; j < cnt; ++j) ret.push_back(n - i);
    }
    contract_assert(enc == 0);
    return ret;
  }
};
