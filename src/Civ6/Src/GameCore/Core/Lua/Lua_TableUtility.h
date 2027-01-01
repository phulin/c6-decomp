#pragma once

#include "CivTech/Libs/Lua/Lua_Types.h"

namespace GameCore::Lua::Utility {

// XP2 declaration 0x2ce8360
int GetNumberOrHash(::Lua::Table::Field& kField);

} // namespace GameCore::Lua::Utility
