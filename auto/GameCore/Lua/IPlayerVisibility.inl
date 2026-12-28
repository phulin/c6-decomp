#pragma once
#include "GameCore/Lua/IPlayerVisibility.hpp"
namespace GameCore::Lua {
inline const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
