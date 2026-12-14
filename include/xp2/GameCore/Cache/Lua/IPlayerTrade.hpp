#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">> {
public:
    // XP2 declaration 0x279e960
    static const char * GetTypeName();
    // XP2 declaration 0x27a8f60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8fd0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8fe0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x27a90d0
    IPlayerTrade();
protected:
    // XP2 declaration 0x27a90f0
    // DWARF: static int32 lGetNumOutgoingRoutes(lua_State * L);
    static int32_t lGetNumOutgoingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9100
    // DWARF: static int32 lGetOutgoingRouteCapacity(lua_State * L);
    static int32_t lGetOutgoingRouteCapacity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9110
    // DWARF: static int32 lGetLandRangeRefuel(lua_State * L);
    static int32_t lGetLandRangeRefuel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9120
    // DWARF: static int32 lGetWaterRangeRefuel(lua_State * L);
    static int32_t lGetWaterRangeRefuel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9130
    // DWARF: static int32 lGetInternationalYieldModifier(lua_State * L);
    static int32_t lGetInternationalYieldModifier(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
