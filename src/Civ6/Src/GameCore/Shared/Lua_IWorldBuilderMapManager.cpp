#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerrainBuilder.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderMapManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderMapManager.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42240
void IWorldBuilderMapManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetTerrainType, 0, "lSetTerrainType", 0);
    lua_setfield(L, t, "SetTerrainType");
    hks_pushnamedcclosure(L, lSetContinentType, 0, "lSetContinentType", 0);
    lua_setfield(L, t, "SetContinentType");
    hks_pushnamedcclosure(L, lSetFeatureType, 0, "lSetFeatureType", 0);
    lua_setfield(L, t, "SetFeatureType");
    hks_pushnamedcclosure(L, lSetResourceType, 0, "lSetResourceType", 0);
    lua_setfield(L, t, "SetResourceType");
    hks_pushnamedcclosure(L, lSetImprovementType, 0, "lSetImprovementType", 0);
    lua_setfield(L, t, "SetImprovementType");
    hks_pushnamedcclosure(L, lSetRouteType, 0, "lSetRouteType", 0);
    lua_setfield(L, t, "SetRouteType");
    hks_pushnamedcclosure(L, lEditRiver, 0, "lEditRiver", 0);
    lua_setfield(L, t, "EditRiver");
    hks_pushnamedcclosure(L, lDoesPlotBorderRiver, 0, "lDoesPlotBorderRiver", 0);
    lua_setfield(L, t, "DoesPlotBorderRiver");
    hks_pushnamedcclosure(L, lEditCliff, 0, "lEditCliff", 0);
    lua_setfield(L, t, "EditCliff");
    hks_pushnamedcclosure(L, lSetRevealed, 0, "lSetRevealed", 0);
    lua_setfield(L, t, "SetRevealed");
    hks_pushnamedcclosure(L, lSetAllRevealed, 0, "lSetAllRevealed", 0);
    lua_setfield(L, t, "SetAllRevealed");
    hks_pushnamedcclosure(L, lGetPlotValue, 0, "lGetPlotValue", 0);
    lua_setfield(L, t, "GetPlotValue");
    hks_pushnamedcclosure(L, lSetPlotValue, 0, "lSetPlotValue", 0);
    lua_setfield(L, t, "SetPlotValue");
    hks_pushnamedcclosure(L, lCanPlaceFeature, 0, "lCanPlaceFeature", 0);
    lua_setfield(L, t, "CanPlaceFeature");
    hks_pushnamedcclosure(L, lCanPlaceResource, 0, "lCanPlaceResource", 0);
    lua_setfield(L, t, "CanPlaceResource");
    hks_pushnamedcclosure(L, lCanPlaceImprovement, 0, "lCanPlaceImprovement", 0);
    lua_setfield(L, t, "CanPlaceImprovement");
    hks_pushnamedcclosure(L, lGetFeaturePlacementPlotList, 0, "lGetFeaturePlacementPlotList", 0);
    lua_setfield(L, t, "GetFeaturePlacementPlotList");
    hks_pushnamedcclosure(L, lIsImprovementPlaceable, 0, "lIsImprovementPlaceable", 0);
    lua_setfield(L, t, "IsImprovementPlaceable");
    hks_pushnamedcclosure(L, lIsWonderTooClose, 0, "lIsWonderTooClose", 0);
    lua_setfield(L, t, "IsWonderTooClose");
    hks_pushnamedcclosure(L, lGetContinentPlots, 0, "lGetContinentPlots", 0);
    lua_setfield(L, t, "GetContinentPlots");
    hks_pushnamedcclosure(L, lGetDimensionsFromTiled, 0, "lGetDimensionsFromTiled", 0);
    lua_setfield(L, t, "GetDimensionsFromTiled");
    hks_pushnamedcclosure(L, lLoadPlotsFromTiled, 0, "lLoadPlotsFromTiled", 0);
    lua_setfield(L, t, "LoadPlotsFromTiled");
    hks_pushnamedcclosure(L, lSetImprovementPillaged, 0, "lSetImprovementPillaged", 0);
    lua_setfield(L, t, "SetImprovementPillaged");
    hks_pushnamedcclosure(L, lSetCoastalLowland, 0, "lSetCoastalLowland", 0);
    lua_setfield(L, t, "SetCoastalLowland");
}

