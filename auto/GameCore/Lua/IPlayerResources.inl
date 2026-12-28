#pragma once
#include "GameCore/Lua/IPlayerResources.hpp"
namespace GameCore::Lua {
inline const char * IPlayerResources::GetTypeName() { return "PlayerResources"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
