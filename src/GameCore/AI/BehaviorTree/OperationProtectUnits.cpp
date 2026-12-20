#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "RecycledIDContainer.hpp"
#include "Simulation/UnitPromotionChoice.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
bool protectionOwner(const Player::Instance& player) {
    const auto& config = player.game->GetConfiguration(player.id);
    return !config.IsHuman() && (config.IsMinor() || config.level == Simulation::Initialization::barbarian);
}

float protectionFraction(const OperationProtectUnitsData& fields) {
    const auto* percent = fields.ProtectPercent.Get();
    // Update's constant at 0x2f06164 is the rounded product, one ULP below 0.33f.
    return float(percent ? *percent : 33) * 0.01f;
}

bool needsHealing(const Unit::Instance& unit, float fraction) {
    return float(unit.health.damage) >= float(unit.health.max_damage) * fraction;
}

int protectionBombard(const Unit::Instance& unit, const Simulation::Initialization::StartingGrants& grants) {
    const auto& row = grants.types.at(unit.GetType());
    return Simulation::Stats::Unit{unit.health, unit.GetType(), row.domain, row.ranged, row.bombard,
                                   unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()}.GetBombardCombat();
}

void promoteInOperation(Player::Instance& player, Unit::Instance& unit, std::optional<int> horizon) {
    if (!unit.GetExperience().CanPromote()) return;
    const auto choice = Simulation::ChooseUnitPromotion(player, unit, horizon);
    if (choice == UnitPromotionTypes{-1}) return;

    auto& commands = *player.game->commands;
    Unit::Commands::Request command;
    Unit::Commands::Promote::MakeRequests(commands, int(choice), command);
    auto& state = *commands.worlds.formation;
    Simulation::UnitCommands::Actor actor{state.operations(unit), unit};
    actor.operations.Clear();
    Simulation::UnitCommands::Promotions promotions{unit.EditExperience(), state.military(player.id).health,
        Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED()};
    promotions.signals = player.game->signals.get();
    actor.promotions = &promotions;
    if (commands.CanStart(actor, command, false, nullptr)) commands.Start(actor, command);
    player.roster->manager.SetProcessedTurn(unit.GetID(), true);
}

void protectionMove(Unit::Operations::Manager& orders, PlotCoord location, int layer) {
    if (!orders.moves || !orders.moves->placement_rules)
        throw std::logic_error("operation protection needs formation placement");
    const auto& rules = *orders.moves->placement_rules;
    if (rules.GetFriendlyUnitsOfTypeCount(rules.occupants(location, layer), false))
        orders.Add(Unit::Operations::SwapUnits::MakeRequest(*orders.context.registry, location.x, location.y, 0));
    else
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, location.x, location.y, 0));
}

void protectionPillage(Unit::Instance& unit, Unit::Operations::Manager& orders) {
    using Unit::Operations::Pillage;
    const auto request = Pillage::MakeRequest(orders.context);
    if (request.runtime_id == -1 || !orders.CanStart(request)) return;
    const auto& world = dynamic_cast<const Pillage&>(*orders.FindHandler(request.runtime_id)).world;
    const auto& yields = world.build.yields;
    const auto& tile = yields.plots.at(yields.map.GetPlotIndex(unit.GetLocation()));
    const int district = tile.GetDistrictType(), improvement = tile.GetImprovementType();
    if (district != -1 ? world.CalculateDistrictPlunder(&unit, district) > 0
                       : improvement != -1 && world.CalculateImprovementPlunder(&unit, improvement) > 0)
        orders.Add(Pillage::MakeRequest(orders.context));
}
} // namespace


// Linux XP2 RVA 0x26f2f30
GameCore::AI::BehaviorTree::ACTION_STATE OperationProtectUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    const auto* operation = currentTree.GetOperation();
    if (!operation || !protectionOwner(owner)) return BT_FAILURE;
    auto& fields = data.get<OperationProtectUnitsData>();
    const float fraction = protectionFraction(fields);
    fields.EndangeredUnits = false;
    const auto& influence = owner.GetInfluenceMap();
    for (const auto& team : *operation) {
        if (!team.GetEndangeredMembers().empty()) {
            fields.EndangeredUnits = true;
            continue;
        }
        for (auto id : team) {
            const auto& roster = *owner.GetUnits();
            const auto* unit = roster.units.Slots().Find(id);
            if (!unit || unit->operations.IsDelayedDeath() || !unit->GetLocation().IsValid()) continue;
            const auto key = unit->GetID();
            // Update tests exposed land units even on land. Execute also requires water.
            if (!needsHealing(*unit, fraction)) {
                if (roster.movement.units.at(key).GetDomain() != 2 ||
                    roster.movement.GetFormation(key)->IncludesUnitOfClass(*owner.game->grants, 3)) continue;
                const auto* plot = unit->GetPlot(*owner.game->map);
                if (!plot || influence.GetInfluence(plot->index) <= 0) continue;
            }
            fields.EndangeredUnits = true;
            break;
        }
    }
    return BT_SUCCESS;
}

// XP2 pending 0x26f3130
const char * OperationProtectUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f3130: mov    rdi,rcx
    0x26f3133: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f3130);
}

