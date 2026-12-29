#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ClearPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "au/GameCore/AI/BehaviorTree/CheckPlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26debc0
GameCore::AI::BehaviorTree::ACTION_STATE CheckPlotNode::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    GameCore::AI::BehaviorTree::ACTION_STATE,
    bool,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree &) {
    GameCore::AI::BehaviorTree::CheckPlotData & myData = data.CheckPlot;
    myData.BlockingFeature = static_cast<GameCore::FeatureTypes>(-1);
    if (myData.HarvestResource.Get()) *myData.HarvestResource.Get() = false;
    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const GameCore::Map::Plot::Instance * plot =
        GameCore::Context::Globals::GetMap()->GetPlot(*myData.PlotToCheck.Get());
    if (!plot) return ACTION_STATE::BT_FAILURE;

    GameCore::PlotCoord * moveLocation = myData.PlotToMove.Get();
    if (moveLocation) *moveLocation = plot->GetLocation();

    if (myData.BuilderType == static_cast<GameCore::UnitTypes>(0)) {
        const GameCore::Definition::UnitCollection & units =
            GameCore::Definitions::GetUnitDefinitions();
        int cheapestAvailableCost = 0;
        GameCore::UnitTypes cheapestAvailableUnit = static_cast<GameCore::UnitTypes>(-1);
        GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
        if (myData.ImprovementsToCheck.Get() && myData.ImprovementsToCheck.Get()->size() != 0)
            improvement = myData.ImprovementsToCheck.Get()->at(0).Item;

        if (improvement != static_cast<GameCore::ImprovementTypes>(-1)) {
            const GameCore::Definition::Improvement *const & improvementDef =
                GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<unsigned int>(improvement));
            const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & validBuildUnits =
                improvementDef->GetValidBuildUnits();
            for (const GameCore::Definition::Improvement_ValidBuildUnit *const & validBuilder :
                 validBuildUnits) {
                if (!validBuilder) continue;
                const GameCore::Definition::Unit * unit = validBuilder->GetUnitReference();
                const GameCore::UnitTypes builder =
                    static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                const int unitCost = owner.GetUnits().GetCost(builder);
                if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1) ||
                    unitCost < cheapestAvailableCost) {
                    bool isTrainable = false;
                    for (const GameCore::City::Instance & city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanTrain(
                                builder, true, nullptr, static_cast<GameCore::MilitaryFormationTypes>(0), false, false)) {
                            isTrainable = true;
                            break;
                        }
                    }
                    if (!isTrainable) continue;
                    cheapestAvailableUnit = builder;
                    cheapestAvailableCost = unitCost;
                }
            }
            if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1))
                return ACTION_STATE::BT_FAILURE;
        } else {
            for (GameCore::Definition::Unit *const & unit : units) {
                if (unit->GetBuildCharges() <= 0) continue;
                if (!owner.GetUnits().CanEverTrain(
                        static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()))) {
                    continue;
                }
                const int unitCost = owner.GetUnits().GetCost(
                    static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()));
                if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1) ||
                    unitCost < cheapestAvailableCost) {
                    bool isTrainable = false;
                    for (const GameCore::City::Instance & city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanTrain(
                                static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), true, nullptr,
                                static_cast<GameCore::MilitaryFormationTypes>(0), false, false)) {
                            isTrainable = true;
                            break;
                        }
                    }
                    if (!isTrainable) continue;
                    cheapestAvailableUnit =
                        static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                    cheapestAvailableCost = unitCost;
                }
            }
        }

        myData.BuilderType = cheapestAvailableUnit;
        if (myData.BuilderType == static_cast<GameCore::UnitTypes>(-1))
            return ACTION_STATE::BT_ERROR;
    }

    if (myData.BuilderList.Get()) {
        myData.BuilderList.Get()->clear();
        myData.BuilderList.Get()->push_back(
            GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>(
                myData.BuilderType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
    }

    const GameCore::DistrictTypes district =
        myData.DistrictToCheck.Get() && myData.DistrictToCheck.Get()->size() != 0
            ? myData.DistrictToCheck.Get()->at(0).Item : static_cast<GameCore::DistrictTypes>(-1);
    const GameCore::BuildingTypes building =
        myData.BuildingsToCheck.Get() && myData.BuildingsToCheck.Get()->size() != 0
            ? myData.BuildingsToCheck.Get()->at(0).Item : static_cast<GameCore::BuildingTypes>(-1);
    const GameCore::ImprovementTypes improvement =
        myData.ImprovementsToCheck.Get() && myData.ImprovementsToCheck.Get()->size() != 0
            ? myData.ImprovementsToCheck.Get()->at(0).Item : static_cast<GameCore::ImprovementTypes>(-1);

    if (district == static_cast<GameCore::DistrictTypes>(-1) &&
        building == static_cast<GameCore::BuildingTypes>(-1) &&
        improvement == static_cast<GameCore::ImprovementTypes>(-1)) {
        if (!myData.DistrictToCheck.Get() && !myData.BuildingsToCheck.Get() &&
            !myData.ImprovementsToCheck.Get())
            return ACTION_STATE::BT_ERROR;
        return ACTION_STATE::BT_SUCCESS;
    }

    GameCore::Map::Improvement::Builder & builder =
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
    if (district != static_cast<GameCore::DistrictTypes>(-1) &&
        (builder.CanHaveDistrict(plot, district, owner.GetID(), false, false, false, false, nullptr) ||
         plot->GetCityAttributes().GetDistrictType() == district)) {
        return ACTION_STATE::BT_SUCCESS;
    }

    if (building != static_cast<GameCore::BuildingTypes>(-1)) {
        const GameCore::Definition::BuildingReference & bldgDef =
            GameCore::Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned int>(building));
        if (bldgDef->IsRequiresPlacement()) {
            if (builder.CanHaveWonder(plot, building, owner.GetID(),
                                      false, false, false, true, false, nullptr)) {
                return ACTION_STATE::BT_SUCCESS;
            }
        } else if (bldgDef->GetPrereqDistrictReference()) {
            const GameCore::DistrictTypes prereqDistrict =
                static_cast<GameCore::DistrictTypes>(
                    bldgDef->GetPrereqDistrictReference()->GetCollectionIndex());
            if (plot->GetCityAttributes().GetDistrictType() == prereqDistrict ||
                builder.CanHaveDistrict(plot, prereqDistrict, owner.GetID(),
                                        false, false, false, false, nullptr)) {
                return ACTION_STATE::BT_SUCCESS;
            }
        }
    }

    if ((improvement != static_cast<GameCore::ImprovementTypes>(-1) &&
         builder.CanHaveImprovement(plot, improvement, owner.GetID(), false)) ||
        (plot->IsImprovementPillaged() && improvement == plot->GetImprovementType())) {
        if (plot->IsImpassable() && moveLocation) {
            bool ownedAdjacentSpot = false;
            const GameCore::PlayerTypes ownerId = owner.GetID();
            const auto checkForAdjacent = [moveLocation, ownerId, &ownedAdjacentSpot](
                const GameCore::Map::Plot::Instance * adjacent) {
                if (ownedAdjacentSpot) return;
                if (adjacent->IsImpassable()) return;
                if (adjacent->GetUnitCount() != 0) return;
                *moveLocation = adjacent->GetLocation();
                ownedAdjacentSpot = adjacent->GetOwner() == ownerId;
            };
            const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
            map.IterateRing(plot, 1, checkForAdjacent);
        }
        return ACTION_STATE::BT_SUCCESS;
    }

    if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1))
        return ACTION_STATE::BT_FAILURE;
    if (plot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1))
        myData.BlockingFeature = plot->GetFeatureType();
    else if (plot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1) &&
             myData.HarvestResource.Get()) {
        *myData.HarvestResource.Get() = true;
    }

    if (!owner.IsHuman() && plot->GetFeatureType() == static_cast<GameCore::FeatureTypes>(-1) &&
        owner.GetResources().GetVisibleResource(plot->GetResourceType()) == static_cast<GameCore::ResourceTypes>(-1) &&
        plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1))
        return ACTION_STATE::BT_ERROR;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/ClearPlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df560
