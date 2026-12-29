#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d4b10
const char* ChooseCityForBuildingNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ChooseCity;
    output = "";
    if (myData.BuildingList.Get() && myData.BuildingList.Get()->size()) {
        if (result == ACTION_STATE::BT_FAILURE) {
            if (myData.NoTech)
                output = "No tech for: ";
            else
                output = "No city for: ";
            output += Definitions::GetBuildingDefinitions().At(uint(myData.BuildingList.Get()->at(0).Item))->GetBuildingType();
        } else {
            output = "Building: ";
            output += Definitions::GetBuildingDefinitions().At(uint(myData.BuildingList.Get()->at(0).Item))->GetBuildingType();
            if (myData.NeededDistrict.Get() && myData.NeededDistrict.Get()->size()) {
                output += " District: ";
                output += Definitions::GetDistrictDefinitions().At(uint(myData.NeededDistrict.Get()->at(0).Item))->GetDistrictType();
            }
        }
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d4e50
const char* ChooseRailroadTarget::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    if (const auto* goal = data.CityBuildRailroad.NextPlot.Get())
        output.Format("Goal %d %d", goal->x, goal->y);
    else
        output = "NO LOCATION";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
