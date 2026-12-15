#include "Simulation/Religion/Types.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Plot/Yields.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>
#include <stdexcept>

namespace Simulation::ReligiousUnits {
namespace {
using Initialization::UnitType;
using Simulation::Religion::none;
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

Id ReligionDefinitions::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c43e80
void Religion::Initialize(const Instance& unit, Simulation::Movement::Unit& moving, const Simulation::Initialization::UnitType& type) {
    parent = Parent{unit.owner, unit.id};
    Reset(moving, type);
}

// Linux XP2 RVA 0x2c43ec0
void Religion::Reset(Simulation::Movement::Unit& moving, const Simulation::Initialization::UnitType& type) {
    moving.religious_strength = type.religious_strength;
    moving.religion = Simulation::Religion::none;
    spread = type.spread_charges;
    heal = type.religious_heal_charges;
    deferred = 0;
    initiation_yield = Simulation::Religion::none;
    initiation_amount = 0;
    evict_percent = type.religion_evict_percent;
    foreign_modifier = 0;
    converts_barbarians = no_foreign = false;
    relic_flag = land_victory_flag = false;
    land_victory = improvement_faith = district_faith = 0;
    relic_source = Simulation::Religion::none;
    population.clear();
}

// Linux XP2 RVA 0x2c43fa0
void Religion::SetReligionType(Simulation::Movement::Unit& unit, Simulation::ReligiousUnits::Hash value, std::span<const Simulation::ReligiousUnits::Hash> hashes) {
    unit.religion = Simulation::ReligiousUnits::ReligionDefinitions{hashes}.GetIndex(value);
}

// Linux XP2 RVA 0x213ce80
Simulation::ReligiousUnits::Id Religion::GetReligionType(const Simulation::Movement::Unit& unit) { return unit.religion; }

// Linux XP2 RVA 0x213ce90
Simulation::ReligiousUnits::Id Religion::GetReligiousStrength(const Simulation::Movement::Unit& unit) { return unit.religious_strength; }

// Linux XP2 RVA 0x2ce6290
void Religion::ChangeReligiousStrength(Simulation::Movement::Unit& unit, Simulation::ReligiousUnits::Id delta) {
    unit.religious_strength = Simulation::ReligiousUnits::add(unit.religious_strength, delta);
}

// Linux XP2 RVA 0x213ccc0
Simulation::ReligiousUnits::Id Religion::GetSpreadCharges() const { return spread; }

// Local shared report for both signed charge counters.
void Religion::ChangeCharges(Simulation::ReligiousUnits::Id& charges, Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects& effects) {
    const auto old = charges;
    charges = Simulation::ReligiousUnits::add(charges, delta);
    if (delta && parent) {
        effects.Send(parent->owner, parent->unit,
                     {static_cast<Simulation::SkipTurn::EventType>(0xb2176dc4), 0, charges, old});
    }
}

// Linux XP2 RVA 0x2c44090
void Religion::ChangeSpreadCharges(Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects& effects) {
    ChangeCharges(spread, delta, effects);
}

// Linux XP2 RVA 0x213cfd0
Simulation::ReligiousUnits::Id Religion::GetReligiousHealCharges() const { return heal; }

// Linux XP2 RVA 0x2c44100
void Religion::ChangeReligiousHealCharges(Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects& effects) {
    ChangeCharges(heal, delta, effects);
}

// Linux XP2 RVA 0x2bf0eb0
Simulation::ReligiousUnits::Id Religion::GetNWDeferredCharges() const { return deferred; }

// Linux XP2 RVA 0x2422ce0
void Religion::ChangeNWDeferredCharges(Simulation::ReligiousUnits::Id delta) { deferred = Simulation::ReligiousUnits::add(deferred, delta); }

// Linux XP2 RVA 0x213ccf0
Simulation::ReligiousUnits::Id Religion::GetEvictPercent() const { return evict_percent; }

// Linux XP2 RVA 0x2ce63e0
void Religion::SetEvictPercent(Simulation::ReligiousUnits::Id value) { evict_percent = value; }

// Linux XP2 RVA 0x2422840
void Religion::ChangeEvictPercent(Simulation::ReligiousUnits::Id delta) { evict_percent = Simulation::ReligiousUnits::add(evict_percent, delta); }

// Linux XP2 RVA 0x2ce63f0
Simulation::ReligiousUnits::Id Religion::GetForeignSpreadModifier() const { return foreign_modifier; }

// Linux XP2 RVA 0x2ce6400
void Religion::SetForeignSpreadModifier(Simulation::ReligiousUnits::Id value) { foreign_modifier = value; }

// Linux XP2 RVA 0x2422920
void Religion::ChangeForeignSpreadModifier(Simulation::ReligiousUnits::Id delta) {
    foreign_modifier = Simulation::ReligiousUnits::add(foreign_modifier, delta);
}

// Linux XP2 RVA 0x20e0910
bool Religion::IsNoForeignSpread() const { return no_foreign; }

// Linux XP2 RVA 0x2422d20
void Religion::SetNoForeignSpread(bool value) { no_foreign = value; }

// Linux XP2 RVA 0x2ce6350
Simulation::ReligiousUnits::Id Religion::GetInitiationYield() const { return initiation_yield; }

// Linux XP2 RVA 0x2422bb0
void Religion::SetInitiationYield(Simulation::ReligiousUnits::Id yield) { initiation_yield = yield; }

// Linux XP2 RVA 0x2ce63d0
Simulation::ReligiousUnits::Id Religion::GetInitiationAmount() const { return initiation_amount; }

// Linux XP2 RVA 0x2422bc0
void Religion::SetInitiationAmount(Simulation::ReligiousUnits::Id amount) { initiation_amount = amount; }

// Linux XP2 RVA 0x2c44230
Simulation::ReligiousUnits::Id Religion::GetInitiationYieldPopulation(Simulation::ReligiousUnits::Id yield) const {
    Simulation::ReligiousUnits::Id total = 0;
    for (const auto& row : population) if (row.yield == yield) total = Simulation::ReligiousUnits::add(total, row.amount);
    return total;
}

// Linux XP2 RVA 0x2c44170
void Religion::ChangeInitiationYieldPopulation(Simulation::ReligiousUnits::Id yield, Simulation::ReligiousUnits::Id delta) {
    if (delta > 0) {
        population.push_back({yield, delta});
    } else if (delta < 0) {
        std::erase_if(population, [=](const auto& row) {
            return row.yield == yield && row.amount == -Simulation::ReligiousUnits::Wide{delta};
        });
    }
}

// Linux XP2 RVA 0x2ce6460
bool Religion::IsConvertsBarbarians() const { return converts_barbarians; }

// Linux XP2 RVA 0x2422700
void Religion::SetConvertsBarbarians(bool value) { converts_barbarians = value; }

// Linux XP2 RVA 0x28e1200
bool Religion::IsLandVictorySpread() const { return land_victory > 0; }

// Linux XP2 RVA 0x2422be0
void Religion::AddLandVictorySpread() { land_victory = Simulation::ReligiousUnits::add(land_victory, 1); }

// Linux XP2 RVA 0x2422bf0
void Religion::RemoveLandVictorySpread() { land_victory = Simulation::ReligiousUnits::add(land_victory, -1); }

// Linux XP2 RVA 0x28e0b20
Simulation::ReligiousUnits::Id Religion::GetDistrictFaithOnPlunder() const { return district_faith; }

// Linux XP2 RVA 0x2428fc0
void Religion::ChangeDistrictFaithOnPlunder(Simulation::ReligiousUnits::Id delta) {
    district_faith = Simulation::ReligiousUnits::add(district_faith, delta);
}

// Linux XP2 RVA 0x28e0b30
Simulation::ReligiousUnits::Id Religion::GetImprovementFaithOnPlunder() const { return improvement_faith; }

// Linux XP2 RVA 0x2428fe0
void Religion::ChangeImprovementFaithOnPlunder(Simulation::ReligiousUnits::Id delta) {
    improvement_faith = Simulation::ReligiousUnits::add(improvement_faith, delta);
}

// Linux XP2 RVA 0x28e0430
Simulation::ReligiousUnits::Id Religion::IsRelicUponDeath() const { return relic_source; }

// Linux XP2 RVA 0x2423080
void Religion::SetRelicUponDeath(Simulation::ReligiousUnits::Id source) { relic_source = source; }

} // namespace GameCore::Unit

namespace GameCore::Unit::Operations {

// Local adapter for BaseHandler's immutable hash.
SpreadReligion::SpreadReligion(Simulation::ReligiousUnits::SpreadRules& rules, Simulation::ReligiousUnits::Preview* preview, Simulation::ReligiousUnits::Hash hash)
    : BaseHandler(hash), rules(rules), preview(preview) {}

// Linux XP2 RVA 0x2dacd90
SpreadReligion::SpreadReligion(Simulation::ReligiousUnits::SpreadRules& rules, Simulation::ReligiousUnits::Preview* preview)
    : SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2dadac0
Simulation::ReligiousUnits::Hash SpreadReligion::GetOperationHash() { return 0x5eea3a1a; }

// Linux XP2 RVA 0x2dacd60
Simulation::ReligiousUnits::Id SpreadReligion::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return Simulation::ReligiousUnits::operation_type(context, GetOperationHash());
}

// Linux XP2 RVA 0x2dadaa0
Simulation::SkipTurn::Request SpreadReligion::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da9820
RemoveHeresy::RemoveHeresy(Simulation::ReligiousUnits::SpreadRules& rules, Simulation::ReligiousUnits::Preview* preview)
    : SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2da9cd0
Simulation::ReligiousUnits::Hash RemoveHeresy::GetOperationHash() { return 0xe24f39a9; }

// Linux XP2 RVA 0x2da97f0
Simulation::ReligiousUnits::Id RemoveHeresy::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return Simulation::ReligiousUnits::operation_type(context, GetOperationHash());
}

