#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnits : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer> {
public:
    // XP2 declaration 0x27b4b70
    static void Register(lua_State * L);
    // XP2 declaration 0x27b4be0
    static GameCore::Cache::Map::UnitContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x27b4c00
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27b4d10
    static int32_t lAreUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b4d80
    static int32_t lAreUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b4e70
    static int32_t lGetUnitCountInPlot(lua_State * L);
    // XP2 declaration 0x27b4ee0
    static int32_t lGetUnitByIndexInPlot(lua_State * L);
    // XP2 declaration 0x27b4fd0
    static int32_t lGetUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b5110
    static int32_t lGetPlayerUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b5260
    static int32_t lGetPlayerUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b54b0
    static int32_t lGetUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b56e0
    static int32_t lGetUnitsInPlotLayerIndex(lua_State * L);
    // XP2 declaration 0x27b5920
    static int32_t lGetUnitCountInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b5a00
    static int32_t lGetUnitCountInPlotLayerIndex(lua_State * L);
    // XP2 declaration 0x27b5b10
    static int32_t lGetLayerCount(lua_State * L);
public:
    // XP2 declaration 0x27b5bc0
    IUnits();
    // Linux XP2 RVA 0x27b5e10
    static const char* GetInstanceName() { return "Units"; }
};

} // namespace GameCore::Cache::Lua
