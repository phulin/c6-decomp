#include "GameCore/AI/Planning/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CombatOrderVector.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/NavalPillageNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9810
ACTION_STATE NavalPillageNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26e98a0
void NavalPillageNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> unitList;
    for (unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
            unitList.push_back(unit);
        }
    }

    GameCore::AI::CombatOrderVector combatOrders;
    for (const GameCore::Unit::Instance *& unit : unitList) {
        if (!unit) continue;
        if (unit->IsDelayedDeath()) continue;
        if (!unit->CanMove()) continue;
        if (!unit->GetAiPlanner()) continue;

        bool hasAttacked = false;
        for (const GameCore::AI::Planning::Instance::TargetInformation & target :
             unit->GetAiPlanner()->GetPotentialTargets()) {
            if (target.TargetType != GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                target.NumAttackPositions <= 0) {
                continue;
            }

            hasAttacked = true;
            GameCore::AI::TargetList targets;
            targets = player.GetTargets().GetTargetList().Filter(
                [target](const GameCore::AI::AiTarget & candidate) {
                    return candidate.TargetId == target.TargetId;
                });
            player.GetTacticalAI().PlanCombatMoves(unitList, targets, combatOrders, false, true);
            player.GetTacticalAI().ExecuteAttack(combatOrders);
            break;
        }

        if (!hasAttacked && unit->GetRange() > 0) {
            for (const GameCore::AI::Planning::Instance::TargetInformation & target :
                 unit->GetAiPlanner()->GetPotentialTargets()) {
                if (target.TargetType < GameCore::AI::TARGET_LOW_PRIORITY_UNIT ||
                    target.TargetType > GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
                    continue;
                }

                GameCore::AI::TargetList targets;
                targets = player.GetTargets().GetTargetList().Filter(
                    [target](const GameCore::AI::AiTarget & candidate) {
                        return candidate.TargetId == target.TargetId;
                    });
                player.GetTacticalAI().PlanCombatMoves(unitList, targets, combatOrders, false, true);
                player.GetTacticalAI().ExecuteAttack(combatOrders);
                break;
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
