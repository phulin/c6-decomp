#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IMapCityPlots : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> {
public:
    // Linux XP2 RVA 0x27997b0
    static const char* GetTypeName() { return "CityPlots"; }
    // XP2 declaration 0x27997d0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2799840
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2799850
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2799970
    static int32_t lGetWorkingCity(lua_State * L);
    // XP2 declaration 0x27999f0
    static int32_t lGetWorkingCityID(lua_State * L);
    // XP2 declaration 0x2799a80
    static int32_t lGetPurchasedByCity(lua_State * L);
    // XP2 declaration 0x2799b00
    static int32_t lGetPurchasedByCityID(lua_State * L);
    // XP2 declaration 0x2799b90
    static int32_t lGetPurchasedPlots(lua_State * L);
    // XP2 declaration 0x2799ca0
    static int32_t lGetVisiblePurchasedPlots(lua_State * L);
public:
    // XP2 declaration 0x2799e20
    IMapCityPlots();
};

} // namespace GameCore::Cache::Lua
