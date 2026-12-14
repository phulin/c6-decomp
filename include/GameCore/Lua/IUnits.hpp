#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IUnits : public GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer> {
public:
    // XP2 declaration 0x2ce6850
    static GameCore::Map::UnitContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ce6870
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ce6910
    static int32_t lAreUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce6980
    static int32_t lAreUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce6a60
    static int32_t lGetUnitCountInPlot(lua_State * L);
    // XP2 declaration 0x2ce6ad0
    static int32_t lGetUnitCountInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce6bb0
    static int32_t lGetUnitByIndexInPlot(lua_State * L);
    // XP2 declaration 0x2ce6ca0
    static int32_t lGetUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce6e40
    static int32_t lGetUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce70f0
    static int32_t lGetPlayerUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce7260
    static int32_t lGetPlayerUnitsInPlotLayerID(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9460
    static const char* GetInstanceName() { return "Units"; }
};

} // namespace GameCore::Lua
