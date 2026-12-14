#include "c6/unit_state.hpp"

#include "c6/rebase.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::initialization {

// Linux XP2 RVA 0x2c29b40
std::shared_ptr<modifiers::ModifierObject> StartingUnit::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x2c26a20
void StartingUnit::SetModifierObject(std::shared_ptr<modifiers::ModifierObject> object) const {
    modifier = std::move(object);
}

// Linux XP2 RVA 0x2421a00
const plot_yield::PropertyMap& StartingUnit::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2423000
plot_yield::PropertyMap& StartingUnit::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x20037c0
const UnitType* StartingUnit::GetDefinition(const StartingGrants& grants) const {
    return grants.Definition(type);
}

// Linux XP2 RVA 0x2c1c640
bool StartingUnit::InitializeInstance(const StartingGrants& grants, Hash key) {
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
void StartingUnit::InitializeDomain(const StartingGrants& grants, movement::Unit& moving) const {
    // The roster normally holds the decoded index. Preserve the native hash
    // mapping for callers resolving a definition with a raw Domain value.
    const auto* row = GetDefinition(grants);
    const Id domain = row ? row->domain : -1;
    switch (static_cast<Hash>(domain)) {
    case 0x643eada3: moving.domain = 0; break;
    case 0x5397d46f: moving.domain = 1; break;
    case 0xb6e1baac: moving.domain = 2; break;
    case 0xc03bbd2f: moving.domain = 3; break;
    case 0x44c22cdb: moving.domain = 4; break;
    default: moving.domain = domain >= 0 && domain <= 4 ? domain : -1;
    }
}

// Linux XP2 RVA 0x2c12b50
bool StartingUnit::InitializeCommon(const StartingGrants& grants, Hash key, movement::Unit& moving) {
    const bool valid = InitializeInstance(grants, key);
    moving.embarked = false;
    operations.delayed_death = health.delayed_death = false;
    moving.immobile = false;
    operations.automation = -1;
    moving.activity = skip_turn::awake;
    InitializeDomain(grants, moving);
    return valid;
}

// Linux XP2 RVA 0x21b9e20
void StartingUnit::SetAiPlanner(const void* planner) { ai_planner = planner; }

// Linux XP2 RVA 0x213cea0
const combat::MeleeUnit& StartingUnit::GetCombatModifiers() const { return health; }

// Linux XP2 RVA 0x2c2c540
const unit_sight::State& StartingUnit::GetSightModifiers() const { return vision; }

// Linux XP2 RVA 0x2c1c6e0
void StartingUnit::InitializeDefinition(const StartingGrants& grants, Hash key) {
    const auto* row = grants.FindUnitDefinition(key);
    type = row ? static_cast<Id>(row - grants.types.data()) : -1;
    trade.definition = row != nullptr;
    trade.trader = row && row->IsMakeTradeRoute();
    trade.type_hash = row ? row->hash : none;
}

// Linux XP2 RVA 0x2c1c850
void StartingUnit::InitializePostLoad(const StartingGrants& grants) {
    InitializeDefinition(grants, static_cast<Hash>(type));
}

// Linux XP2 RVA 0x20037e0
UnitExperience& StartingGrants::GetExperience(StartingUnit& unit) const {
    return experience(unit);
}

// Linux XP2 RVA 0x2004620
const PlotCoord& StartingUnit::GetLocation() const {
    return operations.location;
}

// Linux XP2 RVA 0x2004670
Id StartingUnit::GetOwner() const {
    return owner;
}

// Linux XP2 RVA 0x2021490
Hash StartingUnit::GetID() const {
    return id;
}

// Linux XP2 RVA 0x20214c0
bool StartingUnit::HasProcessedTurn() const {
    return processed_turn;
}

// Linux XP2 RVA 0x20e0710
const std::vector<skip_turn::Node>& StartingUnit::GetOperationQueue() const {
    return operations.queue;
}

// Linux XP2 RVA 0x20e0900
const religious_units::UnitReligion& StartingUnit::GetReligion() const {
    return religion;
}

// Linux XP2 RVA 0x213cd10
Id StartingUnit::GetX() const {
    return operations.location.x;
}

// Linux XP2 RVA 0x213cd20
Id StartingUnit::GetY() const {
    return operations.location.y;
}

// Linux XP2 RVA 0x2c1c820
const Map::Plot* StartingUnit::GetPlot(const Map& map) const {
    return map.GetPlot(GetX(), GetY());
}

// The Unit::Instance vtable slot at 0x3ae5f90 calls IsKindOf(0) (0x2c26a90).
// For this concrete type it always selects the live map's container.
// Linux XP2 RVA 0x2c1c790
Id StartingUnit::GetLocationLayer(const UnitContainer& occupants) const {
    const auto position = PlotCoord::Copy(GetLocation());
    if (!position.IsValid()) return -1;
    const auto key = unit_lifetime::GetComponentID(*this);
    return occupants.GetUnitLayerID({key.owner, key.id}, position.x, position.y);
}

// Linux XP2 RVA 0x21a3f90
LayeredPlotCoord::LayeredPlotCoord(const PlotCoord& source, Hash value)
    : location(PlotCoord::Copy(source)), layer(value) {}

// Linux XP2 RVA 0x21a3c40
LayeredPlotCoord StartingUnit::GetLayeredLocation(const UnitContainer& occupants) const {
    return {GetLocation(), static_cast<Hash>(GetLocationLayer(occupants))};
}

// Linux XP2 RVA 0x2420460
void StartingUnit::SetDominantOnConquer(bool value) {
    dominant_on_conquer = value;
}

// Linux XP2 RVA 0x28bcef0
bool StartingUnit::IsDominantOnConquer() const {
    return dominant_on_conquer;
}

// Linux XP2 RVA 0x2422860
void StartingUnit::SetExertsZOC(bool value) {
    zoc = value;
}

// Linux XP2 RVA 0x2422c90
void StartingUnit::SetCanAttackAfterMoving(bool value) {
    attack_after_moving = value;
}

// Linux XP2 RVA 0x242ce30
Id StartingUnit::GetDisasterCharges() const {
    return disaster_charges;
}

// Linux XP2 RVA 0x265b1c0
void StartingUnit::SetActionCharges(Id count) {
    action_charges = count;
}

// Linux XP2 RVA 0x28296f0
void StartingUnit::SetBarbarianTargetPlayer(Id player) {
    barbarian_target = player;
}

// Linux XP2 RVA 0x2c28a00
void StartingUnit::ChangeAttackRange(Id delta) {
    unit_state::AttackRangeModifiers{*this}.ChangeAttackRange(delta);
}

} // namespace c6::initialization

