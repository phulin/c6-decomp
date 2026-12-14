#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnits : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer">> {
public:
    // XP2 declaration 0x27b4b70
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4be0
    // DWARF: static GameCore::Cache::Map::UnitContainer * GetInstance(lua_State *, int);
    static GameCore::Cache::Map::UnitContainer * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27b4c00
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27b4d10
    // DWARF: static int32 lAreUnitsInPlot(lua_State * L);
    static int32_t lAreUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4d80
    // DWARF: static int32 lAreUnitsInPlotLayerID(lua_State * L);
    static int32_t lAreUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4e70
    // DWARF: static int32 lGetUnitCountInPlot(lua_State * L);
    static int32_t lGetUnitCountInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4ee0
    // DWARF: static int32 lGetUnitByIndexInPlot(lua_State * L);
    static int32_t lGetUnitByIndexInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4fd0
    // DWARF: static int32 lGetUnitsInPlot(lua_State * L);
    static int32_t lGetUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b5110
    // DWARF: static int32 lGetPlayerUnitsInPlot(lua_State * L);
    static int32_t lGetPlayerUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b5260
    // DWARF: static int32 lGetPlayerUnitsInPlotLayerID(lua_State * L);
    static int32_t lGetPlayerUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b54b0
    // DWARF: static int32 lGetUnitsInPlotLayerID(lua_State * L);
    static int32_t lGetUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b56e0
    // DWARF: static int32 lGetUnitsInPlotLayerIndex(lua_State * L);
    static int32_t lGetUnitsInPlotLayerIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b5920
    // DWARF: static int32 lGetUnitCountInPlotLayerID(lua_State * L);
    static int32_t lGetUnitCountInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b5a00
    // DWARF: static int32 lGetUnitCountInPlotLayerIndex(lua_State * L);
    static int32_t lGetUnitCountInPlotLayerIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b5b10
    // DWARF: static int32 lGetLayerCount(lua_State * L);
    static int32_t lGetLayerCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b5bc0
    IUnits();
    // XP2 declaration 0x27b5e10
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
