#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9230
unsigned int NavalChooseTargetDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26e9560
unsigned int NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & current, GameCore::AI::BehaviorTree::ACTION_STATE child, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (child == ACTION_STATE::BT_READY) return 0;
    current = child;
    return decision.Jump;
}

// Linux XP2 RVA 0x26e9240
GameCore::AI::BehaviorTree::ACTION_STATE NavalChooseTargetDecorator::Update(
    GameCore::AI::BehaviorTree::DecisionState & decision,
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    GameCore::AI::Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;

    GameCore::AI::BehaviorTree::NavalChooseTargetData & myData = data.NavalChooseTarget;
    ACTION_STATE failOnNoTarget = ACTION_STATE::BT_FAILURE;
    if (myData.FailIfNoTarget.Get()) {
        failOnNoTarget = *myData.FailIfNoTarget.Get()
            ? ACTION_STATE::BT_FAILURE
            : ACTION_STATE::BT_SUCCESS;
    }

    if (myData.ActualDomain == GameCore::DomainTypes{0}) {
        if (myData.DomainString.Get()) {
            myData.ActualDomain = GameCore::Definition::Utility::NameToDomainType(
                GameCore::Utilities::MakeHash(myData.DomainString.Get()->c_str()));
        } else {
            myData.ActualDomain = GameCore::DomainTypes{2};
        }
    }

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    // Linux XP2 RVA 0x26e9e00
    auto domainFilter = [map, myData](const GameCore::AI::AiTarget & target) {
        if (target.TargetType < GameCore::AI::TARGET_CIVILIAN ||
            target.TargetType > GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            return false;
        }
        if (!map->GetPlot(target.Location)) return false;
        return map->GetPlot(target.Location)->IsWater() ==
            (myData.ActualDomain == GameCore::DomainTypes{0});
    };
    const GameCore::AI::TargetList & allTargets = owner.GetTargets().GetTargetList();
    GameCore::AI::TargetList goodTargets = allTargets.Filter(domainFilter);

    GameCore::PlotCoord bestLocation;
    int bestDistance = 0;
    myData.FoundValidTarget = false;
    for (const GameCore::AI::AiTarget & target : goodTargets) {
        const int distance = map->GetPlotDistance(op->GetTargetPoint(), target.Location);
        const bool bestLocationIsValid = bestLocation.IsValid();
        if (distance >= bestDistance) {
            if (bestLocationIsValid) continue;
        }
        bestLocation = target.Location;
        myData.FoundValidTarget = true;
        bestDistance = distance;
    }

    if (bestLocation.IsValid()) {
        decision.StartAt = decision.FirstChild;
        op->SetTargetAndRallyPoints(bestLocation, bestLocation);
        return ACTION_STATE::BT_SUCCESS;
    }
    decision.StartAt = decision.Jump;
    return failOnNoTarget;
}

} // namespace GameCore::AI::BehaviorTree
