#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerResources.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayerResources : public GameCore::Cache::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2813ad0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813b40
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2813cc0
    // DWARF: static int32 lGetReservedResourceAmount(lua_State * L);
    static int32_t lGetReservedResourceAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813d20
    // DWARF: static int32 lIsResourceBanned(lua_State * L);
    static int32_t lIsResourceBanned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813d80
    // DWARF: static int32 lGetResourceAccumulationPerTurn(lua_State * L);
    static int32_t lGetResourceAccumulationPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813de0
    // DWARF: static int32 lGetResourceImportPerTurn(lua_State * L);
    static int32_t lGetResourceImportPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813e40
    // DWARF: static int32 lGetBonusResourcePerTurn(lua_State * L);
    static int32_t lGetBonusResourcePerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813ea0
    // DWARF: static int32 lGetUnitResourceDemandPerTurn(lua_State * L);
    static int32_t lGetUnitResourceDemandPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813f00
    // DWARF: static int32 lGetPowerResourceDemandPerTurn(lua_State * L);
    static int32_t lGetPowerResourceDemandPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813f60
    // DWARF: static int32 lGetResourceStockpileCap(lua_State * L);
    static int32_t lGetResourceStockpileCap(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2813fc0
    IPlayerResources();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
