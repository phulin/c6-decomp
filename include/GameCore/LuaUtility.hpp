#pragma once

#include <optional>

namespace GameCore {
bool luaL_optbool(std::optional<bool> converted, bool fallback);
}
