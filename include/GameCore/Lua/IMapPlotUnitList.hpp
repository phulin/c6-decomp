#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapPlotUnitList : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
public:
    // Linux XP2 RVA 0x2cc4d50
    static const char* GetTypeName() { return "PlotUnitList"; }
    // XP2 declaration 0x2cca200
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cca290
    static int32_t lUnits(lua_State * L);
    // XP2 declaration 0x2cca2e0
    static int32_t lUnitsAux(lua_State * L);
    // XP2 declaration 0x2cca450
    static int32_t lGetCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2cca480
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
