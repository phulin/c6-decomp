#include "c6/apostle_operations.hpp"

#include "c6/unit_owner.hpp"

#include <stdexcept>

namespace c6::apostle_operations {
namespace {

Unit& actor(const Rules& rules, const ops::Manager& manager) {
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

void report_start(const Rules& rules, ops::Manager& manager, Hash hash, Hash visible_event) {
    if (rules.observer_can_see_player)
        manager.Send({ops::EventType(0xb6b48d9c), 0, manager.operations.location.x, manager.operations.location.y});
    manager.Send({ops::EventType::started, hash, 0});
    if (rules.visible_to_local_player) manager.Send({ops::EventType(0x981a9186), visible_event});
}

void consume(const Rules& rules, ops::Manager& manager, Unit& unit) {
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
                     std::vector<initialization::Occupant>* targets) {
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

// Linux XP2 RVA 0x213cce0
bool Definition::IsEvangelizeBelief() const { return evangelize; }

// Linux XP2 RVA 0x2273880
void Definition::SetIsEvangelizeBelief(bool value) { evangelize = value; }

// Linux XP2 RVA 0x26d76c0
bool Definition::IsLaunchInquisition() const { return inquisition; }

// Linux XP2 RVA 0x2273950
void Definition::SetIsLaunchInquisition(bool value) { inquisition = value; }

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(std::optional<religion::Q8> amount_q8) {
    amount = amount_q8.value_or(-256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(religion::PlayerReligion& player) const {
    player.SetStartInquisitionCharges(amount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(religion::PlayerReligion& player) const {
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
bool AdjustUnitConvertsBarbarians::Apply(Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts == 0);
    return true;
}

// Linux XP2 RVA 0x2d9cd70
EvangelizeBelief::EvangelizeBelief(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9d090
Hash EvangelizeBelief::GetOperationHash() { return 0xa4a61aed; }

// Linux XP2 RVA 0x2d9cd40
Id EvangelizeBelief::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cd00
std::unique_ptr<EvangelizeBelief> EvangelizeBelief::Create(Rules& rules) {
    return std::make_unique<EvangelizeBelief>(rules);
}

// Linux XP2 RVA 0x2d9ccd0
bool EvangelizeBelief::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9cda0
bool EvangelizeBelief::CanStart(const ops::Manager& manager, const ops::Operation&,
                                std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    const auto* def = definition(rules, unit.type);
    if (!def || !def->IsEvangelizeBelief()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    const auto& game = rules.world.religions;
    if (!player.HasCreatedReligion(game) ||
        game.HasBeliefEachType(player.GetReligionTypeCreated(game), player) ||
        !manager.unit.CanMove()) return false;
    return visible_only || full_check(rules, unit, true);
}

// Linux XP2 RVA 0x2d9cf40
void EvangelizeBelief::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x16f63841);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.ChangeNumBeliefsEarned(1, rules.world.religions, rules.effects);
    consume(rules, manager, unit);
    data.remove = true;
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da03e0
Hash LaunchInquisition::GetOperationHash() { return 0xbcc1d2a7; }

// Linux XP2 RVA 0x2da0010
Id LaunchInquisition::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9ffd0
std::unique_ptr<LaunchInquisition> LaunchInquisition::Create(Rules& rules) {
    return std::make_unique<LaunchInquisition>(rules);
}

// Linux XP2 RVA 0x2d9ffa0
bool LaunchInquisition::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da0070
bool LaunchInquisition::CanStart(const ops::Manager& manager, const ops::Operation&,
                                 std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    const auto* def = definition(rules, unit.type);
    if (!def || !def->IsLaunchInquisition() || !manager.unit.CanMove()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    if (!player.HasCreatedReligion(rules.world.religions) || player.HasLaunchedInquisition()) return false;
    return visible_only || full_check(rules, unit, player.GetStartInquisitionCharges() == -1);
}

// Linux XP2 RVA 0x2da0200
void LaunchInquisition::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x63136d46);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.SetLaunchedInquisition(true);
    const auto type = player.GetReligionTypeCreated(rules.world.religions);
    rules.world.religions.inquisition_launched.Emit(player.id, type);
    if (rules.inquisition_launched) rules.inquisition_launched(player.id, type);
    const auto cost = player.GetStartInquisitionCharges();
    if (cost != -1 && cost < unit.religion.GetSpreadCharges()) {
        unit.religion.ChangeSpreadCharges(Id(0u - Hash(cost)), manager.effects);
        finish_moves(rules, unit);
    } else {
        consume(rules, manager, unit);
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9b900
Hash ConvertBarbarians::GetOperationHash() { return 0x4cab9003; }

// Linux XP2 RVA 0x2d9b2f0
Id ConvertBarbarians::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b2b0
std::unique_ptr<ConvertBarbarians> ConvertBarbarians::Create(Rules& rules) {
    return std::make_unique<ConvertBarbarians>(rules);
}

// Linux XP2 RVA 0x2d9b280
bool ConvertBarbarians::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9b350
bool ConvertBarbarians::CanStart(const ops::Manager& manager, const ops::Operation&,
                                 std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    if (unit.religion.GetSpreadCharges() <= 0 || !unit.religion.IsConvertsBarbarians() ||
        !manager.unit.CanMove()) return false;
    return visible_only || find_barbarians(rules, unit, nullptr);
}

// Linux XP2 RVA 0x2d9b500
void ConvertBarbarians::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x70d07fde);
    std::vector<initialization::Occupant> targets;
    find_barbarians(rules, unit, &targets);
    for (const auto key : targets) {
        if (!rules.transfer || &rules.transfer->lifetime.world != &rules.world)
            throw std::invalid_argument("conversion requires the live ownership manager");
        auto* target = rules.world.grants.players.at(key.owner).FindByID(key.id);
        rules.transfer->ChangeOwner(target, unit.owner, false, true);
    }
    unit.religion.ChangeSpreadCharges(-1, manager.effects);
    if (unit.religion.GetSpreadCharges() > 0) finish_moves(rules, unit);
    else consume(rules, manager, unit);
    data.action = true;
}

} // namespace c6::apostle_operations

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ConvertBarbarians
// XP2 pending 0x2d9b910
c6::apostle_operations::ConvertBarbarians::~ConvertBarbarians() {
    /* XP2 assembly
    0x2d9b910: push   rbx
    0x2d9b911: mov    rbx,rdi
    0x2d9b914: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9b919: mov    rdi,rbx
    0x2d9b91c: pop    rbx
    0x2d9b91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::EvangelizeBelief
// XP2 pending 0x2d9d0a0
c6::apostle_operations::EvangelizeBelief::~EvangelizeBelief() {
    /* XP2 assembly
    0x2d9d0a0: push   rbx
    0x2d9d0a1: mov    rbx,rdi
    0x2d9d0a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9d0a9: mov    rdi,rbx
    0x2d9d0ac: pop    rbx
    0x2d9d0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9d0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::LaunchInquisition
// XP2 pending 0x2da0400
c6::apostle_operations::LaunchInquisition::~LaunchInquisition() {
    /* XP2 assembly
    0x2da0400: push   rbx
    0x2da0401: mov    rbx,rdi
    0x2da0404: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da0409: mov    rdi,rbx
    0x2da040c: pop    rbx
    0x2da040d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da0400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInquisitionStartCharges
// XP2 pending 0x2435ed0
c6::apostle_operations::AdjustInquisitionStartCharges::~AdjustInquisitionStartCharges() {
    /* XP2 assembly
    0x2435ed0: push   rbx
    0x2435ed1: mov    rbx,rdi
    0x2435ed4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ed9: mov    rdi,rbx
    0x2435edc: pop    rbx
    0x2435edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435ed0";
}
// XP2 pending 0x2583fd0
c6::apostle_operations::AdjustInquisitionStartCharges::AdjustInquisitionStartCharges() {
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
    throw "TODO: reconstruct 0x2583fd0";
}
// XP2 pending 0x23a5500
const char * c6::apostle_operations::AdjustInquisitionStartCharges::GetTypeName() {
    /* XP2 assembly
    0x23a5500: lea    rax,[rip+0xaf8ea6]        # 2e9e3ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c7d>
    0x23a5507: ret
    */
    throw "TODO: reconstruct 0x23a5500";
}
// XP2 pending 0x23a5510
void c6::apostle_operations::AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5510: ret
    */
    throw "TODO: reconstruct 0x23a5510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitConvertsBarbarians
// XP2 pending 0x2432d40
c6::apostle_operations::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians() {
    /* XP2 assembly
    0x2432d40: push   rbx
    0x2432d41: mov    rbx,rdi
    0x2432d44: mov    rax,QWORD PTR [rip+0x16e790d]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x2432d4b: add    rax,0x10
    0x2432d4f: mov    QWORD PTR [rbx],rax
    0x2432d52: lea    rdi,[rbx+0x10]
    0x2432d56: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432d5b: mov    rdi,rbx
    0x2432d5e: pop    rbx
    0x2432d5f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432d40";
}
// XP2 pending 0x2432d70
c6::apostle_operations::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians() {
    /* XP2 assembly
    0x2432d70: push   rbx
    0x2432d71: mov    rbx,rdi
    0x2432d74: call   1e7f340 <GameEffects::Effects::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians()@plt>
    0x2432d79: mov    rdi,rbx
    0x2432d7c: pop    rbx
    0x2432d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432d70";
}
// XP2 pending 0x24b4710
c6::apostle_operations::AdjustUnitConvertsBarbarians::AdjustUnitConvertsBarbarians() {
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
    throw "TODO: reconstruct 0x24b4710";
}
// XP2 pending 0x23568b0
const char * c6::apostle_operations::AdjustUnitConvertsBarbarians::GetTypeName() {
    /* XP2 assembly
    0x23568b0: lea    rax,[rip+0xb4232b]        # 2e98be2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34b2>
    0x23568b7: ret
    */
    throw "TODO: reconstruct 0x23568b0";
}
// XP2 pending 0x23568c0
void c6::apostle_operations::AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23568c0: ret
    */
    throw "TODO: reconstruct 0x23568c0";
}
#endif // XP2 scaffold