// Linux XP2 RVA 0x2d43470
int32 IWorldBuilderMapManager::lCanPlaceImprovement(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 3, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value = lua_gettop(L);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::Map::GetInstance();
            auto& improvementBuilder = GameCore::Map::EditInstance().GetImprovementBuilder();
            result = improvementBuilder.CanHaveImprovement(instance.GetPlot(plotCoord), static_cast<GameCore::ImprovementTypes>(numberOrHash), static_cast<GameCore::PlayerTypes>((value > intValue ? lua_tointeger(L, intValue + 1) : -1)), (value2 < (intValue + 2) ? 0 : lua_toboolean(L, intValue + 2)));
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d43380
int32 IWorldBuilderMapManager::lCanPlaceResource(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::Map::GetInstance();
            auto& resourceBuilder = instance.GetResourceBuilder();
            result = resourceBuilder.CanHaveResource(instance.GetPlot(plotCoord), static_cast<GameCore::ResourceTypes>(numberOrHash), (value2 > intValue ? lua_toboolean(L, intValue + 1) : 0));
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d42d00
int32 IWorldBuilderMapManager::lDoesPlotBorderRiver(lua_State * L) {
    GetInstance(L, 1, true);
    GameCore::PlotCoord plotCoord;
    const auto value = lua_gettop(L);
    int intValue;
    lua_pushboolean(L, GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, value - 2, &intValue) && GameCore::WorldBuilder::Map::Manager::GetInstance().DoesPlotBorderRiver(plotCoord));
    return 1;
}

// Linux XP2 RVA 0x2d42d80
int32 IWorldBuilderMapManager::lEditCliff(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, value - 2, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_toboolean(L, intValue + 1);
            const auto value3 = lua_gettop(L);
            auto& instance = GameCore::WorldBuilder::Map::Manager::GetInstance();
            result = instance.EditCliff(value2, plotCoord, static_cast<GameCore::DirectionTypes>(numberOrHash), (value3 >= 5 ? lua_toboolean(L, (intValue + 1) + 1) : 0));
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d42bf0
int32 IWorldBuilderMapManager::lEditRiver(lua_State * L) {
    bool result;
    int result3;
    GameCore::WorldBuilder::Command::IResultCode result2;
    int result4;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, value - 2, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_toboolean(L, intValue + 1);
            const auto value3 = lua_gettop(L);
            auto& instance = GameCore::WorldBuilder::Map::Manager::GetInstance();
            const auto river = instance.EditRiver(value2, plotCoord, static_cast<GameCore::DirectionTypes>(numberOrHash), (value3 >= 5 ? lua_toboolean(L, (intValue + 1) + 1) : 0));
            result = river == static_cast<GameCore::WorldBuilder::Command::IResultCode>(0);
            result2 = river;
        } else {
            result = false;
            result2 = static_cast<GameCore::WorldBuilder::Command::IResultCode>(0);
        }
        result3 = result;
        result4 = static_cast<int>(result2);
    } else {
        result3 = 0;
        result4 = 0;
    }
    lua_pushboolean(L, result3);
    lua_pushinteger(L, result4);
    return 2;
}

