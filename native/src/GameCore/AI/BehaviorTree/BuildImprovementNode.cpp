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
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Repair.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3340
ACTION_STATE BuildImprovementNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    BuildImprovementData & myData = data.BuildImprovement;
    const IdPriorityList * workers = myData.WorkerList.Get();
    const ImprovementPriorityList * improvements = myData.ImprovementList.Get();
    myData.Repairing = false;

    GameCore::IdList myUnits;
    if (workers) {
        auto it = workers->begin();
        for (; it != workers->end(); ++it) myUnits.push_back(it->Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    const GameModifierAnalysis & trigger = currentTree.GetTrigger();
    bool isRailroad = trigger.City && trigger.CityId.IsValid();
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;
    if ((!improvements || improvements->size() == 0) && !isRailroad) return ACTION_STATE::BT_FAILURE;
    if (!myData.ImprovementLocation.Get()) return ACTION_STATE::BT_FAILURE;
    const PlotCoord & location = *myData.ImprovementLocation.Get();
    if (!location.IsValid()) return ACTION_STATE::BT_FAILURE;

    PlotCoord builderLocation = myData.BuilderLocation.Get()
        ? *myData.BuilderLocation.Get()
        : location;
    myData.ChosenBuilder = UINT32_MAX;

    Unit::Instance * chosenBuilder = nullptr;
    bool hasUnitOnWay = false;
    auto it = myUnits.begin();
    for (; it != myUnits.end(); ++it) {
        Unit::Instance * builder = owner.GetUnits().Find(*it);
        if (!builder) continue;
        if (builder->GetBuildCharges() <= 0) continue;
        if (builder->GetLocation() == location) {
            chosenBuilder = builder;
            break;
        }
        if (builder->GetAiPlanner() &&
            builder->GetAiPlanner()->CanReach(builderLocation, 1, true, 0, nullptr)) {
            chosenBuilder = builder;
            break;
        }
        if (builder->GetAiPlanner() &&
            builder->GetAiPlanner()->CanReach(builderLocation, 1, false, 0, nullptr)) {
            hasUnitOnWay = true;
        }
    }

    if (chosenBuilder) myData.ChosenBuilder = chosenBuilder->GetID();
    if (myData.ChosenBuilder == UINT32_MAX) {
        return hasUnitOnWay ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
    }

    const Map::Improvement::Builder & improvementBuilder = Context::Globals::GetMap()->GetImprovementBuilder();
    const Map::Plot::Instance * chosenPlot = Context::Globals::GetMap()->GetPlot(location);
    myData.ChosenImprovement = ImprovementTypes(-1);
    if (improvements) {
        auto improvement = improvements->begin();
        for (; improvement != improvements->end(); ++improvement) {
            if (chosenPlot->GetImprovementType() == improvement->Item && chosenPlot->IsImprovementPillaged()) {
                myData.Repairing = true;
                myData.ChosenImprovement = improvement->Item;
                break;
            }
            if (chosenPlot->GetCityAttributes().GetDistrictType() != DistrictTypes(-1)) continue;
            if (!improvementBuilder.CanHaveImprovement(chosenPlot, improvement->Item, owner.GetID(), true)) continue;
            myData.ChosenImprovement = improvement->Item;
            break;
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
