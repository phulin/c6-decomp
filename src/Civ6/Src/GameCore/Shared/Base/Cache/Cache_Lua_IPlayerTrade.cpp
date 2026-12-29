#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a8f60
void IPlayerTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerTrade.cpp"),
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

// Linux XP2 RVA 0x27a9130
int32 IPlayerTrade::lGetInternationalYieldModifier(lua_State * L) {
    return BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(L, &GameCore::Cache::Player::Trade::GetInternationalYieldModifier);
}

// Linux XP2 RVA 0x27a8fd0
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
