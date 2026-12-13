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

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveHeresy
// XP2 pending 0x2da9ce0
c6::religious_units::RemoveHeresy::~RemoveHeresy() {
    throw "TODO: reconstruct 0x2da9ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpreadReligion
// XP2 pending 0x2dadae0
c6::religious_units::SpreadReligion::~SpreadReligion() {
    throw "TODO: reconstruct 0x2dadae0";
}
// XP2 pending 0x2da9d00
c6::religious_units::SpreadReligion::ClassParameters * c6::religious_units::SpreadReligion::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2da9d00";
}
// XP2 pending 0x2da9d10
const c6::religious_units::SpreadReligion::ClassParameters * c6::religious_units::SpreadReligion::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2da9d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::SpreadReligion
// XP2 pending 0x2dc8cd0
c6::religious_units::xp2::SpreadReligion::~SpreadReligion() {
    throw "TODO: reconstruct 0x2dc8cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Religion
// XP2 pending 0x2c43e30
c6::religious_units::UnitReligion::UnitReligion() {
    throw "TODO: reconstruct 0x2c43e30";
}
// XP2 pending 0x2c43e60
c6::religious_units::UnitReligion::~UnitReligion() {
    throw "TODO: reconstruct 0x2c43e60";
}
// XP2 pending 0x2c43fb0
AutoVariableString c6::religious_units::UnitReligion::toString() const {
    throw "TODO: reconstruct 0x2c43fb0";
}
#endif // XP2 scaffold