// Linux XP2 RVA 0x2da9cb0
Simulation::SkipTurn::Request RemoveHeresy::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8620
SpreadReligion::SpreadReligion(Simulation::ReligiousUnits::SpreadRules& rules, Simulation::ReligiousUnits::Preview* preview)
    : GameCore::Unit::Operations::SpreadReligion(rules, preview, GetOperationHash()) {}

// Linux XP2 RVA 0x2dc8cc0
Simulation::ReligiousUnits::Hash SpreadReligion::GetOperationHash() { return 0x5eea3a1a; }

// Linux XP2 RVA 0x2dc85f0
Simulation::ReligiousUnits::Id SpreadReligion::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return Simulation::ReligiousUnits::operation_type(context, GetOperationHash());
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

GameCore::Unit::Instance& SpreadReligion::Actor(const Manager& manager) const {
    auto& state = rules.world.grants.players.at(manager.context.owner);
    auto& actor = state.units.at(manager.context.unit_id);
    if (&actor.operations != &manager.operations || &state.movement.units.at(actor.id) != &manager.unit)
        throw std::invalid_argument("Spread Religion requires the live unit and operation queue");
    return actor;
}

// Linux XP2 RVA 0x2dad800
GameCore::City::Instance* SpreadReligion::GetEligibleTargetCity(
    const Manager& manager, const GameCore::Map::IInstance::Plot* origin) const {
    if (!origin) return nullptr;
    const auto& actor = Actor(manager);
    auto& world = rules.world;
    const auto candidate = [&](const GameCore::Map::IInstance::Plot* plot, bool center) -> GameCore::City::Instance* {
        if (!plot) return nullptr;
        const auto& tile = world.plots.at(plot->index);
        if (!tile.city || (center && tile.owner != actor.owner)) return nullptr;
        // Resolve the live center separately from the tile ownership check.
        for (auto& [owner, player] : world.players) {
            for (auto& city : player.cities.Native()) {
                if (city.view.location != plot->location) continue;
                if (actor.religion.IsNoForeignSpread() && city.key.owner != actor.owner) return nullptr;
                return &city;
            }
        }
        return nullptr;
    };
    if (auto* city = candidate(origin, true)) return city;
    for (Simulation::ReligiousUnits::Id d = 0; d < 6; ++d) {
        if (auto* city = candidate(world.religions.map.GetAdjacentPlot(origin->location, d), false))
            return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dad960
Simulation::ReligiousUnits::Q8 SpreadReligion::ComputePressure(const Manager& manager, bool foreign) const {
    const auto& actor = Actor(manager);
    const auto strength = GameCore::Unit::Religion::GetReligiousStrength(manager.unit);
    const auto base = Simulation::ReligiousUnits::percent(Simulation::ReligiousUnits::whole(strength), rules.strength_multiplier) >> 8;
    const auto remaining = Simulation::ReligiousUnits::Id(Simulation::ReligiousUnits::Wide{base} - actor.health.damage);
    const auto pressure = Simulation::ReligiousUnits::whole(std::max(0, remaining));
    const auto bonus = actor.religion.GetForeignSpreadModifier();
    return foreign && bonus > 0 ? Simulation::ReligiousUnits::percent(pressure, Simulation::ReligiousUnits::add(100, bonus)) : pressure;
}

bool SpreadReligion::CheckTarget(const Manager& manager, std::optional<Simulation::PlotCoord> location,
                                 bool visible_only) const {
    if (!manager.unit.CanMove()) return false;
    if (visible_only) return true;
    const auto& game = rules.world.religions;
    auto* city = GetEligibleTargetCity(manager, location ? game.map.GetPlot(*location) : nullptr);
    if (!city) return false;
    if (preview) {
        const auto& actor = Actor(manager);
        *preview = {};
        city->faith.SimulateSpreadReligion(GameCore::Unit::Religion::GetReligionType(manager.unit),
            actor.religion.GetEvictPercent(), ComputePressure(manager, actor.owner != city->key.owner),
            preview->majority, preview->followers, game);
    }
    return true;
}

// Linux XP2 RVA 0x2dacdc0
bool SpreadReligion::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                              std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    const auto& actor = Actor(manager);
    if (actor.religion.GetSpreadCharges() <= 0 || GameCore::Unit::Religion::GetReligionType(manager.unit) == Simulation::Religion::none ||
        Simulation::ReligiousUnits::Hash(actor.type) >= rules.world.grants.types.size() || rules.inquisitor(actor).value_or(false))
        return false;
    return CheckTarget(manager, location, visible_only);
}

// Linux XP2 RVA 0x2da9850
bool RemoveHeresy::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                            std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    const auto& actor = Actor(manager);
    if (actor.religion.GetSpreadCharges() <= 0) return false;
    if (Simulation::ReligiousUnits::Hash(actor.type) < rules.world.grants.types.size() && !rules.inquisitor(actor).value_or(true))
        return false;
    return CheckTarget(manager, location, visible_only);
}

