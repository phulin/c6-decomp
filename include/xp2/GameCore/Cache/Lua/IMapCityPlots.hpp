#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IMapCityPlots : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots">> {
public:
    // XP2 declaration 0x27997b0
    static const char * GetTypeName();
    // XP2 declaration 0x27997d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799840
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799850
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2799970
    // DWARF: static int32 lGetWorkingCity(lua_State * L);
    static int32_t lGetWorkingCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27999f0
    // DWARF: static int32 lGetWorkingCityID(lua_State * L);
    static int32_t lGetWorkingCityID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799a80
    // DWARF: static int32 lGetPurchasedByCity(lua_State * L);
    static int32_t lGetPurchasedByCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799b00
    // DWARF: static int32 lGetPurchasedByCityID(lua_State * L);
    static int32_t lGetPurchasedByCityID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799b90
    // DWARF: static int32 lGetPurchasedPlots(lua_State * L);
    static int32_t lGetPurchasedPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2799ca0
    // DWARF: static int32 lGetVisiblePurchasedPlots(lua_State * L);
    static int32_t lGetVisiblePurchasedPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2799e20
    IMapCityPlots();
};

} // namespace xp2::GameCore::Cache::Lua
