#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class UnitContainer; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnits : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer> {
public:
    // XP2 declaration 0x27b4b70
    static void Register(lua_State * L);
    // XP2 declaration 0x27b5e10
    static const char * GetInstanceName();
    // XP2 declaration 0x27b4be0
    static GameCore::Cache::Map::UnitContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x27b4c00
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27b4d10
    static int32 lAreUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b4d80
    static int32 lAreUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b4e70
    static int32 lGetUnitCountInPlot(lua_State * L);
    // XP2 declaration 0x27b4ee0
    static int32 lGetUnitByIndexInPlot(lua_State * L);
    // XP2 declaration 0x27b4fd0
    static int32 lGetUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b5110
    static int32 lGetPlayerUnitsInPlot(lua_State * L);
    // XP2 declaration 0x27b5260
    static int32 lGetPlayerUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b54b0
    static int32 lGetUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b56e0
    static int32 lGetUnitsInPlotLayerIndex(lua_State * L);
    // XP2 declaration 0x27b5920
    static int32 lGetUnitCountInPlotLayerID(lua_State * L);
    // XP2 declaration 0x27b5a00
    static int32 lGetUnitCountInPlotLayerIndex(lua_State * L);
    // XP2 declaration 0x27b5b10
    static int32 lGetLayerCount(lua_State * L);
};

inline const char * IUnits::GetInstanceName() { return "Units"; }
}
