#include "GameCore/Cache/Lua/ICityReligion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e90
const char * ICityReligion::GetTypeName() { return "CacheCityReligion"; }

// Linux XP2 RVA 0x277efd0
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277ef60
void ICityReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityReligion.cpp",
            27, 51, 0) ICityReligion());
    }
}

// Linux XP2 RVA 0x277efe0
void ICityReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetMajorityReligion, 0, "lGetMajorityReligion", 0);
    lua_setfield(L, t, "GetMajorityReligion");
    hks_pushnamedcclosure(L, lGetActivePantheon, 0, "lGetActivePantheon", 0);
    lua_setfield(L, t, "GetActivePantheon");
    hks_pushnamedcclosure(L, lGetReligionsInCity, 0, "lGetReligionsInCity", 0);
    lua_setfield(L, t, "GetReligionsInCity");
    hks_pushnamedcclosure(L, lGetReligiousPressureSources, 0, "lGetReligiousPressureSources", 0);
    lua_setfield(L, t, "GetReligiousPressureSources");
    hks_pushnamedcclosure(L, lGetPressureFromCity, 0, "lGetPressureFromCity", 0);
    lua_setfield(L, t, "GetPressureFromCity");
    hks_pushnamedcclosure(L, lGetTotalPressureOnCity, 0, "lGetTotalPressureOnCity", 0);
    lua_setfield(L, t, "GetTotalPressureOnCity");
    hks_pushnamedcclosure(L, lGetNextReligion, 0, "lGetNextReligion", 0);
    lua_setfield(L, t, "GetNextReligion");
    hks_pushnamedcclosure(L, lGetTurnsToNextReligion, 0, "lGetTurnsToNextReligion", 0);
    lua_setfield(L, t, "GetTurnsToNextReligion");
}

} // namespace GameCore::Cache::Lua