ACTION_STATE ClearPlotNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    auto& myData = data.ClearPlot;
    const auto* goal = myData.PlotToClear.Get();
    myData.ChosenBuilder = static_cast<GameCore::IDType>(-1);

    GameCore::IdList myUnits;
    if (!myData.BuilderUnit.Get()) {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), myUnits);
    } else {
        const auto* idList = myData.BuilderUnit.Get();
        for (auto it = idList->begin(); it != idList->end(); ++it)
            myUnits.push_back(it->Item);
    }

    bool hasBuilderOnWay = false;
    for (GameCore::IdList::const_iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        auto* unit = owner.GetUnits().Find(*it);
        if (unit && !unit->IsDelayedDeath() && unit->GetBuildCharges() > 0) {
            if (!goal || unit->GetLocation() == *goal ||
                (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(*goal, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = unit->GetID();
                return ACTION_STATE::BT_SUCCESS;
            } else if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(*goal, 1, false, 0, nullptr)) {
                hasBuilderOnWay = true;
            }
        }
    }

    if (hasBuilderOnWay) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26df7d0
void ClearPlotNode::Execute(NodeData& data, BehaviorTree&, Manager&, Player::Instance& player) {
    auto& myData = data.ClearPlot;
    auto* unit = player.GetUnits().Find(myData.ChosenBuilder);
    const bool isHuman = player.IsHuman();
    if (isHuman || !unit) return;
    if (unit->IsDelayedDeath()) return;

    if (static_cast<int>(unit->GetPlot()->GetImprovementType()) != -1) {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::RemoveImprovement::MakeRequest(), Unit::Operations::USE_REQUEST);
    } else if (myData.ResourceHarvesting.Get() && *myData.ResourceHarvesting.Get()) {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::HarvestResource::MakeRequest(), Unit::Operations::USE_REQUEST);
    } else {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::RemoveFeature::MakeRequest(), Unit::Operations::USE_REQUEST);
    }

    if (myData.ReleaseWhenDone.Get() && *myData.ReleaseWhenDone.Get())
        unit->SetAiController(static_cast<GameCore::IDType>(-1));
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "au/GameCore/AI/BehaviorTree/PurchasePlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df930
ACTION_STATE PurchasePlotNode::Update(
    NodeData & data,
    const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    PurchasePlotData & myData = data.PurchasePlot;
    myData.MakeContract = false;

    if (!myData.Position.Get()) return ACTION_STATE::BT_ERROR;
    const bool hasValidPosition = myData.Position.Get()->IsValid();
    ACTION_STATE result = ACTION_STATE::BT_SUCCESS;
    if (!hasValidPosition) return result;

    if (myData.PlotContract && currentTree.GetContract(myData.PlotContract) != nullptr) return ACTION_STATE::BT_RUNNING;

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(*myData.Position.Get());
    const GameCore::PlayerTypes plotOwner = plot->GetOwner();
    const GameCore::PlayerTypes ownerId = owner.GetID();
    result = ACTION_STATE::BT_SUCCESS;
    if (plotOwner == ownerId) return result;
    result = ACTION_STATE::BT_FAILURE;
    if (plotOwner == static_cast<GameCore::PlayerTypes>(-1)) {
        myData.MakeContract = true;
        result = ACTION_STATE::BT_RUNNING;
        return result;
    }
    return result;
}

