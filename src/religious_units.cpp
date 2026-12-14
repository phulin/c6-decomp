#include "c6/religious_units.hpp"
#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::religious_units {
namespace {
using initialization::StartingUnit;
using initialization::UnitType;
using religion::none;
using Wide = std::int64_t;

Id add(Id a, Id b) { return Id(Wide{a} + b); }
Q8 whole(Id n) { return Q8(Wide{n} * 256); }

// FixedPointT<8> narrows the product before division by 100.
Q8 percent(Q8 amount, Id rate) {
    const auto product = Q8((Wide{amount} * whole(rate)) >> 8);
    return product / 100;
}

Id operation_type(const ops::Context& context, Hash hash) {
    for (const auto& [id, handler] : context.handlers) {
        if (handler && handler->hash == hash) return id;
    }
    return -1;
}
} // namespace

// Linux XP2 RVA 0x2956b70
Id ReligionDefinitions::GetTypeIndex(Hash value) const {
    if (value < hashes.size()) return Id(value);
    if (value <= 0x7ff) return none;
    const auto found = std::ranges::find(hashes, value);
    return found == hashes.end() ? none : Id(found - hashes.begin());
}

// Linux XP2 RVA 0x29522b0
Id ReligionDefinitions::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

// Linux XP2 RVA 0x2c43e80
void UnitReligion::Initialize(const StartingUnit& unit, movement::Unit& moving, const UnitType& type) {
    parent = Parent{unit.owner, unit.id};
    Reset(moving, type);
}

// Linux XP2 RVA 0x2c43ec0
void UnitReligion::Reset(movement::Unit& moving, const UnitType& type) {
    moving.religious_strength = type.religious_strength;
    moving.religion = none;
    spread = type.spread_charges;
    heal = type.religious_heal_charges;
    deferred = 0;
    initiation_yield = none;
    initiation_amount = 0;
    evict_percent = type.religion_evict_percent;
    foreign_modifier = 0;
    converts_barbarians = no_foreign = false;
    relic_flag = land_victory_flag = false;
    land_victory = improvement_faith = district_faith = 0;
    relic_source = none;
    population.clear();
}

// Linux XP2 RVA 0x2c43fa0
void UnitReligion::SetReligionType(movement::Unit& unit, Hash value, std::span<const Hash> hashes) {
    unit.religion = ReligionDefinitions{hashes}.GetIndex(value);
}

// Linux XP2 RVA 0x213ce80
Id UnitReligion::GetReligionType(const movement::Unit& unit) { return unit.religion; }

// Linux XP2 RVA 0x213ce90
Id UnitReligion::GetReligiousStrength(const movement::Unit& unit) { return unit.religious_strength; }

// Linux XP2 RVA 0x2ce6290
void UnitReligion::ChangeReligiousStrength(movement::Unit& unit, Id delta) {
    unit.religious_strength = add(unit.religious_strength, delta);
}

// Linux XP2 RVA 0x213ccc0
Id UnitReligion::GetSpreadCharges() const { return spread; }

// Local shared report for both signed charge counters.
void UnitReligion::ChangeCharges(Id& charges, Id delta, ops::Effects& effects) {
    const auto old = charges;
    charges = add(charges, delta);
    if (delta && parent) {
        effects.Send(parent->owner, parent->unit,
                     {static_cast<ops::EventType>(0xb2176dc4), 0, charges, old});
    }
}

// Linux XP2 RVA 0x2c44090
void UnitReligion::ChangeSpreadCharges(Id delta, ops::Effects& effects) {
    ChangeCharges(spread, delta, effects);
}

// Linux XP2 RVA 0x213cfd0
Id UnitReligion::GetReligiousHealCharges() const { return heal; }

// Linux XP2 RVA 0x2c44100
void UnitReligion::ChangeReligiousHealCharges(Id delta, ops::Effects& effects) {
    ChangeCharges(heal, delta, effects);
}

// Linux XP2 RVA 0x2bf0eb0
Id UnitReligion::GetNWDeferredCharges() const { return deferred; }