// Linux XP2 RVA 0x2d43580
int32 IWorldBuilderMapManager::lGetFeaturePlacementPlotList(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    const auto value = lua_gettop(L);
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, value - 2, &intValue)) {
        GameCore::Map::Terrain::Builder::FeatureParam featureParam;
        GameCore::Map::Terrain::Builder::FeatureCheckOptions featureCheckOptions;
        if (!GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(L, intValue, featureParam, featureCheckOptions)) {
            featureParam.eFeature = static_cast<GameCore::FeatureTypes>(luaL_checkinteger(L, intValue));
            GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(L, intValue + 1, featureParam, featureCheckOptions);
        }
        auto& value2 = GameCore::Map::Get();
        auto* plot = value2.GetPlot(plotCoord);
        if (plot) {
            eastl::vector<int, eastl::allocator> vector;
            auto& terrainBuilder = GameCore::Map::Get().GetTerrainBuilder();
            terrainBuilder.GetFeaturePlacementPlotList(plot, featureParam, featureCheckOptions, vector);
            const auto size2 = vector.size();
            if (size2 > 0) {
                lua_createtable(L, size2, 0);
                auto* begin2 = vector.begin();
                auto* end2 = vector.end();
                int i2 = 1;
                int * it2 = begin2;
                while (end2 != it2) {
                    lua_pushinteger(L, *it2);
                    lua_rawseti(L, -2, i2);
                    ++i2;
                    ++it2;
                }
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d43800
int32 IWorldBuilderMapManager::lIsWonderTooClose(lua_State * L) {
    int result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            auto& instance = GameCore::Map::EditInstance();
            auto* plot = instance.EditPlot(plotCoord);
            result = plot && !GameCore::Map::EditInstance().GetTerrainBuilder().NaturalWonderDistanceCheck(plot, static_cast<GameCore::FeatureTypes>(numberOrHash));
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d42f30
int32 IWorldBuilderMapManager::lSetAllRevealed(lua_State * L) {
    GetInstance(L, 1, true);
    lua_pushboolean(L, lua_gettop(L) >= 3 && GameCore::WorldBuilder::Map::Manager::GetInstance().SetAllRevealed(lua_toboolean(L, 2), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x2d45000
int32 IWorldBuilderMapManager::lSetCoastalLowland(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue) && lua_gettop(L) >= intValue) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            auto& coastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
            auto& instance = GameCore::Map::GetInstance();
            coastalLowlands.AddCoastalLowland(instance.GetPlotIndex(plotCoord), static_cast<GameCore::CoastalLowlandTypes>(numberOrHash));
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2d42790
int32 IWorldBuilderMapManager::lSetContinentType(lua_State * L) {
    int result;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        result = GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue) && GameCore::WorldBuilder::Map::Manager::GetInstance().SetContinent(static_cast<GameCore::ContinentTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, intValue)), plotCoord);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2d42a30
int32 IWorldBuilderMapManager::lSetImprovementType(lua_State * L) {
    int result;
    int result2;
    int result3;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            if (lua_gettop(L) < intValue) {
                result = 0;
            } else {
                const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
                result = (lua_gettop(L) > intValue ? GameCore::WorldBuilder::Map::Manager::GetInstance().SetImprovement(static_cast<GameCore::ImprovementTypes>(numberOrHash), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, intValue + 1)), plotCoord) : GameCore::WorldBuilder::Map::Manager::GetInstance().SetImprovement(static_cast<GameCore::ImprovementTypes>(numberOrHash), static_cast<GameCore::PlayerTypes>(-1), plotCoord));
            }
            result2 = result;
        } else {
            result2 = 0;
        }
        result3 = result2;
    } else {
        result3 = 0;
    }
    lua_pushboolean(L, result3);
    return 1;
}

// Linux XP2 RVA 0x2d42960
int32 IWorldBuilderMapManager::lSetResourceType(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::WorldBuilder::Map::Manager::GetInstance();
            result = instance.SetResource(static_cast<GameCore::ResourceTypes>(numberOrHash), (value2 > intValue ? lua_tointeger(L, intValue + 1) : -1), plotCoord);
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d42e70
int32 IWorldBuilderMapManager::lSetRevealed(lua_State * L) {
    int result;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        result = GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2, &intValue) && GameCore::WorldBuilder::Map::Manager::GetInstance().SetRevealed(lua_toboolean(L, intValue), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, intValue + 1)), plotCoord);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2d42b10
int32 IWorldBuilderMapManager::lSetRouteType(lua_State * L) {
    int result;
    int result2;
    int result3;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            if (lua_gettop(L) < intValue) {
                result = 0;
            } else {
                const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
                result = (lua_gettop(L) > intValue ? GameCore::WorldBuilder::Map::Manager::GetInstance().SetRoute(static_cast<GameCore::RouteTypes>(numberOrHash), lua_toboolean(L, intValue + 1), plotCoord) : GameCore::WorldBuilder::Map::Manager::GetInstance().SetRoute(static_cast<GameCore::RouteTypes>(numberOrHash), false, plotCoord));
            }
            result2 = result;
        } else {
            result2 = 0;
        }
        result3 = result2;
    } else {
        result3 = 0;
    }
    lua_pushboolean(L, result3);
    return 1;
}

