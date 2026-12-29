#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtChooseCityForBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "au/GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d4670
ACTION_STATE ChooseCityForBuildingNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                               BehaviorTree &) {
    ChooseCityData & myData = data.ChooseCity;
    const BuildingPriorityList * buildings = myData.BuildingList.Get();
    myData.NoTech = false;
    if (!buildings) return ACTION_STATE::BT_ERROR;
    if (buildings->size() == 0 || !myData.ChosenCityId.Get()) return ACTION_STATE::BT_FAILURE;

    const auto & buildingDefinitions = Definitions::GetBuildingDefinitions();
    BuildingTypes building = BuildingTypes(-1);
    for (size_t i = 0; i < buildings->size(); ++i) {
        const Definition::Building * definition =
            buildingDefinitions.At(static_cast<unsigned int>(buildings->at(i).Item));
        if (owner.GetTechs().HasTechFor(buildings->at(i).Item) &&
            owner.GetCulture().HasCivicsFor(buildings->at(i).Item)) {
            building = BuildingTypes(definition->GetCollectionIndex());
            break;
        }
    }
    if (building == BuildingTypes(-1)) {
        myData.NoTech = true;
        return ACTION_STATE::BT_FAILURE;
    }

    Definitions::GetDistrictDefinitions();
    const Definition::Building * definition = buildingDefinitions.At(static_cast<unsigned int>(building));
    const Definition::District * districtDefinition = definition->GetPrereqDistrictReference();
    if (!districtDefinition) districtDefinition = definition->GetAdjacentDistrictReference();
    const DistrictTypes district =
        districtDefinition ? DistrictTypes(districtDefinition->GetCollectionIndex()) : DistrictTypes(-1);

    const Player::Cities & cities = owner.GetCities();
    auto city = cities.Begin();
    const City::Instance * chosenCity = nullptr;
    int fewestTurns = 0;
    PlotCoord unused;
    bool chosenHasDistrict = false;
    for (; city != cities.End(); ++city) {
        const bool hasDistrict = district == DistrictTypes(-1) ||
            city->GetDistricts().GetNumDistrictsOfType(district, false, true) > 0;
        PlotCoord districtLocation;
        const Map::Plot::Instance * plot = nullptr;
        if (definition->IsRequiresPlacement()) {
            plot = city->GetCityBuildAI().GetBestLocationFor(building, &districtLocation, nullptr);
            if (!plot) continue;
        } else if (!hasDistrict) {
            plot = city->GetCityBuildAI().GetBestLocationFor(district, false);
            if (!plot) continue;
            districtLocation = plot->GetLocation();
        }
        if (chosenCity && ((chosenHasDistrict && !hasDistrict) ||
                           fewestTurns <= (*city).GetBuildQueue().GetTurnsLeft())) continue;

        chosenCity = &*city;
        fewestTurns = (*city).GetBuildQueue().GetTurnsLeft();
        if (plot) {
            if (myData.WonderLocation.Get()) *myData.WonderLocation.Get() = plot->GetLocation();
            if (myData.DistrictLocation.Get()) *myData.DistrictLocation.Get() = districtLocation;
        }
        chosenHasDistrict = hasDistrict;
    }
    if (!chosenCity) return ACTION_STATE::BT_FAILURE;

    *myData.ChosenCityId.Get() = chosenCity->GetID();
    if (myData.NeededDistrict.Get()) {
        if (district == DistrictTypes(-1) || chosenCity->GetDistricts().GetNumDistrictsOfType(district, false, true) > 0)
            myData.NeededDistrict.Get()->clear();
        else
            myData.NeededDistrict.Get()->push_back({district, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY});
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "au/GameCore/AI/BehaviorTree/ChooseRailroadTarget.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d4c80
ACTION_STATE ChooseRailroadTarget::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                          BehaviorTree & currentTree) {
    CityBuildRailroadData & myData = data.CityBuildRailroad;
    if (!myData.OriginCity) {
        const GameModifierAnalysis & trigger = currentTree.GetTrigger();
        if (!trigger.City || trigger.CityId.IsInvalid()) return ACTION_STATE::BT_ERROR;
        myData.OriginCity = trigger.City->GetID();
        myData.DestinationCity = trigger.CityId.GetID();
    }
    PlotCoord * nextPlot = myData.NextPlot.Get();
    if (!nextPlot) return ACTION_STATE::BT_ERROR;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;

    const ::GameCore::Trade::Manager & trade = ::GameCore::Trade::Manager::Get();
    const Map::Instance * map = Context::Globals::GetMap();
    const ::GameCore::Trade::PlotIndexArray * path =
        trade.GetExistingPath(Player::CityID(owner.GetID(), myData.OriginCity),
                              Player::CityID(owner.GetID(), myData.DestinationCity));
    if (!path) return ACTION_STATE::BT_FAILURE;

    for (const int & plotIndex : *path) {
        const Map::Plot::Instance * plot = map->GetPlot(plotIndex);
        if (static_cast<int>(plot->GetRouteType()) < 4) {
            *nextPlot = plot->GetLocation();
            return ACTION_STATE::BT_RUNNING;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
