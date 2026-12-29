#pragma once

#include <ivl/utility/enum>

namespace ivl::games::minesweeper {
enum class info_raw { UNKNOWN, BOMB, CLEAR };
// Represents deduced information.
using info = checked_enum<info_raw>;
} // namespace ivl::games::minesweeper
