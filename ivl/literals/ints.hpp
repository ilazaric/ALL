#pragma once

#include <cstddef>
#include <cstdint>

namespace ivl::literals::ints_exact {

  constexpr uint32_t operator""_u32(unsigned long long int arg) { return static_cast<uint32_t>(arg); }

  constexpr int32_t operator""_i32(unsigned long long int arg) { return static_cast<int32_t>(arg); }

  constexpr uint64_t operator""_u64(unsigned long long int arg) { return static_cast<uint64_t>(arg); }

  constexpr int64_t operator""_i64(unsigned long long int arg) { return static_cast<int64_t>(arg); }

} // namespace ivl::literals::ints_exact
