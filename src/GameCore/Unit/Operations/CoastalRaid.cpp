#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"

#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::CoastalRaid {
namespace {
Id whole(Id amount) { return Id(Hash(amount) << 8); }

Simulation::Movement::Unit& mover(Initialization::StartingGrants& grants, const Unit& unit) {
    return grants.players.at(unit.owner).movement.units.at(unit.id);
}

PlotCoord destination(const ops::Operation& operation) {
    if (!operation.parameters) return Initialization::invalid;
    return GameCore::Unit::Operations::CoastalRaid::GetParameters(operation.parameters.get())->AsLocation();
}

bool defended(const PlotYield::Plot& tile, const GameCore::AI::ValueManager& defs) {
    return tile.district && (tile.district->defensible || tile.IsCity(defs));
}

template<class Predicate>
bool any_neighbor(const GameCore::Map::IInstance& map, const Plot& origin, Predicate match) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(bool can_raid, Simulation::CoastalRaid::Id bonus_q8) {
    enabled = can_raid;
    bonus = bonus_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.SetConductRaid(enabled);
    unit.ChangeRaidBonus(bonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.SetConductRaid(!enabled);
    unit.ChangeRaidBonus(Simulation::CoastalRaid::Id(0u - Simulation::CoastalRaid::Hash(bonus)));
    return true;
}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(bool use_advanced) {
    enabled = use_advanced;
    return true;
}

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::CoastalRaid {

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
            : Components::MovementRules::GetBestRetreatLocation(lifetime.world, victim, city);
        if (!retreat.IsValid() || grants.Set(*victim, retreat, false) != 1) return 0;
        grants.players.at(victim->owner).movement.FinishUnitMoves(victim->id, grants.reports);
        operations(*victim).Clear();
        if (retreated) retreated(*victim);
        return 2;
    }
    const auto& actor = mover(grants, *attacker);
    const auto& roster = grants.players.at(attacker->owner).movement;
    if (actor.formation && FormationCommands::GetUnitCount(roster.formations.at(*actor.formation)) >= 2) {
        FormationCommands::State groups{lifetime, {}, {}, {}};
        if (!groups.CanAddUnit(attacker->owner, *actor.formation, victim)) return 0;
    }
    auto it = become.find(victim->type);
    Id type = it == become.end() ? -1 : it->second;
    const auto& source = mover(grants, *victim);
    if (Fortify::IsCombat(source) && source.domain == actor.domain) {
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
    const Id charges = Builder::GetBuildCharges(*victim);
    const Id damage = victim->health.damage;
    const bool embarked = source.embarked;
    // Standalone unit worlds can run without an active game's AI.
    if (auto* game = GameCore::Context::Globals::GetGame(); game && game->HasGlobalAi())
        game->EditGlobalAi().GetMayhemTracker().LogCapture(attacker, victim);
    lifetime.Kill(victim, true, -1);
    auto* next = grants.InitUnit(attacker->owner, type, Initialization::invalid);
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
        Builder::ChangeBuildCharges(*next, Id(Hash(charges) - Hash(Builder::GetBuildCharges(*next))), effects);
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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9af30
Simulation::CoastalRaid::Hash CoastalRaid::GetOperationHash() { return 0xcfb9b561; }

// Linux XP2 RVA 0x2d9a110
CoastalRaid::CoastalRaid(Simulation::CoastalRaid::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9a0a0
std::unique_ptr<CoastalRaid> CoastalRaid::Create(Simulation::CoastalRaid::World& world) {
    return std::make_unique<CoastalRaid>(world);
}

// Linux XP2 RVA 0x2d9a070
bool CoastalRaid::Register(Simulation::CoastalRaid::Registry& registry, Simulation::CoastalRaid::World& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc68d0
Simulation::CoastalRaid::Hash CoastalRaid::GetOperationHash() { return 0xcfb9b561; }

// Linux XP2 RVA 0x2dc5e90
CoastalRaid::CoastalRaid(Simulation::CoastalRaid::World& world) : GameCore::Unit::Operations::CoastalRaid(world) {}

// Linux XP2 RVA 0x2dc5df0
std::unique_ptr<CoastalRaid> CoastalRaid::Create(Simulation::CoastalRaid::World& world) {
    return std::make_unique<CoastalRaid>(world);
}

// Linux XP2 RVA 0x2dc5dc0
bool CoastalRaid::Register(Simulation::CoastalRaid::Registry& registry, Simulation::CoastalRaid::World& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ade0
std::shared_ptr<Simulation::SkipTurn::Parameters> CoastalRaid::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2d9ae70
bool CoastalRaid::MakeRequest(const Simulation::CoastalRaid::Registry& registry, Simulation::PlotCoord at, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    EditParameters(out.parameters.get())->SetAsLocation(at.x, at.y);
    return true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::CoastalRaid {

Unit& World::Actor(const GameCore::Unit::Operations::Manager& manager) const {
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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ab50
bool CoastalRaid::CanRaidPlot(const Manager& manager, const Simulation::CoastalRaid::Plot* plot) const {
    if (!plot || !manager.context.has_plot) return false;
    const auto& build = world.pillage.build;
    auto& grants = build.game.grants;
    const auto& yields = build.yields;
    const auto* origin = yields.map.GetPlot(manager.operations.location);
    const auto land = [&](const Simulation::CoastalRaid::Plot& p) { return !yields.plots.at(p.index).IsWater(yields.defs); };
    const auto& tile = yields.plots.at(plot->index);
    if (!origin || !land(*plot) || tile.impassable || land(*origin) ||
        !Simulation::CoastalRaid::any_neighbor(yields.map, *origin, land) || Simulation::CoastalRaid::defended(tile, yields.defs)) return false;
    const auto& unit = world.Actor(manager);
    const auto hostile = [&](Simulation::CoastalRaid::Id owner) { return world.pillage.at_war(unit.owner, owner); };
    bool civilian = false;
    for (const auto key : grants.occupants.GetUnits(plot->location, unit.layer)) {
        const auto* other = world.capture.lifetime.EditUnit(key);
        if (!other) continue;
        if (!hostile(other->owner)) return false;
        const auto& state = Simulation::CoastalRaid::mover(grants, *other);
        if (Simulation::Fortify::IsCombat(state)) return false;
        if (!GameCore::Unit::Religion::GetReligiousStrength(state)) civilian = true;
    }
    if (civilian) return true;
    if (tile.GetImprovementType() != -1) {
        return !tile.IsImprovementPillaged() &&
               build.game.plots.at(plot->index).GetImprovementOwner() != unit.owner &&
               (tile.owner == -1 || hostile(tile.owner));
    }
    if (!tile.district) return false;
    const Simulation::CoastalRaid::Id owner = world.district_owner ? world.district_owner(*plot) : tile.owner;
    return (owner == -1 || hostile(owner)) &&
           !Simulation::CoastalRaid::defended(tile, yields.defs) && !tile.IsDistrictPillaged() && tile.IsDistrictComplete() &&
           !yields.defs.districts.at(tile.GetDistrictType()).internal_only;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::CoastalRaid {

Id World::RaidCost(const Unit& unit, bool expansion) const {
    return expansion ? GetMinimumCoastalRaidMovement(unit) : pillage.Cost(unit);
}

}

namespace GameCore::Unit::Operations {

// The separate plot argument is unused. Both handlers read the request location.
bool CoastalRaid::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& operation,
                            std::optional<Simulation::PlotCoord>, bool visible_only) const {
    return CanStart(manager, operation, visible_only, nullptr);
}

// Linux XP2 RVA 0x2d9a7c0
bool CoastalRaid::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& operation,
                            bool visible_only, Simulation::CoastalRaid::Preview* preview) const {
    return CheckRaid(manager, operation, visible_only, preview, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// The separate plot argument is unused. Both handlers read the request location.
bool CoastalRaid::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& operation,
                                 std::optional<Simulation::PlotCoord>, bool visible_only) const {
    return CanStart(manager, operation, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc6550
bool CoastalRaid::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& operation,
                                 bool visible_only, Simulation::CoastalRaid::Preview* preview) const {
    return CheckRaid(manager, operation, visible_only, preview, true);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

bool CoastalRaid::CheckRaid(const Manager& manager, const Simulation::SkipTurn::Operation& operation, bool visible_only,
                            Simulation::CoastalRaid::Preview* preview, bool expansion) const {
    const auto& yields = world.pillage.build.yields;
    const auto& state = manager.unit;
    const auto* origin = yields.map.GetPlot(manager.operations.location);
    if (!Simulation::Fortify::IsCombat(state) || !manager.context.has_plot || !origin || state.domain != 0)
        return false;
    const auto& unit = world.Actor(manager);
    if (!world.capture.Effects(unit).CanConductRaid()) return false;
    if (visible_only) return true;
    const Simulation::CoastalRaid::Id cost = world.RaidCost(unit, expansion);
    if (state.GetMovesRemaining() < Simulation::CoastalRaid::whole(state.GetMaxMoves()) && state.GetMovesRemaining() < Simulation::CoastalRaid::whole(cost)) {
        if (preview) preview->insufficient_moves = true;
        return false;
    }

    const auto at = Simulation::CoastalRaid::destination(operation);
    if (at.IsValid()) {
        const auto* p = yields.map.GetPlot(at);
        return p && yields.plots.at(p->index).owner != unit.owner &&
               Simulation::CoastalRaid::any_neighbor(yields.map, *p, [&](const Simulation::CoastalRaid::Plot& neighbor) { return &neighbor == origin; }) &&
               CanRaidPlot(manager, p);
    }
    if (!preview) return false;
    std::vector<Simulation::CoastalRaid::Hash> plots;
    for (Simulation::CoastalRaid::Id d = 0; d < 6; ++d) {
        const auto* p = yields.map.GetAdjacentPlot(origin->location, d);
        if (!p) continue;
        const Simulation::CoastalRaid::Id owner = yields.plots.at(p->index).owner;
        if (owner != -1 && (owner == unit.owner || !world.pillage.at_war(unit.owner, owner))) continue;
        if (CanRaidPlot(manager, p)) plots.push_back(p->index);
    }
    if (plots.empty()) return false;
    preview->plots = std::move(plots);
    return true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::CoastalRaid {

// Non-unit branch of Start. Keep the improvement identity across
// activation, but look up the plot again for the actual plunder.
void World::RaidSite(Unit& actor, const Plot& site, bool expansion) const {
    auto& build = pillage.build;
    auto& grants = build.game.grants;
    const auto& tile = build.yields.plots.at(site.index);
    const bool hut = tile.IsGoodyHut(build.yields.defs);
    const Id improvement = tile.GetImprovementType();
    Id building = -1, district = -1;
    if (improvement != -1) {
        if (tile.IsImprovementPillaged()) return;
        if (pillage.IsActiveCamp(improvement)) {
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
    const auto delta = Id(0u - Hash(RaidCost(actor, expansion)));
    player.movement.ChangeUnitMovesRemaining(actor.id, whole(delta), grants.reports);
    pillage.AwardPlunder(actor, site);
    if (pillage.on_pillage) pillage.on_pillage(actor, improvement, building, district, site.index);
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9a140
void CoastalRaid::Start(Manager& manager, const Node& node, Simulation::SkipTurn::StartData& data) const {
    ExecuteRaid(manager, node, data, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5ec0
void CoastalRaid::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node& node, Simulation::SkipTurn::StartData& data) const {
    ExecuteRaid(manager, node, data, true);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

void CoastalRaid::ExecuteRaid(Manager& manager, const Node& node, Simulation::SkipTurn::StartData& data,
                              bool expansion) const {
    const auto at = Simulation::CoastalRaid::destination(node);
    if (!at.IsValid()) return;
    const auto* plot = world.pillage.build.yields.map.GetPlot(at);
    if (!plot) return;
    auto& actor = world.Actor(manager);
    auto& grants = world.pillage.build.game.grants;
    auto& capture = world.capture;
    Simulation::CoastalRaid::Unit* victim = nullptr;
    for (const auto key : grants.occupants.GetUnits(at, actor.layer)) {
        auto* other = capture.lifetime.EditUnit(key);
        if (other && !Simulation::Fortify::IsCombat(Simulation::CoastalRaid::mover(grants, *other)) && !other->operations.IsDelayedDeath() &&
            world.pillage.at_war(other->owner, actor.owner)) {
            victim = other;
            break;
        }
    }
    if (!victim) {
        world.RaidSite(actor, *plot, expansion);
    } else if (capture.TryCaptureUnit(victim, &actor, victim->operations.location) == 1) {
        // Both handlers continue with the old pointer, including after delayed removal.
        if (grants.IsValidLocation(*victim, actor.operations.location, 0, nullptr, INT32_MAX) == 1) {
            grants.Set(*victim, actor.operations.location, false);
            capture.operations(*victim).CompleteMovement();
        }
        if (world.on_capture) world.on_capture(actor, *victim);
    } else if (Simulation::Harvest::GetFormationClass(grants, *victim) == 1) {
        Simulation::Combat::ChangeDamage(victim->health, victim->health.max_damage, actor.owner, world.pillage.health);
    }
    if (!expansion || !capture.Effects(actor).GetAdvancedCoastalRaid())
        grants.players.at(actor.owner).movement.FinishUnitMoves(actor.id, grants.reports);
    data.remove = data.action = true;
}

// Linux XP2 RVA 0x2d9b060
GameCore::SharedParameters::SingleLocation* CoastalRaid::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9b070
const GameCore::SharedParameters::SingleLocation* CoastalRaid::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9a0e0
Simulation::CoastalRaid::Id CoastalRaid::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b040
CoastalRaid::~CoastalRaid() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5e60
Simulation::CoastalRaid::Id CoastalRaid::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc68e0
CoastalRaid::~CoastalRaid() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d75f0
const char* AdjustUnitAdvancedCoastalRaid::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_COASTAL_RAID"; }

// Linux XP2 RVA 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260fd80
void AdjustUnitAdvancedCoastalRaid::Construct() {
    /* XP2 assembly
    0x260fd80: push   rbx
    0x260fd81: mov    rbx,rdi
    0x260fd84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260fd89: mov    rax,QWORD PTR [rip+0x150a098]        # 3b19e28 <vtable for GameEffects::Effects::AdjustUnitAdvancedCoastalRaid+0xbce40>
    0x260fd90: add    rax,0x10
    0x260fd94: mov    QWORD PTR [rbx],rax
    0x260fd97: pop    rbx
    0x260fd98: ret
    */
    ::xp2::unimplemented(0x260fd80);
}

// Linux XP2 RVA 0x235ae40
const char* AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c7010
void AdjustUnitRaiding::Construct() {
    /* XP2 assembly
    0x24c7010: push   rbx
    0x24c7011: mov    rbx,rdi
    0x24c7014: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7019: mov    rax,QWORD PTR [rip+0x164b448]        # 3b12468 <vtable for GameEffects::Effects::AdjustUnitRaiding+0xcde60>
    0x24c7020: add    rax,0x10
    0x24c7024: mov    QWORD PTR [rbx],rax
    0x24c7027: pop    rbx
    0x24c7028: ret
    */
    ::xp2::unimplemented(0x24c7010);
}

} // namespace GameEffects::Effects
