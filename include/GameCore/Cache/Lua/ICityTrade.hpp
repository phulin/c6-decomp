#pragma once

#include "xp2/types.hpp"

#include "c6/fixed_point.hpp"
#include <EASTL/vector.h>
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade> {
public:
    // Linux XP2 RVA 0x2773ea0
    static const char* GetTypeName() { return "CacheCityTrade"; }
    // XP2 declaration 0x277f830
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x277f8a0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x277f8b0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277f9d0
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x277fa00
    static int32_t lGetOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x277fa70
    static int32_t lGetIncomingRoutes(lua_State * L);
    // XP2 declaration 0x277fae0
    static int32_t lHasTradeRouteFrom(lua_State * L);
    // XP2 declaration 0x277fbc0
    // DWARF: static int32 lRoutesHelper(lua_State * L, const GameCore::Cache::City::Trade::RoutesVector & routes);
    static int32_t lRoutesHelper(lua_State * L, const xp2::Type<"GameCore::Cache::City::Trade::RoutesVector"> & routes);
    // XP2 declaration 0x277fd90
    // DWARF: static int32 lRouteYieldsHelper(lua_State * L, const eastl::vector<FixedPointT<8>, eastl::allocator> & yields);
    static int32_t lRouteYieldsHelper(lua_State * L, const eastl::vector<c6::FixedPointT<8>> & yields);
public:
    // XP2 declaration 0x277fe70
    ICityTrade();
protected:
    // XP2 declaration 0x277fe90
    static int32_t lHasActiveTradingPost(lua_State * L);
    // XP2 declaration 0x277fea0
    static int32_t lHasInactiveTradingPost(lua_State * L);
};

} // namespace GameCore::Cache::Lua
