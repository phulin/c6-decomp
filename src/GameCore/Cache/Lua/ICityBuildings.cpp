#include "GameCore/Cache/Lua/ICityBuildings.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Types/Vector.inl"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"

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

// Linux XP2 RVA 0x2775e00
int32 ICityBuildings::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x2775e30
int32 ICityBuildings::lGetBuildingsAtLocation(lua_State* L) {
    auto* cityBuildings = GetInstance(L, 1, true);
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr)) {
        cityBuildings->GetBuildingsAtLocation(plot, buildings);
        lua_createtable(L, buildings.size(), 0);
        int index = 1;
        for (const auto building : buildings) {
            lua_pushinteger(L, static_cast<int>(building));
            lua_rawseti(L, -2, index);
            ++index;
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2775f20
int32 ICityBuildings::lIsPillaged(lua_State* L) {
    auto* buildings = GetInstance(L, 1, true);
    lua_pushboolean(L, buildings->IsPillaged(static_cast<BuildingTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2775f70
int32 ICityBuildings::lGetBuildingMaintenance(lua_State* L) {
    auto* buildings = GetInstance(L, 1, true);
    lua_pushinteger(L, buildings->GetBuildingMaintenance(static_cast<BuildingTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2775fc0
int32 ICityBuildings::lGetBuildingNameOverride(lua_State* L) {
    auto* buildings = GetInstance(L, 1, true);
    if (buildings) {
        const auto building = static_cast<BuildingTypes>(lua_tointeger(L, 2));
        Localization::String name;
        if (buildings->GetBuildingNameOverride(building, name)) {
            const char* text = name.toUTF8();
            lua_pushstring(L, text);
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2776090
int32 ICityBuildings::lHasBuilding(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::HasBuilding);
}

// Linux XP2 RVA 0x27760a0
int32 ICityBuildings::lGetNumGreatWorkSlots(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetNumGreatWorkSlots);
}

// Linux XP2 RVA 0x27760b0
int32 ICityBuildings::lGetGreatWorkInSlot(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkInSlot);
}

// Linux XP2 RVA 0x27760c0
int32 ICityBuildings::lGetGreatWorkSlotType(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkSlotType);
}

// Linux XP2 RVA 0x27760d0
int32 ICityBuildings::lGetGreatWorkTypeFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkTypeFromIndex);
}

// Linux XP2 RVA 0x27760e0
int32 ICityBuildings::lGetPlayerFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetPlayerFromIndex);
}

// Linux XP2 RVA 0x27760f0
int32 ICityBuildings::lGetTurnFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetTurnFromIndex);
}

// Linux XP2 RVA 0x2776100
int32 ICityBuildings::lGetCreatorNameFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetCreatorNameFromIndex);
}

// Linux XP2 RVA 0x2776110
int32 ICityBuildings::lIsBuildingThemedCorrectly(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::IsBuildingThemedCorrectly);
}

// Linux XP2 RVA 0x2776120
int32 ICityBuildings::lGetBuildingYieldFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetBuildingYieldFromGreatWorks);
}

// Linux XP2 RVA 0x2776130
int32 ICityBuildings::lGetBuildingTourismFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetBuildingTourismFromGreatWorks);
}

} // namespace GameCore::Cache::Lua
