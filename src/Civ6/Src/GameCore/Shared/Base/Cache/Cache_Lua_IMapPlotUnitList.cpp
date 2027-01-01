#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799f50
void IMapPlotUnitList::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IMapPlotUnitList.cpp)", "Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.cpp"),
            31, 51, 0) IMapPlotUnitList());
    }
}

// Linux XP2 RVA 0x2799fd0
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

// Linux XP2 RVA 0x279a040
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Cache::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x279a090
int32 IMapPlotUnitList::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->size());
    return 1;
}

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279a0c0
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
            const Player::Instance& kPlayer = Context::GetPlayer(kEntry.GetOwner());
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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799fc0
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
