#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d98a0
ACTION_STATE UpgradeUnitsNode::Update(NodeData&, const Player::Instance& owner, BehaviorTree& tree) {
    std::vector<unsigned> ids;
    owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    return ids.empty() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
}

// XP2 pending 0x26d9920
const char * UpgradeUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d9920: mov    rdi,rcx
    0x26d9923: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d9920);
}

// Linux XP2 RVA 0x26d9930
void UpgradeUnitsNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    const auto* flag = data.get<UpgradeUnitsData>().CanDelete.Get();
    const bool canDelete = !flag || *flag;
    auto& game = *player.game;
    if (!player.IsAI(game.config)) return;
    auto& control = player.GetAiControlManager();
    std::vector<unsigned> ids;
    control.GetMyUnits(tree.GetControlId(), ids);
    for (auto id : ids) {
        auto& roster = player.roster->grants;
        auto* unit = roster.FindByID(id);
        if (!unit) continue;
        auto& upgrades = *GameCore::Unit::Upgrade::Manager::Edit(*game.components);
        if (upgrades.CanUpgrade(unit, false, nullptr)) {
            if (player.GetEconomicAI().TryUpgradeUnit(unit) || !canDelete) continue;
            if (upgrades.ResourceForUpgrade(unit) != -1 &&
                (upgrades.experience(*unit).GetLevel() > 1 || roster.GetNumUnitsOfType(unit->GetType()) < 11))
                continue;
        } else if (upgrades.CanUpgrade(unit, true, nullptr)) {
            if (!canDelete) continue;
            const auto* plot = game.map ? unit->GetPlot(*game.map) : nullptr;
            if (!plot || upgrades.lifetime.world.plots.at(plot->index).owner != unit->GetOwner() ||
                upgrades.ResourceForUpgrade(unit) != -1) continue;
        } else {
            control.findUnit(id)->controller = unit->controller = UINT32_MAX;
            player.roster->manager.SetProcessedTurn(id, true);
            if (!canDelete) continue;
        }
        auto request = GameCore::Unit::Commands::Delete::MakeRequest(*game.commands);
        Simulation::UnitCommands::TryUpgradeCommand(upgrades, *unit, request);
    }
}

} // namespace GameCore::AI::BehaviorTree
