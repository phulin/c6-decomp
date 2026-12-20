#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f2060
ACTION_STATE OperationAttackTarget::Update(NodeData&, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    const auto* operation = tree.GetOperation();
    if (!operation) return BT_ERROR;
    if (operation->IsFinished()) return BT_SUCCESS;
    IdList units;
    owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), units);
    return units.empty() ? BT_FAILURE : BT_RUNNING;
}

// XP2 pending 0x26f2100
const char * OperationAttackTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f2100: mov    rdi,rcx
    0x26f2103: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f2100);
}

// Linux XP2 RVA 0x26f2110
void OperationAttackTarget::Execute(NodeData&, BehaviorTree& tree, Manager&, Player::Instance& player) {
    using Unit::Operations::MoveTo;
    using Unit::Operations::RangeAttack;
    const auto* operation = tree.GetOperation();
    auto& game = *player.game;
    const auto& config = game.GetConfiguration(player.id);
    if (!operation || config.IsHuman() || (!config.IsMinor() && config.level != Simulation::Initialization::barbarian))
        return;

    const auto& map = *game.map;
    const auto find = [&](unsigned id) {
        auto* unit = player.EditUnits()->FindByID(id);
        return unit && !unit->operations.IsDelayedDeath() ? unit : nullptr;
    };
    const auto moving = [&](const Unit::Instance& unit) -> const auto& {
        return player.GetUnits()->movement.units.at(unit.GetID());
    };
    const auto processed = [&](const Unit::Instance& unit) {
        player.roster->manager.SetProcessedTurn(unit.GetID(), true);
    };
    const auto formations = [&]() -> Simulation::FormationCommands::State& {
        if (!game.commands || !game.commands->worlds.formation)
            throw std::logic_error("operation attack requires live unit orders");
        return *game.commands->worlds.formation;
    };
    const auto move = [&](Unit::Instance& unit, const PlotCoord& to, int flags) {
        auto& orders = formations().operations(unit);
        orders.Add(MoveTo::MakeRequest(orders.context, to.x, to.y, flags));
    };
    for (const auto& team : *operation) {
        const auto& target = team.GetOpPosition(Operation::OPERATION_POINTS{1});
        if (!target.IsValid()) return;
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || moving(*unit).GetMovesRemaining() <= 0) continue;
            const int range = std::max(1, unit->range);
            const int distance = map.GetPlotDistance(unit->GetLocation(), target);
            if (distance > range) {
                auto approach = PlotCoord::Default();
                const auto* planner = unit->GetAiPlanner();
                if (planner && planner->CanReach(target, 2, false, range, &approach))
                    move(*unit, approach, 0x10);
                else
                    move(*unit, target, 0x10);
            } else if (!distance) {
                auto& orders = formations().operations(*unit);
                Unit::Commands::Request request;
                request.runtime_id = game.commands->GetHandlerIDFromHash(Simulation::UnitCommands::disperse_clan);
                Simulation::UnitCommands::Actor actor{orders, *unit, nullptr, &game.processor};
                if (game.commands->CanStart(actor, request)) game.commands->Start(actor, request);
            }
            processed(*unit);
        }

        // Re-read positions and movement after every member has approached.
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || moving(*unit).GetMovesRemaining() <= 0) continue;
            auto destination = PlotCoord::Default();
            if (const auto* planner = unit->GetAiPlanner()) {
                int turn = 0;
                for (const auto& candidate : planner->GetPotentialTargets()) {
                    if (candidate.TargetLocation != target) continue;
                    for (int i = 0; i < candidate.NumAttackPositions; ++i) {
                        if (destination.IsValid() && candidate.AttackTurn[i] >= turn) continue;
                        turn = candidate.AttackTurn[i];
                        destination = candidate.AttackPositions[i];
                        if (destination == unit->GetLocation()) {
                            turn = 0;
                            break;
                        }
                    }
                }
                if (!destination.IsValid() || !turn) continue;
            } else {
                const int distance = map.GetPlotDistance(unit->GetLocation(), target);
                if (!((unit->range == 0 && distance >= 2) || (unit->range > 0 && distance > unit->range)))
                    continue;
                destination = target;
            }
            processed(*unit);
            move(*unit, destination, 0);
        }
    }

    // The occupied-plot gate is sampled once per team, before any of its shots.
    for (const auto& team : *operation) {
        const auto& target = team.GetOpPosition(Operation::OPERATION_POINTS{1});
        if (game.grants->occupants.GetUnitCount(target) <= 0) continue;
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || !moving(*unit).CanMove() || unit->range <= 0 || moving(*unit).GetMovesRemaining() <= 0)
                continue;
            auto& orders = formations().operations(*unit);
            const auto* registry = game.operations ? game.operations : orders.context.registry;
            if (!registry) throw std::logic_error("operation attack requires a unit operation registry");
            Simulation::SkipTurn::Request request;
            RangeAttack::MakeRequest(*registry, target, request);
            orders.Add(request);
            formations().lifetime.FinishMoves(*unit);
            processed(*unit);
        }
    }

    for (const auto& team : *operation) {
        const auto& target = team.GetOpPosition(Operation::OPERATION_POINTS{1});
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || !moving(*unit).CanMove() || moving(*unit).GetMovesRemaining() <= 0) continue;
            processed(*unit);
            move(*unit, target, 0x10);
            formations().lifetime.FinishMoves(*unit);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
