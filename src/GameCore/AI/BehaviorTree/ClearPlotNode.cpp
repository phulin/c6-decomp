#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/RemoveImprovement.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Types/Vector.inl"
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
    if (!unit || isHuman) return;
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
