#include "GameCore/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IMapPlotUnitList.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc4d50
const char * IMapPlotUnitList::GetTypeName() { return "PlotUnitList"; }

// Linux XP2 RVA 0x2cca480
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cca200
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lUnitsAux, 0, "lUnitsAux", 0);
    lua_setfield(L, t, "UnitsAux");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca290
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

} // namespace GameCore::Lua
