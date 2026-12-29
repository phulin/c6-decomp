#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderCityManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderCityManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3ecd0
void IWorldBuilderCityManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lRemove, 0, "lRemove", 0);
    lua_setfield(L, t, "Remove");
    hks_pushnamedcclosure(L, lRemoveAt, 0, "lRemoveAt", 0);
    lua_setfield(L, t, "RemoveAt");
    hks_pushnamedcclosure(L, lRemoveAll, 0, "lRemoveAll", 0);
    lua_setfield(L, t, "RemoveAll");
    hks_pushnamedcclosure(L, lSetPlotOwner, 0, "lSetPlotOwner", 0);
    lua_setfield(L, t, "SetPlotOwner");
    hks_pushnamedcclosure(L, lGetPlotOwner, 0, "lGetPlotOwner", 0);
    lua_setfield(L, t, "GetPlotOwner");
    hks_pushnamedcclosure(L, lCreateBuilding, 0, "lCreateBuilding", 0);
    lua_setfield(L, t, "CreateBuilding");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lCreateDistrict, 0, "lCreateDistrict", 0);
    lua_setfield(L, t, "CreateDistrict");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lGetCityValue, 0, "lGetCityValue", 0);
    lua_setfield(L, t, "GetCityValue");
    hks_pushnamedcclosure(L, lSetCityValue, 0, "lSetCityValue", 0);
    lua_setfield(L, t, "SetCityValue");
    hks_pushnamedcclosure(L, lGetDistrictValue, 0, "lGetDistrictValue", 0);
    lua_setfield(L, t, "GetDistrictValue");
    hks_pushnamedcclosure(L, lSetDistrictValue, 0, "lSetDistrictValue", 0);
    lua_setfield(L, t, "SetDistrictValue");
}

