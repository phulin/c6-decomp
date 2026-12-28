#pragma once
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }
}
#include "GameCore/Player/Trade.hpp"
namespace GameCore::Lua {
inline int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Trade::GetOutgoingRouteCapacity);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTrade::lCountOutgoingRoutes(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CountOutgoingRoutes);
}
}
