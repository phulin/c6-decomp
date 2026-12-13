#include "c6/unit_operations.hpp"
#include "c6/coastal_raid.hpp"
#include "c6/placement_rules.hpp"

#include "c6/clan_entry.hpp"
#include "c6/formation_commands.hpp"
#include "c6/fortify.hpp"
#include "c6/harvest.hpp"
#include "c6/improvement_entry.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::coastal_raid {
namespace {
Id whole(Id amount) { return Id(Hash(amount) << 8); }

movement::Unit& mover(initialization::StartingGrants& grants, const Unit& unit) {
    return grants.players.at(unit.owner).movement.units.at(unit.id);
}

PlotCoord destination(const ops::Operation& operation) {
    if (!operation.parameters) return initialization::invalid;
    return dynamic_cast<const unit_operations::SingleLocation&>(*operation.parameters).AsLocation();
}

bool defended(const plot_yield::Plot& tile, const plot_yield::Definitions& defs) {
    return tile.district && (tile.district->defensible || tile.IsCity(defs));
}

template<class Predicate>
bool any_neighbor(const Map& map, const Plot& origin, Predicate match) {
    for (Id d = 0; d != 6; ++d) {
        const auto* p = map.GetAdjacentPlot(origin.location, d);
        if (p && match(*p)) return true;
    }
    return false;
}
} // namespace

// Linux XP2 RVA 0x21435d0
bool Modifiers::CanConductRaid() const { return conduct; }

// Linux XP2 RVA 0x2423050
void Modifiers::SetConductRaid(bool value) { conduct = value; }

// Linux XP2 RVA 0x2d9af40
Id Modifiers::GetRaidBonus() const { return bonus; }

// Linux XP2 RVA 0x2423060
void Modifiers::ChangeRaidBonus(Id delta) { bonus = Id(Hash(bonus) + Hash(delta)); }

// Linux XP2 RVA 0x2be25a0
bool Modifiers::GetAdvancedCoastalRaid() const { return advanced > 0; }

// Linux XP2 RVA 0x242cdd0
void Modifiers::ChangeAdvancedCoastalRaid(Id delta) {
    advanced = Id(Hash(advanced) + Hash(delta));
}

