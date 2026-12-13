#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapPlotUnitList
namespace GameCore::Lua {
class IMapPlotUnitList : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    // XP2 declaration 0x2cca200
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cca480
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cc4d50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cca290
    static int32 lUnits(lua_State * L);
    // XP2 declaration 0x2cca2e0
    static int32 lUnitsAux(lua_State * L);
    // XP2 declaration 0x2cca450
    static int32 lGetCount(lua_State * L);
};
}
#endif // XP2 scaffold
