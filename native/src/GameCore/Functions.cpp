#include "GameCore/Functions.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2ce7870
bool luaL_optbool(lua_State* L, int index, bool defaultValue) {
    if (lua_type(L, index) <= 0) return defaultValue;
    return lua_toboolean(L, index);
}

} // namespace GameCore
