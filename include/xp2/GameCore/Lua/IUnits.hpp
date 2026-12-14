#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnits : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IUnits, GameCore::Map::UnitContainer">> {
public:
    // XP2 declaration 0x2ce6850
    // DWARF: static GameCore::Map::UnitContainer * GetInstance(lua_State *, int);
    static GameCore::Map::UnitContainer * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ce6870
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce6910
    // DWARF: static int32 lAreUnitsInPlot(lua_State * L);
    static int32_t lAreUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6980
    // DWARF: static int32 lAreUnitsInPlotLayerID(lua_State * L);
    static int32_t lAreUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6a60
    // DWARF: static int32 lGetUnitCountInPlot(lua_State * L);
    static int32_t lGetUnitCountInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6ad0
    // DWARF: static int32 lGetUnitCountInPlotLayerID(lua_State * L);
    static int32_t lGetUnitCountInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6bb0
    // DWARF: static int32 lGetUnitByIndexInPlot(lua_State * L);
    static int32_t lGetUnitByIndexInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6ca0
    // DWARF: static int32 lGetUnitsInPlot(lua_State * L);
    static int32_t lGetUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6e40
    // DWARF: static int32 lGetUnitsInPlotLayerID(lua_State * L);
    static int32_t lGetUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce70f0
    // DWARF: static int32 lGetPlayerUnitsInPlot(lua_State * L);
    static int32_t lGetPlayerUnitsInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce7260
    // DWARF: static int32 lGetPlayerUnitsInPlotLayerID(lua_State * L);
    static int32_t lGetPlayerUnitsInPlotLayerID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9460
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
