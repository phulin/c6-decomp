#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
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
