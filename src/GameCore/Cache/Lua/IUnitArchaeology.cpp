#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "Types/Vector.inl"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af690
const char * IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }

// Linux XP2 RVA 0x27afdd0
void IUnitArchaeology::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27afd60
void IUnitArchaeology::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitArchaeology.cpp",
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

// Linux XP2 RVA 0x27b0160
int32 IUnitArchaeology::lGetArtifactIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetArtifactIndex);
}

// Linux XP2 RVA 0x27b0170
int32 IUnitArchaeology::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetGreatWorkIndex);
}

// Linux XP2 RVA 0x27b0180
int32 IUnitArchaeology::lGetHomeCityID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeCityID);
}

// Linux XP2 RVA 0x27b0190
int32 IUnitArchaeology::lGetHomeBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeBuilding);
}

} // namespace GameCore::Cache::Lua
