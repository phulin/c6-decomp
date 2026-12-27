#pragma once
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }
}
