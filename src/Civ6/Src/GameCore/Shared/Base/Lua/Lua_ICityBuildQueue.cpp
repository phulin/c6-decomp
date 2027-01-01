#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30c0
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lCanProduce, 0, "lCanProduce", 0);
    lua_setfield(L, t, "CanProduce");
    hks_pushnamedcclosure(L, lGetAvailableProductionTypes, 0, "lGetAvailableProductionTypes", 0);
    lua_setfield(L, t, "GetAvailableProductionTypes");
    hks_pushnamedcclosure(L, lHasProductionProgress, 0, "lHasProductionProgress", 0);
    lua_setfield(L, t, "HasProductionProgress");
    hks_pushnamedcclosure(L, lHasBuildingProductionProgress, 0, "lHasBuildingProductionProgress", 0);
    lua_setfield(L, t, "HasBuildingProductionProgress");
    hks_pushnamedcclosure(L, lHasDistrictProductionProgress, 0, "lHasDistrictProductionProgress", 0);
    lua_setfield(L, t, "HasDistrictProductionProgress");
    hks_pushnamedcclosure(L, lHasBeenPlaced, 0, "lHasBeenPlaced", 0);
    lua_setfield(L, t, "HasBeenPlaced");
    hks_pushnamedcclosure(L, lHasBuildingBeenPlaced, 0, "lHasBuildingBeenPlaced", 0);
    lua_setfield(L, t, "HasBuildingBeenPlaced");
    hks_pushnamedcclosure(L, lHasDistrictBeenPlaced, 0, "lHasDistrictBeenPlaced", 0);
    lua_setfield(L, t, "HasDistrictBeenPlaced");
    hks_pushnamedcclosure(L, lCreateBuilding, 0, "lCreateBuilding", 0);
    lua_setfield(L, t, "CreateBuilding");
    hks_pushnamedcclosure(L, lCreateIncompleteBuilding, 0, "lCreateIncompleteBuilding", 0);
    lua_setfield(L, t, "CreateIncompleteBuilding");
    hks_pushnamedcclosure(L, lCreateDistrict, 0, "lCreateDistrict", 0);
    lua_setfield(L, t, "CreateDistrict");
    hks_pushnamedcclosure(L, lCreateIncompleteDistrict, 0, "lCreateIncompleteDistrict", 0);
    lua_setfield(L, t, "CreateIncompleteDistrict");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lCurrentlyBuilding, 0, "lCurrentlyBuilding", 0);
    lua_setfield(L, t, "CurrentlyBuilding");
    hks_pushnamedcclosure(L, lAddProgress, 0, "lAddProgress", 0);
    lua_setfield(L, t, "AddProgress");
    hks_pushnamedcclosure(L, lFinishProgress, 0, "lFinishProgress", 0);
    lua_setfield(L, t, "FinishProgress");
    hks_pushnamedcclosure(L, lCheckActiveProduction, 0, "lCheckActiveProduction", 0);
    lua_setfield(L, t, "CheckActiveProduction");
}

// Linux XP2 RVA 0x2ca3a60
int32 ICityBuildQueue::lCurrentlyBuilding(lua_State* L) {
    const auto* order = GetInstance(L, 1, true)->Front();
    if (!order) {
        lua_pushstring(L, "NONE");
    } else if (order->eDirective == OrderTypes::ORDER_TRAIN) {
        lua_pushstring(L, Definitions::GetUnitDefinitions().At(static_cast<uint>(order->GetUnitType()))->GetUnitType());
    } else if (order->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        lua_pushstring(L, Definitions::GetBuildingDefinitions().At(static_cast<uint>(order->GetBuildingType()))->GetBuildingType());
    } else if (order->eDirective == OrderTypes::ORDER_ZONE) {
        lua_pushstring(L, Definitions::GetDistrictDefinitions().At(static_cast<uint>(order->GetDistrictType()))->GetDistrictType());
    } else if (order->eDirective == OrderTypes::ORDER_ADVANCE) {
        lua_pushstring(L, Definitions::GetProjectDefinitions().At(static_cast<uint>(order->GetProjectType()))->GetProjectType());
    }
    return 1;
}

// Linux XP2 RVA 0x2ca3c00
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca3410
int32 ICityBuildQueue::lGetTurnsLeft(lua_State * L) {
    luaL_error(L, "Not Implemented.");
    return 0;
}

// Linux XP2 RVA 0x2ca3430
int32 ICityBuildQueue::lCanProduce(lua_State * L) {
    luaL_error(L, "Not Implemented.");
    return 0;
}

// Linux XP2 RVA 0x2ca3450
int32 ICityBuildQueue::lGetAvailableProductionTypes(lua_State * L) {
    luaL_error(L, "Not Implemented.");
    return 0;
}