// Linux XP2 RVA 0x26dfb70
void PurchasePlotNode::Execute(
    NodeData & data,
    BehaviorTree & currentTree,
    Manager &,
    GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    PurchasePlotData & myData = data.PurchasePlot;
    if (!myData.MakeContract) return;
    if (currentTree.GetContract(myData.PlotContract).As<GameCore::AI::Control::PurchasePlotContract>()) return;

    GameCore::AI::Control::Handle contract =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
            GameCore::AI::Control::ContractType::PurchasePlot);
    GameCore::AI::Control::PurchasePlotContract * plotContract =
        contract.As<GameCore::AI::Control::PurchasePlotContract>();
    if (!plotContract) return;

    const GameCore::AI::Control::ControlPriority priority = currentTree.GetRequestPriority();
    contract = plotContract->Initialize(
        *myData.Position.Get(),
        player.GetID(),
        currentTree.GetControlId(),
        static_cast<int>(priority));
    myData.ContractOwner = player.GetID();
    player.GetAiControlManager().SubmitContract(contract);
    currentTree.ManageContract(contract);
    myData.PlotContract = contract->GetId();
    if (myData.Contract.Get()) *myData.Contract.Get() = static_cast<int>(contract->GetId());
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/ReservePlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dfd20
ACTION_STATE ReservePlotNode::Update(NodeData& data, ACTION_STATE, bool,
                                    const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.ReservePlot;
    if (owner.IsHuman())
        return ACTION_STATE::BT_SUCCESS;

    uint tag = myData.ReservationTag.Get()
        ? Utilities::MakeHash(myData.ReservationTag.Get()->c_str()) : 0;
    int value = myData.ReservationValue.Get() ? *myData.ReservationValue.Get() : 0;

    if (myData.CityId != 0 && myData.CityId != UINT32_MAX && myData.ReservedLoc >= 0) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (!pCity)
            return ACTION_STATE::BT_FAILURE;
        auto& ai = pCity->EditCityBuildAI();
        ai.ReleaseReservation(myData.ReservedLoc, currentTree.GetControlId());
    }

    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const auto* plot = Context::Globals::GetMap()->GetPlot(*myData.PlotToCheck.Get());
    if (!plot)
        return ACTION_STATE::BT_FAILURE;

    if (myData.ActualCity.Get() && owner.GetCities().Find(*myData.ActualCity.Get())) {
        myData.CityId = *myData.ActualCity.Get();
    } else {
        IdList cityList;
        owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
        if (cityList.size() == 0) {
            uint plotCity = plot->GetCityAttributes().GetOwningCity().GetID();
            if (plotCity == UINT32_MAX)
                return ACTION_STATE::BT_FAILURE;
            myData.CityId = plotCity;
        } else {
            myData.CityId = cityList.at(0);
        }
    }

    if (plot->GetCityAttributes().GetOwningCity().GetOwner() != owner.GetID())
        return ACTION_STATE::BT_ERROR;

    if (!owner.IsHuman()) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (pCity) {
            auto& ai = pCity->EditCityBuildAI();
            myData.ReservedLoc = ai.TryReservePlot(
                plot->GetLocation(), currentTree.GetControlId(), FixedPoint(value), tag);
            if (myData.ReservedLoc >= 0)
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
