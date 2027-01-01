#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlotUnitList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca200
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lUnitsAux, 0, "lUnitsAux", 0);
    lua_setfield(L, t, "UnitsAux");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

// Linux XP2 RVA 0x2cca290
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2cca450
int32 IMapPlotUnitList::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->size());
    return 1;
}

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca2e0
int32 IMapPlotUnitList::lUnitsAux(lua_State* L) {
    const GameCore::Map::ComponentIDFixedVector* pkList = GetInstance(L, 1, true);
    Unit::Instance* pkUnit = nullptr;

    int i = -1;
    lua_pushvalue(L, -10003);
    int t = lua_gettop(L);

    lua_rawgeti(L, t, 1);
    if (!lua_isnil(L, -1)) {
        i = lua_tointeger(L, -1);
    }
    lua_pop(L, 1);

    if (i == -1) {
        if (pkList->size() > 0) {
            i = 0;
        }
    }

    while (static_cast<uint>(i) < pkList->size()) {
        const GameCore::Player::ComponentID& kEntry = pkList->at(i);
        if (kEntry.IsValid()) {
            Player::Instance& kPlayer = Context::Globals::GetPlayer(kEntry.GetOwner());
            pkUnit = kPlayer.GetUnits().Find(kEntry.GetID());
        }
        ++i;
        if (pkUnit) break;
    }

    lua_pushinteger(L, i);
    lua_rawseti(L, t, 1);

    if (pkUnit) {
        IUnit::Push(L, pkUnit);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca480
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
