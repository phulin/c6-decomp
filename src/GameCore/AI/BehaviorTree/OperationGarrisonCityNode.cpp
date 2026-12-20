#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "Simulation/OperationActors.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f62b0
ACTION_STATE OperationGarrisonCityNode::Update(NodeData&, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    const auto* operation = tree.GetOperation();
    if (!operation || !Simulation::operationNpc(owner.game->GetConfiguration(owner.id))) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    IdList ids;
    owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    return ids.empty() ? BT_FAILURE : BT_RUNNING;
}

// XP2 pending 0x26f6350
const char * OperationGarrisonCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6350: mov    rdi,rcx
    0x26f6353: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f6350);
}

// Linux XP2 RVA 0x26f6360
void OperationGarrisonCityNode::Execute(NodeData&, BehaviorTree& tree, Manager&, Player::Instance& player) {
    const auto* operation = tree.GetOperation();
    const auto& actor = player.game->GetConfiguration(player.id);
    if (!operation || actor.IsHuman() || !Simulation::operationNpc(actor)) return;
    const auto target = operation->GetTargetPoint();
    IdList ids;
    player.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);

    auto& grants = *player.game->grants;
    const auto stats = [&](const Unit::Instance& unit) -> Simulation::Stats::Unit {
        const auto& row = grants.types.at(unit.GetType());
        return {unit.health, unit.GetType(), row.domain, row.ranged, row.bombard,
                unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
    };
    Unit::Instance* incumbent = nullptr;
    Unit::Instance* candidate = nullptr;
    int currentMelee = 0, currentRanged = 0, bestMelee = 0, bestRanged = 0;
    for (auto id : ids) {
        auto* unit = player.EditUnits()->FindByID(id);
        if (!unit) continue;
        if (unit->GetLocation() == target) {
            incumbent = unit;
            currentMelee = unit->health.GetCombat(false);
            currentRanged = std::max(stats(*unit).GetRangedCombat(), int(unsigned(stats(*unit).GetBombardCombat()) - 5));
            continue;
        }
        const auto* planner = unit->GetAiPlanner();
        if (!planner || !planner->CanReach(target, 1, false, 0, nullptr)) continue;
        const int ranged = stats(*unit).GetRangedCombat();
        if (ranged > bestRanged && ranged > currentRanged) {
            bestRanged = ranged;
            candidate = unit;
        } else {
            const int bombard = int(unsigned(stats(*unit).GetBombardCombat()) - 5);
            if (!currentRanged && bombard > bestRanged) {
                bestRanged = bombard;
                candidate = unit;
            }
        }
        const int melee = unit->health.GetCombat(false);
        if (melee > bestMelee && melee > currentMelee) {
            bestMelee = melee;
            // 0x26f6553..0x26f6563 raises the comparison score but only
            // installs a melee candidate when no earlier unit was selected.
            if (!candidate && !bestRanged && !currentRanged) candidate = unit;
        }
    }
    bool fortify = true;
    for (const auto& team : *operation)
        if (team.GetStrengthAdvantage() > 10) fortify = false;

    auto& orders = *player.game->commands->worlds.formation;
    if (!incumbent) {
        for (const auto& key : grants.occupants.GetUnits(target, 0u)) {
            auto* unit = orders.lifetime.EditUnit(key);
            if (!unit) continue;
            const int category = Simulation::Harvest::GetFormationClass(grants, *unit);
            if (category == 0 || category == 3) {
                // XP2 leaves both comparison scores at zero on this path.
                incumbent = unit;
                break;
            }
        }
    }
    const auto processed = [&](Unit::Instance& unit) {
        grants.game.players.at(unit.GetOwner()).roster->manager.SetProcessedTurn(unit.GetID(), true);
    };
    using namespace Unit::Operations;
    if (!incumbent) {
        if (!candidate) return;
        processed(*candidate);
        auto& move = orders.operations(*candidate);
        const auto& rules = *move.moves->placement_rules;
        const auto layer = candidate->GetLocationLayer(grants.occupants);
        if (rules.GetFriendlyUnitsOfTypeCount(move.unit, rules.occupants(target, layer), false)) return;
        move.Add(MoveTo::MakeRequest(move.context, target.x, target.y, 0));
        if (candidate->GetLocation() == target && !stats(*candidate).GetRangedCombat())
            orders.lifetime.FinishMoves(*candidate);
        return;
    }
    processed(*incumbent);
    if (candidate && (bestRanged > currentRanged || (currentRanged <= 0 && bestMelee > currentMelee))) {
        processed(*candidate);
        PlotCoord approach;
        candidate->GetAiPlanner()->CanReach(target, 1, true, 1, &approach);
        auto& move = orders.operations(*candidate);
        if (approach.IsValid() && approach != candidate->GetLocation())
            move.Add(MoveTo::MakeRequest(move.context, approach.x, approach.y, 0));
        move.Add(SwapUnits::MakeRequest(*move.context.registry, target.x, target.y, 0));
        if (candidate->GetLocation() == target) orders.lifetime.FinishMoves(*candidate);
        candidate->SetAIType(UnitAITypes{4});
        incumbent->SetAIType(UnitProduction::DefaultUnitAi(UnitTypes(incumbent->GetType())));
        return;
    }
    if (fortify && !incumbent->range) {
        auto& hold = orders.operations(*incumbent);
        hold.Add(Fortify::MakeRequest(hold.context));
        orders.lifetime.FinishMoves(*incumbent);
    }
    incumbent->SetAIType(UnitAITypes{4});
}

} // namespace GameCore::AI::BehaviorTree
