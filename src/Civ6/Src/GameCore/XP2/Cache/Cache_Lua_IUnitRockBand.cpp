#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IUnitRockBand.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b43c0
void IUnitRockBand::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetRockBandLevel, 0, "lGetRockBandLevel", 0);
    lua_setfield(L, t, "GetRockBandLevel");
    hks_pushnamedcclosure(L, lIsMaxLevel, 0, "lIsMaxLevel", 0);
    lua_setfield(L, t, "IsMaxLevel");
    hks_pushnamedcclosure(L, lIsMaxPromotions, 0, "lIsMaxPromotions", 0);
    lua_setfield(L, t, "IsMaxPromotions");
    hks_pushnamedcclosure(L, lGetAlbumSales, 0, "lGetAlbumSales", 0);
    lua_setfield(L, t, "GetAlbumSales");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
}

// Linux XP2 RVA 0x27b4500
int32 IUnitRockBand::lGetUnit(lua_State * L) {
    GameCore::Cache::Lua::IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27b4530
int32 IUnitRockBand::lGetActivationHighlightPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = luaL_optinteger(L, 2, -1);
    GameCore::Cache::Unit::PlotList plots;
    instance->GetActivationPlots(plots, value);
    if (plots.size() > 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b4620
int32 IUnitRockBand::lGetAreaHighlightPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Unit::PlotList plots;
    instance->GetAreaHighlightPlots(plots);
    if (plots.size() > 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b4710
void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