// Linux XP2 RVA 0x26f3140
void OperationProtectUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance & player) {
    auto* operation = currentTree.EditOperation();
    if (!operation || !protectionOwner(player)) return;
    const auto& map = *player.game->map;
    const auto& influence = player.GetInfluenceMap();
    const auto& target = operation->GetTargetPoint();
    const auto& fields = data.get<OperationProtectUnitsData>();
    const float fraction = protectionFraction(fields);
    const auto* range = fields.ProtectOutsideRange.Get();
    const int minimum = range ? *range : -1;
    if (!fields.EndangeredUnits) return;
    // The mutable iterators dirty the team archive even for an empty operation.
    auto teamIt = operation->begin();
    const auto end = operation->end();
    if (teamIt == end) return;

    auto& roster = *player.EditUnits();
    auto& grants = *player.game->grants;
    auto& state = *player.game->commands->worlds.formation;
    const auto& cities = state.lifetime.world;
    const auto outside = [&](const Unit::Instance& unit) {
        return minimum < 0 || map.GetPlotDistance(target, unit.GetLocation()) >= minimum;
    };
    const auto retreat = [&](Unit::Instance& unit, bool swap, PlotCoord goal, int reserve) {
        const auto* formation = roster.movement.GetFormation(unit.GetID());
        const auto moves = FixedPointT<8>::FromRaw(formation->GetMovesRemaining());
        const auto* safest = influence.GetSafestMovePlotFor(&unit, moves, nullptr, swap, goal, reserve);
        player.roster->manager.SetProcessedTurn(unit.GetID(), true);
        return safest;
    };
    const auto moveTowardGoal = [&](Unit::Instance& unit, bool founder, int reserve) {
        const auto* safest = retreat(unit, founder, operation->GetTargetPoint(), reserve);
        const int layer = unit.GetLocationLayer(grants.occupants);
        if (!safest) return;
        const auto destination = safest->plot.GetLocation();
        auto& orders = state.operations(unit);
        protectionMove(orders, destination, layer);
        if (!orders.unit.GetMovesRemaining() || destination == unit.GetLocation())
            state.lifetime.FinishMoves(unit);
    };

    for (; teamIt != end; ++teamIt) {
        auto& team = *teamIt;
        (void)team.GetStrengthAdvantage();
        for (auto id : team.GetEndangeredMembers()) {
            auto* unit = roster.units.Slots().Find(id);
            if (!unit || !outside(*unit) || protectionBombard(*unit, grants) > 0) continue;
            const bool reserve = unit->GetExperience().CanPromote() && needsHealing(*unit, fraction);
            const bool founder = cities.founders.contains(unit->GetType());
            if ((founder && unit->GetLocation() == operation->GetTargetPoint()) ||
                unit->operations.IsDelayedDeath() || roster.movement.units.at(unit->GetID()).GetMovesRemaining() <= 0) continue;
            const auto* plot = unit->GetPlot(map);
            if (!plot || cities.plots.at(plot->index).city) continue;
            moveTowardGoal(*unit, founder, reserve);
        }

        std::optional<int> horizon;
        if (auto* game = Context::Globals::GetGame(); game && game->global_ai)
            horizon = game->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
        std::vector<Unit::Instance*> release;
        for (auto id : team) {
            auto* unit = roster.units.Slots().Find(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto key = unit->GetID();
            const auto& moving = roster.movement.units.at(key);
            if (moving.GetMovesRemaining() <= 0) continue;
            const auto* plot = unit->GetPlot(map);
            if (!plot || !outside(*unit)) continue;
            const int layer = unit->GetLocationLayer(grants.occupants);
            const auto& tile = cities.plots.at(plot->index);
            const bool exposed = moving.GetDomain() == 2 && tile.water &&
                !roster.movement.GetFormation(key)->IncludesUnitOfClass(grants, 3) &&
                influence.GetInfluence(plot->index) > 0;
            if (!needsHealing(*unit, fraction) && !exposed) continue;

            promoteInOperation(player, *unit, horizon);
            if (protectionBombard(*unit, grants) > 0) continue;
            if (moving.GetDomain() == 0 && state.military(player.id).territory.GetDiplomaticTerritory(player.id, &tile) != 1) {
                release.push_back(unit);
                continue;
            }
            if (moving.GetDomain() == 2 && tile.water) {
                moveTowardGoal(*unit, false, 0);
                if (unit->operations.IsDelayedDeath()) continue;
            }
            auto& orders = state.operations(*unit);
            if (moving.CanMove()) protectionPillage(*unit, orders);
            if (unit->operations.IsDelayedDeath() || !moving.CanMove() || player.game->IsBarbarian(player.id)) continue;

            const auto owner = cities.plots.at(unit->GetPlot(map)->index).owner;
            if (owner != -1 && (!orders.moves || !orders.moves->placement_rules))
                throw std::logic_error("operation protection needs live war relations");
            if ((owner != -1 && orders.moves->placement_rules->IsAtWarWith(player.id, owner)) ||
                influence.GetInfluence(unit->GetLocation()) > 0) {
                const auto* safest = retreat(*unit, false, PlotCoord::Default(), 0);
                if (safest && safest->plot.GetLocation() != unit->GetLocation()) {
                    protectionMove(orders, safest->plot.GetLocation(), layer);
                    state.lifetime.FinishMoves(*unit);
                    if (unit->operations.IsDelayedDeath()) continue;
                }
            }
            orders.Add(Simulation::Fortify::IsFortifyable(moving)
                ? Unit::Operations::Fortify::MakeRequest(orders.context)
                : Unit::Operations::SkipTurn::MakeRequest(orders.context));
            player.roster->manager.SetProcessedTurn(key, true);
            state.lifetime.FinishMoves(*unit);
        }
        for (auto* unit : release) operation->RemoveUnit(unit);
    }
}

} // namespace GameCore::AI::BehaviorTree
