#include "GameCore/Cache/Lua/IPlayerStats.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerStats.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9f0
const char * IPlayerStats::GetTypeName() { return "CachePlayerStats"; }

// Linux XP2 RVA 0x27a7c70
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a7c00
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.cpp",
            27, 51, 0) IPlayerStats());
    }
}

// Linux XP2 RVA 0x27a7c80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumTechsResearched, 0, "lGetNumTechsResearched", 0);
    lua_setfield(L, t, "GetNumTechsResearched");
    hks_pushnamedcclosure(L, lGetNumCivicsCompleted, 0, "lGetNumCivicsCompleted", 0);
    lua_setfield(L, t, "GetNumCivicsCompleted");
    hks_pushnamedcclosure(L, lGetMilitaryStrength, 0, "lGetMilitaryStrength", 0);
    lua_setfield(L, t, "GetMilitaryStrength");
    hks_pushnamedcclosure(L, lGetMilitaryStrengthWithoutTreasury, 0, "lGetMilitaryStrengthWithoutTreasury", 0);
    lua_setfield(L, t, "GetMilitaryStrengthWithoutTreasury");
    hks_pushnamedcclosure(L, lGetNumProjectsAdvanced, 0, "lGetNumProjectsAdvanced", 0);
    lua_setfield(L, t, "GetNumProjectsAdvanced");
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligion, 0, "lGetNumCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetTourism, 0, "lGetTourism", 0);
    lua_setfield(L, t, "GetTourism");
    hks_pushnamedcclosure(L, lGetTourismToolTip, 0, "lGetTourismToolTip", 0);
    lua_setfield(L, t, "GetTourismToolTip");
    hks_pushnamedcclosure(L, lGetNumBuildingsOfType, 0, "lGetNumBuildingsOfType", 0);
    lua_setfield(L, t, "GetNumBuildingsOfType");
}

} // namespace GameCore::Cache::Lua
