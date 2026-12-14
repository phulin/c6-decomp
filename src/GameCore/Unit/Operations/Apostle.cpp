#include "GameCore/Unit/Operations/Apostle.hpp"

#include "GameCore/Unit/Owner.hpp"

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
                     std::vector<Initialization::Occupant>* targets) {
    const auto& grants = rules.world.grants;
    const auto scan = [&](PlotCoord location) {
        for (const auto key : grants.occupants.GetUnits(location, 0)) {
            if (!grants.game.IsBarbarian(key.owner)) continue;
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(std::optional<Simulation::Religion::Q8> amount_q8) {
    amount = amount_q8.value_or(-256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(GameCore::Player::Religion& player) const {
    player.SetStartInquisitionCharges(amount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(GameCore::Player::Religion& player) const {
    player.SetStartInquisitionCharges(-1);
    return true;
}

// Linux XP2 RVA 0x23a55f0
bool AdjustInquisitionStartCharges::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(std::optional<bool> value) {
    converts = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts == 0);
    return true;
}

} // namespace GameEffects::Effects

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
    std::vector<Simulation::Initialization::Occupant> targets;
    Simulation::ApostleOperations::find_barbarians(rules, unit, &targets);
    for (const auto key : targets) {
        if (!rules.transfer || &rules.transfer->lifetime.world != &rules.world)
            throw std::invalid_argument("conversion requires the live ownership manager");
        auto* target = rules.world.grants.players.at(key.owner).FindByID(key.id);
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5500
const char* AdjustInquisitionStartCharges::GetTypeName() { return "EFFECT_ADJUST_INQUISITION_START_CHARGES"; }

// Linux XP2 RVA 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2583fd0
void AdjustInquisitionStartCharges::Construct() {
    /* XP2 assembly
    0x2583fd0: push   rbx
    0x2583fd1: mov    rbx,rdi
    0x2583fd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2583fd9: mov    rax,QWORD PTR [rip+0x159a088]        # 3b1e068 <vtable for GameEffects::Effects::AdjustInquisitionStartCharges+0xcc410>
    0x2583fe0: add    rax,0x10
    0x2583fe4: mov    QWORD PTR [rbx],rax
    0x2583fe7: pop    rbx
    0x2583fe8: ret
    */
    ::xp2::unimplemented(0x2583fd0);
}

// Linux XP2 RVA 0x23568b0
const char* AdjustUnitConvertsBarbarians::GetTypeName() { return "EFFECT_ADJUST_UNIT_CONVERTS_BARBARIANS"; }

// Linux XP2 RVA 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b4710
void AdjustUnitConvertsBarbarians::Construct() {
    /* XP2 assembly
    0x24b4710: push   rbx
    0x24b4711: mov    rbx,rdi
    0x24b4714: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b4719: mov    rax,QWORD PTR [rip+0x1665f38]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x24b4720: add    rax,0x10
    0x24b4724: mov    QWORD PTR [rbx],rax
    0x24b4727: xorps  xmm0,xmm0
    0x24b472a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b472e: pop    rbx
    0x24b472f: ret
    */
    ::xp2::unimplemented(0x24b4710);
}

} // namespace GameEffects::Effects
