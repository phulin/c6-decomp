#pragma once

#include "Lua/Table.hpp"

namespace Lua {

// Linux XP2 RVA 0x2779560
inline Table::Table(lua_State* L, int iStackIndex) : m_kLuaVal(L, iStackIndex) {}

} // namespace Lua
