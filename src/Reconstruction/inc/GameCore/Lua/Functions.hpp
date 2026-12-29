#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

namespace GameCore::Lua {

// XP2 declaration 0x2d482b0
bool CheckScopedInstanceType(lua_State * L, int index, const char * szType);
// XP2 declaration 0x2d48270
void PushScopedInstanceTypeName(lua_State * L, int index);

} // namespace GameCore::Lua
