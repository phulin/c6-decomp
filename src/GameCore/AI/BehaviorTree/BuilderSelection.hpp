#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace Simulation::BuilderSelection {
using GameCore::AI::BehaviorTree::ACTION_STATE;
using GameCore::AI::BehaviorTree::PriorityList;
using GameCore::IdList;
using GameCore::IDType;

inline IdList candidates(const GameCore::Player::Instance& owner, GameCore::AI::BehaviorTree::BehaviorTree& tree,
                         const PriorityList<unsigned>* list) {
    IdList ids;
    if (list) {
        for (const auto& item : *list) ids.push_back(item.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    }
    return ids;
}

// These leaves prefer the first unit able to act this turn. A later candidate
// can still win after an earlier one used its last move reaching the site.
inline ACTION_STATE select(const GameCore::Player::Instance& owner, const IdList& ids, const PlotCoord* target,
                           bool skipDying, IDType& chosen) {
    using enum ACTION_STATE;
    chosen = UINT32_MAX;
    auto result = BT_FAILURE;
    for (const auto id : ids) {
        const auto* unit = owner.roster->grants.FindByID(id);
        if (!unit || (skipDying && unit->operations.IsDelayedDeath()) ||
            Simulation::Builder::GetBuildCharges(*unit) <= 0) continue;
        if (target && unit->GetLocation() != *target) {
            const auto* planner = unit->GetAiPlanner();
            if (!planner) continue;
            if (!planner->CanReach(*target, 1, true, 0, nullptr)) {
                if (planner->CanReach(*target, 1, false, 0, nullptr)) result = BT_RUNNING;
                continue;
            }
        }
        chosen = unit->GetID();
        return BT_SUCCESS;
    }
    return result;
}

inline void release(const GameCore::Player::Instance& player, IDType id) {
    if (auto* unit = player.roster->grants.FindByID(id)) {
        unit->SetAiController(UINT32_MAX);
        if (auto* view = player.GetAiControlManager().findUnit(id)) view->controller = unit->GetAiController();
    }
}

} // namespace Simulation::BuilderSelection