// Linux XP2 RVA 0x2422ce0
void UnitReligion::ChangeNWDeferredCharges(Id delta) { deferred = add(deferred, delta); }

// Linux XP2 RVA 0x213ccf0
Id UnitReligion::GetEvictPercent() const { return evict_percent; }

// Linux XP2 RVA 0x2ce63e0
void UnitReligion::SetEvictPercent(Id value) { evict_percent = value; }

// Linux XP2 RVA 0x2422840
void UnitReligion::ChangeEvictPercent(Id delta) { evict_percent = add(evict_percent, delta); }

// Linux XP2 RVA 0x2ce63f0
Id UnitReligion::GetForeignSpreadModifier() const { return foreign_modifier; }

// Linux XP2 RVA 0x2ce6400
void UnitReligion::SetForeignSpreadModifier(Id value) { foreign_modifier = value; }

// Linux XP2 RVA 0x2422920
void UnitReligion::ChangeForeignSpreadModifier(Id delta) {
    foreign_modifier = add(foreign_modifier, delta);
}

// Linux XP2 RVA 0x20e0910
bool UnitReligion::IsNoForeignSpread() const { return no_foreign; }

// Linux XP2 RVA 0x2422d20
void UnitReligion::SetNoForeignSpread(bool value) { no_foreign = value; }

// Linux XP2 RVA 0x2ce6350
Id UnitReligion::GetInitiationYield() const { return initiation_yield; }

// Linux XP2 RVA 0x2422bb0
void UnitReligion::SetInitiationYield(Id yield) { initiation_yield = yield; }

// Linux XP2 RVA 0x2ce63d0
Id UnitReligion::GetInitiationAmount() const { return initiation_amount; }

// Linux XP2 RVA 0x2422bc0
void UnitReligion::SetInitiationAmount(Id amount) { initiation_amount = amount; }

// Linux XP2 RVA 0x2c44230
Id UnitReligion::GetInitiationYieldPopulation(Id yield) const {
    Id total = 0;
    for (const auto& row : population) if (row.yield == yield) total = add(total, row.amount);
    return total;
}

// Linux XP2 RVA 0x2c44170
void UnitReligion::ChangeInitiationYieldPopulation(Id yield, Id delta) {
    if (delta > 0) {
        population.push_back({yield, delta});
    } else if (delta < 0) {
        std::erase_if(population, [=](const auto& row) {
            return row.yield == yield && row.amount == -Wide{delta};
        });
    }
}

// Linux XP2 RVA 0x2ce6460
bool UnitReligion::IsConvertsBarbarians() const { return converts_barbarians; }

// Linux XP2 RVA 0x2422700
void UnitReligion::SetConvertsBarbarians(bool value) { converts_barbarians = value; }

// Linux XP2 RVA 0x28e1200
bool UnitReligion::IsLandVictorySpread() const { return land_victory > 0; }

// Linux XP2 RVA 0x2422be0
void UnitReligion::AddLandVictorySpread() { land_victory = add(land_victory, 1); }

// Linux XP2 RVA 0x2422bf0
void UnitReligion::RemoveLandVictorySpread() { land_victory = add(land_victory, -1); }

// Linux XP2 RVA 0x28e0b20
Id UnitReligion::GetDistrictFaithOnPlunder() const { return district_faith; }

// Linux XP2 RVA 0x2428fc0
void UnitReligion::ChangeDistrictFaithOnPlunder(Id delta) {
    district_faith = add(district_faith, delta);
}

// Linux XP2 RVA 0x28e0b30
Id UnitReligion::GetImprovementFaithOnPlunder() const { return improvement_faith; }

// Linux XP2 RVA 0x2428fe0
void UnitReligion::ChangeImprovementFaithOnPlunder(Id delta) {
    improvement_faith = add(improvement_faith, delta);
}

// Linux XP2 RVA 0x28e0430
Id UnitReligion::IsRelicUponDeath() const { return relic_source; }

