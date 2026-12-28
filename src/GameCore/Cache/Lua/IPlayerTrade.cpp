#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e960
const char * IPlayerTrade::GetTypeName() { return "CachePlayerTrade"; }

// Linux XP2 RVA 0x27a8fd0
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a8f60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.cpp",
            27, 51, 0) IPlayerTrade());
    }
}

// Linux XP2 RVA 0x27a8fe0
void IPlayerTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumOutgoingRoutes, 0, "lGetNumOutgoingRoutes", 0);
    lua_setfield(L, t, "GetNumOutgoingRoutes");
    hks_pushnamedcclosure(L, lGetOutgoingRouteCapacity, 0, "lGetOutgoingRouteCapacity", 0);
    lua_setfield(L, t, "GetOutgoingRouteCapacity");
    hks_pushnamedcclosure(L, lGetLandRangeRefuel, 0, "lGetLandRangeRefuel", 0);
    lua_setfield(L, t, "GetLandRangeRefuel");
    hks_pushnamedcclosure(L, lGetWaterRangeRefuel, 0, "lGetWaterRangeRefuel", 0);
    lua_setfield(L, t, "GetWaterRangeRefuel");
    hks_pushnamedcclosure(L, lGetInternationalYieldModifier, 0, "lGetInternationalYieldModifier", 0);
    lua_setfield(L, t, "GetInternationalYieldModifier");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9110
int32 IPlayerTrade::lGetLandRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetLandRangeRefuel);
}

// Linux XP2 RVA 0x27a90f0
int32 IPlayerTrade::lGetNumOutgoingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetNumOutgoingRoutes);
}

// Linux XP2 RVA 0x27a9100
int32 IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity);
}

// Linux XP2 RVA 0x27a9120
int32 IPlayerTrade::lGetWaterRangeRefuel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::GetWaterRangeRefuel);
}

} // namespace GameCore::Cache::Lua