namespace c6::unit_state {

// Linux XP2 RVA 0x2c27ff0
bool IsReadyToSelect(const skip_turn::Manager& actor) {
    return actor.IsReadyToMove() && !actor.operations.IsAutomated() && !actor.CanCyclePast();
}

// Linux XP2 RVA 0x2c28320
bool IsReadyToAutomate(const skip_turn::Manager& actor) {
    return actor.unit.CanMove() && !actor.operations.HasPendingOperations();
}

// Linux XP2 RVA 0x2c2c0f0
void AttackRangeModifiers::Reset() {
    unit.range = 0;
}

// Linux XP2 RVA 0x2c2c530
void AttackRangeModifiers::ChangeAttackRange(std::int32_t delta) {
    unit.range = static_cast<std::int32_t>(static_cast<std::uint32_t>(unit.range) + delta);
}

} // namespace c6::unit_state

namespace c6 {

// Linux XP2 RVA 0x2423ac0
void RebaseMember::ChangeAirSlotModifier(std::int32_t delta) {
    extra_air_slots = static_cast<std::int32_t>(static_cast<std::uint32_t>(extra_air_slots) + delta);
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Unit::AttackRangeModifiers
// XP2 pending 0x2c2cbc0
AutoVariableString c6::unit_state::AttackRangeModifiers::toString() const {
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
    throw "TODO: reconstruct 0x2c2cbc0";
}
#endif // XP2 scaffold
