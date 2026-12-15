#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameCore::Unit {

Instance::Archive::Fields::Fields(const Fields&) {}

Instance::Archive::Fields& Instance::Archive::Fields::operator=(const Fields&) {
    bound.reset();
    return *this;
}

// Linux XP2 RVA 0x2c29b40
std::shared_ptr<GameEffects::Objects::ModifierObject> Instance::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x2c26a20
void Instance::SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject> object) const {
    modifier = std::move(object);
}

// Linux XP2 RVA 0x2421a00
const Simulation::PlotYield::PropertyMap& Instance::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2423000
Simulation::PlotYield::PropertyMap& Instance::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x20dee90
bool Instance::IsCombat() const {
    if (health.GetCombat(false) > 0) return true;
    const auto* row = roster ? GetDefinition(*roster) : nullptr;
    const Simulation::Stats::Unit stats{health, GetType(), row ? row->domain : -1,
        row ? row->ranged : 0, row ? row->bombard : 0,
        hero_ranged_modifier, health.GetBombardStrengthModifier()};
    return stats.GetRangedCombat() > 0 || stats.GetBombardCombat() > 0;
}

// Linux XP2 RVA 0x20037c0
const Simulation::Initialization::UnitType* Instance::GetDefinition(const Simulation::Initialization::StartingGrants& grants) const {
    return grants.Definition(type);
}

// Linux XP2 RVA 0x2c1c640
bool Instance::InitializeInstance(const Simulation::Initialization::StartingGrants& grants, Simulation::Initialization::Hash key) {
    unit_services = grants.unit_services;
    operations.location.SetInvalid();
    direction = ai_type = -1;
    processed_turn = false;
    properties.clear();
    lifespan.reset();
    levy_start.reset();
    levy_duration.reset();
    InitializeDefinition(grants, key);
    return GetDefinition(grants) != nullptr;
}

// Linux XP2 RVA 0x2c12bc0
void Instance::InitializeDomain(const Simulation::Initialization::StartingGrants& grants, Simulation::Movement::Unit& moving) const {
    // The roster normally holds the decoded index. Preserve the native hash
    // mapping for callers resolving a definition with a raw Domain value.
    const auto* row = GetDefinition(grants);
    const Simulation::Initialization::Id domain = row ? row->domain : -1;
    switch (static_cast<Simulation::Initialization::Hash>(domain)) {
    case 0x643eada3: moving.domain = 0; break;
    case 0x5397d46f: moving.domain = 1; break;
    case 0xb6e1baac: moving.domain = 2; break;
    case 0xc03bbd2f: moving.domain = 3; break;
    case 0x44c22cdb: moving.domain = 4; break;
    default: moving.domain = domain >= 0 && domain <= 4 ? domain : -1;
    }
}

// Linux XP2 RVA 0x2c12b50
bool Instance::InitializeCommon(const Simulation::Initialization::StartingGrants& grants, Simulation::Initialization::Hash key, Simulation::Movement::Unit& moving) {
    const bool valid = InitializeInstance(grants, key);
    moving.embarked = false;
    operations.delayed_death = health.delayed_death = false;
    moving.immobile = false;
    operations.automation = -1;
    moving.activity = Simulation::SkipTurn::awake;
    InitializeDomain(grants, moving);
    return valid;
}

// Linux XP2 RVA 0x21b9e20
void Instance::SetAiPlanner(GameCore::AI::Planning::Instance* planner) { ai_planner = planner; }

// Linux XP2 RVA 0x213cea0
const Simulation::Combat::MeleeUnit& Instance::GetCombatModifiers() const { return health; }

// Linux XP2 RVA 0x2c2c540
const Simulation::UnitSight::State& Instance::GetSightModifiers() const { return vision; }

// Linux XP2 RVA 0x2c1c6e0
void Instance::InitializeDefinition(const Simulation::Initialization::StartingGrants& grants, Simulation::Initialization::Hash key) {
    const auto* row = grants.FindUnitDefinition(key);
    type = row ? static_cast<Simulation::Initialization::Id>(row - grants.types.data()) : -1;
    trade.definition = row != nullptr;
    trade.trader = row && row->IsMakeTradeRoute();
    trade.type_hash = row ? row->hash : Simulation::Initialization::none;
}

