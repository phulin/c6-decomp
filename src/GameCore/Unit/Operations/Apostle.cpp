#include "GameCore/Unit/Operations/Apostle.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Unit/Owner.hpp"

#include "GameCore/Game/Religion.hpp"
#include <stdexcept>

namespace Simulation::ApostleOperations {
namespace {

Unit& actor(const Rules& rules, const GameCore::Unit::Operations::Manager& manager) {
    auto& player = rules.world.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("apostle operation requires the live unit and queue");
    return unit;
}

const Definition* definition(const Rules& rules, Id type) {
    if (Hash(type) >= rules.world.grants.types.size() || Hash(type) >= rules.definitions.size())
        return nullptr;
    return &rules.definitions[type];
}

bool full_check(const Rules& rules, const Unit& unit, bool require_full) {
    if (require_full && unit.religion.GetSpreadCharges() < rules.world.grants.types.at(unit.type).spread_charges) {
        if (rules.failures) rules.failures->push_back(Failure::charges);
        return false;
    }
    const auto* plot = rules.world.religions.map.GetPlot(unit.operations.location);
    if (plot && rules.world.plots.at(plot->index).owner == unit.owner) return true;
    if (rules.failures) rules.failures->push_back(Failure::territory);
    return false;
}

void report_start(const Rules& rules, GameCore::Unit::Operations::Manager& manager, Hash hash, Hash visible_event) {
    if (rules.observer_can_see_player)
        manager.Send({ops::EventType(0xb6b48d9c), 0, manager.operations.location.x, manager.operations.location.y});
    manager.Send({ops::EventType::started, hash, 0});
    if (rules.visible_to_local_player) manager.Send({ops::EventType(0x981a9186), visible_event});
}

void consume(const Rules& rules, GameCore::Unit::Operations::Manager& manager, Unit& unit) {
    manager.Send({ops::EventType(0xc1300ee7), 0, 0});
    rules.world.DelayedDestroy(&unit);
}

void finish_moves(const Rules& rules, Unit& unit) {
    auto& grants = rules.world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

// CanStart stops on the first barbarian. Start snapshots all keys before
// calling ChangeOwner, which modifies both rosters and the plot containers.
bool find_barbarians(const Rules& rules, const Unit& unit,
                     std::vector<GameCore::Player::ComponentID>* targets) {
    const auto& grants = rules.world.grants;
    const auto scan = [&](PlotCoord location) {
        for (const auto& key : grants.occupants.GetUnits(location)) {
            if (!grants.game.IsBarbarian(int(key.GetOwner()))) continue;
            if (!targets) return true;
            targets->push_back(key);
        }
        return false;
    };
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = rules.world.religions.map.GetAdjacentPlot(unit.operations.location, direction);
        if (plot && scan(plot->location)) return true;
    }
    return scan(unit.operations.location);
}

} // namespace

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9cd70
EvangelizeBelief::EvangelizeBelief(Simulation::ApostleOperations::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9d090
Simulation::ApostleOperations::Hash EvangelizeBelief::GetOperationHash() { return 0xa4a61aed; }

// Linux XP2 RVA 0x2d9cd40
Simulation::ApostleOperations::Id EvangelizeBelief::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cd00
std::unique_ptr<EvangelizeBelief> EvangelizeBelief::Create(Simulation::ApostleOperations::Rules& rules) {
    return std::make_unique<EvangelizeBelief>(rules);
}

// Linux XP2 RVA 0x2d9ccd0
bool EvangelizeBelief::Register(Simulation::UnitOperations::Registry& registry, Simulation::ApostleOperations::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9cda0
bool EvangelizeBelief::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                                std::optional<Simulation::PlotCoord>, bool visible_only) const {
    const auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    const auto* def = Simulation::ApostleOperations::definition(rules, unit.type);
    if (!def || !def->IsEvangelizeBelief()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    const auto& game = rules.world.religions;
    if (!player.HasCreatedReligion(game) ||
        game.HasBeliefEachType(player.GetReligionTypeCreated(game), player) ||
        !manager.unit.CanMove()) return false;
    return visible_only || Simulation::ApostleOperations::full_check(rules, unit, true);
}

// Linux XP2 RVA 0x2d9cf40
void EvangelizeBelief::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    Simulation::ApostleOperations::report_start(rules, manager, hash, 0x16f63841);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.ChangeNumBeliefsEarned(1, rules.world.religions, rules.effects);
    Simulation::ApostleOperations::consume(rules, manager, unit);
    data.remove = true;
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition(Simulation::ApostleOperations::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da03e0
Simulation::ApostleOperations::Hash LaunchInquisition::GetOperationHash() { return 0xbcc1d2a7; }

// Linux XP2 RVA 0x2da0010
Simulation::ApostleOperations::Id LaunchInquisition::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9ffd0
std::unique_ptr<LaunchInquisition> LaunchInquisition::Create(Simulation::ApostleOperations::Rules& rules) {
    return std::make_unique<LaunchInquisition>(rules);
}

// Linux XP2 RVA 0x2d9ffa0
bool LaunchInquisition::Register(Simulation::UnitOperations::Registry& registry, Simulation::ApostleOperations::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da0070
bool LaunchInquisition::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                                 std::optional<Simulation::PlotCoord>, bool visible_only) const {
    const auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    const auto* def = Simulation::ApostleOperations::definition(rules, unit.type);
    if (!def || !def->IsLaunchInquisition() || !manager.unit.CanMove()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    if (!player.HasCreatedReligion(rules.world.religions) || player.HasLaunchedInquisition()) return false;
    return visible_only || Simulation::ApostleOperations::full_check(rules, unit, player.GetStartInquisitionCharges() == -1);
}

// Linux XP2 RVA 0x2da0200
void LaunchInquisition::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    Simulation::ApostleOperations::report_start(rules, manager, hash, 0x63136d46);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.SetLaunchedInquisition(true);
    const auto type = player.GetReligionTypeCreated(rules.world.religions);
    rules.world.religions.inquisition_launched.Emit(player.id, type);
    if (rules.inquisition_launched) rules.inquisition_launched(player.id, type);
    const auto cost = player.GetStartInquisitionCharges();
    if (cost != -1 && cost < unit.religion.GetSpreadCharges()) {
        unit.religion.ChangeSpreadCharges(Simulation::ApostleOperations::Id(0u - Simulation::ApostleOperations::Hash(cost)), manager.effects);
        Simulation::ApostleOperations::finish_moves(rules, unit);
    } else {
        Simulation::ApostleOperations::consume(rules, manager, unit);
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians(Simulation::ApostleOperations::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9b900
Simulation::ApostleOperations::Hash ConvertBarbarians::GetOperationHash() { return 0x4cab9003; }

// Linux XP2 RVA 0x2d9b2f0
Simulation::ApostleOperations::Id ConvertBarbarians::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b2b0
std::unique_ptr<ConvertBarbarians> ConvertBarbarians::Create(Simulation::ApostleOperations::Rules& rules) {
    return std::make_unique<ConvertBarbarians>(rules);
}

// Linux XP2 RVA 0x2d9b280
bool ConvertBarbarians::Register(Simulation::UnitOperations::Registry& registry, Simulation::ApostleOperations::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9b350
bool ConvertBarbarians::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                                 std::optional<Simulation::PlotCoord>, bool visible_only) const {
    const auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    if (unit.religion.GetSpreadCharges() <= 0 || !unit.religion.IsConvertsBarbarians() ||
        !manager.unit.CanMove()) return false;
    return visible_only || Simulation::ApostleOperations::find_barbarians(rules, unit, nullptr);
}

// Linux XP2 RVA 0x2d9b500
void ConvertBarbarians::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::ApostleOperations::actor(rules, manager);
    Simulation::ApostleOperations::report_start(rules, manager, hash, 0x70d07fde);
    std::vector<GameCore::Player::ComponentID> targets;
    Simulation::ApostleOperations::find_barbarians(rules, unit, &targets);
    for (const auto& key : targets) {
        if (!rules.transfer || &rules.transfer->lifetime.world != &rules.world)
            throw std::invalid_argument("conversion requires the live ownership manager");
        auto* target = rules.world.grants.players.at(int(key.GetOwner())).FindByID(key.GetID());
        rules.transfer->ChangeOwner(target, unit.owner, false, true);
    }
    unit.religion.ChangeSpreadCharges(-1, manager.effects);
    if (unit.religion.GetSpreadCharges() > 0) Simulation::ApostleOperations::finish_moves(rules, unit);
    else Simulation::ApostleOperations::consume(rules, manager, unit);
    data.action = true;
}

// Linux XP2 RVA 0x2d9b910
ConvertBarbarians::~ConvertBarbarians() = default;

// Linux XP2 RVA 0x2d9d0a0
EvangelizeBelief::~EvangelizeBelief() = default;

// Linux XP2 RVA 0x2da0400
LaunchInquisition::~LaunchInquisition() = default;

} // namespace GameCore::Unit::Operations
