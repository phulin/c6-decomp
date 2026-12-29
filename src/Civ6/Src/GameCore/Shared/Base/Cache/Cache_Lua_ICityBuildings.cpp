#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildings.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2775ab0
void ICityBuildings::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityBuildings.cpp"),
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
    const bool result = buildings->IsPillaged(static_cast<BuildingTypes>(lua_tointeger(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2775f70
int32 ICityBuildings::lGetBuildingMaintenance(lua_State* L) {
    auto* buildings = GetInstance(L, 1, true);
    lua_pushinteger(L, buildings->GetBuildingMaintenance(static_cast<BuildingTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2775b20
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

} // namespace GameCore::Cache::Lua