// Linux XP2 RVA 0x2d3f1c0
int32 IWorldBuilderCityManager::lRemoveAll(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::City::Manager::GetInstance().RemoveAll(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3fb80
void IWorldBuilderCityManager::PushRequirementsResults(lua_State * L, GameCore::Requirements::Results * pResults) {
    lua_createtable(L, 0, 0);
    lua_pushboolean(L, pResults->MeetsRequirements);
    lua_setfield(L, -2, "MeetsRequirements");
    lua_pushboolean(L, pResults->FullFailure);
    lua_setfield(L, -2, "FullFailure");
    lua_pushboolean(L, pResults->bInProgress);
    lua_setfield(L, -2, "bInProgress");
    lua_pushinteger(L, static_cast<int>(pResults->NeededBuilding));
    lua_setfield(L, -2, "NeededBuilding");
    lua_pushinteger(L, static_cast<int>(pResults->NeededMissingBuilding));
    lua_setfield(L, -2, "NeededMissingBuilding");
    lua_pushinteger(L, static_cast<int>(pResults->NeededCivic));
    lua_setfield(L, -2, "NeededCivic");
    lua_pushinteger(L, static_cast<int>(pResults->NeededDistrict));
    lua_setfield(L, -2, "NeededDistrict");
    lua_pushinteger(L, static_cast<int>(pResults->NeededAdjacentDistrict));
    lua_setfield(L, -2, "NeededAdjacentDistrict");
    lua_pushinteger(L, pResults->NeededPopulation);
    lua_setfield(L, -2, "NeededPopulation");
    lua_pushinteger(L, static_cast<int>(pResults->NeededTech));
    lua_setfield(L, -2, "NeededTech");
    lua_pushboolean(L, pResults->AlreadyExists);
    lua_setfield(L, -2, "AlreadyExists");
    lua_pushboolean(L, pResults->IsOccupied);
    lua_setfield(L, -2, "IsOccupied");
    lua_pushboolean(L, pResults->DistrictIsPillaged);
    lua_setfield(L, -2, "DistrictIsPillaged");
    lua_pushboolean(L, pResults->LocationIsContaminated);
    lua_setfield(L, -2, "LocationIsContaminated");
    lua_pushboolean(L, pResults->DistrictIsOccupied);
    lua_setfield(L, -2, "DistrictIsOccupied");
    lua_pushboolean(L, pResults->NeedsGreatWorkBuilding);
    lua_setfield(L, -2, "NeedsGreatWorldBuilding");
    lua_pushboolean(L, pResults->NeedsPlayerRelicSlot);
    lua_setfield(L, -2, "NeedsPlayerRelicSlot");
    lua_pushboolean(L, pResults->NeedsPantheon);
    lua_setfield(L, -2, "Needs Pantheon");
    lua_pushnumber(L, static_cast<double>(pResults->NeededGold.AsFloat()));
    lua_setfield(L, -2, "NeededGold");
    lua_pushboolean(L, pResults->NeedsOwnTile);
    lua_setfield(L, -2, "NeedsOwnTile");
    lua_pushboolean(L, pResults->NeedsUnownedTile);
    lua_setfield(L, -2, "NeedsUnownedTile");
    lua_pushboolean(L, pResults->NeedsEnemyTerritory);
    lua_setfield(L, -2, "NeedsEnemyTerritory");
    lua_pushboolean(L, pResults->NeedsNonHostileTerritory);
    lua_setfield(L, -2, "NeedsNonHostileTerritory");
    lua_pushboolean(L, pResults->NeedsCityStateTerritory);
    lua_setfield(L, -2, "NeedsCityStateTerritory");
    lua_pushboolean(L, pResults->NeedsSuzerainTerritory);
    lua_setfield(L, -2, "NeedsSuzerainTerritory");
    lua_pushboolean(L, pResults->NeedsAdjacentOwnedTile);
    lua_setfield(L, -2, "NeedsAdjacentOwnedTile");
    lua_pushboolean(L, pResults->NeedsVisibleLuxury);
    lua_setfield(L, -2, "NeedsVisibleLuxury");
    lua_pushboolean(L, pResults->NeedsNoMilitaryUnit);
    lua_setfield(L, -2, "NeedsNoMilitaryUnit");
    lua_pushboolean(L, pResults->NeedsMilitaryUnit);
    lua_setfield(L, -2, "NeedsMilitaryUnit");
    lua_pushinteger(L, static_cast<int>(pResults->NeededDomainType));
    lua_setfield(L, -2, "NeededDomainType");
    lua_pushboolean(L, pResults->NeedsAdjacentBarbarian);
    lua_setfield(L, -2, "NeedsAdjacentBarbarian");
    lua_pushinteger(L, static_cast<int>(pResults->NeededMilitaryFormationType));
    lua_setfield(L, -2, "NeedsMilitaryFormationType");
    lua_pushboolean(L, pResults->NeedsIncompleteSpaceRaceProject);
    lua_setfield(L, -2, "NeedsIncompleteSpaceRaceProject");
    lua_pushboolean(L, pResults->NeedsAdjacentMountain);
    lua_setfield(L, -2, "NeedsAdjacentMountain");
    lua_pushboolean(L, pResults->NeedsOnOrAdjacentNaturalWonder);
    lua_setfield(L, -2, "NeedsOnOrAdjacentNaturalWonder");
    lua_pushinteger(L, static_cast<int>(pResults->NeedsOnOrAdjacentFeatureType));
    lua_setfield(L, -2, "NeedsOnOrAdjacentFeatureType");
    lua_pushinteger(L, static_cast<int>(pResults->NeedsCityGreatWorkObjectType));
    lua_setfield(L, -2, "NeedsCityGreatWorkObjectType");
    lua_pushboolean(L, pResults->NeedsIncompleteWonder);
    lua_setfield(L, -2, "NeedsIncompleteWonder");
    lua_pushboolean(L, pResults->NeedsUnitCanGainExperience);
    lua_setfield(L, -2, "NeedsUnitCanGainExperience");
    lua_pushinteger(L, static_cast<int>(pResults->NeededBuildingTheSecond));
    lua_setfield(L, -2, "NeededBuildingTheSecond");
    lua_pushinteger(L, static_cast<int>(pResults->NeededBuildingTheThird));
    lua_setfield(L, -2, "NeededBuildingTheThird");
    lua_pushboolean(L, pResults->NeedsDifferentOwnerTile);
    lua_setfield(L, -2, "NeedsDifferentOwnerTile");
    lua_pushboolean(L, pResults->NeedsResources);
    lua_setfield(L, -2, "NeedsResources");
    lua_pushboolean(L, pResults->NeedsLocation);
    lua_setfield(L, -2, "NeedsLocation");
    lua_pushboolean(L, pResults->NeedsNotPlayed);
    lua_setfield(L, -2, "NeedsNotPlayed");
    lua_pushboolean(L, pResults->NeedsUnitName);
    lua_setfield(L, -2, "NeedsUnitName");
}

// Linux XP2 RVA 0x2d3f000
int32 IWorldBuilderCityManager::lCreate(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) {
            auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
            auto create = instance.Create(static_cast<GameCore::PlayerTypes>(value), plotCoord);
            if (create.IsValid()) {
                lua_pushinteger(L, static_cast<int>(create.GetPlayer()));
                lua_pushinteger(L, create.GetID());
                return 2;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f3f0
int32 IWorldBuilderCityManager::lCreateBuilding(lua_State * L) {
    bool result;
    GetInstance(L, 1, true);
    GameCore::Requirements::Results results;
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 2, nullptr);
    if (cityID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value = lua_tointeger(L, 4);
        GameCore::PlotCoord plotCoord;
        if (lua_gettop(L) >= 5) GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 5, 0, nullptr);
        auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
        result = instance.CreateBuilding(cityID, static_cast<GameCore::BuildingTypes>(numberOrHash), value, plotCoord, &results);
    } else {
        result = false;
    }
    lua_pushboolean(L, result);
    PushRequirementsResults(L, &results);
    return 2;
}

// Linux XP2 RVA 0x2d3f570
int32 IWorldBuilderCityManager::lCreateDistrict(lua_State * L) {
    bool result;
    GetInstance(L, 1, true);
    GameCore::Requirements::Results results;
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 2, nullptr);
    if (cityID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value = lua_tointeger(L, 4);
        GameCore::PlotCoord plotCoord;
        if (lua_gettop(L) >= 5) GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 5, 0, nullptr);
        auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
        result = instance.CreateDistrict(cityID, static_cast<GameCore::DistrictTypes>(numberOrHash), value, plotCoord, &results);
    } else {
        result = false;
    }
    lua_pushboolean(L, result);
    PushRequirementsResults(L, &results);
    return 2;
}

