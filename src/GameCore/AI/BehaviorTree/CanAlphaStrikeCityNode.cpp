#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "RecycledIDContainer.hpp"
#include "Simulation/OperationActors.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4bc0
ACTION_STATE CanAlphaStrikeCityNode::Update(NodeData&, ACTION_STATE, bool, const Player::Instance& owner,
                                            BehaviorTree& tree) {
    using enum ACTION_STATE;
    const auto* operation = tree.GetOperation();
    if (!operation || !Simulation::operationNpc(owner.game->GetConfiguration(owner.id)) ||
        operation->IsFinished()) return BT_FAILURE;
    const auto point = operation->GetTargetPoint();
    if (!point.IsValid()) return BT_FAILURE;
    auto& game = *owner.game;
    const auto* builder = game.map_instance ? &game.map_instance->GetImprovementBuilder() : game.GetSignals().build;
    const auto* plot = builder ? builder->yields.map.GetPlot(point) : nullptr;
    if (!plot) return BT_FAILURE;
    const auto id = Simulation::TeleportOperations::GetOwningCity(builder->yields.plots.at(plot->index));
    const auto* city = City::CManager::GetCity(id, *builder);
    const auto* center = city ? city->GetDistrict() : nullptr;
    if (!center || !center->defenses) return BT_FAILURE;
    const auto target = center->GetComponentID(builder->yields);
    const auto type = owner.GetTargets().resolve("TARGET_ENEMY_COMBAT_DISTRICT");
    int damage = 0;
    for (const auto& team : *operation) {
        Tactical::UnitList units;
        units.reserve(team.size());
        for (auto member : team) {
            const auto* roster = owner.GetUnits();
            const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(roster->units, member);
            if (!unit || unit->operations.IsDelayedDeath() ||
                !roster->movement.units.at(unit->GetID()).CanMove()) continue;
            if (const auto* planner = unit->GetAiPlanner()) {
                const auto* info = planner->TargetInfo(target, type);
                if (info && info->NumAttackPositions > 0) {
                    const int best = *std::max_element(info->ExpectedDamage, info->ExpectedDamage + info->NumAttackPositions);
                    damage = int(unsigned(damage) + unsigned(best));
                }
            }
            units.push_back(unit);
        }
    }
    constexpr auto garrison = Simulation::Defense::garrison;
    const int maximum = center->defenses->GetMaxDamage(garrison, 0);
    const int remaining = int(unsigned(maximum) - unsigned(center->defenses->GetDamage(garrison)));
    return float(damage) >= 0.5f * float(remaining) ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26f4ea0
const char * CanAlphaStrikeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ea0: cmp    esi,0x1
    0x26f4ea3: lea    rcx,[rip+0x8115be]        # 2f06468 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x388>
    0x26f4eaa: lea    rax,[rip+0x8115c8]        # 2f06479 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x399>
    0x26f4eb1: cmove  rax,rcx
    0x26f4eb5: ret
    */
    xp2::unimplemented(0x26f4ea0);
}

} // namespace GameCore::AI::BehaviorTree
