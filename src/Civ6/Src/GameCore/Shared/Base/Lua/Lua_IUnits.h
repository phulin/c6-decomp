#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class UnitContainer; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnits : public GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer> {
public:
    // XP2 declaration 0x2ce9460
    static const char * GetInstanceName();
    // XP2 declaration 0x2ce6850
    static GameCore::Map::UnitContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ce6870
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ce6910
    static int32 lAreUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce6980
    static int32 lAreUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce6a60
    static int32 lGetUnitCountInPlot(lua_State * L);
    // XP2 declaration 0x2ce6ad0
    static int32 lGetUnitCountInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce6bb0
    static int32 lGetUnitByIndexInPlot(lua_State * L);
    // XP2 declaration 0x2ce6ca0
    static int32 lGetUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce6e40
    static int32 lGetUnitsInPlotLayerID(lua_State * L);
    // XP2 declaration 0x2ce70f0
    static int32 lGetPlayerUnitsInPlot(lua_State * L);
    // XP2 declaration 0x2ce7260
    static int32 lGetPlayerUnitsInPlotLayerID(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IUnits::GetInstanceName() { return "Units"; }
}
