#pragma once
#include "GameCore/Lua/IPlayerWMDs.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }
}
namespace GameCore::Lua {
inline void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