// Shared order of the base and expansion handlers.
void SpreadReligion::ApplySpread(Manager& manager, Simulation::SkipTurn::StartData& data, bool per_population) const {
    auto& world = rules.world;
    auto& grants = world.grants;
    auto& actor = Actor(manager);
    auto& unit = actor.religion;
    const auto observed = [&] { return rules.observer_can_see && rules.observer_can_see(actor.owner); };
    if (observed()) {
        const auto location = manager.operations.location;
        manager.Send({Simulation::SkipTurn::EventType(0xb6b48d9c), 0, location.x, location.y});
    }
    const auto* plot = manager.context.has_plot ?
        world.religions.map.GetPlot(manager.operations.location) : nullptr;
    if (auto* city = GetEligibleTargetCity(manager, plot)) {
        const bool visible = rules.local_visibility && rules.local_visibility(manager.operations.location);
        manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
        if (visible) manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0xcfeda39a});
        const auto type = GameCore::Unit::Religion::GetReligionType(manager.unit);
        if (type != Simulation::Religion::none) {
            const auto pressure = ComputePressure(manager, actor.owner != city->key.owner);
            const auto initiated = city->faith.HasBeenInitiated(type);
            if (Simulation::ReligiousUnits::Hash(actor.type) < grants.types.size() && unit.GetEvictPercent() > 0)
                city->faith.RemoveOtherReligions(type, unit.GetEvictPercent());
            city->faith.AddReligiousPressure(type, pressure, actor.owner, world.religions);
            const auto name = world.religions.GetReligion(type) ? Simulation::ReligiousUnits::NameArgument::religion :
                              per_population ? Simulation::ReligiousUnits::NameArgument::empty : Simulation::ReligiousUnits::NameArgument::omitted;
            constexpr auto report = Simulation::SkipTurn::EventType(0x45b517d6);
            if (rules.city_report) {
                rules.city_report(*city, {report, Simulation::ReligiousUnits::Hash(rules.indices.faith), pressure >> 8,
                                          type, city->view.location}, name);
            }
            if (city->faith.GetMajorityReligion() == type && !initiated) {
                const auto grant = [&](Simulation::ReligiousUnits::Id yield, Simulation::ReligiousUnits::Id amount) {
                    grants.GrantYield(actor.owner, yield, Simulation::ReligiousUnits::whole(amount), rules.indices);
                    if (!observed()) return;
                    const auto& ids = rules.indices;
                    const bool labeled = yield == ids.culture || yield == ids.faith ||
                                         yield == ids.gold || yield == ids.science;
                    manager.Send({report, Simulation::ReligiousUnits::Hash(yield), labeled ? std::optional{amount} : std::nullopt,
                                  {}, manager.operations.location});
                };
                if (per_population) {
                    for (const auto yield : rules.yields) {
                        const auto flat_yield = unit.GetInitiationYield();
                        const auto rate = unit.GetInitiationYieldPopulation(yield);
                        auto amount = grants.AdjustForGameSpeed(Simulation::ReligiousUnits::Id(Simulation::ReligiousUnits::Wide{rate} * city->city.population));
                        if (yield == flat_yield) amount = Simulation::ReligiousUnits::add(amount, unit.GetInitiationAmount());
                        if (amount > 0) grant(yield, amount);
                    }
                } else if (const auto yield = unit.GetInitiationYield(); yield != Simulation::Religion::none) {
                    grant(yield, unit.GetInitiationAmount());
                }
            }
        }
        unit.ChangeSpreadCharges(-1, manager.effects);
        if (unit.GetSpreadCharges() > 0) {
            grants.players.at(actor.owner).movement.FinishUnitMoves(actor.id, grants.reports);
        } else {
            manager.Send({static_cast<Simulation::SkipTurn::EventType>(0xc1300ee7), 0, 0});
            world.DelayedDestroy(&actor);
        }
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2dad1f0
void SpreadReligion::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    ApplySpread(manager, data, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8650
void SpreadReligion::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    ApplySpread(manager, data, true);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d00
Simulation::SkipTurn::Parameters* SpreadReligion::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return parameters;
}