// Linux XP2 RVA 0x28e1430
bool Modifiers::CanCaptureCombatUnits() const { return capture_combat; }

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(bool can_raid, Id bonus_q8) {
    enabled = can_raid;
    bonus = bonus_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(Modifiers& unit) const {
    unit.SetConductRaid(enabled);
    unit.ChangeRaidBonus(bonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(Modifiers& unit) const {
    unit.SetConductRaid(!enabled);
    unit.ChangeRaidBonus(Id(0u - Hash(bonus)));
    return true;
}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(bool use_advanced) {
    enabled = use_advanced;
    return true;
}

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? -1 : 1);
    return true;
}

const Modifiers& Capture::Effects(const Unit& unit) const {
    static const Modifiers empty{};
    const auto it = modifiers.find({unit.owner, unit.id});
    return it == modifiers.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2be10c0
Id Capture::GetCaptureChance(const Unit& victim, const Unit& attacker) const {
    const auto& unit = mover(lifetime.world.grants, attacker);
    const Id best = std::max({attacker.health.GetCombat(), unit.ranged_combat, unit.bombard_combat});
    const Id difference = whole(Id(Hash(best) - Hash(victim.health.GetCombat())));
    const Id denominator = whole(base_difference);
    if (denominator <= 0) return 0;
    // Q8 division truncates toward zero. AsInt after the multiply rounds down.
    const Id ratio = Id(std::int64_t(difference) * 256 / denominator);
    const Id change = Id(Hash(ratio) * 50u) >> 8;
    return std::clamp(50 + change, 0, 100);
}

// Linux XP2 RVA 0x28e1450
void Capture::AssignReligion(Unit& target, const Unit& source) const {
    // The native assignment includes the parent pointer (0x28e1610).
    target.religion = source.religion;
    auto& grants = lifetime.world.grants;
    auto& out = mover(grants, target);
    const auto& in = mover(grants, source);
    out.religion = in.religion;
    out.religious_strength = in.religious_strength;
}

// Linux XP2 RVA 0x28ca1d0
Id Capture::TryCaptureUnit(Unit* victim, Unit* attacker, PlotCoord location,
                           Id override_type, bool allow_capture, WorkerCityID city) const {
    if (!victim || !attacker || !location.IsValid()) return 0;
    auto& grants = lifetime.world.grants;
    if (grants.types.at(victim->type).spy) return 0;
    if (retreat_types.contains(victim->type)) {
        const auto retreat = best_retreat ? best_retreat(*victim, city)
            : components::MovementRules::GetBestRetreatLocation(lifetime.world, victim, city);
        if (!retreat.IsValid() || grants.Set(*victim, retreat, false) != 1) return 0;
        grants.players.at(victim->owner).movement.FinishUnitMoves(victim->id, grants.reports);
        operations(*victim).Clear();
        if (retreated) retreated(*victim);
        return 2;
    }
    const auto& actor = mover(grants, *attacker);
    const auto& roster = grants.players.at(attacker->owner).movement;
    if (actor.formation && formation_commands::GetUnitCount(roster.formations.at(*actor.formation)) >= 2) {
        formation_commands::State groups{lifetime, {}, {}, {}};
        if (!groups.CanAddUnit(attacker->owner, *actor.formation, victim)) return 0;
    }
    auto it = become.find(victim->type);
    Id type = it == become.end() ? -1 : it->second;
    const auto& source = mover(grants, *victim);
    if (fortify::IsCombat(source) && source.domain == actor.domain) {
        if ((!Effects(*attacker).CanCaptureCombatUnits() && !allow_capture) ||
            victim->IsBarbarian(grants.game)) return 0;
        const Id chance = GetCaptureChance(*victim, *attacker);
        if (chance < grants.game.GetRandNum(100)) return 0;
        type = override_type == -1 ? victim->type : override_type;
        const Id damage = grants.types.at(type).combat > 0 ? Id(float(max_hit_points) * 0.75f) : 0;
        victim->health.SetDamage(damage, health);
    }
    if (type == -1) return 0;

    const Id owner = victim->owner;
    const Id charges = builder::GetBuildCharges(*victim);
    const Id damage = victim->health.damage;
    const bool embarked = source.embarked;
    lifetime.Kill(victim, true, -1);
    auto* next = grants.InitUnit(attacker->owner, type, initialization::invalid);
    // Once the victim is removed even allocation or placement failure returns 1.
    if (!next) return 1;
    auto& movement = mover(grants, *next);
    movement.SetOriginalOwner(owner);
    if (attacker->IsBarbarian(grants.game)) {
        movement.tribe = next->barbarian_tribe = attacker->GetBarbarianTribeIndex();
    }
    if (!grants.IsValidLocation(*next, location, 0, nullptr, INT32_MAX)) {
        lifetime.Kill(next, true, -1);
        return 1;
    }
    grants.Set(*next, location, true);
    if (charges > 0) {
        builder::ChangeBuildCharges(*next, Id(Hash(charges) - Hash(builder::GetBuildCharges(*next))), effects);
    }
    next->health.SetDamage(damage, health);
    next->health.embarked = movement.embarked = embarked;
    AssignReligion(*next, *victim);
    grants.players.at(next->owner).movement.FinishUnitMoves(next->id, grants.reports);
    next->processed_turn = true;
    if (captured) captured(*next);
    if (notify) notify(*victim, *next);
    return 1;
}

// Linux XP2 RVA 0x2d9af30
Hash CoastalRaid::GetOperationHash() { return 0xcfb9b561; }

// Linux XP2 RVA 0x2d9a110
CoastalRaid::CoastalRaid(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9a0a0
std::unique_ptr<CoastalRaid> CoastalRaid::Create(World& world) {
    return std::make_unique<CoastalRaid>(world);
}

// Linux XP2 RVA 0x2d9a070
bool CoastalRaid::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc68d0
Hash xp2::CoastalRaid::GetOperationHash() { return 0xcfb9b561; }

// Linux XP2 RVA 0x2dc5e90
xp2::CoastalRaid::CoastalRaid(World& world) : coastal_raid::CoastalRaid(world) {}

// Linux XP2 RVA 0x2dc5df0
std::unique_ptr<xp2::CoastalRaid> xp2::CoastalRaid::Create(World& world) {
    return std::make_unique<CoastalRaid>(world);
}

// Linux XP2 RVA 0x2dc5dc0
bool xp2::CoastalRaid::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9ade0
std::shared_ptr<ops::Parameters> CoastalRaid::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2d9ae70
bool CoastalRaid::MakeRequest(const Registry& registry, PlotCoord at, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<unit_operations::SingleLocation&>(*out.parameters).SetAsLocation(at.x, at.y);
    return true;
}

Unit& World::Actor(const ops::Manager& manager) const {
    if (&capture.lifetime.world != &pillage.build.game || &entry.build != &pillage.build)
        throw std::invalid_argument("Coastal Raid requires a shared map and unit roster");
    return pillage.Actor(manager);
}

// Linux XP2 RVA 0x2be1b80
Id World::GetMinimumCoastalRaidMovement(const Unit& unit) const {
    Id cost = capture.Effects(unit).GetAdvancedCoastalRaid() ? advanced_cost : INT32_MAX;
    if (pillage.Effects(unit).GetAdvancedPillaging()) cost = std::min(cost, pillage.advanced_cost);
    cost = std::min(cost, pillage.movement_cost);
    return cost == INT32_MAX ? mover(pillage.build.game.grants, unit).GetMaxMoves() : cost;
}

// Linux XP2 RVA 0x2d9ab50
bool CoastalRaid::CanRaidPlot(const ops::Manager& manager, const Plot* plot) const {
    if (!plot || !manager.context.has_plot) return false;
    const auto& build = world.pillage.build;
    auto& grants = build.game.grants;
    const auto& yields = build.yields;
    const auto* origin = yields.map.GetPlot(manager.operations.location);
    const auto land = [&](const Plot& p) { return !yields.plots.at(p.index).IsWater(yields.defs); };
    const auto& tile = yields.plots.at(plot->index);
    if (!origin || !land(*plot) || tile.impassable || land(*origin) ||
        !any_neighbor(yields.map, *origin, land) || defended(tile, yields.defs)) return false;
    const auto& unit = world.Actor(manager);
    const auto hostile = [&](Id owner) { return world.pillage.at_war(unit.owner, owner); };
    bool civilian = false;
    for (const auto key : grants.occupants.GetUnits(plot->location, unit.layer)) {
        const auto* other = world.capture.lifetime.EditUnit(key);
        if (!other) continue;
        if (!hostile(other->owner)) return false;
        const auto& state = mover(grants, *other);
        if (fortify::IsCombat(state)) return false;
        if (!religious_units::UnitReligion::GetReligiousStrength(state)) civilian = true;
    }
    if (civilian) return true;
    if (tile.GetImprovementType() != -1) {
        return !tile.IsImprovementPillaged() &&
               build.game.plots.at(plot->index).GetImprovementOwner() != unit.owner &&
               (tile.owner == -1 || hostile(tile.owner));
    }
    if (!tile.district) return false;
    const Id owner = world.district_owner ? world.district_owner(*plot) : tile.owner;
    return (owner == -1 || hostile(owner)) &&
           !defended(tile, yields.defs) && !tile.IsDistrictPillaged() && tile.IsDistrictComplete() &&
           !yields.defs.districts.at(tile.GetDistrictType()).internal_only;
}

// Local adapter. The separate plot argument is unused by XP2.
bool xp2::CoastalRaid::CanStart(const ops::Manager& manager, const ops::Operation& operation,
                                 std::optional<PlotCoord>, bool visible_only) const {
    return CanStart(manager, operation, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc6550
bool xp2::CoastalRaid::CanStart(const ops::Manager& manager, const ops::Operation& operation,
                                 bool visible_only, Preview* preview) const {
    const auto& yields = world.pillage.build.yields;
    const auto& state = manager.unit;
    const auto* origin = yields.map.GetPlot(manager.operations.location);
    if (!fortify::IsCombat(state) || !manager.context.has_plot || !origin || state.domain != 0)
        return false;
    const auto& unit = world.Actor(manager);
    if (!world.capture.Effects(unit).CanConductRaid()) return false;
    if (visible_only) return true;
    const Id cost = world.GetMinimumCoastalRaidMovement(unit);
    if (state.GetMovesRemaining() < whole(state.GetMaxMoves()) && state.GetMovesRemaining() < whole(cost)) {
        if (preview) preview->insufficient_moves = true;
        return false;
    }

    const auto at = destination(operation);
    if (at.IsValid()) {
        const auto* p = yields.map.GetPlot(at);
        return p && yields.plots.at(p->index).owner != unit.owner &&
               any_neighbor(yields.map, *p, [&](const Plot& neighbor) { return &neighbor == origin; }) &&
               CanRaidPlot(manager, p);
    }
    if (!preview) return false;
    std::vector<Hash> plots;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = yields.map.GetAdjacentPlot(origin->location, d);
        if (!p) continue;
        const Id owner = yields.plots.at(p->index).owner;
        if (owner != -1 && (owner == unit.owner || !world.pillage.at_war(unit.owner, owner))) continue;
        if (CanRaidPlot(manager, p)) plots.push_back(p->index);
    }
    if (plots.empty()) return false;
    preview->plots = std::move(plots);
    return true;
}

// Non-unit branch of XP2 Start. Keep the improvement identity across
// activation, but look up the plot again for the actual plunder.
void World::RaidSite(Unit& actor, const Plot& site) const {
    auto& build = pillage.build;
    auto& grants = build.game.grants;
    const auto& tile = build.yields.plots.at(site.index);
    const bool hut = tile.IsGoodyHut(build.yields.defs);
    const Id improvement = tile.GetImprovementType();
    Id building = -1, district = -1;
    if (improvement != -1) {
        if (tile.IsImprovementPillaged()) return;
        const auto caps = grants.game.capability_manager;
        const bool active = caps ? Clans::IsActive(*caps) : pillage.clans_active;
        if (active && improvement == build.GetBarbarianCampImprovement()) {
            if (!clans) throw std::logic_error("Coastal Raid requires clan dispersal for an active camp");
            clans->ClearCamp(site.location, actor.owner, &actor);
        } else if (!entry.UnitActivateImprovement(&actor, &site)) {
            pillage.SetImprovementPillaged(&site, true, actor.owner);
        }
    } else {
        if (!tile.district || defended(tile, build.yields.defs)) return;
        auto* city = pillage.Owner(site);
        auto* roster = city ? city->queue.effects.districts : nullptr;
        auto* work = roster ? roster->EditDistrictAt(site.location) : nullptr;
        if (!work) return;
        building = pillage.first_pillagable_building(*city, *work);
        if (building != -1) {
            const Id cost = pillage.production_cost(*city, building);
            city->buildings.SetPillaged(building, true, false, actor.owner, city->queue, cost);
        } else {
            if (!work->state.complete || work->IsPillaged() ||
                build.yields.defs.districts.at(work->GetType()).internal_only) return;
            district = work->GetType();
            roster->SetPillaged(district, work->GetLocation(build.yields.map), true, actor.owner, -1, city->queue);
        }
    }
    if (!hut) {
        auto* stats = pillage.players.at(actor.owner).stats;
        if (!stats) throw std::logic_error("Coastal Raid requires player stats");
        stats->ChangeNumPillagedTiles(1);
    }
    const auto bonus = grants.AdjustForGameSpeed(capture.Effects(actor).GetRaidBonus());
    auto& player = grants.players.at(actor.owner);
    if (bonus > 0) player.treasury.ChangeGoldBalance(whole(bonus));
    const auto delta = Id(0u - Hash(GetMinimumCoastalRaidMovement(actor)));
    player.movement.ChangeUnitMovesRemaining(actor.id, whole(delta), grants.reports);
    pillage.AwardPlunder(actor, site);
    if (pillage.on_pillage) pillage.on_pillage(actor, improvement, building, district, site.index);
}

// Linux XP2 RVA 0x2dc5ec0
void xp2::CoastalRaid::Start(ops::Manager& manager, const ops::Node& node, ops::StartData& data) const {
    const auto at = destination(node);
    if (!at.IsValid()) return;
    const auto* plot = world.pillage.build.yields.map.GetPlot(at);
    if (!plot) return;
    auto& actor = world.Actor(manager);
    auto& grants = world.pillage.build.game.grants;
    auto& capture = world.capture;
    Unit* victim = nullptr;
    for (const auto key : grants.occupants.GetUnits(at, actor.layer)) {
        auto* other = capture.lifetime.EditUnit(key);
        if (other && !fortify::IsCombat(mover(grants, *other)) && !other->operations.IsDelayedDeath() &&
            world.pillage.at_war(other->owner, actor.owner)) {
            victim = other;
            break;
        }
    }
    if (!victim) {
        world.RaidSite(actor, *plot);
    } else if (capture.TryCaptureUnit(victim, &actor, victim->operations.location) == 1) {
        // XP2 continues with the old pointer, including after delayed removal.
        if (grants.IsValidLocation(*victim, actor.operations.location, 0, nullptr, INT32_MAX) == 1) {
            grants.Set(*victim, actor.operations.location, false);
            capture.operations(*victim).CompleteMovement();
        }
        if (world.on_capture) world.on_capture(actor, *victim);
    } else if (harvest::GetFormationClass(grants, *victim) == 1) {
        combat::ChangeDamage(victim->health, victim->health.max_damage, actor.owner, world.pillage.health);
    }
    if (!capture.Effects(actor).GetAdvancedCoastalRaid())
        grants.players.at(actor.owner).movement.FinishUnitMoves(actor.id, grants.reports);
    data.remove = data.action = true;
}

} // namespace c6::coastal_raid

namespace c6 {

// Linux XP2 RVA 0x2d9b060
unit_operations::SingleLocation* coastal_raid::CoastalRaid::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9b070
const unit_operations::SingleLocation* coastal_raid::CoastalRaid::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::CoastalRaid
// XP2 pending 0x2d9b040
c6::coastal_raid::CoastalRaid::~CoastalRaid() {
    throw "TODO: reconstruct 0x2d9b040";
}
// XP2 pending 0x2d9a0e0
GameCore::UnitOperationTypes c6::coastal_raid::CoastalRaid::GetOperationType() {
    throw "TODO: reconstruct 0x2d9a0e0";
}
// XP2 pending 0x2d9a140
void c6::coastal_raid::CoastalRaid::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    throw "TODO: reconstruct 0x2d9a140";
}
// XP2 pending 0x2d9a7c0
bool c6::coastal_raid::CoastalRaid::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x2d9a7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::CoastalRaid
// XP2 pending 0x2dc68e0
c6::coastal_raid::xp2::CoastalRaid::~CoastalRaid() {
    throw "TODO: reconstruct 0x2dc68e0";
}
// XP2 pending 0x2dc5e60
GameCore::UnitOperationTypes c6::coastal_raid::xp2::CoastalRaid::GetOperationType() {
    throw "TODO: reconstruct 0x2dc5e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedCoastalRaid
// XP2 pending 0x2438440
c6::coastal_raid::AdjustUnitAdvancedCoastalRaid::~AdjustUnitAdvancedCoastalRaid() {
    throw "TODO: reconstruct 0x2438440";
}
// XP2 pending 0x260fd80
c6::coastal_raid::AdjustUnitAdvancedCoastalRaid::AdjustUnitAdvancedCoastalRaid() {
    throw "TODO: reconstruct 0x260fd80";
}
// XP2 pending 0x23d75f0
const char * c6::coastal_raid::AdjustUnitAdvancedCoastalRaid::GetTypeName() {
    throw "TODO: reconstruct 0x23d75f0";
}
// XP2 pending 0x23d7600
void c6::coastal_raid::AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitRaiding
// XP2 pending 0x2433600
c6::coastal_raid::AdjustUnitRaiding::~AdjustUnitRaiding() {
    throw "TODO: reconstruct 0x2433600";
}
// XP2 pending 0x24c7010
c6::coastal_raid::AdjustUnitRaiding::AdjustUnitRaiding() {
    throw "TODO: reconstruct 0x24c7010";
}
// XP2 pending 0x235ae40
const char * c6::coastal_raid::AdjustUnitRaiding::GetTypeName() {
    throw "TODO: reconstruct 0x235ae40";
}
// XP2 pending 0x235ae50
void c6::coastal_raid::AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235ae50";
}
#endif // XP2 scaffold
