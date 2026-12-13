#pragma once

#include <optional>

namespace GameCore {
// Linux XP2 RVA 0x2ce7870
inline bool luaL_optbool(std::optional<bool> converted, bool fallback) {
    return converted.value_or(fallback);
}
}
