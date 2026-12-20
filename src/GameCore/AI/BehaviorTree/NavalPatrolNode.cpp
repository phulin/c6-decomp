#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9580
ACTION_STATE NavalPatrolNode::Update(NodeData&, const Player::Instance& owner, BehaviorTree& currentTree) {
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    return units.empty() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// XP2 pending 0x26e9600
const char * NavalPatrolNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9600: mov    rdi,rcx
    0x26e9603: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9600);
}

// Linux XP2 RVA 0x26e9610
void NavalPatrolNode::Execute(NodeData&, BehaviorTree& currentTree, Manager&, Player::Instance& player) {
    const auto& config = player.game->GetConfiguration(player.GetID());
    if (config.IsHuman() || config.IsMajor()) return;
    IdList units;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    for (auto id : units) {
        auto* unit = player.EditUnits()->FindByID(id);
        Homeland::Locations forbidden;
        if (!unit || unit->operations.IsDelayedDeath() || !unit->GetLocation().IsValid() ||
            player.GetUnits()->movement.units.at(id).GetMovesRemaining() <= 0) continue;
        const auto target = Homeland::FindExplorationPoint(unit, 0, player, forbidden, true, nullptr);
        player.roster->manager.SetProcessedTurn(id, true);
        if (!target.IsValid()) continue;
        auto& orders = player.game->commands->worlds.formation->operations(*unit);
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, target.x, target.y, 0));
    }
}

} // namespace GameCore::AI::BehaviorTree