// Linux XP2 RVA 0x2c1c850
void Instance::InitializePostLoad(const Simulation::Initialization::StartingGrants& grants) {
    InitializeDefinition(grants, static_cast<Simulation::Initialization::Hash>(type));
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x20037e0
GameCore::Unit::Experience& StartingGrants::GetExperience(GameCore::Unit::Instance& unit) const {
    return experience(unit);
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2004620
const Simulation::PlotCoord& Instance::GetLocation() const {
    return operations.location;
}

// Linux XP2 RVA 0x2004670
Simulation::Initialization::Id Instance::GetOwner() const {
    return owner;
}

// Linux XP2 RVA 0x2021490
Simulation::Initialization::Hash Instance::GetID() const {
    return id;
}

// Linux XP2 RVA 0x20214c0
bool Instance::HasProcessedTurn() const {
    return processed_turn;
}

// Linux XP2 RVA 0x20e0710
const std::vector<GameCore::Unit::Operations::Node>& Instance::GetOperationQueue() const {
    return operations.queue;
}

// Linux XP2 RVA 0x20e0900
const Religion& Instance::GetReligion() const {
    return religion;
}

// Linux XP2 RVA 0x213cd10
Simulation::Initialization::Id Instance::GetX() const {
    return operations.location.x;
}

// Linux XP2 RVA 0x213cd20
Simulation::Initialization::Id Instance::GetY() const {
    return operations.location.y;
}

// Linux XP2 RVA 0x2c1c820
const GameCore::Map::IInstance::Plot* Instance::GetPlot(const GameCore::Map::IInstance& map) const {
    return map.GetPlot(GetX(), GetY());
}

// The Unit::Instance vtable slot at 0x3ae5f90 calls IsKindOf(0) (0x2c26a90).
// For this concrete type it always selects the live map's container.
// Linux XP2 RVA 0x2c1c790
Simulation::Initialization::Id Instance::GetLocationLayer(const GameCore::Map::UnitContainer& occupants) const {
    const auto position = Simulation::PlotCoord::Copy(GetLocation());
    if (!position.IsValid()) return -1;
    const auto key = Simulation::UnitLifetime::GetComponentID(*this);
    return occupants.GetUnitLayerID(key, position.x, position.y);
}

} // namespace GameCore::Unit

namespace GameCore {

// Linux XP2 RVA 0x21a3f90
LayeredPlotCoord::LayeredPlotCoord(const Simulation::PlotCoord& source, Simulation::Initialization::Hash value)
    : location(Simulation::PlotCoord::Copy(source)), layer(value) {}

} // namespace GameCore

namespace GameCore::Unit {

// Linux XP2 RVA 0x21a3c40
GameCore::LayeredPlotCoord Instance::GetLayeredLocation(const GameCore::Map::UnitContainer& occupants) const {
    return {GetLocation(), static_cast<Simulation::Initialization::Hash>(GetLocationLayer(occupants))};
}

// Linux XP2 RVA 0x2420460
void Instance::SetDominantOnConquer(bool value) {
    dominant_on_conquer = value;
}

// Linux XP2 RVA 0x28bcef0
bool Instance::IsDominantOnConquer() const {
    return dominant_on_conquer;
}

// Linux XP2 RVA 0x2422860
void Instance::SetExertsZOC(bool value) {
    zoc = value;
}

// Linux XP2 RVA 0x2422c90
void Instance::SetCanAttackAfterMoving(bool value) {
    attack_after_moving = value;
}

// Linux XP2 RVA 0x242ce30
Simulation::Initialization::Id Instance::GetDisasterCharges() const {
    return disaster_charges;
}

// Linux XP2 RVA 0x265b1c0
void Instance::SetActionCharges(Simulation::Initialization::Id count) {
    action_charges = count;
}

// Linux XP2 RVA 0x28296f0
void Instance::SetBarbarianTargetPlayer(Simulation::Initialization::Id player) {
    barbarian_target = player;
}

// Linux XP2 RVA 0x2c28a00
void Instance::ChangeAttackRange(Simulation::Initialization::Id delta) {
    AttackRangeModifiers{*this}.ChangeAttackRange(delta);
}

} // namespace GameCore::Unit

namespace Simulation::UnitState {

// Linux XP2 RVA 0x2c27ff0
bool IsReadyToSelect(const GameCore::Unit::Operations::Manager& actor) {
    return actor.IsReadyToMove() && !actor.operations.IsAutomated() && !actor.CanCyclePast();
}

// Linux XP2 RVA 0x2c28320
bool IsReadyToAutomate(const GameCore::Unit::Operations::Manager& actor) {
    return actor.unit.CanMove() && !actor.operations.HasPendingOperations();
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c0f0
void AttackRangeModifiers::Reset() {
    unit.range = 0;
}

// Linux XP2 RVA 0x2c2c530
void AttackRangeModifiers::ChangeAttackRange(std::int32_t delta) {
    unit.range = static_cast<std::int32_t>(static_cast<std::uint32_t>(unit.range) + delta);
}

} // namespace GameCore::Unit

namespace Simulation {

// Linux XP2 RVA 0x2423ac0
void RebaseMember::ChangeAirSlotModifier(std::int32_t delta) {
    extra_air_slots = static_cast<std::int32_t>(static_cast<std::uint32_t>(extra_air_slots) + delta);
}

} // namespace Simulation

namespace GameCore::Unit {

// XP2 pending 0x2c2cbc0
AutoVariableString AttackRangeModifiers::toString() const {
    /* XP2 assembly
    0x2c2cbc0: push   r14
    0x2c2cbc2: push   rbx
    0x2c2cbc3: push   rax
    0x2c2cbc4: mov    r14,rsi
    0x2c2cbc7: mov    rbx,rdi
    0x2c2cbca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2cbcf: mov    esi,0x20
    0x2c2cbd4: mov    rdi,rbx
    0x2c2cbd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2cbdc: mov    edx,DWORD PTR [r14]
    0x2c2cbdf: lea    rsi,[rip+0x345d3d]        # 2f72923 <typeinfo name for GameCore::Unit::Instance+0xb33>
    0x2c2cbe6: xor    eax,eax
    0x2c2cbe8: mov    rdi,rbx
    0x2c2cbeb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2cbf0: mov    rax,rbx
    0x2c2cbf3: add    rsp,0x8
    0x2c2cbf7: pop    rbx
    0x2c2cbf8: pop    r14
    0x2c2cbfa: ret
    0x2c2cbfb: mov    r14,rax
    0x2c2cbfe: mov    rdi,rbx
    0x2c2cc01: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cc06: mov    rdi,r14
    0x2c2cc09: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2cbc0);
}

} // namespace GameCore::Unit