// Linux XP2 RVA 0x2da9d10
const Simulation::SkipTurn::Parameters* SpreadReligion::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return parameters;
}

// Linux XP2 RVA 0x2da9ce0
RemoveHeresy::~RemoveHeresy() = default;

// Linux XP2 RVA 0x2dadae0
SpreadReligion::~SpreadReligion() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8cd0
SpreadReligion::~SpreadReligion() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit {

// XP2 pending 0x2c43e30
void Religion::Construct() {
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
    ::xp2::unimplemented(0x2c43e30);
}

// XP2 pending 0x2c43e60
void Religion::Destruct() {
    /* XP2 assembly
    0x2c43e60: push   rbx
    0x2c43e61: mov    rbx,rdi
    0x2c43e64: lea    rdi,[rbx+0x40]
    0x2c43e68: call   1fa6570 <eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>::~vector()@plt>
    0x2c43e6d: mov    rdi,rbx
    0x2c43e70: pop    rbx
    0x2c43e71: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x2c43e60);
}

// XP2 pending 0x2c43fb0
AutoVariableString Religion::toString() const {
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
    ::xp2::unimplemented(0x2c43fb0);
}

const std::optional<Religion::Parent>& Religion::ParentUnit() const { return parent; }

} // namespace GameCore::Unit
