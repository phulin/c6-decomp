#include "GameCore/Cache/Lua/ICityBuildings.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e20
const char * ICityBuildings::GetTypeName() { return "CacheCityBuildings"; }

// Linux XP2 RVA 0x2775b20
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2775ab0
void ICityBuildings::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildings.cpp",
            27, 51, 0) ICityBuildings());
    }
}

// Linux XP2 RVA 0x2775b30
void ICityBuildings::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetBuildingsAtLocation, 0, "lGetBuildingsAtLocation", 0);
    lua_setfield(L, t, "GetBuildingsAtLocation");
    hks_pushnamedcclosure(L, lHasBuilding, 0, "lHasBuilding", 0);
    lua_setfield(L, t, "HasBuilding");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lGetNumGreatWorkSlots, 0, "lGetNumGreatWorkSlots", 0);
    lua_setfield(L, t, "GetNumGreatWorkSlots");
    hks_pushnamedcclosure(L, lGetGreatWorkInSlot, 0, "lGetGreatWorkInSlot", 0);
    lua_setfield(L, t, "GetGreatWorkInSlot");
    hks_pushnamedcclosure(L, lGetGreatWorkSlotType, 0, "lGetGreatWorkSlotType", 0);
    lua_setfield(L, t, "GetGreatWorkSlotType");
    hks_pushnamedcclosure(L, lGetGreatWorkTypeFromIndex, 0, "lGetGreatWorkTypeFromIndex", 0);
    lua_setfield(L, t, "GetGreatWorkTypeFromIndex");
    hks_pushnamedcclosure(L, lGetPlayerFromIndex, 0, "lGetPlayerFromIndex", 0);
    lua_setfield(L, t, "GetPlayerFromIndex");
    hks_pushnamedcclosure(L, lGetTurnFromIndex, 0, "lGetTurnFromIndex", 0);
    lua_setfield(L, t, "GetTurnFromIndex");
    hks_pushnamedcclosure(L, lGetCreatorNameFromIndex, 0, "lGetCreatorNameFromIndex", 0);
    lua_setfield(L, t, "GetCreatorNameFromIndex");
    hks_pushnamedcclosure(L, lIsBuildingThemedCorrectly, 0, "lIsBuildingThemedCorrectly", 0);
    lua_setfield(L, t, "IsBuildingThemedCorrectly");
    hks_pushnamedcclosure(L, lGetBuildingYieldFromGreatWorks, 0, "lGetBuildingYieldFromGreatWorks", 0);
    lua_setfield(L, t, "GetBuildingYieldFromGreatWorks");
    hks_pushnamedcclosure(L, lGetBuildingTourismFromGreatWorks, 0, "lGetBuildingTourismFromGreatWorks", 0);
    lua_setfield(L, t, "GetBuildingTourismFromGreatWorks");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetBuildingNameOverride, 0, "lGetBuildingNameOverride", 0);
    lua_setfield(L, t, "GetBuildingNameOverride");
}

} // namespace GameCore::Cache::Lua
