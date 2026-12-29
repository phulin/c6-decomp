#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitArchaeology.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IUnitArchaeology.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27afd60
void IUnitArchaeology::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnitArchaeology.cpp"),
            27, 51, 0) IUnitArchaeology());
    }
}

// Linux XP2 RVA 0x27afde0
void IUnitArchaeology::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
    hks_pushnamedcclosure(L, lGetArtifactIndex, 0, "lGetArtifactIndex", 0);
    lua_setfield(L, t, "GetArtifactIndex");
    hks_pushnamedcclosure(L, lGetGreatWorkIndex, 0, "lGetGreatWorkIndex", 0);
    lua_setfield(L, t, "GetGreatWorkIndex");
    hks_pushnamedcclosure(L, lGetHomeCityID, 0, "lGetHomeCityID", 0);
    lua_setfield(L, t, "GetHomeCityID");
    hks_pushnamedcclosure(L, lGetHomeBuilding, 0, "lGetHomeBuilding", 0);
    lua_setfield(L, t, "GetHomeBuilding");
}

// Linux XP2 RVA 0x27aff30
int32 IUnitArchaeology::lGetUnit(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27aff60
int32 IUnitArchaeology::lGetActivationHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const int range = luaL_optinteger(L, 2, -1);
    Unit::PlotList plots;
    unit->GetActivationPlots(plots, range);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0050
int32 IUnitArchaeology::lGetAreaHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    Unit::PlotList plots;
    unit->GetAreaHighlightPlots(plots);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
