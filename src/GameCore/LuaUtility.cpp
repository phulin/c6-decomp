#include "GameCore/LuaUtility.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2ce7870
bool luaL_optbool(std::optional<bool> converted, bool fallback) {
    return converted.value_or(fallback);
}

} // namespace GameCore
