#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Repair.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"
#include "au/GameCore/AI/BehaviorTree/BuildImprovementNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3340
ACTION_STATE BuildImprovementNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    BuildImprovementData & myData = data.BuildImprovement;
    const IdPriorityList * workers = myData.WorkerList.Get();
    const ImprovementPriorityList * improvements = myData.ImprovementList.Get();
    myData.Repairing = false;

    GameCore::IdList myUnits;
    if (workers == nullptr) {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    } else {
        for (auto it = workers->begin(); it != workers->end(); ++it)
            myUnits.push_back(it->Item);
    }

    const GameModifierAnalysis & trigger = currentTree.GetTrigger();
    bool isRailroad = trigger.City && trigger.CityId.IsValid();
    if (myUnits.size() == 0 ||
        ((improvements == nullptr || improvements->size() == 0) && !isRailroad))
        return ACTION_STATE::BT_FAILURE;
    if (!myData.ImprovementLocation.Get()) return ACTION_STATE::BT_FAILURE;
    const PlotCoord & location = *myData.ImprovementLocation.Get();
    if (!location.IsValid()) return ACTION_STATE::BT_FAILURE;

    PlotCoord builderLocation = myData.BuilderLocation.Get()
        ? *myData.BuilderLocation.Get()
        : location;
    myData.ChosenBuilder = UINT32_MAX;

    Unit::Instance * chosenBuilder = nullptr;
    bool hasUnitOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        Unit::Instance * builder = owner.GetUnits().Find(*it);
        if (builder != nullptr && builder->GetBuildCharges() > 0) {
            if (builder->GetLocation() == location ||
                (builder->GetAiPlanner() != nullptr &&
                 builder->GetAiPlanner()->CanReach(builderLocation, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = builder->GetID();
                chosenBuilder = builder;
                break;
            } else if (builder->GetAiPlanner() != nullptr &&
                       builder->GetAiPlanner()->CanReach(builderLocation, 1, false, 0, nullptr)) {
                hasUnitOnWay = true;
            }
        }
    }

    if (myData.ChosenBuilder == UINT32_MAX) {
        if (hasUnitOnWay) return ACTION_STATE::BT_RUNNING;
        return ACTION_STATE::BT_FAILURE;
    }

    const Map::Improvement::Builder & improvementBuilder = Context::Globals::GetMap()->GetImprovementBuilder();
    const Map::Plot::Instance * chosenPlot = Context::Globals::GetMap()->GetPlot(location);
    myData.ChosenImprovement = ImprovementTypes(-1);
    if (improvements != nullptr) {
        for (auto improvement = improvements->begin(); improvement != improvements->end(); ++improvement) {
            if (chosenPlot->GetImprovementType() == improvement->Item && chosenPlot->IsImprovementPillaged()) {
                myData.Repairing = true;
                myData.ChosenImprovement = improvement->Item;
                break;
            }
            if (chosenPlot->GetCityAttributes().GetDistrictType() == DistrictTypes(-1) &&
                improvementBuilder.CanHaveImprovement(chosenPlot, improvement->Item, owner.GetID(), true)) {
                myData.ChosenImprovement = improvement->Item;
                break;
            }
        }
    }

    if (myData.ChosenImprovement == ImprovementTypes(-1) && !isRailroad) {
        chosenBuilder->SetAiController(UINT32_MAX);
        return ACTION_STATE::BT_FAILURE;
    }
    if (!myData.Release.Get() || *myData.Release.Get()) chosenBuilder->SetAiController(UINT32_MAX);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d37e0
void BuildImprovementNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    const GameModifierAnalysis & trigger = currentTree.GetTrigger();
    const bool isRailroad = trigger.City && trigger.CityId.IsValid();
    if (player.IsHuman()) return;

    BuildImprovementData & myData = data.BuildImprovement;
    Unit::Instance * unit = player.GetUnits().Find(myData.ChosenBuilder);
    const PlotCoord & location = *myData.ImprovementLocation.Get();
    const PlotCoord builderLocation = myData.BuilderLocation.Get()
        ? *myData.BuilderLocation.Get()
        : location;
    if (!unit) return;
    if (unit->IsDelayedDeath()) return;
    if (!(unit->GetLocation() == builderLocation)) return;

    if (myData.ChosenImprovement == ImprovementTypes(-1)) {
        if (!isRailroad) return;
        Unit::Operations::Request request;
        Unit::Operations::XP2::BuildRoute::MakeRequest(&request);
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        return;
    }

    Unit::Operations::Request request;
    if (location == builderLocation) {
        if (myData.Repairing) {
            Unit::Operations::Repair::MakeRequest(myData.ChosenImprovement, &request);
        } else {
            Unit::Operations::BuildImprovement::MakeRequest(myData.ChosenImprovement, &request);
        }
    } else {
        Unit::Operations::XP2::BuildImprovementAdjacent::MakeRequest(myData.ChosenImprovement, location, &request);
    }
    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
}

} // namespace GameCore::AI::BehaviorTree
