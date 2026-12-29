#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

namespace GameCore {

// XP2 declaration 0x2ce7870
bool luaL_optbool(lua_State * L, int idx, bool bdefault);

} // namespace GameCore
