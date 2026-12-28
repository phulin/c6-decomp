#pragma once
#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerTrade::GetTypeName() { return "CachePlayerTrade"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetLandRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetLandRangeRefuel);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetNumOutgoingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetNumOutgoingRoutes);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTrade::lGetWaterRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetWaterRangeRefuel);
}
}