// Linux XP2 RVA 0x2423080
void UnitReligion::SetRelicUponDeath(Id source) { relic_source = source; }

// Local adapter for BaseHandler's immutable hash.
SpreadReligion::SpreadReligion(SpreadRules& rules, Preview* preview, Hash hash)
    : BaseHandler(hash), rules(rules), preview(preview) {}

// Linux XP2 RVA 0x2dacd90
SpreadReligion::SpreadReligion(SpreadRules& rules, Preview* preview)
    : SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2dadac0
Hash SpreadReligion::GetOperationHash() { return 0x5eea3a1a; }

// Linux XP2 RVA 0x2dacd60
Id SpreadReligion::GetOperationType(const ops::Context& context) {
    return operation_type(context, GetOperationHash());
}

// Linux XP2 RVA 0x2dadaa0
ops::Request SpreadReligion::MakeRequest(const ops::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da9820
RemoveHeresy::RemoveHeresy(SpreadRules& rules, Preview* preview)
    : SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2da9cd0
Hash RemoveHeresy::GetOperationHash() { return 0xe24f39a9; }

// Linux XP2 RVA 0x2da97f0
Id RemoveHeresy::GetOperationType(const ops::Context& context) {
    return operation_type(context, GetOperationHash());
}

// Linux XP2 RVA 0x2da9cb0
ops::Request RemoveHeresy::MakeRequest(const ops::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2dc8620
xp2::SpreadReligion::SpreadReligion(SpreadRules& rules, Preview* preview)
    : religious_units::SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2dc8cc0
Hash xp2::SpreadReligion::GetOperationHash() { return 0x5eea3a1a; }

// Linux XP2 RVA 0x2dc85f0
Id xp2::SpreadReligion::GetOperationType(const ops::Context& context) {
    return operation_type(context, GetOperationHash());
}

StartingUnit& SpreadReligion::Actor(const ops::Manager& manager) const {
    auto& state = rules.world.grants.players.at(manager.context.owner);
    auto& actor = state.units.at(manager.context.unit_id);
    if (&actor.operations != &manager.operations || &state.movement.units.at(actor.id) != &manager.unit)
        throw std::invalid_argument("Spread Religion requires the live unit and operation queue");
    return actor;
}

// Linux XP2 RVA 0x2dad800
found_city::Record* SpreadReligion::GetEligibleTargetCity(
    const ops::Manager& manager, const Map::Plot* origin) const {
    if (!origin) return nullptr;
    const auto& actor = Actor(manager);
    auto& world = rules.world;
    const auto candidate = [&](const Map::Plot* plot, bool center) -> found_city::Record* {
        if (!plot) return nullptr;
        const auto& tile = world.plots.at(plot->index);
        if (!tile.city || (center && tile.owner != actor.owner)) return nullptr;
        // Resolve the live center separately from the tile ownership check.
        for (auto& [owner, player] : world.players) {
            for (auto& [id, city] : player.cities) {
                if (city.view.location != plot->location) continue;
                if (actor.religion.IsNoForeignSpread() && city.key.owner != actor.owner) return nullptr;
                return &city;
            }
        }
        return nullptr;
    };
    if (auto* city = candidate(origin, true)) return city;
    for (Id d = 0; d < 6; ++d) {
        if (auto* city = candidate(world.religions.map.GetAdjacentPlot(origin->location, d), false))
            return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dad960
Q8 SpreadReligion::ComputePressure(const ops::Manager& manager, bool foreign) const {
    const auto& actor = Actor(manager);
    const auto strength = UnitReligion::GetReligiousStrength(manager.unit);
    const auto base = percent(whole(strength), rules.strength_multiplier) >> 8;
    const auto remaining = Id(Wide{base} - actor.health.damage);
    const auto pressure = whole(std::max(0, remaining));
    const auto bonus = actor.religion.GetForeignSpreadModifier();
    return foreign && bonus > 0 ? percent(pressure, add(100, bonus)) : pressure;
}

bool SpreadReligion::CheckTarget(const ops::Manager& manager, std::optional<PlotCoord> location,
                                 bool visible_only) const {
    if (!manager.unit.CanMove()) return false;
    if (visible_only) return true;
    const auto& game = rules.world.religions;
    auto* city = GetEligibleTargetCity(manager, location ? game.map.GetPlot(*location) : nullptr);
    if (!city) return false;
    if (preview) {
        const auto& actor = Actor(manager);
        *preview = {};
        city->faith.SimulateSpreadReligion(UnitReligion::GetReligionType(manager.unit),
            actor.religion.GetEvictPercent(), ComputePressure(manager, actor.owner != city->key.owner),
            preview->majority, preview->followers, game);
    }
    return true;
}

// Linux XP2 RVA 0x2dacdc0
bool SpreadReligion::CanStart(const ops::Manager& manager, const ops::Operation&,
                              std::optional<PlotCoord> location, bool visible_only) const {
    const auto& actor = Actor(manager);
    if (actor.religion.GetSpreadCharges() <= 0 || UnitReligion::GetReligionType(manager.unit) == none ||
        Hash(actor.type) >= rules.world.grants.types.size() || rules.inquisitor(actor).value_or(false))
        return false;
    return CheckTarget(manager, location, visible_only);
}

// Linux XP2 RVA 0x2da9850
bool RemoveHeresy::CanStart(const ops::Manager& manager, const ops::Operation&,
                            std::optional<PlotCoord> location, bool visible_only) const {
    const auto& actor = Actor(manager);
    if (actor.religion.GetSpreadCharges() <= 0) return false;
    if (Hash(actor.type) < rules.world.grants.types.size() && !rules.inquisitor(actor).value_or(true))
        return false;
    return CheckTarget(manager, location, visible_only);
}

// Shared order of the base and expansion handlers.
void SpreadReligion::ApplySpread(ops::Manager& manager, ops::StartData& data, bool per_population) const {
    auto& world = rules.world;
    auto& grants = world.grants;
    auto& actor = Actor(manager);
    auto& unit = actor.religion;
    const auto observed = [&] { return rules.observer_can_see && rules.observer_can_see(actor.owner); };
    if (observed()) {
        const auto location = manager.operations.location;
        manager.Send({ops::EventType(0xb6b48d9c), 0, location.x, location.y});
    }
    const auto* plot = manager.context.has_plot ?
        world.religions.map.GetPlot(manager.operations.location) : nullptr;
    if (auto* city = GetEligibleTargetCity(manager, plot)) {
        const bool visible = rules.local_visibility && rules.local_visibility(manager.operations.location);
        manager.Send({ops::EventType::started, hash, 0});
        if (visible) manager.Send({ops::EventType(0x981a9186), 0xcfeda39a});
        const auto type = UnitReligion::GetReligionType(manager.unit);
        if (type != none) {
            const auto pressure = ComputePressure(manager, actor.owner != city->key.owner);
            const auto initiated = city->faith.HasBeenInitiated(type);
            if (Hash(actor.type) < grants.types.size() && unit.GetEvictPercent() > 0)
                city->faith.RemoveOtherReligions(type, unit.GetEvictPercent());
            city->faith.AddReligiousPressure(type, pressure, actor.owner, world.religions);
            const auto name = world.religions.GetReligion(type) ? NameArgument::religion :
                              per_population ? NameArgument::empty : NameArgument::omitted;
            constexpr auto report = ops::EventType(0x45b517d6);
            if (rules.city_report) {
                rules.city_report(*city, {report, Hash(rules.indices.faith), pressure >> 8,
                                          type, city->view.location}, name);
            }
            if (city->faith.GetMajorityReligion() == type && !initiated) {
                const auto grant = [&](Id yield, Id amount) {
                    grants.GrantYield(actor.owner, yield, whole(amount), rules.indices);
                    if (!observed()) return;
                    const auto& ids = rules.indices;
                    const bool labeled = yield == ids.culture || yield == ids.faith ||
                                         yield == ids.gold || yield == ids.science;
                    manager.Send({report, Hash(yield), labeled ? std::optional{amount} : std::nullopt,
                                  {}, manager.operations.location});
                };
                if (per_population) {
                    for (const auto yield : rules.yields) {
                        const auto flat_yield = unit.GetInitiationYield();
                        const auto rate = unit.GetInitiationYieldPopulation(yield);
                        auto amount = grants.AdjustForGameSpeed(Id(Wide{rate} * city->city.population));
                        if (yield == flat_yield) amount = add(amount, unit.GetInitiationAmount());
                        if (amount > 0) grant(yield, amount);
                    }
                } else if (const auto yield = unit.GetInitiationYield(); yield != none) {
                    grant(yield, unit.GetInitiationAmount());
                }
            }
        }
        unit.ChangeSpreadCharges(-1, manager.effects);
        if (unit.GetSpreadCharges() > 0) {
            grants.players.at(actor.owner).movement.FinishUnitMoves(actor.id, grants.reports);
        } else {
            manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
            world.DelayedDestroy(&actor);
        }
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2dad1f0
void SpreadReligion::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    ApplySpread(manager, data, false);
}

// Linux XP2 RVA 0x2dc8650
void xp2::SpreadReligion::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    ApplySpread(manager, data, true);
}

} // namespace c6::religious_units

namespace c6 {

// Linux XP2 RVA 0x2da9d00
skip_turn::Parameters* religious_units::SpreadReligion::EditParameters(skip_turn::Parameters* parameters) {
    return parameters;
}

// Linux XP2 RVA 0x2da9d10
const skip_turn::Parameters* religious_units::SpreadReligion::GetParameters(const skip_turn::Parameters* parameters) {
    return parameters;
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveHeresy
// XP2 pending 0x2da9ce0
c6::religious_units::RemoveHeresy::~RemoveHeresy() {
    /* XP2 assembly
    0x2da9ce0: push   rbx
    0x2da9ce1: mov    rbx,rdi
    0x2da9ce4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da9ce9: mov    rdi,rbx
    0x2da9cec: pop    rbx
    0x2da9ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da9ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpreadReligion
// XP2 pending 0x2dadae0
c6::religious_units::SpreadReligion::~SpreadReligion() {
    /* XP2 assembly
    0x2dadae0: push   rbx
    0x2dadae1: mov    rbx,rdi
    0x2dadae4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dadae9: mov    rdi,rbx
    0x2dadaec: pop    rbx
    0x2dadaed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dadae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::SpreadReligion
// XP2 pending 0x2dc8cd0
c6::religious_units::xp2::SpreadReligion::~SpreadReligion() {
    /* XP2 assembly
    0x2dc8cd0: push   rbx
    0x2dc8cd1: mov    rbx,rdi
    0x2dc8cd4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc8cd9: mov    rdi,rbx
    0x2dc8cdc: pop    rbx
    0x2dc8cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc8cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Religion
// XP2 pending 0x2c43e30
c6::religious_units::UnitReligion::UnitReligion() {
    /* XP2 assembly
    0x2c43e30: push   r14
    0x2c43e32: push   rbx
    0x2c43e33: push   rax
    0x2c43e34: mov    rbx,rdi
    0x2c43e37: call   1f3cae0 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr()@plt>
    0x2c43e3c: lea    rdi,[rbx+0x40]
    0x2c43e40: call   1ea9620 <eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>::vector()@plt>
    0x2c43e45: add    rsp,0x8
    0x2c43e49: pop    rbx
    0x2c43e4a: pop    r14
    0x2c43e4c: ret
    0x2c43e4d: mov    r14,rax
    0x2c43e50: mov    rdi,rbx
    0x2c43e53: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x2c43e58: mov    rdi,r14
    0x2c43e5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c43e30";
}
// XP2 pending 0x2c43e60
c6::religious_units::UnitReligion::~UnitReligion() {
    /* XP2 assembly
    0x2c43e60: push   rbx
    0x2c43e61: mov    rbx,rdi
    0x2c43e64: lea    rdi,[rbx+0x40]
    0x2c43e68: call   1fa6570 <eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>::~vector()@plt>
    0x2c43e6d: mov    rdi,rbx
    0x2c43e70: pop    rbx
    0x2c43e71: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x2c43e60";
}
// XP2 pending 0x2c43fb0
AutoVariableString c6::religious_units::UnitReligion::toString() const {
    /* XP2 assembly
    0x2c43fb0: push   rbp
    0x2c43fb1: push   r15
    0x2c43fb3: push   r14
    0x2c43fb5: push   r13
    0x2c43fb7: push   r12
    0x2c43fb9: push   rbx
    0x2c43fba: sub    rsp,0x28
    0x2c43fbe: mov    rbx,rsi
    0x2c43fc1: mov    r14,rdi
    0x2c43fc4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c43fc9: mov    esi,0x200
    0x2c43fce: mov    rdi,r14
    0x2c43fd1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c43fd6: mov    edx,DWORD PTR [rbx+0x8]
    0x2c43fd9: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c43fdc: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c43fe0: mov    r9d,DWORD PTR [rbx+0x14]
    0x2c43fe4: mov    eax,DWORD PTR [rbx+0x18]
    0x2c43fe7: mov    QWORD PTR [rsp+0x20],rax
    0x2c43fec: mov    eax,DWORD PTR [rbx+0x1c]
    0x2c43fef: mov    QWORD PTR [rsp+0x18],rax
    0x2c43ff4: mov    eax,DWORD PTR [rbx+0x20]
    0x2c43ff7: mov    QWORD PTR [rsp+0x10],rax
    0x2c43ffc: mov    eax,DWORD PTR [rbx+0x24]
    0x2c43fff: mov    QWORD PTR [rsp+0x8],rax
    0x2c44004: mov    eax,DWORD PTR [rbx+0x28]
    0x2c44007: mov    QWORD PTR [rsp],rax
    0x2c4400b: movzx  ebp,BYTE PTR [rbx+0x2c]
    0x2c4400f: movzx  r10d,BYTE PTR [rbx+0x2d]
    0x2c44014: movzx  r11d,BYTE PTR [rbx+0x2e]
    0x2c44019: mov    r15d,DWORD PTR [rbx+0x30]
    0x2c4401d: mov    r12d,DWORD PTR [rbx+0x34]
    0x2c44021: mov    r13d,DWORD PTR [rbx+0x38]
    0x2c44025: mov    ebx,DWORD PTR [rbx+0x3c]
    0x2c44028: lea    rsi,[rip+0x32f171]        # 2f731a0 <Serialization::InitiationYieldPopulation_CurrentVersion+0x4>
    0x2c4402f: mov    eax,0x0
    0x2c44034: mov    rdi,r14
    0x2c44037: push   rbx
    0x2c44038: push   r13
    0x2c4403a: push   r12
    0x2c4403c: push   r15
    0x2c4403e: push   r11
    0x2c44040: push   r10
    0x2c44042: push   rbp
    0x2c44043: push   QWORD PTR [rsp+0x38]
    0x2c44047: push   QWORD PTR [rsp+0x48]
    0x2c4404b: push   QWORD PTR [rsp+0x58]
    0x2c4404f: push   QWORD PTR [rsp+0x68]
    0x2c44053: push   QWORD PTR [rsp+0x78]
    0x2c44057: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c4405c: add    rsp,0x60
    0x2c44060: mov    rax,r14
    0x2c44063: add    rsp,0x28
    0x2c44067: pop    rbx
    0x2c44068: pop    r12
    0x2c4406a: pop    r13
    0x2c4406c: pop    r14
    0x2c4406e: pop    r15
    0x2c44070: pop    rbp
    0x2c44071: ret
    0x2c44072: mov    rbx,rax
    0x2c44075: mov    rdi,r14
    0x2c44078: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c4407d: mov    rdi,rbx
    0x2c44080: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c43fb0";
}
#endif // XP2 scaffold
