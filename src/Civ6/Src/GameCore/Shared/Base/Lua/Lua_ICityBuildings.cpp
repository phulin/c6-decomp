#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3df0
void ICityBuildings::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lHasBuilding, 0, "lHasBuilding", 0);
    lua_setfield(L, t, "HasBuilding");
    hks_pushnamedcclosure(L, lSetBuildingLocation, 0, "lSetBuildingLocation", 0);
    lua_setfield(L, t, "SetBuildingLocation");
    hks_pushnamedcclosure(L, lGetBuildingLocation, 0, "lGetBuildingLocation", 0);
    lua_setfield(L, t, "GetBuildingLocation");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lSetPillaged, 0, "lSetPillaged", 0);
    lua_setfield(L, t, "SetPillaged");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetBuildingNameOverride, 0, "lGetBuildingNameOverride", 0);
    lua_setfield(L, t, "GetBuildingNameOverride");
}

// Linux XP2 RVA 0x2ca3f90
int32 ICityBuildings::lGetCity(lua_State * L) {
    GameCore::Lua::ICity::Push(L, &GetInstance(L, 1, true)->EditCity());
    return 1;
}

// Linux XP2 RVA 0x2ca3fc0
int32 ICityBuildings::lSetBuildingLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_tointeger(L, 2);
        int intValue;
        if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 3, 0, nullptr)) {
            instance->SetBuildingLocation(static_cast<GameCore::BuildingTypes>(value), intValue);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca4030
int32 ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_tointeger(L, 2);
        Localization::String string;
        if (instance->GetBuildingNameOverride(static_cast<GameCore::BuildingTypes>(value), string)) {
            lua_pushstring(L, string.toUTF8());
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca40e0
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