// Linux XP2 RVA 0x2d3ef70
int32 IWorldBuilderCityManager::lGetCity(lua_State * L) {
    if (lua_gettop(L) == 3) {
        GameCore::Player::ComponentID componentID;
        componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        componentID.SetID(lua_tointeger(L, 3));
        if (componentID.IsValid()) {
            auto* city = GameCore::City::CManager::EditCity(componentID);
            if (city) {
                GameCore::Lua::ICity::Push(L, city);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f2d0
int32 IWorldBuilderCityManager::lGetPlotOwner(lua_State * L) {
    auto& instance = GameCore::Map::GetInstance();
    GameCore::PlotCoord plotCoord;
    if (lua_gettop(L) >= 2) {
        int intValue;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, &intValue) && instance.IsPlot(plotCoord)) {
            auto* plot = instance.GetPlot(plotCoord);
            if (plot && plot->IsOwned()) {
                lua_createtable(L, 0, 2);
                lua_pushinteger(L, static_cast<int>(plot->GetOwner()));
                lua_setfield(L, -2, "PlayerID");
                lua_pushinteger(L, plot->GetCityAttributes().GetOwningCity().GetID());
                lua_setfield(L, -2, "CityID");
                return 1;
            }
            lua_pushnil(L);
            return 1;
        }
        lua_pushnil(L);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2d3f0d0
int32 IWorldBuilderCityManager::lRemove(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 0, nullptr);
        if (cityID.IsValid()) {
            GameCore::WorldBuilder::City::Manager::GetInstance().Remove(cityID);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f140
int32 IWorldBuilderCityManager::lRemoveAt(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            auto* cityAt = GameCore::City::CManager::GetCityAt(plotCoord);
            if (cityAt) {
                auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
                instance.Remove(cityAt->GetComponentID());
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f4e0
int32 IWorldBuilderCityManager::lRemoveBuilding(lua_State * L) {
    GetInstance(L, 1, true);
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 1, nullptr);
    lua_pushboolean(L, cityID.IsValid() && GameCore::WorldBuilder::City::Manager::GetInstance().RemoveBuilding(cityID, static_cast<GameCore::BuildingTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x2d3f720
int32 IWorldBuilderCityManager::lGetCityValue(lua_State * L) {
    GameCore::WorldBuilder::ValueEntry * result;
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 1, nullptr);
    if (cityID.IsValid()) {
        GetInstance(L, 1, true);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        if (lua_gettop(L) >= 4) {
            result = const_cast<GameCore::WorldBuilder::ValueEntry *>((lua_isstring(L, 4) != 0 ? &GameCore::WorldBuilder::City::Manager::GetInstance().GetCityValue(cityID, numberOrHash, lua_tostring(L, 4)) : &GameCore::WorldBuilder::City::Manager::GetInstance().GetCityValue(cityID, numberOrHash)));
        } else {
            auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
            result = const_cast<GameCore::WorldBuilder::ValueEntry *>(&instance.GetCityValue(cityID, numberOrHash));
        }
        auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
        scriptSystem->PushDataVariantValue(L, result->GetValue());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f930
int32 IWorldBuilderCityManager::lGetDistrictValue(lua_State * L) {
    GameCore::WorldBuilder::ValueEntry * result;
    GetInstance(L, 1, true);
    auto districtID = GameCore::Lua::Utility::GetDistrictID(L, 2, 1, nullptr);
    if (districtID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        if (lua_gettop(L) >= 4) {
            result = const_cast<GameCore::WorldBuilder::ValueEntry *>((lua_isstring(L, 4) != 0 ? &GameCore::WorldBuilder::City::Manager::GetInstance().GetDistrictValue(districtID, numberOrHash, lua_tostring(L, 4)) : &GameCore::WorldBuilder::City::Manager::GetInstance().GetDistrictValue(districtID, numberOrHash)));
        } else {
            auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
            result = const_cast<GameCore::WorldBuilder::ValueEntry *>(&instance.GetDistrictValue(districtID, numberOrHash));
        }
        auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
        scriptSystem->PushDataVariantValue(L, result->GetValue());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f820
int32 IWorldBuilderCityManager::lSetCityValue(lua_State * L) {
    GetInstance(L, 1, true);
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 1, nullptr);
    if (cityID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        GameCore::WorldBuilder::ValueEntry valueEntry;
        if (lua_isnumber(L, 4) != 0) {
            valueEntry.SetValue(Data::TypedVariant(lua_tointeger(L, 4)));
        } else {
            valueEntry.SetValue(lua_tostring(L, 4));
        }
        GameCore::WorldBuilder::City::Manager::GetInstance().SetCityValue(cityID, numberOrHash, std::move(valueEntry));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3fa20
int32 IWorldBuilderCityManager::lSetDistrictValue(lua_State * L) {
    GetInstance(L, 1, true);
    auto districtID = GameCore::Lua::Utility::GetDistrictID(L, 2, 1, nullptr);
    if (districtID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        GameCore::WorldBuilder::ValueEntry valueEntry;
        if (lua_isboolean(L, 4) != 0) {
            valueEntry.SetValue(Data::TypedVariant(lua_toboolean(L, 4)));
        } else {
            if (lua_isnumber(L, 4) != 0) {
                valueEntry.SetValue(Data::TypedVariant(lua_tointeger(L, 4)));
            } else {
                valueEntry.SetValue(lua_tostring(L, 4));
            }
        }
        auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
        instance.SetDistrictValue(districtID, numberOrHash, std::move(valueEntry));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3fb70
void IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
