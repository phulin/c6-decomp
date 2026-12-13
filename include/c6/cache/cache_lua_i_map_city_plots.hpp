#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IMapCityPlots
namespace GameCore::Cache::Lua {
class IMapCityPlots : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> {
public:
    // XP2 declaration 0x2799e20
    IMapCityPlots();
    // XP2 declaration 0x27997d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2799850
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2799840
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27997b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2799970
    static int32 lGetWorkingCity(lua_State * L);
    // XP2 declaration 0x27999f0
    static int32 lGetWorkingCityID(lua_State * L);
    // XP2 declaration 0x2799a80
    static int32 lGetPurchasedByCity(lua_State * L);
    // XP2 declaration 0x2799b00
    static int32 lGetPurchasedByCityID(lua_State * L);
    // XP2 declaration 0x2799b90
    static int32 lGetPurchasedPlots(lua_State * L);
    // XP2 declaration 0x2799ca0
    static int32 lGetVisiblePurchasedPlots(lua_State * L);
};
}
#endif // XP2 scaffold
