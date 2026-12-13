#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IMapPlotUnitList
namespace GameCore::Cache::Lua {
class IMapPlotUnitList : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    // XP2 declaration 0x279a230
    IMapPlotUnitList();
    // XP2 declaration 0x2799f50
    static void Register(lua_State * L);
    // XP2 declaration 0x2799fd0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2799fc0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27997c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x279a040
    static int32 lUnits(lua_State * L);
    // XP2 declaration 0x279a0c0
    static int32 lUnitsAux(lua_State * L);
    // XP2 declaration 0x279a090
    static int32 lGetCount(lua_State * L);
};
}
#endif // XP2 scaffold
