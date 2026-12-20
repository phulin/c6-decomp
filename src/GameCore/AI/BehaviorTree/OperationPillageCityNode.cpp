#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "Simulation/OperationActors.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
bool pillageEnabled(const SharedData<const bool>& field) {
    const auto* value = field.Get();
    return !value || *value;
}
} // namespace

// Linux XP2 RVA 0x26f6970
GameCore::AI::BehaviorTree::ACTION_STATE OperationPillageCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!Simulation::operationNpc(config)) return BT_FAILURE;
    const auto& fields = data.get<OperationPillageData>();
    const bool districts = pillageEnabled(fields.PillageDistricts);
    const bool improvements = pillageEnabled(fields.PillageImprovements);
    const bool huts = pillageEnabled(fields.GoodyHuts);
    if (!districts && !improvements && !huts) return BT_ERROR;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    return units.empty() ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26f6a80
const char * OperationPillageCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6a80: mov    rdi,rcx
    0x26f6a83: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f6a80);
}

// Linux XP2 RVA 0x26f6a90
void OperationPillageCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    using namespace Unit::Operations;
    const auto* operation = currentTree.GetOperation();
    const auto& config = player.game->GetConfiguration(player.id);
    if (!operation || config.IsHuman() || !Simulation::operationNpc(config)) return;

    const auto* registry = player.game->operations;
    if (!registry && player.game->components)
        registry = Simulation::UnitOperations::Registry::Get(*player.game->components);
    if (!registry || !player.game->commands || !player.game->commands->worlds.formation) return;
    const auto* pillage = dynamic_cast<const Unit::Operations::XP2::Pillage*>(
        registry->GetHandlerFromHash(Pillage::GetOperationHash()));
    if (!pillage) return;
    const auto* coastal = dynamic_cast<const Unit::Operations::XP2::CoastalRaid*>(
        registry->GetHandlerFromHash(CoastalRaid::GetOperationHash()));
    auto& formations = *player.game->commands->worlds.formation;
    const auto& yields = pillage->world.build.yields;
    const auto& map = yields.map;
    const auto* center = map.GetPlot(operation->GetTargetPoint());
    const unsigned city = center ? yields.plots.at(center->index).city_id : UINT32_MAX;
    const auto& fields = data.get<OperationPillageData>();
    const bool districts = pillageEnabled(fields.PillageDistricts);
    const bool improvements = pillageEnabled(fields.PillageImprovements);
    const bool huts = pillageEnabled(fields.GoodyHuts);
    const auto& targets = player.GetTargets();
    if (targets.begin() == targets.end()) return;
    const auto improvement = targets.resolve("TARGET_ENEMY_IMPROVEMENT");
    const auto district = targets.resolve("TARGET_ENEMY_PASSIVE_DISTRICT");
    const auto hut = targets.resolve("TARGET_GOODY_HUT");
    for (const auto& target : targets) {
        const auto type = target.TargetType;
        if (type == AiTargetType{-1} || !((improvements && type == improvement) ||
            (districts && type == district) || (huts && type == hut))) continue;
        const auto* point = map.GetPlot(target.Location);
        if (!point) continue;
        const auto& tile = yields.plots.at(point->index);
        const bool water = tile.IsWater(yields.defs);
        if (city != UINT32_MAX && tile.city_id != city) continue;
        if (type == improvement && tile.IsImprovementPillaged()) continue;
        if (type == district && (!tile.IsDistrictComplete() || tile.IsDistrictPillaged() ||
                                 tile.GetWonderType() != -1)) continue;

        auto destination = PlotCoord::Default();
        Unit::Instance* selected = nullptr;
        int bestDistance = 0;
        bool raid = false;
        for (const auto& team : *operation) {
            for (auto id : team) {
                auto& roster = *player.EditUnits();
                auto* unit = roster.units.Slots().Find(id);
                if (!unit) continue;
                const auto& moving = roster.movement.units.at(unit->GetID());
                if (moving.GetDomain() == 2 && water) continue;
                const auto& row = player.game->grants->types.at(unit->GetType());
                const Simulation::Stats::Unit stats{unit->health, unit->GetType(), row.domain,
                    row.ranged, row.bombard, unit->health.ranged_modifier, unit->health.GetBombardStrengthModifier()};
                if (stats.GetBombardCombat() > 0) continue;
                const auto* group = roster.movement.GetFormation(unit->GetID());
                if (!group || Simulation::FormationCommands::GetUnitCount(*group) > 1 ||
                    unit->operations.IsDelayedDeath() || moving.GetMovesRemaining() <= 0) continue;
                if (type != hut && !Simulation::UnitPillage::CanPillage(moving)) continue;
                // The unequal branch at 0x26f6ea9 skips the unit, even for huts.
                if (unit->GetLocation() != target.Location) continue;
                auto& orders = formations.operations(*unit);
                if (orders.context.registry != registry || !orders.CanStart(Pillage::MakeRequest(orders.context)))
                    continue;

                const auto moves = FixedPointT<8>::FromRaw(group->GetMovesRemaining());
                // XP2 reads the minimum cost but only the raid modifier sets the approach radius.
                if (coastal) (void)coastal->world.GetMinimumCoastalRaidMovement(*unit);
                bool canRaid = false;
                if (moving.GetDomain() == 0) {
                    if (!coastal) throw std::logic_error("naval pillage requires XP2 coastal raid modifiers");
                    canRaid = coastal->world.capture.Effects(*unit).CanConductRaid();
                }
                const auto& origin = unit->GetLocation();
                if (map.GetPlotDistance(target.Location, origin) >= 2 * moves.AsInt() && type != hut) continue;
                auto candidate = PlotCoord::Default();
                const auto* planner = unit->GetAiPlanner();
                bool reachable = planner && planner->CanReach(target.Location, 2, true, canRaid, &candidate);
                if (reachable) {
                    if (!orders.moves || !orders.moves->placement_rules)
                        throw std::logic_error("operation pillage requires formation placement");
                    const auto& rules = *orders.moves->placement_rules;
                    reachable = group->IsValidLocation(rules.units(), candidate, 0, nullptr,
                                                       INT32_MAX, {}, rules.Validator()) != 0;
                }
                if (!reachable) {
                    if (type != hut) continue;
                    candidate = target.Location;
                }
                const int distance = map.GetPlotDistance(origin, candidate);
                if (destination.IsValid() && distance >= bestDistance) continue;
                bestDistance = distance;
                destination = candidate;
                selected = unit;
                raid = canRaid;
            }
        }
        if (!destination.IsValid() || !selected) continue;
        player.roster->manager.SetProcessedTurn(selected->GetID(), true);
        auto& orders = formations.operations(*selected);
        orders.Add(MoveTo::MakeRequest(orders.context, destination.x, destination.y, 0));
        if (raid) {
            Simulation::SkipTurn::Request request;
            CoastalRaid::MakeRequest(*registry, target.Location, request);
            orders.Add(request);
        } else if (selected->GetLocation() == target.Location) {
            orders.Add(Pillage::MakeRequest(orders.context));
        }
        if (selected->GetLocation() == target.Location) formations.lifetime.FinishMoves(*selected);
    }
}

} // namespace GameCore::AI::BehaviorTree
