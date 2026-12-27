#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/DistrictPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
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
