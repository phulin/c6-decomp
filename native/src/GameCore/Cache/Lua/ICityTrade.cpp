#include "GameCore/Cache/Lua/ICityTrade.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773ea0
const char * ICityTrade::GetTypeName() { return "CacheCityTrade"; }

// Linux XP2 RVA 0x277f8a0
void ICityTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277f830
void ICityTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityTrade.cpp",
            27, 51, 0) ICityTrade());
    }
}

// Linux XP2 RVA 0x277f8b0
void ICityTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lHasActiveTradingPost, 0, "lHasActiveTradingPost", 0);
    lua_setfield(L, t, "HasActiveTradingPost");
    hks_pushnamedcclosure(L, lHasInactiveTradingPost, 0, "lHasInactiveTradingPost", 0);
    lua_setfield(L, t, "HasInactiveTradingPost");
    hks_pushnamedcclosure(L, lGetOutgoingRoutes, 0, "lGetOutgoingRoutes", 0);
    lua_setfield(L, t, "GetOutgoingRoutes");
    hks_pushnamedcclosure(L, lGetIncomingRoutes, 0, "lGetIncomingRoutes", 0);
    lua_setfield(L, t, "GetIncomingRoutes");
    hks_pushnamedcclosure(L, lHasTradeRouteFrom, 0, "lHasTradeRouteFrom", 0);
    lua_setfield(L, t, "HasTradeRouteFrom");
}

} // namespace GameCore::Cache::Lua