// Linux XP2 RVA 0x2ca3470
int32 ICityBuildQueue::lHasProductionProgress(lua_State* L) {
    City::BuildQueue* pkInstance = GetInstance(L, 1, true);

    const uint eObjectType = Utility::GetNumberOrHash(L, 2);
    if (eObjectType == 0xd8a30267) {
        const BuildingTypes eType = static_cast<BuildingTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasProductionProgress(eType));
        return 1;
    } else if (eObjectType == 0x80d3734) {
        const DistrictTypes eType = static_cast<DistrictTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasProductionProgress(eType));
        return 1;
    } else if (eObjectType == 0x15d11e18) {
        const UnitTypes eType = static_cast<UnitTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasProductionProgress(eType));
        return 1;
    }

    luaL_error(L, "Unknown production type.");
    return 0;
}

// Linux XP2 RVA 0x2ca3530
int32 ICityBuildQueue::lHasBuildingProductionProgress(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasProductionProgress(static_cast<GameCore::BuildingTypes>(lua_tointeger(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x2ca3580
int32 ICityBuildQueue::lHasDistrictProductionProgress(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasProductionProgress(static_cast<GameCore::DistrictTypes>(lua_tointeger(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x2ca35d0
int32 ICityBuildQueue::lHasBeenPlaced(lua_State* L) {
    City::BuildQueue* pkInstance = GetInstance(L, 1, true);

    const uint eObjectType = Utility::GetNumberOrHash(L, 2);
    if (eObjectType == 0xd8a30267) {
        const BuildingTypes eType = static_cast<BuildingTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasBeenPlaced(eType));
        return 1;
    } else if (eObjectType == 0x80d3734) {
        const DistrictTypes eType = static_cast<DistrictTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasBeenPlaced(eType));
        return 1;
    } else if (eObjectType == 0x15d11e18) {
        const UnitTypes eType = static_cast<UnitTypes>(lua_tointeger(L, 3));
        lua_pushboolean(L, pkInstance->HasBeenPlaced(HashID(static_cast<int>(eType))));
        return 1;
    }

    luaL_error(L, "Unknown production type.");
    return 0;
}

// Linux XP2 RVA 0x2ca36b0
int32 ICityBuildQueue::lHasBuildingBeenPlaced(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasBeenPlaced(static_cast<GameCore::BuildingTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ca3700
int32 ICityBuildQueue::lHasDistrictBeenPlaced(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasBeenPlaced(static_cast<GameCore::DistrictTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ca3750
int32 ICityBuildQueue::lCreateBuilding(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    GameCore::PlotCoord plotCoord;
    GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 3, 0, nullptr);
    const bool created = instance->CreateBuilding(static_cast<GameCore::BuildingTypes>(value), plotCoord, 100, false, false);
    lua_pushboolean(L, created);
    return 1;
}

// Linux XP2 RVA 0x2ca37d0
int32 ICityBuildQueue::lCreateIncompleteBuilding(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    int cost = 100;
    GameCore::PlotCoord plotCoord;
    int intValue;
    GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 3, 1, &intValue);
    if (intValue <= lua_gettop(L)) cost = lua_tointeger(L, intValue);
    const bool created = instance->CreateBuilding(static_cast<GameCore::BuildingTypes>(value), plotCoord, cost, false, false);
    lua_pushboolean(L, created);
    return 1;
}

// Linux XP2 RVA 0x2ca3880
int32 ICityBuildQueue::lCreateDistrict(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    const auto district = DistrictTypes(lua_tointeger(L, 2));
    PlotCoord location;
    Utility::GetPlotLocation(L, &location, 3, 0, nullptr);
    const bool created = queue->CreateDistrict(district, location, 100);
    lua_pushboolean(L, created);
    return 1;
}

// Linux XP2 RVA 0x2ca3900
int32 ICityBuildQueue::lCreateIncompleteDistrict(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    int cost = 100;
    GameCore::PlotCoord plotCoord;
    int intValue;
    GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 3, 1, &intValue);
    if (intValue <= lua_gettop(L)) cost = lua_tointeger(L, intValue);
    const bool created = instance->CreateDistrict(static_cast<GameCore::DistrictTypes>(value), plotCoord, cost);
    lua_pushboolean(L, created);
    return 1;
}

// Linux XP2 RVA 0x2ca39f0
int32 ICityBuildQueue::lRemoveDistrict(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (GameCore::Lua::CheckScopedInstanceType(L, 2, GameCore::Lua::IDistrict::GetTypeName())) {
        instance->RemoveDistrict(GameCore::Lua::IDistrict::GetInstance(L, 2, true)->GetType());
    } else {
        instance->RemoveDistrict(static_cast<GameCore::DistrictTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    }
    return 0;
}

// Linux XP2 RVA 0x2ca39b0
int32 ICityBuildQueue::lRemoveBuilding(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->RemoveBuilding(static_cast<GameCore::BuildingTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ca3b50
int32 ICityBuildQueue::lAddProgress(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->AddProgress(FixedPointT<8u>(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ca3ba0
int32 ICityBuildQueue::lFinishProgress(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        instance->FinishProgress();
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca3bd0
int32 ICityBuildQueue::lCheckActiveProduction(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        instance->CheckActiveProduction();
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