// Linux XP2 RVA 0x2d42fa0
int32 IWorldBuilderMapManager::lGetPlotValue(lua_State * L) {
    const auto value = lua_gettop(L);
    int intValue;
    int intValue2;
    if (GameCore::Lua::IMapPlot::GetPlotIndex(L, &intValue, 2, value - 2, &intValue2)) {
        auto* instance = GetInstance(L, 1, true);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        if (lua_gettop(L) >= 4 && lua_isstring(L, 4) != 0) {
            auto& plotValue = instance->GetPlotValue(intValue, static_cast<GameCore::Map::Properties::Types>(numberOrHash), lua_tostring(L, 4));
            auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
            scriptSystem->PushDataVariantValue(L, plotValue.GetValue());
            return 1;
        }
        auto& plotValue2 = instance->GetPlotValue(intValue, static_cast<GameCore::Map::Properties::Types>(numberOrHash));
        auto* scriptSystem2 = GameCore::Context::Globals::GetScriptSystem();
        scriptSystem2->PushDataVariantValue(L, plotValue2.GetValue());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2d44f20
int32 IWorldBuilderMapManager::lSetImprovementPillaged(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue) && lua_gettop(L) >= intValue) {
            const auto value2 = lua_toboolean(L, intValue);
            auto& instance = GameCore::Map::GetInstance();
            auto* plot = instance.GetPlot(plotCoord);
            if (plot) {
                auto& improvementBuilder = GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
                improvementBuilder.SetImprovementPillaged(const_cast<GameCore::Map::Plot::Instance *>(plot), value2, static_cast<GameCore::PlayerTypes>(-1));
            }
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2d438c0
int32 IWorldBuilderMapManager::lGetContinentPlots(lua_State * L) {
    int result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) == 2 && lua_isnumber(L, 2) != 0) {
        const auto value = lua_tointeger(L, 2);
        auto& instance = GameCore::Map::GetInstance();
        const auto plotCount = instance.GetPlotCount();
        lua_createtable(L, (((plotCount >> 31) >> 30) + plotCount * 1) >> 2, 0);
        int i2 = 1;
        int i3 = 0;
        while (plotCount != i3) {
            auto* plot = instance.GetPlot(i3);
            if (static_cast<int>(plot->GetContinentType()) == static_cast<int>(value)) {
                if (plot->IsWater()) {
                    const auto lake = plot->IsLake();
                    if (lake) {
                        lua_pushinteger(L, i3);
                        lua_rawseti(L, -2, i2);
                    }
                    result = (lake ? i2 + 1 : i2);
                } else {
                    lua_pushinteger(L, i3);
                    lua_rawseti(L, -2, i2);
                    result = i2 + 1;
                }
                result2 = result;
            } else {
                result2 = i2;
            }
            i2 = result2;
            ++i3;
        }
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2d42670
int32 IWorldBuilderMapManager::lSetTerrainType(lua_State * L) {
    int result;
    int result2;
    int result3;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            auto& instance = GameCore::WorldBuilder::Map::Manager::GetInstance();
            if (instance.SetTerrain(static_cast<GameCore::TerrainTypes>(numberOrHash), plotCoord)) {
                auto& instance2 = GameCore::Map::EditInstance();
                auto* plot = instance2.EditPlot(plotCoord);
                if (plot && static_cast<int>(plot->GetResourceType()) >= 0) {
                    const auto resourceType = plot->GetResourceType();
                    auto& resourceBuilder = GameCore::Map::GetInstance().GetResourceBuilder();
                    if (!resourceBuilder.CanHaveResource(plot, resourceType, true)) {
                        auto& instance3 = GameCore::WorldBuilder::Map::Manager::GetInstance();
                        instance3.SetResource(static_cast<GameCore::ResourceTypes>(-1), 0, plotCoord);
                    }
                }
                result = 1;
            } else {
                result = 0;
            }
            result2 = result;
        } else {
            result2 = 0;
        }
        result3 = result2;
    } else {
        result3 = 0;
    }
    lua_pushboolean(L, result3);
    return 1;
}

// Linux XP2 RVA 0x2d450d0
void IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
