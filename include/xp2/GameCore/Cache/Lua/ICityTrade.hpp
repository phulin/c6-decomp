#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityTrade : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade">> {
public:
    // XP2 declaration 0x2773ea0
    static const char * GetTypeName();
    // XP2 declaration 0x277f830
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f8a0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f8b0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277f9d0
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277fa00
    // DWARF: static int32 lGetOutgoingRoutes(lua_State * L);
    static int32_t lGetOutgoingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277fa70
    // DWARF: static int32 lGetIncomingRoutes(lua_State * L);
    static int32_t lGetIncomingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277fae0
    // DWARF: static int32 lHasTradeRouteFrom(lua_State * L);
    static int32_t lHasTradeRouteFrom(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277fbc0
    // DWARF: static int32 lRoutesHelper(lua_State * L, const GameCore::Cache::City::Trade::RoutesVector & routes);
    static int32_t lRoutesHelper(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::Cache::City::Trade::RoutesVector"> & routes);
    // XP2 declaration 0x277fd90
    // DWARF: static int32 lRouteYieldsHelper(lua_State * L, const eastl::vector<FixedPointT<8>, eastl::allocator> & yields);
    static int32_t lRouteYieldsHelper(xp2::Type<"lua_State"> * L, const xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> & yields);
public:
    // XP2 declaration 0x277fe70
    ICityTrade();
protected:
    // XP2 declaration 0x277fe90
    // DWARF: static int32 lHasActiveTradingPost(lua_State * L);
    static int32_t lHasActiveTradingPost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277fea0
    // DWARF: static int32 lHasInactiveTradingPost(lua_State * L);
    static int32_t lHasInactiveTradingPost(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
