#include "c6/unit_operations.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/game_stats.hpp"
#include "c6/heroes.hpp"
#include "c6/player_events.hpp"
#include "c6/combat_strength.hpp"
#include "city_combat.hpp"
#include "c6/melee_operations.hpp"
#include "c6/espionage.hpp"
#include "c6/formation_commands.hpp"
#include "c6/visibility.hpp"
#include "c6/npc.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::ranged_operations {
namespace {

constexpr auto garrison = TurnDistrict::garrison, outer = TurnDistrict::outer;

Id add(Id a, Id b) {
    return Id(Hash(a) + Hash(b));
}

Id q8(Id value) {
    return Id(Hash(value) << 8);
}

Id ceil_q8(Id value) {
    return (value >> 8) + ((value & 255) != 0);
}

Hash promotion_class(const Actor& a) {
    const auto& xp = a.xp.state;
    const auto type = Hash(xp.unit.GetType());
    return type < xp.player.types.size() ? xp.player.types[type].promotion_class : UINT32_MAX;
}

Type physical(const Unit& a, Type fallback) {
    if (a.ranged_combat > 0 && a.ranged_combat > a.bombard_combat && a.ranged_combat > a.combat)
        return Type::ranged;
    if (a.bombard_combat > 0 && a.bombard_combat > a.ranged_combat && a.bombard_combat > a.combat)
        return Type::bombard;
    return fallback;
}

Type preferred(const Unit& a) {
    if (a.ranged_combat > a.bombard_combat) return Type::ranged;
    if (a.bombard_combat > a.ranged_combat) return Type::bombard;
    return Type::none;
}

void append_target(const World& world, const Actor& a, const Map::Plot& plot, Targets& targets) {
    targets.plots.push_back(plot.index);
    const bool legal = world.TestRangedAttackInto(a, plot.location);
    targets.types.push_back(legal ? 0x34fec04du : 0u);
    targets.any |= legal;
}

} // namespace

// Linux XP2 RVA 0x20e9c60
const Hash* PromotionClasses::Find(Hash type) const {
    if (const auto* row = At(type)) return row;
    const auto it = std::ranges::find(hashes, type);
    return it == hashes.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x295b170
Id PromotionClasses::GetTypeIndex(Hash type) const {
    if (type < hashes.size()) return Id(type);
    if (!IsHash(type)) return -1;
    const auto* ref = Find(type);
    return ref ? Id(ref - hashes.data()) : -1;
}

// Linux XP2 RVA 0x29538b0
Id PromotionClasses::GetIndex(Hash type) const {
    return GetTypeIndex(type);
}

// Linux XP2 RVA 0x2167880
bool Actor::IsBypassWalls() const {
    return bypass_walls;
}

// Linux XP2 RVA 0x2167890
bool Actor::IsEnableWallAttack() const {
    return enable_wall_attack;
}

// Linux XP2 RVA 0x2be21c0
bool Actor::GetIgnoreRangedVsDistrictPenalty() const {
    return ignore_district_penalty;
}

// Linux XP2 RVA 0x2c29680
bool Actor::HasBypassWallsPromotionClass(Hash type, const PromotionClasses& classes) const {
    const auto* ref = classes.Find(type);
    return ref && bypass_classes.contains(*ref);
}

// Linux XP2 RVA 0x2c29770
bool Actor::HasEnableWallAttackPromotionClass(Hash type, const PromotionClasses& classes) const {
    const auto* ref = classes.Find(type);
    return ref && wall_attack_classes.contains(*ref);
}

// Linux XP2 RVA 0x2be2160
bool PlayerWalls::GetEnableWallAttackWholeGamePromotionClass(
    Id index, const initialization::GrantPlayer* units) const {
    return (units ? units->wall_attack_by_class : attack_by_class).at(index) > 0;
}

// Linux XP2 RVA 0x2be2180
bool PlayerWalls::GetEnableWallAttackWholeGameSameReligion() const {
    return same_religion > 0;
}

// Linux XP2 RVA 0x2b5fdb0
bool PlayerWalls::GetEnableWallAttackWholeGameSameReligionPromotionClass(
    Hash type, const PromotionClasses& classes) const {
    const Id index = classes.GetIndex(type);
    return index != -1 && index < std::ssize(same_religion_by_class) && same_religion_by_class[index] > 0;
}

// Linux XP2 RVA 0x26f92d0
bool CityWalls::GetPreventBypassOuterDefenses() const {
    return city.prevent_bypass > 0;
}

// Linux XP2 RVA 0x26f92e0
bool CityWalls::GetPreventMeleeAttackOuterDefenses() const {
    return city.prevent_melee > 0;
}

// Linux XP2 RVA 0x2c289f0
Id Actor::GetRange() const {
    return xp.state.unit.range;
}

// Linux XP2 RVA 0x2c281e0
Id Actor::GetFormationUnitCount() const {
    return orders.formation ? Id(formation_commands::GetUnitCount(orders.formation->formation)) : -1;
}

// Linux XP2 RVA 0x2c27f20
bool Actor::GetCanAttackAfterMoving() const {
    const auto& unit = orders.unit;
    return attack_after_moving || (unit.base_moves && unit.GetMaxMoves() > *unit.base_moves);
}

// Linux XP2 RVA 0x28e0800
bool Actor::GetCanMoveAfterAttacking() const {
    return orders.unit.move_after_attacking > 0;
}

// Linux XP2 RVA 0x26b0d90
Id Actor::GetAttacksRemaining() const {
    return orders.unit.attacks_remaining;
}

// Linux XP2 RVA 0x2c27e40
bool Actor::ChangeAttacksRemaining(Id delta) {
    auto& attacks = orders.unit.attacks_remaining;
    const Id next = std::max(0, add(attacks, delta));
    if (next == attacks) return false;
    attacks = next;
    orders.Send({ops::EventType(0x35597c21), 0, attacks});
    return true;
}

// Linux XP2 RVA 0x293d400
void Actor::SyncMovesRemaining(movement::Player& player, movement::Reporter& reports) const {
    player.UpdateAttributes(orders.unit.formation.value(), reports);
}

// Linux XP2 RVA 0x28ccce0
Type GetCombatType(const Unit* a, const Unit* d) {
    if (!a) return Type::none;
    if (a->domain == 1) return Type::air;
    if (!d) return Type::none;
    if (a->religious_strength > 0 && d->religious_strength > 0) return Type::religious;
    return physical(*a, Type::melee);
}

// Linux XP2 RVA 0x28ccf20
Type GetCombatType(const Unit* a, const Site* d) {
    if (!a) return Type::none;
    if (a->domain == 1) return Type::air;
    if (!d) return Type::none;
    return physical(*a, a->religious_strength > 0 ? Type::religious : Type::melee);
}

// Linux XP2 RVA 0x2be0720
bool CanAttackDomain(const Unit& a, Id domain) {
    return domain != 1 || (a.domain == 1 && a.bombard_combat <= a.ranged_combat);
}

// Linux XP2 RVA 0x28e04e0
bool CanBypassCombatUnits(const Unit& unit) {
    return unit.bypass_combat;
}

// Linux XP2 RVA 0x24225d0
void SetBypassCombatUnits(Unit& unit, bool value) {
    unit.bypass_combat = value;
}

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(std::optional<bool> bypass) {
    enabled = bypass.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(Unit& unit) const {
    SetBypassCombatUnits(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(Unit& unit) const {
    SetBypassCombatUnits(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x28e0500
bool CanFightWhileEmbarked(const Unit& unit) {
    return unit.fight_while_embarked;
}

// Linux XP2 RVA 0x242cef0
void SetFightWhileEmbarked(Unit& unit, bool value) {
    unit.fight_while_embarked = value;
}

// Linux XP2 RVA 0x23d7e70
bool AdjustUnitFightWhileEmbarked::Initialize(std::optional<bool> can_fight) {
    enabled = can_fight.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d7ee0
bool AdjustUnitFightWhileEmbarked::Apply(Unit& unit) const {
    SetFightWhileEmbarked(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x23d7f10
bool AdjustUnitFightWhileEmbarked::Remove(Unit& unit) const {
    SetFightWhileEmbarked(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x2be11f0
bool CanFightWhileEmbarked(const Unit& a, Type type) {
    return (type != Type::ranged && type != Type::bombard) || a.domain != 2 ||
           !a.embarked || CanFightWhileEmbarked(a);
}

// Linux XP2 RVA 0x2be0290
bool World::CanAttackPlayer(const Actor& a, Id player, Id target) const {
    if (player == -1 || target == -1) return false;
    if (placement(a).IsAtWarWith(player, target)) return true;
    return can_declare(player, target) && !banned(player, 0x1b4d9d8f) && !banned(target, 0x1b4d9d8f);
}

// Linux XP2 RVA 0x2be0240
bool World::CanAttackTarget(const Actor& a, Id player, const Site* d, Type type) const {
    return player != -1 && d && type != Type::religious && d->defensible &&
           CanAttackPlayer(a, player, d->owner);
}

// Linux XP2 RVA 0x2bd91a0
bool World::CanAttackTarget(const Actor& a, const Site& d, Type type) const {
    const auto& unit = a.orders.unit;
    if (!fortify::IsCombat(unit) || unit.owner == d.owner) return false;
    if (unit.embarked && !unit.fight_while_embarked && type != Type::melee && unit.domain != 1)
        return false;
    if (!a.GetCanAttackAfterMoving() && unit.HasMoved()) return false;
    return CanAttackTarget(a, unit.owner, &d, type);
}

// Linux XP2 RVA 0x2be0340
bool World::CanAttackTarget(const Actor& attacker, const Actor& defender, Type type) const {
    const auto& a = attacker.orders.unit;
    const auto& d = defender.orders.unit;
    if (!attacker.GetCanAttackAfterMoving() && a.HasMoved()) return false;
    if (type == Type::religious && a.religious_strength > 0) return d.religious_strength > 0;
    if (!fortify::IsCombat(a) || (!attacker.target_air && d.domain == 1)) return false;
    switch (type) {
    case Type::ranged:
    case Type::bombard: {
        if (a.ranged_combat <= 0 && a.bombard_combat <= 0) return false;
        bool valid = d.formation_class != 2 && d.formation_class != 1;
        if ((d.formation_class == 1 || d.embarked) && CanBypassCombatUnits(a)) valid = true;
        if (d.formation_class == 1 && defender.maintenance.unit.health.GetCombat(true) != 0 &&
            defender.GetFormationUnitCount() == 1) valid = true;
        if (!valid) return false;
        break;
    }
    case Type::melee:
        if (a.ranged_combat >= a.combat || a.bombard_combat >= a.combat ||
            (a.domain == 2 && d.embarked) || (a.domain != d.domain && !d.embarked)) return false;
        break;
    case Type::air:
        if (d.domain != 1 && (d.formation_class == 2 ||
            (a.bombard_combat <= 0 && a.ranged_combat <= 0))) return false;
        break;
    default: return false;
    }
    return CanAttackPlayer(attacker, a.owner, d.owner);
}

const Unit* World::best_defender(const Actor& a, PlotCoord location, Hash flags) const {
    const auto& unit = a.orders.unit;
    if (!CanAttackDomain(unit, 1)) flags |= 0x10;
    return placement(a).GetBestDefender(location, -1, unit.owner, &unit, flags);
}

// Linux XP2 RVA 0x28ccc20
bool World::TestPriorityTargetAttackInto(const Actor& a, PlotCoord location) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    const auto* site = placement(a).GetEnemyDistrict(location, unit.owner);
    if (site && site->defensible) return false;
    const auto* defender = best_defender(a, location, 0x29);
    if (!defender || fortify::IsCombat(*defender)) return false;
    return CanAttackTarget(a, actor(*defender), GetCombatType(&unit, defender));
}

// Linux XP2 RVA 0x28ccde0
bool World::TestRangedAttackInto(const Actor& a, PlotCoord location) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    auto type = preferred(unit);
    const auto* d = placement(a).GetEnemyDistrict(location, unit.owner);
    if (d && d->defensible) {
        if (type == Type::none) type = GetCombatType(&unit, d);
        return CanAttackTarget(a, *d, type);
    }
    const auto* defender = best_defender(a, location);
    if (!defender) return false;
    if (type == Type::none) type = GetCombatType(&unit, defender);
    return CanAttackTarget(a, actor(*defender), type);
}

// Linux XP2 RVA 0x2da6cc0
RangeAttack::RangeAttack(World& state) : BaseHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2da7770
Hash RangeAttack::GetOperationHash() {
    return 0x09d0292a;
}

// Linux XP2 RVA 0x2da6c50
std::unique_ptr<RangeAttack> RangeAttack::Create(World& state) {
    return std::make_unique<RangeAttack>(state);
}

// Linux XP2 RVA 0x2da6c20
bool RangeAttack::Register(Registry& registry, World& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2da6c90
Id RangeAttack::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da7470
bool RangeAttack::MakeRequest(const Registry& registry, PlotCoord target, ops::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    request.runtime_id = handler->GetType();
    request.parameters = handler->MakeParameters();
    static_cast<unit_operations::SingleLocation&>(*request.parameters).SetAsLocation(target.x, target.y);
    return true;
}

// Linux XP2 RVA 0x2da7530
std::shared_ptr<ops::Parameters> RangeAttack::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2da6d80
bool RangeAttack::HasNecessaryVisionOfPlot(const Actor& a, PlotCoord from, PlotCoord to,
                                           Id range, bool indirect) const {
    const auto owner = a.orders.unit.owner;
    return world.sight.visibility.GetVisibility(owner).GetRevealedState(to) == visibility::State::visible &&
           (indirect || world.sight.CanSeePlot(&a.xp.state.unit, owner, range, from, to));
}

// Linux XP2 RVA 0x2da76b0
void RangeAttack::VisitRing(const Actor& a, const Map::Plot* plot, Targets& targets) const {
    if (plot && world.sight.visibility.GetVisibility(a.orders.unit.owner).GetRevealedState(plot->location)
                == visibility::State::visible)
        append_target(world, a, *plot, targets);
}

void Targets::Publish(unit_operations::Results& out) && {
    if (plots.empty()) return;
    out.arrays[0x7341ab55] = std::move(plots);
    out.arrays[0x257d8b5f] = std::move(types);
}

// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           std::optional<PlotCoord>, bool visible_only,
                           unit_operations::Results* results) const {
    Targets targets;
    const bool allowed = CanStart(manager, request, visible_only, results ? &targets : nullptr);
    if (results) std::move(targets).Publish(*results);
    return allowed;
}

// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           std::optional<PlotCoord>, bool visible_only) const {
    return CanStart(manager, request, visible_only, nullptr);
}

// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           bool visible_only, Targets* out) const {
    const auto& unit = manager.unit;
    if (!unit.formation || !manager.formation) return false;
    const auto& a = world.actor(unit);
    if ((!a.GetCanAttackAfterMoving() && unit.HasMoved()) ||
        !CanFightWhileEmbarked(unit, Type::ranged) || unit.domain == 1 ||
        (unit.ranged_combat <= 0 && unit.bombard_combat <= 0)) return false;
    if (visible_only) return true;
    if (manager.FormationFriendlyCount() > manager.context.plot_unit_limit) return false;
    const auto from = manager.operations.location;
    const auto range = a.GetRange();
    const auto& map = world.placement(a).map;
    const auto target = request.parameters ? request.parameters->target : PlotCoord{-9999, -9999};
    if (target.IsValid()) {
        const auto modifiers = request.parameters->GetModifiers();
        if (Map::GetPlotDistance(from, target, map.GetGridWidth(), map.GetGridHeight(),
                                 map.IsWrapX(), map.IsWrapY()) > range ||
            !HasNecessaryVisionOfPlot(a, from, target, range, range > 2) ||
            !world.TestRangedAttackInto(a, target)) return false;
        if (modifiers != 16) return true;
        for (const auto* other : world.placement(a).occupants(target, unit.layer))
            if (other && fortify::IsCombat(*other)) return true;
        return false;
    }
    if (!out) return true;
    Targets targets;
    if (range >= 3) {
        for (Hash ring = 1; ring <= Hash(range); ++ring)
            map.IterateRing(from.x, from.y, ring, [&](const auto* plot) { VisitRing(a, plot, targets); });
    } else {
        const auto& roster = a.xp.state.unit;
        std::vector<unit_sight::PlotEntry> plots;
        world.sight.GetSightPlots(unit.owner, range, from.x, from.y, roster.CanSeeThroughFeatures(),
                                  roster.CanSeeThroughTerrain(), plots);
        for (const auto& entry : plots)
            if (entry.distance <= range) append_target(world, a, *map.GetPlot(entry.plot), targets);
    }
    const bool any = targets.any;
    // The result map's two array keys are written only for a nonempty list.
    if (!targets.plots.empty()) *out = std::move(targets);
    return any;
}

// Linux XP2 RVA 0x2da6cf0
bool RangeAttack::Update(ops::Manager& manager, const ops::Node& node, ops::ProcessingData& data) const {
    if (!node.parameters) throw std::invalid_argument("RangeAttack update requires SingleLocation");
    auto& a = world.actor(manager.unit);
    if (world.TestRangedAttackInto(a, node.parameters->target)) {
        world.RangedAttackInto(a, node.parameters->target);
        data.done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2be1dc0
bool World::BypassSupport(const Actor* other, Hash type) const {
    return other && (other->IsBypassWalls() || other->HasBypassWallsPromotionClass(type, promotion_classes));
}

// Linux XP2 RVA 0x2be1ed0
bool World::MeleeSupport(const Actor* other, Hash type) const {
    return other && (other->IsEnableWallAttack() ||
                     other->HasEnableWallAttackPromotionClass(type, promotion_classes));
}

// Linux XP2 RVA 0x2be18e0
bool World::TestAdjacentEnemyUnits(const District& d, const Actor& a,
                                   const std::function<bool(const Actor*)>& test) const {
    const auto& rules = placement(a);
    const Id owner = a.orders.unit.owner;
    if (owner == -1 || !rules.IsAtWarWith(owner, d.site.owner)) return false;
    auto& grants = sight.units;
    const auto& occupants = grants.occupants;
    for (Id dir = 0; dir < 6; ++dir) {
        const auto* adjacent = rules.map.GetAdjacentPlot(d.location, dir);
        if (!adjacent) continue;
        for (Id layer = 0; layer < occupants.GetLayerCount(); ++layer) {
            for (const auto key : occupants.GetUnitsByIndex(adjacent->location, layer)) {
                const auto player = grants.players.find(key.owner);
                if (player == grants.players.end()) continue;
                const auto* unit = player->second.FindByID(key.id);
                if (!unit || unit->operations.IsDelayedDeath() || unit->owner != owner) continue;
                if (test(&actor(player->second.movement.units.at(unit->id)))) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bd9100
bool World::CanBypassOuterDefenses(const District& d, const Actor& a) const {
    const auto* ref = promotion_classes.Find(promotion_class(a));
    const Hash type = ref ? *ref : UINT32_MAX;
    return TestAdjacentEnemyUnits(d, a, [this, type](const Actor* u) { return BypassSupport(u, type); });
}

// Linux XP2 RVA 0x2bd9260
bool World::CanMeleeAttackOuterDefenses(const District& d, const Actor& a) const {
    const auto* ref = promotion_classes.Find(promotion_class(a));
    const Hash type = ref ? *ref : UINT32_MAX;
    return TestAdjacentEnemyUnits(d, a, [this, type](const Actor* u) { return MeleeSupport(u, type); });
}

// Linux XP2 RVA 0x2be01e0
Hash World::GetDefenseType(const District& d, const Actor& a) const {
    if (d.damage.outer_damage == d.damage.outer_max || CanBypassOuterDefenses(d, a)) return garrison;
    return outer;
}

// Linux XP2 RVA 0x2bd93b0
Id CalculateExperienceEarned(const Results& r, bool attacking, bool kill) {
    const auto member = [](Actor* actor) -> std::optional<city_combat::ExperienceMember> {
        if (!actor) return {};
        return city_combat::ExperienceMember{actor->xp, actor->orders.unit,
            actor->maintenance.unit.health.barbarian, actor->free_cities};
    };
    const auto a = member(r.attacker), d = member(r.defender);
    return city_combat::CalculateExperienceEarned(attacking, a ? &*a : nullptr, d ? &*d : nullptr,
        r.type, r.GetVersusType(), kill, r.district && r.district->site.owner != -1 && r.district->free_cities);
}

} // namespace c6::ranged_operations

namespace c6::city_combat {

// Unit opponents cap XP before the multiplier. District capture and ordinary
// district attacks cap the base instead. A district strike has a fixed award.
// Linux XP2 RVA 0x2bd93b0
Id CalculateExperienceEarned(bool attacking, const ExperienceMember* a, const ExperienceMember* d,
                             Type type, Hash versus, bool kill, bool free_district) {
    using ranged_operations::add;
    using ranged_operations::q8;
    using ranged_operations::ceil_q8;
    const auto* member = attacking ? a : d;
    if (!member || !member->xp.CanEarnExperience() || (!attacking && !fortify::IsCombat(d->movement))) return 0;
    if (a && d && d->movement.owner != -1) {
        const auto& opponent = attacking ? *d : *a;
        if ((opponent.barbarian || opponent.free_cities) && member->xp.state.GetLevel() >= 2) return 1;
    }
    if (versus == city_range_attack::district_vs_unit) return 2;
    const auto bonus = a ? a->xp.GetExperienceModifier(true) : 256;
    if (versus == 0xc2f3d823 && attacking) {
        const Id base = free_district && a->xp.state.GetLevel() >= 2 ? 1 : (kill ? 10 : 3);
        return ceil_q8(Id(Hash(base) * Hash(bonus)));
    }
    if (!a || !d) return 0;
    const bool ranged = type == Type::ranged || type == Type::bombard;
    const auto& unit = a->movement;
    const Id attack = q8(type == Type::ranged ? unit.ranged_combat :
                         type == Type::bombard ? unit.bombard_combat : unit.combat);
    const Id defense = q8(d->movement.combat);
    if (attack <= 0 || defense <= 0) return 0;
    const Id numerator = Id(Hash(attacking ? defense : attack) * (kill ? 2u : 1u));
    const auto ratio = Id((std::int64_t(numerator) * 256) / (attacking ? attack : defense));
    const auto base = ceil_q8(add(q8((ranged ? 1 : 2) + attacking), ratio));
    const auto multiplier = attacking ? bonus : d->xp.GetExperienceModifier(false);
    return std::min(10, ceil_q8(Id(Hash(base) * Hash(multiplier))));
}

} // namespace c6::city_combat

namespace c6::ranged_operations {

void World::emit(Step step, const Results& r) const {
    if (effect) effect(step, r);
}

namespace {

// The physical strength helpers share the wounded, fuel, terrain and
// proposed-effect terms. Flanking, support, river and landing are melee only.
combat::MeleeUnit snapshot(const Actor& actor) {
    auto unit = actor.maintenance.unit.health;
    const auto& movement = actor.orders.unit;
    unit.domain = movement.domain;
    unit.remaining_moves_q8 = movement.GetMovesRemaining();
    unit.embarked = movement.embarked;
    unit.can_fight_embarked = movement.fight_while_embarked;
    unit.fortify_turns = fortify::GetFortifyTurns(actor.orders.operations);
    unit.combat_adjacency = false;
    unit.delayed_death = actor.orders.operations.IsDelayedDeath() || unit.delayed_death;
    return unit;
}

} // namespace

void World::strengths(Results& r, combat::MeleeContext context) const {
    const auto& a = r.attacker->orders.unit;
    const bool ranged = r.GetAttackIsRanged();
    auto& attack = r.attack.strength;
    auto& defense = r.defense.strength;
    const bool melee = r.type == Type::melee;
    if (!melee) context.river_crossing = context.coastal_land = false;
    context.type = combat::CombatType(r.type);
    context.pass_results_to_modifiers = !r.execution;
    auto attacker = snapshot(*r.attacker);
    attacker.ignore_rivers = a.ignore_rivers;
    attacker.ignore_shores = a.ignore_shores;
    attack.base_q8 = q8(melee ? attacker.GetCombat(attacker.embarked && context.coastal_land)
                              : ranged ? a.ranged_combat : a.bombard_combat);
    if (r.defender) {
        const auto defender = snapshot(*r.defender);
        const auto& d = r.defender->orders.unit;
        defense.base_q8 = q8(d.combat);
        attack.modifier_q8 = combat::GetAttackStrengthModifier(attacker, defender, context);
        defense.modifier_q8 = combat::GetDefenseStrengthModifier(defender, attacker, context);
    } else {
        const auto& district = *r.district;
        const auto* live = district.strike && district.strike->strength ? district.strike : nullptr;
        defense.base_q8 = live ? live->GetBaseDefenseStrength() : district.site.base_defense_q8;
        const Id base_mods = live ? live->GetBaseDefenseStrengthModifiers(false) : district.defense_modifier_q8;
        if (proposals) {
            context.proposals = proposals;
            const auto* plot = sight.tiles.map.GetPlot(r.location);
            context.proposal_id = proposals->ProposeCombat({attacker, district.site.owner, plot, context.type});
        }
        attack.modifier_q8 = combat::GetAttackStrengthModifier(attacker, district,
            r.attacker->GetIgnoreRangedVsDistrictPenalty(), context);
        defense.modifier_q8 = add(base_mods, combat::GetDefenseStrengthModifier(district, attacker, context));
        if (proposals) proposals->ForgetCombat(context.proposal_id);
    }
}

void World::generate_unit(Results& r, Type type, Random* random) const {
    r.type = type;
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    if (type == Type::bombard) emit(Step::forget, r);
    const auto damage = combat::CalculateUnitVsUnitDamage(r.defense.strength, r.attack.strength, random);
    const auto& defender = r.defender->maintenance.unit.health;
    const auto final_damage = add(defender.damage, damage);
    if (type == Type::ranged) emit(Step::forget, r);
    const bool kill = final_damage >= 100;
    r.defense.StoreHit({r.defense.strength, damage, final_damage});
    r.attack.StoreHit({r.attack.strength});
    r.SetMaxHitPoints(Slot::attacker, r.attacker->maintenance.unit.health.max_damage);
    r.SetMaxHitPoints(Slot::defender, defender.max_damage);
    r.SetExperience(Slot::defender, CalculateExperienceEarned(r, false, false));
    r.SetExperience(Slot::attacker, CalculateExperienceEarned(r, true, kill));
    r.advances = r.retaliates = false;
}

// Linux XP2 RVA 0x28d08c0
void World::GenerateRangedUnitVsUnitCombatResults(Results& r, Random* random) const {
    generate_unit(r, Type::ranged, random);
}

// Linux XP2 RVA 0x28d1750
void World::GenerateBombardUnitVsUnitCombatResults(Results& r, Random* random) const {
    generate_unit(r, Type::bombard, random);
}

// Linux XP2 RVA 0x2bd8cc0
Id World::CalculateDamage(const Results& r, Hash defense, Random* random) const {
    const auto& d = *r.district;
    const auto& a = *r.attacker;
    const auto& attack = r.attack.strength;
    const auto& defend = r.defense.strength;
    Id urban = 0;
    bool prevent_bypass = false, prevent_melee = false;
    if (d.site.owner != -1) {
        if (d.free_cities) {
            if (d.site.defensible && d.walls) {
                const auto* game = sight.units.game.components;
                const auto* manager = game ? FreeCitiesManager::Get(*game) : free_cities;
                const auto* city = manager ? manager->GetFreeCityAt(d.walls->city.identity.location) : nullptr;
                if (city) urban = city->GetUrbanDefenses();
            }
        } else if (const auto owner = wall_effects.find(d.site.owner);
                   owner != wall_effects.end() && owner->second.buildings) {
            urban = owner->second.buildings->GetCityUrbanDefenses();
        }
        if (d.site.defensible && d.walls) {
            prevent_bypass = d.walls->GetPreventBypassOuterDefenses();
            prevent_melee = d.walls->GetPreventMeleeAttackOuterDefenses();
        }
    }
    const bool bypass = !urban && CanBypassOuterDefenses(d, a) && !prevent_bypass;
    DamageParameters p{add(attack.base_q8, attack.modifier_q8), add(defend.base_q8, defend.modifier_q8),
                       d.damage.garrison_max, d.damage.outer_damage, d.damage.outer_max, defense,
                       10, 1, 24, 5, 12, bypass};
    if (!CanAttackTarget(a, d.site, r.type)) return 0;
    const auto value = c6::CalculateDamage(p, random);
    if (defense != outer || value <= 0) return value;

    bool permanent = false, same_religion = false;
    const Id owner = a.orders.unit.owner;
    const auto player = wall_effects.find(owner);
    if (owner != -1) {
        const PlayerWalls empty{};
        const auto& effects = player != wall_effects.end() ? player->second : empty;
        const auto type = promotion_class(a);
        const auto* ref = promotion_classes.Find(type);
        if (ref) {
            const Id index = Id(ref - promotion_classes.hashes.data());
            const auto units = sight.units.players.find(owner);
            if (units != sight.units.players.end() && !units->second.wall_attack_by_class.empty())
                permanent = effects.GetEnableWallAttackWholeGamePromotionClass(index, &units->second);
            else if (!effects.attack_by_class.empty())
                permanent = effects.GetEnableWallAttackWholeGamePromotionClass(index);
        }
        if (d.walls && (effects.GetEnableWallAttackWholeGameSameReligion() ||
                        effects.GetEnableWallAttackWholeGameSameReligionPromotionClass(type, promotion_classes))) {
            if (!religions) throw std::invalid_argument("Wall attack requires the religion manager");
            const auto& faith = sight.units.players.at(owner).religion;
            same_religion = faith.GetReligionTypeCreated(*religions) == d.walls->city.faith.GetMajorityReligion();
        }
    }

    Hash percent = 0;
    if (r.type == Type::melee) {
        const bool support = !urban && !prevent_melee && CanMeleeAttackOuterDefenses(d, a);
        percent = support || permanent || same_religion ? 100 : 15;
    } else if (r.type == Type::ranged) {
        percent = a.GetIgnoreRangedVsDistrictPenalty() ? 100 : 50;
    } else if (r.type == Type::bombard) {
        percent = 100;
    }
    return Id(Hash(value) * percent) / 100;
}

// Linux XP2 RVA 0x291f920
bool District::HasMaxDamage() const {
    return damage.garrison_damage >= damage.garrison_max;
}

// Linux XP2 RVA 0x2be06d0
bool CanCapture(const Actor& a, const District&) {
    const auto& unit = a.orders.unit;
    const auto melee = snapshot(a).GetCombat();
    return unit.ranged_combat <= melee && unit.bombard_combat <= melee;
}

// Linux XP2 RVA 0x28d0110
void World::GenerateMeleeUnitVsDistrictCombatResults(Results& r, Random* random) const {
    auto& a = *r.attacker;
    auto& d = *r.district;
    const auto& unit = a.maintenance.unit.health;
    const auto& site = d.damage;
    r.type = Type::melee;
    r.district_major = sight.units.game.processor.players.at(d.site.owner).major;
    r.defense_type = GetDefenseType(d, a);
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    emit(Step::forget, r);
    combat::MemberDamage attack{r.attack.strength}, defense{r.defense.strength};
    attack.damage_to = city_range_attack::Manager::CalculateDamage(
        add(defense.strength.base_q8, defense.strength.modifier_q8),
        add(attack.strength.base_q8, attack.strength.modifier_q8), random);
    defense.damage_to = CalculateDamage(r, garrison, random);
    const auto outer_hit = CalculateDamage(r, outer, random);
    attack.final_damage_to = add(unit.damage, attack.damage_to);
    defense.final_damage_to = add(site.garrison_damage, defense.damage_to);
    if (attack.final_damage_to >= unit.max_damage && defense.final_damage_to >= site.garrison_max) {
        const bool save_district = Id(Hash(attack.final_damage_to) - Hash(unit.max_damage)) >
                                   Id(Hash(defense.final_damage_to) - Hash(site.garrison_max));
        auto& saved = save_district ? defense : attack;
        saved.final_damage_to = add(save_district ? site.garrison_max : unit.max_damage, -1);
        saved.damage_to = Id(Hash(saved.final_damage_to) - Hash(save_district ? site.garrison_damage : unit.damage));
    }
    const bool lethal = defense.final_damage_to >= site.garrison_max;
    r.SetDamageFrom(Slot::defender, attack.damage_to);
    r.SetDefenseDamageTo(Slot::defender, outer_hit);
    r.SetFinalDefenseDamageTo(Slot::defender, add(site.outer_damage, outer_hit));
    r.defense.StoreHit(defense);
    r.attack.StoreHit(attack);
    r.SetMaxHitPoints(Slot::attacker, unit.max_damage);
    r.SetMaxHitPoints(Slot::defender, site.garrison_max);
    r.SetMaxDefenseHitPoints(Slot::defender, site.outer_max);
    r.SetExperience(Slot::attacker, CalculateExperienceEarned(r, true, lethal && site.city_center));
    r.SetExperience(Slot::defender, 0);
    r.advances = lethal && CanCapture(a, d) && (a.orders.unit.domain != 0 || !site.city_center || unit.major);
    r.retaliates = true;
    r.attack.era = sight.units.game.players.at(a.orders.unit.owner).era;
    r.defense.era = sight.units.game.players.at(d.site.owner).era;
}

void World::generate_district(Results& r, Type type, Random* random) const {
    r.type = type;
    r.defense_type = GetDefenseType(*r.district, *r.attacker);
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    emit(Step::forget, r);
    const auto& district = r.district->damage;
    const auto damage = CalculateDamage(r, garrison, random);
    const auto final_damage = add(district.garrison_damage, damage);
    const auto outer_hit = CalculateDamage(r, outer, random);
    r.defense.StoreHit({r.defense.strength, damage, final_damage});
    r.SetDefenseDamageTo(Slot::defender, outer_hit);
    r.SetFinalDefenseDamageTo(Slot::defender, add(district.outer_damage, outer_hit));
    r.attack.StoreHit({r.attack.strength});
    r.SetMaxHitPoints(Slot::attacker, r.attacker->maintenance.unit.health.max_damage);
    r.SetMaxHitPoints(Slot::defender, district.garrison_max);
    r.SetMaxDefenseHitPoints(Slot::defender, district.outer_max);
    r.SetExperience(Slot::attacker, district.garrison_damage < district.garrison_max
        ? CalculateExperienceEarned(r, true, false) : 0);
    r.SetExperience(Slot::defender, 0);
    r.SetEra(Slot::attacker, sight.units.game.players.at(r.attacker->orders.unit.owner).era);
    r.SetEra(Slot::defender, sight.units.game.players.at(r.district->site.owner).era);
    r.advances = r.retaliates = false;
}

// Linux XP2 RVA 0x28d0de0
void World::GenerateRangedUnitVsDistrictCombatResults(Results& r, Random* random) const {
    generate_district(r, Type::ranged, random);
}

// Linux XP2 RVA 0x28d1b80
void World::GenerateBombardUnitVsDistrictCombatResults(Results& r, Random* random) const {
    generate_district(r, Type::bombard, random);
}

namespace {

city_range_attack::Results strike_view(const Results& r) {
    city_range_attack::Results strike;
    strike.district = r.attacking_district->strike;
    strike.unit = r.defender ? &r.defender->xp.state.unit : nullptr;
    strike.location = r.location;
    strike.type = Hash(r.type);
    strike.versus = r.GetVersusType();
    strike.attacker = r.attack;
    strike.defender = r.defense;
    strike.garrison_hp = r.attack.maximum;
    strike.outer_hp = r.attack.outer_max;
    strike.unit_hp = r.defense.maximum;
    strike.attacker_era = r.attack.era;
    strike.defender_era = r.defense.era;
    strike.experience = r.defense.xp;
    strike.attacker_damage_from = r.attack.damage_from;
    strike.defender_damage_from = r.defense.damage_from;
    strike.retreat_when_killed = r.defense.GetFlag(0);
    strike.individual_placement = r.individual_placement;
    strike.wmd = r.wmd;
    return strike;
}

} // namespace

// Linux XP2 RVA 0x28cf220
bool World::GenerateRangedCombatResults(Results* r, Random* random, bool execution) const {
    if (!r) return false;
    r->execution = execution;
    switch (r->GetVersusType()) {
    case 0x58e7998b: GenerateRangedUnitVsUnitCombatResults(*r, random); break;
    case 0xc2f3d823: GenerateRangedUnitVsDistrictCombatResults(*r, random); break;
    case city_range_attack::district_vs_unit: {
        if (!strikes || !r->attacking_district->strike) return false;
        auto strike = strike_view(*r);
        strike.execution = execution;
        if (!strikes->GenerateRangedDistrictVsUnitCombatResults(strike, random)) return false;
        r->type = Type::ranged;
        r->attack.StoreHit(strike.attacker);
        r->defense.StoreHit(strike.defender);
        r->attack.maximum = strike.garrison_hp;
        r->attack.outer_max = strike.outer_hp;
        r->defense.maximum = strike.unit_hp;
        r->attack.xp = 0;
        r->defense.xp = strike.experience;
        r->attack.era = strike.attacker_era;
        r->defense.era = strike.defender_era;
        r->advances = r->retaliates = false;
        break;
    }
    default: return false;
    }
    return true;
}

// Linux XP2 RVA 0x28cf290
bool World::GenerateBombardCombatResults(Results* r, Random* random) const {
    if (!r || !r->attacker) return false;
    if (r->defender) GenerateBombardUnitVsUnitCombatResults(*r, random);
    else if (r->district) GenerateBombardUnitVsDistrictCombatResults(*r, random);
    else return false;
    return true;
}

// Linux XP2 RVA 0x28cd390
Type World::GetCombatTypeFromMembers(const Results& r) {
    if (r.attacker) {
        const auto& a = r.attacker->orders.unit;
        if (a.domain == 1) return Type::air;
        if (r.wmd != UINT32_MAX) return Type::icbm;
        if (r.defender) return GetCombatType(&a, &r.defender->orders.unit);
        return r.district ? GetCombatType(&a, &r.district->site) : Type::none;
    }
    if (!r.attacking_district) return Type::none;
    if (r.wmd != UINT32_MAX) return Type::icbm;
    return Type(city_range_attack::Manager::GetCombatType(r.attacking_district->strike,
        r.defender ? &r.defender->xp.state.unit : nullptr));
}

// Linux XP2 RVA 0x28cf1a0
void World::SetCombatTypeFromMembers(Results* r) {
    if (r) r->type = GetCombatTypeFromMembers(*r);
}

// Linux XP2 RVA 0x28cdef0
bool World::GenerateCombatResults(Results& r, Random* random, bool execution) const {
    if (r.type == Type::none) SetCombatTypeFromMembers(&r);
    r.execution = execution;
    bool generated = false;
    switch (r.type) {
    case Type::melee: generated = GenerateMeleeCombatResults(&r, random); break;
    case Type::religious: generated = GenerateReligiousCombatResults(&r, random, execution); break;
    case Type::air: generated = GenerateAirCombatResults(&r, random); break;
    case Type::ranged: generated = GenerateRangedCombatResults(&r, random, execution); break;
    case Type::bombard: generated = GenerateBombardCombatResults(&r, random); break;
    case Type::icbm: generated = generate_icbm && generate_icbm(r, random, execution); break;
    default: break;
    }
    city_combat::AdjustRetreats(*this, r);
    return generated;
}

// Explicit melee, ranged and bombard lack support members at 0x28cd150.
// Linux XP2 RVA 0x28ca120
bool World::GenerateCombatResults(Type type, Actor* attacker, Actor* defender, Results& r) const {
    if (!attacker || !defender) return false;
    r.SetUnit(Slot::attacker, attacker);
    r.SetDistrict(Slot::defender, nullptr);
    r.SetUnit(Slot::defender, defender);
    if (!r.GetLocation().IsValid()) r.SetLocation(r.GetLocation(Slot::defender));
    r.SetType(type);
    AddSupportMembers(&r, 0);
    return GenerateCombatResults(r, &gameplay);
}

// Linux XP2 RVA 0x28c9dd0
bool World::GenerateCombatResults(Type type, Actor* attacker, District* district, Results& r) const {
    if (!attacker || !district) return false;
    r.SetUnit(Slot::attacker, attacker);
    r.SetUnit(Slot::defender, nullptr);
    r.SetDistrict(Slot::defender, district);
    r.SetLocation(r.GetLocation(Slot::defender));
    r.SetType(type);
    AddSupportMembers(&r, 0);
    return GenerateCombatResults(r, &gameplay);
}

// Linux XP2 RVA 0x28b93e0
void ChangeDamage(District* district, Id delta, Hash defense, Id owner, Id turn) {
    if (district) district->damage.ChangeDamage(defense, delta, owner, turn, district->effects);
}

// Linux XP2 RVA 0x28d89a0
void World::ResolveRangedUnitVsUnitCombat(const Results& r) const {
    if (!r.attacker || !r.defender) return;
    auto& a = *r.attacker;
    auto& d = *r.defender;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(d.orders.operations.location)) return;
    auto& target = d.maintenance.unit.health;
    combat::ChangeDamage(target, r.defense.damage_to, a.orders.unit.owner, health);
    a.xp.state.ChangeExperience(r.attack.xp);
    d.xp.state.ChangeExperience(r.defense.xp);
    if (joint_war_xp) {
        joint_war_xp(d.orders.unit.owner, a.orders.unit.owner, r.location, r.defense.xp);
        joint_war_xp(a.orders.unit.owner, d.orders.unit.owner, r.location, r.attack.xp);
    }
    if (target.IsDead()) {
        emit(Step::propose_melee, r);
        const bool captured = capture_allowed && capture_allowed(r) &&
            d.orders.unit.domain == a.orders.unit.domain && try_capture(r) == 1;
        if (!captured) {
            if (Hash(d.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7) emit(Step::create_relic, r);
            emit(Step::defeated, r);
            emit(Step::death_notice, r);
        }
        emit(Step::forget_melee, r);
    } else if (sight.units.game.config.IsAnyMultiplayer()) {
        emit(Step::multiplayer_notice, r);
    }
    a.orders.Clear();
    d.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x28d9280
void World::ResolveRangedUnitVsDistrictCombat(const Results& r) const {
    if (!r.attacker || !r.district) return;
    auto& a = *r.attacker;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(r.district->location)) return;
    const Id owner = a.orders.unit.owner;
    const Id turn = a.orders.context.turn;
    if (r.defense.outer > 0 && r.district->damage.outer_max > 0)
        ChangeDamage(r.district, r.defense.outer, outer, owner, turn);
    ChangeDamage(r.district, r.defense.damage_to, garrison, owner, turn);
    a.xp.state.ChangeExperience(r.attack.xp);
    if (joint_war_xp) joint_war_xp(owner, r.district->site.owner, r.location, r.attack.xp);
    a.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x28d5590
void World::ResolveRangedCombat(const Results& r) const {
    switch (r.GetVersusType()) {
    case 0x58e7998b: ResolveRangedUnitVsUnitCombat(r); break;
    case 0xc2f3d823: ResolveRangedUnitVsDistrictCombat(r); break;
    case city_range_attack::district_vs_unit:
        if (strikes && r.attacking_district->strike)
            strikes->ResolveRangedDistrictVsUnitCombat(strike_view(r));
        break;
    }
}

// Linux XP2 RVA 0x28c9750
void World::Initialize(const std::function<void(Hash)>& register_log) {
    // Only the combat log registration is observable. The CSV header is presentation.
    if (register_log) register_log(0x13f5d8ac);
}

// Linux XP2 RVA 0x28ceb00
bool World::IsEnemyOrZOC(Id player, PlotCoord location, const movement::Placement& rules) {
    if (rules.GetBestDefender(location, -1, player, nullptr, 1)) return true;
    const auto domain = rules.plot(location).water ? 0 : 2;
    return rules.IsInEnemyZOC(player, domain, -1, location, 0, {}, false);
}

// Linux XP2 RVA 0x28cf430
PlotCoord World::FindRetreatWhenKilledPlot(const Actor* subject, bool first_valid) const {
    const auto* map = sight.units.game.map;
    if (!subject || !map) return PlotCoord::Default();
    const auto& unit = subject->xp.state.unit;
    const auto* origin = unit.GetPlot(*map);
    if (!origin || unit.owner == -1 || !sight.units.game.GetPlayer(unit.owner)) return PlotCoord::Default();
    const auto* definition = unit.GetDefinition(sight.units);
    const auto sites = retreats.find(unit.owner);
    if (!definition || sites == retreats.end()) return PlotCoord::Default();
    const auto& locations = sites->second;
    auto best = PlotCoord::Default();
    Id nearest = INT32_MAX;
    const auto consider = [&](const Map::Plot& tile) {
        if (tile.location == origin->location ||
            placement(*subject).IsValidLocation(subject->orders.unit, tile.location, 8) != 1) return false;
        if (first_valid) {
            best = tile.location;
            return true;
        }
        const auto distance = map->GetPlotDistance(tile.location, origin->location);
        if (distance < nearest) {
            nearest = distance;
            best = tile.location;
        }
        return false;
    };
    for (const auto& rule : retreat_rules) {
        if (rule.unit != definition->hash) continue;
        if (rule.building != -1 && locations.cities) {
            for (const auto& [id, city] : locations.cities->GetList()) {
                const auto& buildings = city.GetBuildings();
                if (!buildings.HasBuilding(rule.building)) continue;
                const auto* tile = map->GetPlot(buildings.GetBuildingLocation(rule.building));
                if (tile && consider(*tile)) return best;
            }
        }
        if (rule.improvement != -1) {
            for (const auto index : locations.improvement_plots) {
                const auto* tile = map->GetPlot(index);
                if (!tile || tile->location == origin->location) continue;
                const auto& info = sight.tiles.plots.at(index);
                if (info.GetImprovementType() == rule.improvement && !info.IsImprovementPillaged() &&
                    consider(*tile)) return best;
            }
        }
    }
    return best;
}

// Linux XP2 RVA 0x28d56d0
bool World::TryForcedRetreat(Actor* attacker, Actor* defender, const Results& results, Hash /*report_id*/) const {
    const auto* map = sight.units.game.map;
    if (!attacker || !defender || !map || !fortify::IsCombat(defender->orders.unit) ||
        results.GetDamageTo(Slot::defender) <= results.GetDamageTo(Slot::attacker)) return false;
    auto& a = attacker->orders;
    auto& d = defender->orders;
    const auto from = d.operations.location;
    using Direction = Hexspace::Direction;
    const auto away = Direction::TurnAround(map->GetDirectionToPlot(from, a.operations.location));
    const auto* target = map->GetAdjacentPlot(from, away);
    // No side search or additional damage if the initial neighbor is off the map.
    if (!target || !d.formation) return false;
    ops::MoveExecution retreat(d);
    if (retreat.TestMoveTo(target, 0) <= 0) {
        target = map->GetAdjacentPlot(from, Direction::TurnRight(away));
        if (!target || retreat.TestMoveTo(target, 0) <= 0) {
            target = map->GetAdjacentPlot(from, Direction::TurnLeft(away));
            if (target && retreat.TestMoveTo(target, 0) <= 0) target = nullptr;
        }
    }
    if (!target) {
        const combat::Strength defense{q8(results.GetCombatStrength(Slot::defender)),
                                       q8(results.GetStrengthModifier(Slot::defender))};
        const combat::Strength attack{q8(results.GetCombatStrength(Slot::attacker)),
                                      q8(add(10, results.GetStrengthModifier(Slot::attacker)))};
        const auto damage = combat::CalculateUnitVsUnitDamage(defense, attack, nullptr);
        combat::ChangeDamage(defender->maintenance.unit.health,
            damage - results.GetDamageTo(Slot::defender), a.unit.owner, health);
        return false;
    }
    retreat.SetFormation(target->location, 1, 0);
    d.formation->CompleteMovement();
    ops::MoveExecution(a).SetFormation(from, 1, 0);
    auto& group = *a.formation;
    if (group.formation.CanCapture()) {
        const auto& rules = placement(*attacker);
        const auto layer = rules.GetLocationLayer(group.location);
        for (auto i = rules.occupants(from, layer).size(); i > 0; --i) {
            const auto occupants = rules.occupants(from, layer);
            if (i > occupants.size()) continue;
            const auto* other = occupants[i - 1];
            if (!other || rules.delayed_death(*other) || fortify::IsCombat(*other)) continue;
            auto& victim = actor(*other);
            const auto* def = victim.xp.state.unit.GetDefinition(sight.units);
            if ((def && def->spy) || !rules.IsAtWarWith(a.unit.owner, other->owner)) continue;
            auto* captor = group.EditCombatUnit();
            if (!captor) continue;
            auto& effects = a.moves->captures;
            if (effects.try_capture(victim.orders, *captor, victim.orders.operations.location)) continue;
            effects.kill(victim.orders, true, a.unit.owner);
            effects.notify(victim.orders, *captor, 0x3f11d594, from);
            if (other->religious_strength > 0)
                effects.impact(-1, other->religion, group.location, a.unit.owner, true);
        }
    }
    a.formation->CompleteMovement();
    return true;
}

// Linux XP2 RVA 0x28cbbe0
void World::ResolveCombat(Results& r) const {
    const auto& local = sight.visibility.GetVisibility(sight.units.game.local_observer);
    auto* a = r.attacker;
    auto* d = r.defender;
    if (report_visibility) {
        if (a) report_visibility(r, 0);
        if (d) report_visibility(r, 1);
        if (r.interceptor.actor) report_visibility(r, 2);
    }
    // Visibility selects the placement path before deaths can change sight.
    r.individual_placement = local.IsVisible(r.location) ||
        (a && local.IsVisible(a->orders.operations.location)) ||
        (d && local.IsVisible(d->orders.operations.location)) ||
        (!a && r.type == Type::icbm && r.attacking_district && local.IsVisible(r.attacking_district->location));
    if (report_combat) report_combat(r);
    switch (r.type) {
    case Type::melee: ResolveMeleeCombat(r); break;
    case Type::religious: ResolveReligiousCombat(r); break;
    case Type::air: ResolveAirCombat(r); break;
    case Type::ranged:
    case Type::bombard: ResolveRangedCombat(r); break;
    case Type::icbm:
        if (resolve_icbm) resolve_icbm(r);
        break;
    default: break;
    }
    if (a) {
        a->ChangeAttacksRemaining(-1);
        if (!a->GetCanMoveAfterAttacking()) {
            auto& player = sight.units.players.at(a->orders.unit.owner).movement;
            if (a->GetAttacksRemaining() <= 0)
                player.FinishFormationMoves(a->orders.unit.formation.value(), reports);
            a->SyncMovesRemaining(player, reports);
        }
        if (d && a->force_retreat) {
            if (a->orders.moves && d->orders.moves) TryForcedRetreat(a, d, r, 0);
            else emit(Step::force_retreat, r);
        }
    }
    AwardPostCombatEffects(r);
    if (war && a) war->ApplyWarWeariness(r, placement(*a), &sight.units.game);
    else if (strikes && r.attacking_district && !a) strikes->ApplyWarWeariness(strike_view(r));
    else emit(Step::weariness, r);
    if (d && d->orders.unit.activity == fortify::sentry) {
        d->orders.Clear();
        d->orders.SetActivityType(ops::awake);
    }
    auto* registry = sight.units.game.components;
    auto* records = registry ? stats::GameStats::Edit(*registry) : game_stats;
    if (records) records->OnCombatOccuredBeforeSignal(r);
    else emit(Step::stats, r);
    if (auto* heroes = sight.units.hero_manager; heroes && heroes->IsActive())
        heroes->OnCombatOcurred(r);
    sight.units.game.GetSignals().combat_occurred.Emit(r);
    emit(Step::game_signal, r);
    if (a && d) emit(Step::player_signal, r);
}

// Linux XP2 RVA 0x28ccaf0
bool World::PriorityTargetAttackInto(Actor& a, PlotCoord location) const {
    const auto& unit = a.orders.unit;
    const auto type = unit.bombard_combat > unit.ranged_combat ? Type::bombard : Type::ranged;
    const auto* defender = best_defender(a, location, 0x29);
    Results r;
    if (!defender || !GenerateCombatResults(type, &a, &actor(*defender), r)) return false;
    r.defender->orders.SetAutomateType(-1);
    fortify::SetFortifyTurns(a.orders.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.orders.SetAutomateType(-1);
    a.orders.CompleteMovement();
    ResolveCombat(r);
    return true;
}

// Linux XP2 RVA 0x28cc5a0
bool World::RangedAttackInto(Actor& a, PlotCoord location) const {
    auto& manager = a.orders;
    const auto& unit = manager.unit;
    const auto type = unit.bombard_combat > unit.ranged_combat ? Type::bombard : Type::ranged;
    Results r;
    const auto* site = placement(a).GetEnemyDistrict(location, unit.owner);
    if (site && site->defensible) {
        if (!GenerateCombatResults(type, &a, &district(*site), r)) return false;
    } else {
        const auto* defender = best_defender(a, location);
        if (!defender || !GenerateCombatResults(type, &a, &actor(*defender), r)) return false;
        r.defender->orders.SetAutomateType(-1);
    }
    fortify::SetFortifyTurns(manager.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.maintenance.SetForfeitHiddenVisibility();
    manager.SetAutomateType(-1);
    manager.CompleteMovement();
    ResolveCombat(r);
    return true;
}

// Linux XP2 RVA 0x28cca30
bool World::RangedAttackInto(Actor& a, Id x, Id y) const {
    return RangedAttackInto(a, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28cca60
bool World::RangedAttackInto(Actor& a, const Map::Plot* plot) const {
    return plot && RangedAttackInto(a, plot->location);
}

} // namespace c6::ranged_operations

namespace c6 {

// Linux XP2 RVA 0x2d956e0
unit_operations::SingleLocation* ranged_operations::AirAttack::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d956f0
const unit_operations::SingleLocation* ranged_operations::AirAttack::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2da7800
unit_operations::SingleLocation* ranged_operations::RangeAttack::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2da7810
const unit_operations::SingleLocation* ranged_operations::RangeAttack::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Combat::Manager
// XP2 pending 0x28c9780
void c6::ranged_operations::World::Uninitialize() {
    /* XP2 assembly
    0x28c9780: ret
    */
    throw "TODO: reconstruct 0x28c9780";
}
// XP2 pending 0x28cca90
bool c6::ranged_operations::World::RangedAttackInto(GameCore::District::Instance * pkDistrict, int iX, int iY) {
    /* XP2 assembly
    0x28cca90: push   r14
    0x28cca92: push   rbx
    0x28cca93: push   rax
    0x28cca94: mov    rbx,rdi
    0x28cca97: mov    r14,rsp
    0x28cca9a: mov    rdi,r14
    0x28cca9d: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x28ccaa2: mov    rdi,rbx
    0x28ccaa5: mov    rsi,r14
    0x28ccaa8: call   1e03ed0 <GameCore::Combat::Manager::RangedAttackInto(GameCore::District::Instance*, GameCore::PlotCoord const&)@plt>
    0x28ccaad: add    rsp,0x8
    0x28ccab1: pop    rbx
    0x28ccab2: pop    r14
    0x28ccab4: ret
    */
    throw "TODO: reconstruct 0x28cca90";
}
// XP2 pending 0x28ccac0
bool c6::ranged_operations::World::RangedAttackInto(GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28ccac0: push   r14
    0x28ccac2: push   rbx
    0x28ccac3: push   rax
    0x28ccac4: mov    rbx,rdi
    0x28ccac7: test   rsi,rsi
    0x28ccaca: je     28ccae4
    0x28ccacc: mov    r14,rsp
    0x28ccacf: mov    rdi,r14
    0x28ccad2: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28ccad7: mov    rdi,rbx
    0x28ccada: mov    rsi,r14
    0x28ccadd: call   1e03ed0 <GameCore::Combat::Manager::RangedAttackInto(GameCore::District::Instance*, GameCore::PlotCoord const&)@plt>
    0x28ccae2: jmp    28ccae6
    0x28ccae4: xor    eax,eax
    0x28ccae6: add    rsp,0x8
    0x28ccaea: pop    rbx
    0x28ccaeb: pop    r14
    0x28ccaed: ret
    */
    throw "TODO: reconstruct 0x28ccac0";
}
// XP2 pending 0x28cd070
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY) {
    /* XP2 assembly
    0x28cd070: push   r14
    0x28cd072: push   rbx
    0x28cd073: push   rax
    0x28cd074: mov    rbx,rdi
    0x28cd077: mov    r14,rsp
    0x28cd07a: mov    rdi,r14
    0x28cd07d: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x28cd082: mov    rdi,rbx
    0x28cd085: mov    rsi,r14
    0x28cd088: call   1ed4f50 <GameCore::Combat::Manager::TestRangedAttackInto(GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x28cd08d: add    rsp,0x8
    0x28cd091: pop    rbx
    0x28cd092: pop    r14
    0x28cd094: ret
    */
    throw "TODO: reconstruct 0x28cd070";
}
// XP2 pending 0x28cd0a0
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28cd0a0: push   rbp
    0x28cd0a1: push   r14
    0x28cd0a3: push   rbx
    0x28cd0a4: mov    rbx,rsi
    0x28cd0a7: mov    r14,rdi
    0x28cd0aa: test   rbx,rbx
    0x28cd0ad: je     28cd0d1
    0x28cd0af: mov    rdi,rbx
    0x28cd0b2: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28cd0b7: mov    ebp,eax
    0x28cd0b9: mov    rdi,rbx
    0x28cd0bc: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28cd0c1: mov    rdi,r14
    0x28cd0c4: mov    esi,ebp
    0x28cd0c6: mov    edx,eax
    0x28cd0c8: pop    rbx
    0x28cd0c9: pop    r14
    0x28cd0cb: pop    rbp
    0x28cd0cc: jmp    1f64cf0 <GameCore::Combat::Manager::TestRangedAttackInto(GameCore::Unit::Instance const*, int, int)@plt>
    0x28cd0d1: xor    eax,eax
    0x28cd0d3: pop    rbx
    0x28cd0d4: pop    r14
    0x28cd0d6: pop    rbp
    0x28cd0d7: ret
    */
    throw "TODO: reconstruct 0x28cd0a0";
}
// XP2 pending 0x28cd0e0
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, int iX, int iY) {
    /* XP2 assembly
    0x28cd0e0: push   r14
    0x28cd0e2: push   rbx
    0x28cd0e3: push   rax
    0x28cd0e4: mov    rbx,rdi
    0x28cd0e7: mov    r14,rsp
    0x28cd0ea: mov    rdi,r14
    0x28cd0ed: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x28cd0f2: mov    rdi,rbx
    0x28cd0f5: mov    rsi,r14
    0x28cd0f8: call   1f32fe0 <GameCore::Combat::Manager::TestRangedAttackInto(GameCore::District::Instance const*, GameCore::PlotCoord const&)@plt>
    0x28cd0fd: add    rsp,0x8
    0x28cd101: pop    rbx
    0x28cd102: pop    r14
    0x28cd104: ret
    */
    throw "TODO: reconstruct 0x28cd0e0";
}
// XP2 pending 0x28cd110
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28cd110: push   rbp
    0x28cd111: push   r14
    0x28cd113: push   rbx
    0x28cd114: mov    rbx,rsi
    0x28cd117: mov    r14,rdi
    0x28cd11a: test   rbx,rbx
    0x28cd11d: je     28cd141
    0x28cd11f: mov    rdi,rbx
    0x28cd122: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28cd127: mov    ebp,eax
    0x28cd129: mov    rdi,rbx
    0x28cd12c: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28cd131: mov    rdi,r14
    0x28cd134: mov    esi,ebp
    0x28cd136: mov    edx,eax
    0x28cd138: pop    rbx
    0x28cd139: pop    r14
    0x28cd13b: pop    rbp
    0x28cd13c: jmp    1f310c0 <GameCore::Combat::Manager::TestRangedAttackInto(GameCore::District::Instance const*, int, int)@plt>
    0x28cd141: xor    eax,eax
    0x28cd143: pop    rbx
    0x28cd144: pop    r14
    0x28cd146: pop    rbp
    0x28cd147: ret
    */
    throw "TODO: reconstruct 0x28cd110";
}
// XP2 pending 0x28ce400
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28ce400: push   rbp
    0x28ce401: push   r15
    0x28ce403: push   r14
    0x28ce405: push   rbx
    0x28ce406: sub    rsp,0xfa8
    0x28ce40d: mov    r14d,edx
    0x28ce410: mov    rbp,rsi
    0x28ce413: mov    rbx,rdi
    0x28ce416: mov    r15,rsp
    0x28ce419: mov    rdi,r15
    0x28ce41c: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x28ce421: mov    rdi,r15
    0x28ce424: mov    rsi,rbp
    0x28ce427: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x28ce42c: xor    esi,esi
    0x28ce42e: mov    rdi,r15
    0x28ce431: mov    rdx,rbx
    0x28ce434: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x28ce439: mov    rdi,rsp
    0x28ce43c: mov    esi,r14d
    0x28ce43f: call   1e636d0 <GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes)@plt>
    0x28ce444: mov    rdi,rbx
    0x28ce447: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x28ce44c: mov    rdi,rsp
    0x28ce44f: cmp    eax,0x1
    0x28ce452: jne    28ce45b
    0x28ce454: mov    esi,0x46a0d8c5
    0x28ce459: jmp    28ce460
    0x28ce45b: mov    esi,0x61c414a2
    0x28ce460: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x28ce465: mov    rdi,rsp
    0x28ce468: xor    esi,esi
    0x28ce46a: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x28ce46f: mov    rdi,rsp
    0x28ce472: mov    esi,0x2
    0x28ce477: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28ce47c: mov    rbx,rax
    0x28ce47f: test   rbx,rbx
    0x28ce482: je     28ce49d
    0x28ce484: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x28ce489: mov    rcx,QWORD PTR [rax]
    0x28ce48c: mov    edx,0xffffffff
    0x28ce491: mov    rdi,rax
    0x28ce494: mov    rsi,rbx
    0x28ce497: call   QWORD PTR [rcx+0xc0]
    0x28ce49d: mov    rdi,rsp
    0x28ce4a0: xor    esi,esi
    0x28ce4a2: mov    edx,0x1
    0x28ce4a7: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x28ce4ac: test   al,al
    0x28ce4ae: je     28ce4bc
    0x28ce4b0: mov    bl,0x1
    0x28ce4b2: mov    rdi,rsp
    0x28ce4b5: call   1f7d060 <GameCore::Combat::Manager::ResolveCombat(GameCore::Combat::Results&)@plt>
    0x28ce4ba: jmp    28ce4be
    0x28ce4bc: xor    ebx,ebx
    0x28ce4be: mov    rdi,rsp
    0x28ce4c1: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x28ce4c6: mov    eax,ebx
    0x28ce4c8: add    rsp,0xfa8
    0x28ce4cf: pop    rbx
    0x28ce4d0: pop    r14
    0x28ce4d2: pop    r15
    0x28ce4d4: pop    rbp
    0x28ce4d5: ret
    0x28ce4d6: jmp    28ce4d8
    0x28ce4d8: mov    rbx,rax
    0x28ce4db: mov    rdi,rsp
    0x28ce4de: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x28ce4e3: mov    rdi,rbx
    0x28ce4e6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28ce400";
}
// XP2 pending 0x28ce960
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28ce960: push   rbp
    0x28ce961: push   r14
    0x28ce963: push   rbx
    0x28ce964: sub    rsp,0x10
    0x28ce968: mov    ebp,ecx
    0x28ce96a: mov    rbx,rdi
    0x28ce96d: lea    r14,[rsp+0x8]
    0x28ce972: mov    rdi,r14
    0x28ce975: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x28ce97a: mov    rdi,rbx
    0x28ce97d: mov    rsi,r14
    0x28ce980: mov    edx,ebp
    0x28ce982: call   1ea77a0 <GameCore::Combat::Manager::WMDStrikeInto(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x28ce987: add    rsp,0x10
    0x28ce98b: pop    rbx
    0x28ce98c: pop    r14
    0x28ce98e: pop    rbp
    0x28ce98f: ret
    */
    throw "TODO: reconstruct 0x28ce960";
}
// XP2 pending 0x28ce990
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28ce990: push   rbp
    0x28ce991: push   r14
    0x28ce993: push   rbx
    0x28ce994: sub    rsp,0x10
    0x28ce998: mov    ebp,edx
    0x28ce99a: mov    rbx,rdi
    0x28ce99d: test   rsi,rsi
    0x28ce9a0: je     28ce9be
    0x28ce9a2: lea    r14,[rsp+0x8]
    0x28ce9a7: mov    rdi,r14
    0x28ce9aa: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28ce9af: mov    rdi,rbx
    0x28ce9b2: mov    rsi,r14
    0x28ce9b5: mov    edx,ebp
    0x28ce9b7: call   1ea77a0 <GameCore::Combat::Manager::WMDStrikeInto(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x28ce9bc: jmp    28ce9c0
    0x28ce9be: xor    eax,eax
    0x28ce9c0: add    rsp,0x10
    0x28ce9c4: pop    rbx
    0x28ce9c5: pop    r14
    0x28ce9c7: pop    rbp
    0x28ce9c8: ret
    */
    throw "TODO: reconstruct 0x28ce990";
}
// XP2 pending 0x28ce4f0
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28ce4f0: push   rbp
    0x28ce4f1: push   r15
    0x28ce4f3: push   r14
    0x28ce4f5: push   r12
    0x28ce4f7: push   rbx
    0x28ce4f8: sub    rsp,0xfb0
    0x28ce4ff: mov    r15d,ecx
    0x28ce502: mov    r14,rdx
    0x28ce505: mov    rbp,rsi
    0x28ce508: mov    r12,rdi
    0x28ce50b: lea    rbx,[rsp+0x8]
    0x28ce510: mov    rdi,rbx
    0x28ce513: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x28ce518: mov    rdi,rbx
    0x28ce51b: mov    rsi,r14
    0x28ce51e: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x28ce523: mov    rdi,rbx
    0x28ce526: mov    rsi,rbp
    0x28ce529: call   1ed5f70 <GameCore::Combat::Results::SetAltSourceLocation(GameCore::PlotCoord const&)@plt>
    0x28ce52e: xor    esi,esi
    0x28ce530: mov    rdi,rbx
    0x28ce533: mov    rdx,r12
    0x28ce536: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x28ce53b: lea    rbx,[rsp+0x8]
    0x28ce540: mov    rdi,rbx
    0x28ce543: mov    esi,r15d
    0x28ce546: call   1e636d0 <GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes)@plt>
    0x28ce54b: mov    esi,0x61c414a2
    0x28ce550: mov    rdi,rbx
    0x28ce553: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x28ce558: mov    rdi,r12
    0x28ce55b: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x28ce560: mov    edx,0xffffffff
    0x28ce565: xor    r9d,r9d
    0x28ce568: mov    rdi,r14
    0x28ce56b: mov    ecx,eax
    0x28ce56d: mov    r8,r12
    0x28ce570: call   1f5b420 <GameCore::Combat::Manager::GetBestAntiAir(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x28ce575: test   rax,rax
    0x28ce578: je     28ce58c
    0x28ce57a: lea    rdi,[rsp+0x8]
    0x28ce57f: mov    esi,0x3
    0x28ce584: mov    rdx,rax
    0x28ce587: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x28ce58c: lea    rdi,[rsp+0x8]
    0x28ce591: xor    esi,esi
    0x28ce593: mov    edx,0x1
    0x28ce598: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x28ce59d: test   al,al
    0x28ce59f: je     28ce5af
    0x28ce5a1: mov    bl,0x1
    0x28ce5a3: lea    rdi,[rsp+0x8]
    0x28ce5a8: call   1f7d060 <GameCore::Combat::Manager::ResolveCombat(GameCore::Combat::Results&)@plt>
    0x28ce5ad: jmp    28ce5b1
    0x28ce5af: xor    ebx,ebx
    0x28ce5b1: lea    rdi,[rsp+0x8]
    0x28ce5b6: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x28ce5bb: mov    eax,ebx
    0x28ce5bd: add    rsp,0xfb0
    0x28ce5c4: pop    rbx
    0x28ce5c5: pop    r12
    0x28ce5c7: pop    r14
    0x28ce5c9: pop    r15
    0x28ce5cb: pop    rbp
    0x28ce5cc: ret
    0x28ce5cd: jmp    28ce5cf
    0x28ce5cf: mov    rbx,rax
    0x28ce5d2: lea    rdi,[rsp+0x8]
    0x28ce5d7: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x28ce5dc: mov    rdi,rbx
    0x28ce5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28ce4f0";
}
// XP2 pending 0x28ce5f0
GameCore::Unit::Instance * c6::ranged_operations::World::GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, uint uiOptions) {
    /* XP2 assembly
    0x28ce5f0: push   rbp
    0x28ce5f1: push   r15
    0x28ce5f3: push   r14
    0x28ce5f5: push   r13
    0x28ce5f7: push   r12
    0x28ce5f9: push   rbx
    0x28ce5fa: sub    rsp,0x48
    0x28ce5fe: mov    r12d,r9d
    0x28ce601: mov    QWORD PTR [rsp+0x20],r8
    0x28ce606: mov    r14d,ecx
    0x28ce609: mov    DWORD PTR [rsp+0x18],edx
    0x28ce60d: mov    rbp,rdi
    0x28ce610: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28ce615: mov    rcx,QWORD PTR [rax]
    0x28ce618: mov    QWORD PTR [rsp+0x30],rax
    0x28ce61d: mov    rdi,rax
    0x28ce620: call   QWORD PTR [rcx+0xc0]
    0x28ce626: xor    ebx,ebx
    0x28ce628: xor    edx,edx
    0x28ce62a: mov    rdi,rax
    0x28ce62d: mov    QWORD PTR [rsp+0x38],rbp
    0x28ce632: mov    rsi,rbp
    0x28ce635: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x28ce63a: mov    r15,rax
    0x28ce63d: cmp    r14d,0xffffffff
    0x28ce641: mov    DWORD PTR [rsp+0x14],r12d
    0x28ce646: je     28ce659
    0x28ce648: and    r12d,0x40
    0x28ce64c: je     28ce659
    0x28ce64e: mov    edi,r14d
    0x28ce651: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x28ce656: mov    rbx,rax
    0x28ce659: mov    QWORD PTR [rsp+0x28],rbx
    0x28ce65e: mov    rdi,r15
    0x28ce661: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28ce666: mov    rbx,rax
    0x28ce669: mov    rdi,r15
    0x28ce66c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28ce671: cmp    rbx,rax
    0x28ce674: mov    DWORD PTR [rsp+0x10],r14d
    0x28ce679: je     28ce7a6
    0x28ce67f: cmp    r14d,0xffffffff
    0x28ce683: sete   al
    0x28ce686: test   BYTE PTR [rsp+0x14],0x1
    0x28ce68b: sete   r14b
    0x28ce68f: or     r14b,al
    0x28ce692: xor    ebp,ebp
    0x28ce694: mov    r13d,DWORD PTR [rsp+0x18]
    0x28ce699: nop    DWORD PTR [rax+0x0]
    0x28ce6a0: mov    r12,rbp
    0x28ce6a3: mov    rdi,rbx
    0x28ce6a6: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x28ce6ab: mov    rbp,rax
    0x28ce6ae: test   rbp,rbp
    0x28ce6b1: je     28ce780
    0x28ce6b7: mov    rdi,rbp
    0x28ce6ba: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x28ce6bf: test   al,al
    0x28ce6c1: jne    28ce780
    0x28ce6c7: mov    rdi,rbp
    0x28ce6ca: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce6cf: cmp    eax,DWORD PTR [rsp+0x10]
    0x28ce6d3: je     28ce780
    0x28ce6d9: mov    rdi,rbp
    0x28ce6dc: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x28ce6e1: mov    rdi,rax
    0x28ce6e4: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x28ce6e9: test   eax,eax
    0x28ce6eb: jle    28ce780
    0x28ce6f1: cmp    r13d,0xffffffff
    0x28ce6f5: je     28ce704
    0x28ce6f7: mov    rdi,rbp
    0x28ce6fa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce6ff: cmp    eax,r13d
    0x28ce702: jne    28ce780
    0x28ce704: test   r14b,r14b
    0x28ce707: jne    28ce720
    0x28ce709: mov    rdi,rbp
    0x28ce70c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce711: mov    edi,eax
    0x28ce713: mov    esi,DWORD PTR [rsp+0x10]
    0x28ce717: call   1efa9c0 <GameCore::Combat::Manager::IsEnemy(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x28ce71c: test   al,al
    0x28ce71e: je     28ce780
    0x28ce720: mov    rdi,QWORD PTR [rsp+0x28]
    0x28ce725: test   rdi,rdi
    0x28ce728: je     28ce736
    0x28ce72a: mov    rsi,rbp
    0x28ce72d: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x28ce732: test   al,al
    0x28ce734: je     28ce780
    0x28ce736: test   BYTE PTR [rsp+0x14],0x4
    0x28ce73b: je     28ce755
    0x28ce73d: mov    rdi,rbp
    0x28ce740: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x28ce745: test   al,al
    0x28ce747: je     28ce780
    0x28ce749: mov    rdi,rbp
    0x28ce74c: call   1ecfc60 <GameCore::Unit::Instance::IsCargo() const@plt>
    0x28ce751: test   al,al
    0x28ce753: jne    28ce780
    0x28ce755: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28ce75a: mov    rdi,rax
    0x28ce75d: mov    rsi,rbp
    0x28ce760: mov    rdx,r12
    0x28ce763: mov    rcx,QWORD PTR [rsp+0x20]
    0x28ce768: call   1e43070 <GameCore::Rules::Combat::Instance::IsBetterAntiAirThan(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x28ce76d: test   al,al
    0x28ce76f: jne    28ce783
    0x28ce771: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28ce780: mov    rbp,r12
    0x28ce783: add    rbx,0x8
    0x28ce787: mov    rdi,r15
    0x28ce78a: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28ce78f: cmp    rbx,rax
    0x28ce792: jne    28ce6a0
    0x28ce798: test   rbp,rbp
    0x28ce79b: mov    r14d,DWORD PTR [rsp+0x10]
    0x28ce7a0: jne    28ce948
    0x28ce7a6: cmp    r14d,0xffffffff
    0x28ce7aa: sete   al
    0x28ce7ad: test   BYTE PTR [rsp+0x14],0x1
    0x28ce7b2: sete   cl
    0x28ce7b5: or     cl,al
    0x28ce7b7: mov    BYTE PTR [rsp+0xf],cl
    0x28ce7bb: xor    ebp,ebp
    0x28ce7bd: xor    ebx,ebx
    0x28ce7bf: nop
    0x28ce7c0: mov    r14,rbp
    0x28ce7c3: mov    rbp,QWORD PTR [rsp+0x30]
    0x28ce7c8: mov    rax,QWORD PTR [rbp+0x0]
    0x28ce7cc: mov    rdi,rbp
    0x28ce7cf: call   QWORD PTR [rax+0xc0]
    0x28ce7d5: mov    r12,rax
    0x28ce7d8: lea    r15,[rsp+0x40]
    0x28ce7dd: mov    rdi,r15
    0x28ce7e0: mov    rsi,rbp
    0x28ce7e3: mov    rdx,QWORD PTR [rsp+0x38]
    0x28ce7e8: mov    DWORD PTR [rsp+0x1c],ebx
    0x28ce7ec: mov    ecx,ebx
    0x28ce7ee: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x28ce7f3: xor    edx,edx
    0x28ce7f5: mov    rdi,r12
    0x28ce7f8: mov    rsi,r15
    0x28ce7fb: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x28ce800: mov    r13,rax
    0x28ce803: mov    rdi,r13
    0x28ce806: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28ce80b: mov    r12,rax
    0x28ce80e: mov    rdi,r13
    0x28ce811: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28ce816: mov    rbp,r14
    0x28ce819: cmp    r12,rax
    0x28ce81c: je     28ce938
    0x28ce822: mov    r14d,DWORD PTR [rsp+0x10]
    0x28ce827: jmp    28ce860
    0x28ce829: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28ce82e: mov    rdi,rax
    0x28ce831: mov    rsi,rbp
    0x28ce834: mov    r14,rbx
    0x28ce837: mov    rdx,r14
    0x28ce83a: mov    rcx,QWORD PTR [rsp+0x20]
    0x28ce83f: call   1e43070 <GameCore::Rules::Combat::Instance::IsBetterAntiAirThan(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x28ce844: test   al,al
    0x28ce846: jne    28ce84b
    0x28ce848: mov    rbp,r14
    0x28ce84b: mov    r14d,DWORD PTR [rsp+0x10]
    0x28ce850: jmp    28ce923
    0x28ce855: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28ce860: mov    rbx,rbp
    0x28ce863: mov    rdi,r12
    0x28ce866: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x28ce86b: mov    rbp,rax
    0x28ce86e: test   rbp,rbp
    0x28ce871: je     28ce920
    0x28ce877: mov    rdi,rbp
    0x28ce87a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x28ce87f: test   al,al
    0x28ce881: jne    28ce920
    0x28ce887: mov    rdi,rbp
    0x28ce88a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce88f: cmp    eax,r14d
    0x28ce892: je     28ce920
    0x28ce898: mov    rdi,rbp
    0x28ce89b: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x28ce8a0: mov    rdi,rax
    0x28ce8a3: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x28ce8a8: test   eax,eax
    0x28ce8aa: jle    28ce920
    0x28ce8ac: mov    r15d,DWORD PTR [rsp+0x18]
    0x28ce8b1: cmp    r15d,0xffffffff
    0x28ce8b5: je     28ce8c4
    0x28ce8b7: mov    rdi,rbp
    0x28ce8ba: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce8bf: cmp    eax,r15d
    0x28ce8c2: jne    28ce920
    0x28ce8c4: cmp    BYTE PTR [rsp+0xf],0x0
    0x28ce8c9: jne    28ce8e1
    0x28ce8cb: mov    rdi,rbp
    0x28ce8ce: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28ce8d3: mov    edi,eax
    0x28ce8d5: mov    esi,r14d
    0x28ce8d8: call   1efa9c0 <GameCore::Combat::Manager::IsEnemy(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x28ce8dd: test   al,al
    0x28ce8df: je     28ce920
    0x28ce8e1: mov    rdi,QWORD PTR [rsp+0x28]
    0x28ce8e6: test   rdi,rdi
    0x28ce8e9: je     28ce8f7
    0x28ce8eb: mov    rsi,rbp
    0x28ce8ee: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x28ce8f3: test   al,al
    0x28ce8f5: je     28ce920
    0x28ce8f7: test   BYTE PTR [rsp+0x14],0x4
    0x28ce8fc: je     28ce829
    0x28ce902: mov    rdi,rbp
    0x28ce905: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x28ce90a: test   al,al
    0x28ce90c: je     28ce920
    0x28ce90e: mov    rdi,rbp
    0x28ce911: call   1ecfc60 <GameCore::Unit::Instance::IsCargo() const@plt>
    0x28ce916: test   al,al
    0x28ce918: je     28ce829
    0x28ce91e: xchg   ax,ax
    0x28ce920: mov    rbp,rbx
    0x28ce923: add    r12,0x8
    0x28ce927: mov    rdi,r13
    0x28ce92a: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28ce92f: cmp    r12,rax
    0x28ce932: jne    28ce860
    0x28ce938: mov    ebx,DWORD PTR [rsp+0x1c]
    0x28ce93c: add    ebx,0x1
    0x28ce93f: cmp    ebx,0x6
    0x28ce942: jne    28ce7c0
    0x28ce948: mov    rax,rbp
    0x28ce94b: add    rsp,0x48
    0x28ce94f: pop    rbx
    0x28ce950: pop    r12
    0x28ce952: pop    r13
    0x28ce954: pop    r14
    0x28ce956: pop    r15
    0x28ce958: pop    rbp
    0x28ce959: ret
    */
    throw "TODO: reconstruct 0x28ce5f0";
}
// XP2 pending 0x28cedf0
bool c6::ranged_operations::World::HasReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, uint uiOptions) {
    /* XP2 assembly
    0x28cedf0: push   rbp
    0x28cedf1: push   r15
    0x28cedf3: push   r14
    0x28cedf5: push   r13
    0x28cedf7: push   r12
    0x28cedf9: push   rbx
    0x28cedfa: push   rax
    0x28cedfb: mov    DWORD PTR [rsp+0x4],ecx
    0x28cedff: mov    r13d,edx
    0x28cee02: mov    r15d,esi
    0x28cee05: mov    rbx,rdi
    0x28cee08: cmp    r13d,0xffffffff
    0x28cee0c: je     28cee1b
    0x28cee0e: mov    edi,r13d
    0x28cee11: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x28cee16: mov    r12,rax
    0x28cee19: jmp    28cee1e
    0x28cee1b: xor    r12d,r12d
    0x28cee1e: mov    rdi,rbx
    0x28cee21: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28cee26: mov    rbp,rax
    0x28cee29: jmp    28cee34
    0x28cee2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28cee30: add    rbp,0x8
    0x28cee34: mov    rdi,rbx
    0x28cee37: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28cee3c: cmp    rbp,rax
    0x28cee3f: je     28ceed4
    0x28cee45: mov    rdi,rbp
    0x28cee48: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x28cee4d: mov    r14,rax
    0x28cee50: test   r14,r14
    0x28cee53: je     28cee30
    0x28cee55: mov    rdi,r14
    0x28cee58: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x28cee5d: test   al,al
    0x28cee5f: jne    28cee30
    0x28cee61: mov    rdi,r14
    0x28cee64: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28cee69: cmp    eax,r13d
    0x28cee6c: je     28cee30
    0x28cee6e: cmp    r15d,0xffffffff
    0x28cee72: je     28cee81
    0x28cee74: mov    rdi,r14
    0x28cee77: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28cee7c: cmp    eax,r15d
    0x28cee7f: jne    28cee30
    0x28cee81: test   r12,r12
    0x28cee84: je     28cee95
    0x28cee86: mov    rdi,r12
    0x28cee89: mov    rsi,r14
    0x28cee8c: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x28cee91: test   al,al
    0x28cee93: je     28cee30
    0x28cee95: test   BYTE PTR [rsp+0x4],0x4
    0x28cee9a: je     28ceeb8
    0x28cee9c: mov    rdi,r14
    0x28cee9f: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x28ceea4: test   al,al
    0x28ceea6: je     28cee30
    0x28ceea8: mov    rdi,r14
    0x28ceeab: call   1ecfc60 <GameCore::Unit::Instance::IsCargo() const@plt>
    0x28ceeb0: test   al,al
    0x28ceeb2: jne    28cee30
    0x28ceeb8: mov    rdi,r14
    0x28ceebb: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x28ceec0: mov    rdi,rax
    0x28ceec3: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x28ceec8: test   eax,eax
    0x28ceeca: jle    28cee30
    0x28ceed0: mov    al,0x1
    0x28ceed2: jmp    28ceed6
    0x28ceed4: xor    eax,eax
    0x28ceed6: add    rsp,0x8
    0x28ceeda: pop    rbx
    0x28ceedb: pop    r12
    0x28ceedd: pop    r13
    0x28ceedf: pop    r14
    0x28ceee1: pop    r15
    0x28ceee3: pop    rbp
    0x28ceee4: ret
    */
    throw "TODO: reconstruct 0x28cedf0";
}
// XP2 pending 0x28cf0e0
GameCore::District::Instance * c6::ranged_operations::World::GetDefensibleDistrict(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x28cf0e0: push   rbx
    0x28cf0e1: sub    rsp,0x10
    0x28cf0e5: mov    rbx,rdi
    0x28cf0e8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x28cf0ed: test   al,al
    0x28cf0ef: je     28cf147
    0x28cf0f1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28cf0f6: mov    rcx,QWORD PTR [rax]
    0x28cf0f9: mov    rdi,rax
    0x28cf0fc: call   QWORD PTR [rcx+0xd0]
    0x28cf102: mov    rdi,rax
    0x28cf105: mov    rsi,rbx
    0x28cf108: call   1e61430 <GameCore::Map::CityContainer::GetCityAttributes(GameCore::PlotCoord const&) const@plt>
    0x28cf10d: lea    rbx,[rsp+0x8]
    0x28cf112: mov    rdi,rbx
    0x28cf115: mov    rsi,rax
    0x28cf118: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x28cf11d: mov    rdi,rbx
    0x28cf120: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x28cf125: test   al,al
    0x28cf127: je     28cf147
    0x28cf129: lea    rdi,[rsp+0x8]
    0x28cf12e: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x28cf133: mov    rbx,rax
    0x28cf136: test   rbx,rbx
    0x28cf139: je     28cf147
    0x28cf13b: mov    rdi,rbx
    0x28cf13e: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x28cf143: test   al,al
    0x28cf145: jne    28cf149
    0x28cf147: xor    ebx,ebx
    0x28cf149: mov    rax,rbx
    0x28cf14c: add    rsp,0x10
    0x28cf150: pop    rbx
    0x28cf151: ret
    */
    throw "TODO: reconstruct 0x28cf0e0";
}
// XP2 pending 0x28cea90
bool c6::ranged_operations::World::IsEnemyAt(const GameCore::Unit::Instance * pkUnit, int iX, int iY) {
    /* XP2 assembly
    0x28cea90: push   r14
    0x28cea92: push   rbx
    0x28cea93: push   rax
    0x28cea94: mov    rbx,rdi
    0x28cea97: mov    r14,rsp
    0x28cea9a: mov    rdi,r14
    0x28cea9d: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x28ceaa2: mov    rdi,rbx
    0x28ceaa5: mov    rsi,r14
    0x28ceaa8: call   1fb0990 <GameCore::Combat::Manager::IsEnemyAt(GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x28ceaad: add    rsp,0x8
    0x28ceab1: pop    rbx
    0x28ceab2: pop    r14
    0x28ceab4: ret
    */
    throw "TODO: reconstruct 0x28cea90";
}
// XP2 pending 0x28ceac0
bool c6::ranged_operations::World::IsEnemyAt(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28ceac0: push   rbp
    0x28ceac1: push   r14
    0x28ceac3: push   rbx
    0x28ceac4: mov    rbx,rsi
    0x28ceac7: mov    r14,rdi
    0x28ceaca: test   rbx,rbx
    0x28ceacd: je     28ceaf1
    0x28ceacf: mov    rdi,rbx
    0x28cead2: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28cead7: mov    ebp,eax
    0x28cead9: mov    rdi,rbx
    0x28ceadc: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28ceae1: mov    rdi,r14
    0x28ceae4: mov    esi,ebp
    0x28ceae6: mov    edx,eax
    0x28ceae8: pop    rbx
    0x28ceae9: pop    r14
    0x28ceaeb: pop    rbp
    0x28ceaec: jmp    1fb33a0 <GameCore::Combat::Manager::IsEnemyAt(GameCore::Unit::Instance const*, int, int)@plt>
    0x28ceaf1: xor    eax,eax
    0x28ceaf3: pop    rbx
    0x28ceaf4: pop    r14
    0x28ceaf6: pop    rbp
    0x28ceaf7: ret
    */
    throw "TODO: reconstruct 0x28ceac0";
}
// XP2 pending 0x28cf370
bool c6::ranged_operations::World::GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    /* XP2 assembly
    0x28cf370: push   rbp
    0x28cf371: push   r15
    0x28cf373: push   r14
    0x28cf375: push   rbx
    0x28cf376: push   rax
    0x28cf377: mov    r14d,edx
    0x28cf37a: mov    r15d,esi
    0x28cf37d: mov    rbx,rdi
    0x28cf380: test   rbx,rbx
    0x28cf383: je     28cf3a9
    0x28cf385: xor    esi,esi
    0x28cf387: mov    rdi,rbx
    0x28cf38a: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28cf38f: test   rax,rax
    0x28cf392: je     28cf3b8
    0x28cf394: movzx  esi,r15b
    0x28cf398: movzx  edx,r14b
    0x28cf39c: mov    rdi,rbx
    0x28cf39f: call   1f32030 <GameCore::Combat::Manager::GenerateUnitICBMCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x28cf3a4: mov    bpl,0x1
    0x28cf3a7: jmp    28cf3ab
    0x28cf3a9: xor    ebp,ebp
    0x28cf3ab: mov    eax,ebp
    0x28cf3ad: add    rsp,0x8
    0x28cf3b1: pop    rbx
    0x28cf3b2: pop    r14
    0x28cf3b4: pop    r15
    0x28cf3b6: pop    rbp
    0x28cf3b7: ret
    0x28cf3b8: xor    ebp,ebp
    0x28cf3ba: xor    esi,esi
    0x28cf3bc: mov    rdi,rbx
    0x28cf3bf: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28cf3c4: test   rax,rax
    0x28cf3c7: je     28cf3ab
    0x28cf3c9: movzx  esi,r15b
    0x28cf3cd: movzx  edx,r14b
    0x28cf3d1: mov    rdi,rbx
    0x28cf3d4: add    rsp,0x8
    0x28cf3d8: pop    rbx
    0x28cf3d9: pop    r14
    0x28cf3db: pop    r15
    0x28cf3dd: pop    rbp
    0x28cf3de: jmp    1f09e80 <GameCore::Combat::Manager::GenerateCityICBMCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x28cf370";
}
// XP2 pending 0x28d4a40
bool c6::ranged_operations::World::GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    /* XP2 assembly
    0x28d4a40: push   rbp
    0x28d4a41: push   r15
    0x28d4a43: push   r14
    0x28d4a45: push   r13
    0x28d4a47: push   r12
    0x28d4a49: push   rbx
    0x28d4a4a: sub    rsp,0xe8
    0x28d4a51: mov    DWORD PTR [rsp+0x4c],edx
    0x28d4a55: mov    DWORD PTR [rsp+0x48],esi
    0x28d4a59: mov    rbx,rdi
    0x28d4a5c: xor    r12d,r12d
    0x28d4a5f: xor    esi,esi
    0x28d4a61: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d4a66: mov    r14,rax
    0x28d4a69: mov    esi,0x3
    0x28d4a6e: mov    rdi,rbx
    0x28d4a71: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d4a76: mov    r15,rax
    0x28d4a79: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28d4a7e: mov    rbp,rax
    0x28d4a81: mov    rax,QWORD PTR [rbp+0x0]
    0x28d4a85: mov    r13,QWORD PTR [rax+0x78]
    0x28d4a89: mov    rdi,rbx
    0x28d4a8c: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28d4a91: mov    rdi,rbp
    0x28d4a94: mov    rsi,rax
    0x28d4a97: call   r13
    0x28d4a9a: mov    rbp,rax
    0x28d4a9d: xor    esi,esi
    0x28d4a9f: mov    rdi,r14
    0x28d4aa2: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x28d4aa7: lea    rdi,[rsp+0x40]
    0x28d4aac: mov    esi,eax
    0x28d4aae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28d4ab3: lea    rdi,[rsp+0x10]
    0x28d4ab8: xor    esi,esi
    0x28d4aba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28d4abf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28d4ac4: mov    rdi,rax
    0x28d4ac7: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x28d4acc: mov    rdi,rax
    0x28d4acf: call   1f4d080 <GameEffects::Instance::GetCombatProposals()@plt>
    0x28d4ad4: mov    r13,rax
    0x28d4ad7: lea    rdi,[rsp+0x60]
    0x28d4adc: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28d4ae1: test   r15,r15
    0x28d4ae4: je     28d4d1f
    0x28d4aea: mov    rcx,rbp
    0x28d4aed: lea    rbp,[rsp+0x68]
    0x28d4af2: mov    r8d,0x2ec4ce4d
    0x28d4af8: mov    rdi,rbp
    0x28d4afb: mov    rsi,r14
    0x28d4afe: mov    rdx,r15
    0x28d4b01: mov    QWORD PTR [rsp+0x50],rcx
    0x28d4b06: call   1e7b070 <GameEffects::ProposedCombat::ProposedCombat(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::CombatTypes)@plt>
    0x28d4b0b: mov    rdi,r13
    0x28d4b0e: mov    rsi,rbp
    0x28d4b11: call   1e837a0 <GameEffects::CombatProposals::ProposeCombat(GameEffects::ProposedCombat const&)@plt>
    0x28d4b16: mov    r12d,eax
    0x28d4b19: mov    rdi,r15
    0x28d4b1c: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x28d4b21: lea    rdi,[rsp+0x38]
    0x28d4b26: mov    esi,eax
    0x28d4b28: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28d4b2d: lea    rdi,[rsp+0x8]
    0x28d4b32: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28d4b37: cmp    BYTE PTR [rsp+0x4c],0x0
    0x28d4b3c: mov    QWORD PTR [rsp+0x58],r13
    0x28d4b41: je     28d4bc0
    0x28d4b43: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4b48: mov    rbp,rax
    0x28d4b4b: mov    rdi,rbx
    0x28d4b4e: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28d4b53: sub    rsp,0x8
    0x28d4b57: lea    rdi,[rsp+0x8]
    0x28d4b5c: mov    r9d,0x2ec4ce4d
    0x28d4b62: mov    rsi,rbp
    0x28d4b65: mov    rdx,r14
    0x28d4b68: mov    rcx,rax
    0x28d4b6b: mov    r8,r15
    0x28d4b6e: push   0x1
    0x28d4b70: push   0x0
    0x28d4b72: push   r12
    0x28d4b74: call   1e123d0 <GameCore::Rules::Combat::Instance::GetAttackStrengthModifier(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, bool)@plt>
    0x28d4b79: add    rsp,0x20
    0x28d4b7d: lea    rdi,[rsp+0x10]
    0x28d4b82: mov    rsi,rsp
    0x28d4b85: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28d4b8a: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4b8f: sub    rsp,0x8
    0x28d4b93: lea    rdi,[rsp+0x8]
    0x28d4b98: mov    r9d,0x2ec4ce4d
    0x28d4b9e: mov    rsi,rax
    0x28d4ba1: mov    rdx,r15
    0x28d4ba4: mov    rcx,QWORD PTR [rsp+0x58]
    0x28d4ba9: mov    r8,r14
    0x28d4bac: push   0x1
    0x28d4bae: push   0x0
    0x28d4bb0: push   r12
    0x28d4bb2: call   1e57690 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x28d4bb7: add    rsp,0x20
    0x28d4bbb: mov    r13,r12
    0x28d4bbe: jmp    28d4c39
    0x28d4bc0: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4bc5: mov    rbp,rax
    0x28d4bc8: mov    rdi,rbx
    0x28d4bcb: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28d4bd0: sub    rsp,0x8
    0x28d4bd4: lea    rdi,[rsp+0x8]
    0x28d4bd9: mov    r9d,0x2ec4ce4d
    0x28d4bdf: mov    rsi,rbp
    0x28d4be2: mov    rdx,r14
    0x28d4be5: mov    rcx,rax
    0x28d4be8: mov    r8,r15
    0x28d4beb: push   0x1
    0x28d4bed: push   rbx
    0x28d4bee: push   r12
    0x28d4bf0: call   1e123d0 <GameCore::Rules::Combat::Instance::GetAttackStrengthModifier(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, bool)@plt>
    0x28d4bf5: add    rsp,0x20
    0x28d4bf9: lea    rdi,[rsp+0x10]
    0x28d4bfe: mov    rsi,rsp
    0x28d4c01: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28d4c06: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4c0b: sub    rsp,0x8
    0x28d4c0f: lea    rdi,[rsp+0x8]
    0x28d4c14: mov    r9d,0x2ec4ce4d
    0x28d4c1a: mov    rsi,rax
    0x28d4c1d: mov    rdx,r15
    0x28d4c20: mov    rcx,QWORD PTR [rsp+0x58]
    0x28d4c25: mov    r8,r14
    0x28d4c28: push   0x1
    0x28d4c2a: push   rbx
    0x28d4c2b: push   r12
    0x28d4c2d: call   1e57690 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x28d4c32: add    rsp,0x20
    0x28d4c36: mov    r13,r12
    0x28d4c39: lea    rdi,[rsp+0x8]
    0x28d4c3e: mov    rsi,rsp
    0x28d4c41: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28d4c46: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4c4b: mov    rbp,rax
    0x28d4c4e: lea    rdi,[rsp+0x30]
    0x28d4c53: lea    rsi,[rsp+0x40]
    0x28d4c58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4c5d: lea    rdi,[rsp+0x28]
    0x28d4c62: lea    rsi,[rsp+0x10]
    0x28d4c67: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4c6c: lea    rdi,[rsp+0x20]
    0x28d4c71: lea    rsi,[rsp+0x38]
    0x28d4c76: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4c7b: lea    rdi,[rsp+0x18]
    0x28d4c80: lea    rsi,[rsp+0x8]
    0x28d4c85: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4c8a: movzx  r9d,BYTE PTR [rsp+0x48]
    0x28d4c90: lea    rsi,[rsp+0x30]
    0x28d4c95: lea    rdx,[rsp+0x28]
    0x28d4c9a: lea    rcx,[rsp+0x20]
    0x28d4c9f: lea    r8,[rsp+0x18]
    0x28d4ca4: mov    rdi,rbp
    0x28d4ca7: call   1e0c410 <GameCore::Rules::Combat::Instance::CalculateUnitVsUnitDamage(FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, bool)@plt>
    0x28d4cac: mov    r12d,eax
    0x28d4caf: mov    esi,0x3
    0x28d4cb4: mov    rdi,rbx
    0x28d4cb7: mov    edx,r12d
    0x28d4cba: call   1ec7c70 <GameCore::Combat::Results::SetDamageFrom(GameCore::Combat::CombatMemberTypes, int)@plt>
    0x28d4cbf: xor    esi,esi
    0x28d4cc1: mov    rdi,r15
    0x28d4cc4: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x28d4cc9: test   eax,eax
    0x28d4ccb: jle    28d4d08
    0x28d4ccd: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4cd2: mov    esi,0x0
    0x28d4cd7: mov    r8d,0x2ec4ce4d
    0x28d4cdd: mov    r9d,0x58e7998b
    0x28d4ce3: mov    rdi,rax
    0x28d4ce6: mov    rdx,r14
    0x28d4ce9: mov    rcx,r15
    0x28d4cec: push   0xffffffffffffffff
    0x28d4cee: push   0x0
    0x28d4cf0: call   1ef2d70 <GameCore::Rules::Combat::Instance::CalculateExperienceEarned(bool, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes, GameCore::CombatVersusTypes, bool, GameCore::PlayerTypes)@plt>
    0x28d4cf5: add    rsp,0x10
    0x28d4cf9: mov    esi,0x1
    0x28d4cfe: mov    rdi,rbx
    0x28d4d01: mov    edx,eax
    0x28d4d03: call   1ec1ca0 <GameCore::Combat::Results::SetExperience(GameCore::Combat::CombatMemberTypes, int)@plt>
    0x28d4d08: mov    rdi,QWORD PTR [rsp+0x58]
    0x28d4d0d: mov    esi,r13d
    0x28d4d10: call   1ef0c80 <GameEffects::CombatProposals::ForgetCombat(unsigned int)@plt>
    0x28d4d15: lea    rdi,[rsp+0x68]
    0x28d4d1a: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x28d4d1f: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4d24: mov    rdi,rax
    0x28d4d27: mov    rsi,r14
    0x28d4d2a: mov    edx,r12d
    0x28d4d2d: mov    rcx,rbx
    0x28d4d30: call   1f1d700 <GameCore::Rules::Combat::Instance::CanDeployWMD(GameCore::Unit::Instance const*, int, GameCore::Combat::Results*)@plt>
    0x28d4d35: mov    al,0x1
    0x28d4d37: add    rsp,0xe8
    0x28d4d3e: pop    rbx
    0x28d4d3f: pop    r12
    0x28d4d41: pop    r13
    0x28d4d43: pop    r14
    0x28d4d45: pop    r15
    0x28d4d47: pop    rbp
    0x28d4d48: ret
    0x28d4d49: jmp    28d4d57
    0x28d4d4b: jmp    28d4d57
    0x28d4d4d: jmp    28d4d57
    0x28d4d4f: jmp    28d4d57
    0x28d4d51: jmp    28d4d57
    0x28d4d53: jmp    28d4d57
    0x28d4d55: jmp    28d4d57
    0x28d4d57: mov    rbx,rax
    0x28d4d5a: lea    rdi,[rsp+0x68]
    0x28d4d5f: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x28d4d64: mov    rdi,rbx
    0x28d4d67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28d4a40";
}
// XP2 pending 0x28d4d70
bool c6::ranged_operations::World::GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    /* XP2 assembly
    0x28d4d70: push   rbp
    0x28d4d71: push   r15
    0x28d4d73: push   r14
    0x28d4d75: push   r13
    0x28d4d77: push   r12
    0x28d4d79: push   rbx
    0x28d4d7a: sub    rsp,0xe8
    0x28d4d81: mov    r14d,edx
    0x28d4d84: mov    ebp,esi
    0x28d4d86: mov    rbx,rdi
    0x28d4d89: xor    r13d,r13d
    0x28d4d8c: xor    esi,esi
    0x28d4d8e: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d4d93: mov    r15,rax
    0x28d4d96: test   r15,r15
    0x28d4d99: je     28d4fc1
    0x28d4d9f: mov    DWORD PTR [rsp+0x54],r14d
    0x28d4da4: mov    DWORD PTR [rsp+0x50],ebp
    0x28d4da8: mov    esi,0x3
    0x28d4dad: mov    rdi,rbx
    0x28d4db0: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d4db5: mov    r12,rax
    0x28d4db8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28d4dbd: mov    rbp,rax
    0x28d4dc0: mov    rax,QWORD PTR [rbp+0x0]
    0x28d4dc4: mov    r14,QWORD PTR [rax+0x78]
    0x28d4dc8: mov    rdi,rbx
    0x28d4dcb: call   1e7f990 <GameCore::Combat::Results::GetAltSourceLocation() const@plt>
    0x28d4dd0: mov    rdi,rbp
    0x28d4dd3: mov    rsi,rax
    0x28d4dd6: call   r14
    0x28d4dd9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28d4dde: mov    rbp,rax
    0x28d4de1: mov    rax,QWORD PTR [rbp+0x0]
    0x28d4de5: mov    r14,QWORD PTR [rax+0x78]
    0x28d4de9: mov    QWORD PTR [rsp+0x10],rbx
    0x28d4dee: mov    rdi,rbx
    0x28d4df1: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28d4df6: mov    rdi,rbp
    0x28d4df9: mov    rsi,rax
    0x28d4dfc: call   r14
    0x28d4dff: mov    r14,rax
    0x28d4e02: lea    rdi,[rsp+0x48]
    0x28d4e07: mov    edx,0x1
    0x28d4e0c: mov    rsi,r15
    0x28d4e0f: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x28d4e14: lea    rdi,[rsp+0x40]
    0x28d4e19: xor    esi,esi
    0x28d4e1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28d4e20: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28d4e25: mov    rdi,rax
    0x28d4e28: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x28d4e2d: mov    rdi,rax
    0x28d4e30: call   1f4d080 <GameEffects::Instance::GetCombatProposals()@plt>
    0x28d4e35: mov    rbx,rax
    0x28d4e38: lea    rdi,[rsp+0x60]
    0x28d4e3d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28d4e42: test   r12,r12
    0x28d4e45: je     28d4fa6
    0x28d4e4b: lea    rbp,[rsp+0x68]
    0x28d4e50: mov    r8d,0x2ec4ce4d
    0x28d4e56: mov    rdi,rbp
    0x28d4e59: mov    rsi,r15
    0x28d4e5c: mov    rdx,r12
    0x28d4e5f: mov    rcx,r14
    0x28d4e62: call   1e45ab0 <GameEffects::ProposedCombat::ProposedCombat(GameCore::District::Instance const*, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::CombatTypes)@plt>
    0x28d4e67: mov    QWORD PTR [rsp+0x58],rbx
    0x28d4e6c: mov    rdi,rbx
    0x28d4e6f: mov    rsi,rbp
    0x28d4e72: call   1e837a0 <GameEffects::CombatProposals::ProposeCombat(GameEffects::ProposedCombat const&)@plt>
    0x28d4e77: mov    r13d,eax
    0x28d4e7a: mov    rdi,r12
    0x28d4e7d: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x28d4e82: lea    rdi,[rsp+0x38]
    0x28d4e87: mov    esi,eax
    0x28d4e89: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28d4e8e: lea    rdi,[rsp+0x8]
    0x28d4e93: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28d4e98: cmp    BYTE PTR [rsp+0x54],0x0
    0x28d4e9d: je     28d4ed3
    0x28d4e9f: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4ea4: sub    rsp,0x8
    0x28d4ea8: lea    rdi,[rsp+0x8]
    0x28d4ead: mov    r9d,0x2ec4ce4d
    0x28d4eb3: mov    rsi,rax
    0x28d4eb6: mov    rdx,r12
    0x28d4eb9: mov    rcx,r14
    0x28d4ebc: mov    r8,r15
    0x28d4ebf: push   0x1
    0x28d4ec1: push   0x0
    0x28d4ec3: push   r13
    0x28d4ec5: call   1f7ada0 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x28d4eca: add    rsp,0x20
    0x28d4ece: mov    r14,r13
    0x28d4ed1: jmp    28d4f07
    0x28d4ed3: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4ed8: sub    rsp,0x8
    0x28d4edc: lea    rdi,[rsp+0x8]
    0x28d4ee1: mov    r9d,0x2ec4ce4d
    0x28d4ee7: mov    rsi,rax
    0x28d4eea: mov    rdx,r12
    0x28d4eed: mov    rcx,r14
    0x28d4ef0: mov    r8,r15
    0x28d4ef3: push   0x1
    0x28d4ef5: push   QWORD PTR [rsp+0x20]
    0x28d4ef9: push   r13
    0x28d4efb: call   1f7ada0 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, unsigned int, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x28d4f00: add    rsp,0x20
    0x28d4f04: mov    r14,r13
    0x28d4f07: lea    rdi,[rsp+0x8]
    0x28d4f0c: mov    rsi,rsp
    0x28d4f0f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28d4f14: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4f19: mov    rbp,rax
    0x28d4f1c: lea    rdi,[rsp+0x30]
    0x28d4f21: lea    rsi,[rsp+0x48]
    0x28d4f26: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4f2b: lea    rdi,[rsp+0x28]
    0x28d4f30: lea    rsi,[rsp+0x40]
    0x28d4f35: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4f3a: lea    rdi,[rsp+0x20]
    0x28d4f3f: lea    rsi,[rsp+0x38]
    0x28d4f44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4f49: lea    rdi,[rsp+0x18]
    0x28d4f4e: lea    rsi,[rsp+0x8]
    0x28d4f53: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28d4f58: movzx  r9d,BYTE PTR [rsp+0x50]
    0x28d4f5e: lea    rsi,[rsp+0x30]
    0x28d4f63: lea    rdx,[rsp+0x28]
    0x28d4f68: lea    rcx,[rsp+0x20]
    0x28d4f6d: lea    r8,[rsp+0x18]
    0x28d4f72: mov    rdi,rbp
    0x28d4f75: call   1e0c410 <GameCore::Rules::Combat::Instance::CalculateUnitVsUnitDamage(FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, bool)@plt>
    0x28d4f7a: mov    r13d,eax
    0x28d4f7d: mov    esi,0x3
    0x28d4f82: mov    rdi,QWORD PTR [rsp+0x10]
    0x28d4f87: mov    edx,r13d
    0x28d4f8a: call   1ec7c70 <GameCore::Combat::Results::SetDamageFrom(GameCore::Combat::CombatMemberTypes, int)@plt>
    0x28d4f8f: mov    rdi,QWORD PTR [rsp+0x58]
    0x28d4f94: mov    esi,r14d
    0x28d4f97: call   1ef0c80 <GameEffects::CombatProposals::ForgetCombat(unsigned int)@plt>
    0x28d4f9c: lea    rdi,[rsp+0x68]
    0x28d4fa1: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x28d4fa6: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28d4fab: mov    rdi,rax
    0x28d4fae: mov    rsi,r15
    0x28d4fb1: mov    edx,r13d
    0x28d4fb4: mov    rcx,QWORD PTR [rsp+0x10]
    0x28d4fb9: call   1e2eb30 <GameCore::Rules::Combat::Instance::CanDeployWMD(GameCore::District::Instance const*, int, GameCore::Combat::Results*)@plt>
    0x28d4fbe: mov    r13b,0x1
    0x28d4fc1: mov    eax,r13d
    0x28d4fc4: add    rsp,0xe8
    0x28d4fcb: pop    rbx
    0x28d4fcc: pop    r12
    0x28d4fce: pop    r13
    0x28d4fd0: pop    r14
    0x28d4fd2: pop    r15
    0x28d4fd4: pop    rbp
    0x28d4fd5: ret
    0x28d4fd6: jmp    28d4fde
    0x28d4fd8: jmp    28d4fde
    0x28d4fda: jmp    28d4fde
    0x28d4fdc: jmp    28d4fde
    0x28d4fde: mov    rbx,rax
    0x28d4fe1: lea    rdi,[rsp+0x68]
    0x28d4fe6: call   1e2dd50 <GameEffects::ProposedCombat::~ProposedCombat()@plt>
    0x28d4feb: mov    rdi,rbx
    0x28d4fee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28d4d70";
}
// XP2 pending 0x28d5660
void c6::ranged_operations::World::ResolveICBMCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID) {
    /* XP2 assembly
    0x28d5660: push   rbx
    0x28d5661: mov    rbx,rdi
    0x28d5664: xor    esi,esi
    0x28d5666: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d566b: test   rax,rax
    0x28d566e: je     28d5679
    0x28d5670: mov    rdi,rbx
    0x28d5673: pop    rbx
    0x28d5674: jmp    1f6ac70 <GameCore::Combat::Manager::ResolveUnitICBMCombat(GameCore::Combat::Results const&, unsigned int)@plt>
    0x28d5679: xor    esi,esi
    0x28d567b: mov    rdi,rbx
    0x28d567e: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28d5683: test   rax,rax
    0x28d5686: je     28d5691
    0x28d5688: mov    rdi,rbx
    0x28d568b: pop    rbx
    0x28d568c: jmp    1f59200 <GameCore::Combat::Manager::ResolveDistrictICBMCombat(GameCore::Combat::Results const&, unsigned int)@plt>
    0x28d5691: pop    rbx
    0x28d5692: ret
    */
    throw "TODO: reconstruct 0x28d5660";
}
// XP2 pending 0x28dd7e0
void c6::ranged_operations::World::ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID) {
    /* XP2 assembly
    0x28dd7e0: push   rbp
    0x28dd7e1: push   r15
    0x28dd7e3: push   r14
    0x28dd7e5: push   r12
    0x28dd7e7: push   rbx
    0x28dd7e8: sub    rsp,0xa0
    0x28dd7ef: mov    r12,rdi
    0x28dd7f2: xor    esi,esi
    0x28dd7f4: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28dd7f9: mov    r14,rax
    0x28dd7fc: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28dd801: mov    rbx,rax
    0x28dd804: mov    rax,QWORD PTR [rbx]
    0x28dd807: mov    rbp,QWORD PTR [rax+0x78]
    0x28dd80b: mov    rdi,r12
    0x28dd80e: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28dd813: mov    rdi,rbx
    0x28dd816: mov    rsi,rax
    0x28dd819: call   rbp
    0x28dd81b: mov    r15,rax
    0x28dd81e: test   r14,r14
    0x28dd821: je     28dd958
    0x28dd827: test   r15,r15
    0x28dd82a: je     28dd958
    0x28dd830: mov    rdi,r12
    0x28dd833: call   1f62c80 <GameCore::Combat::Results::GetWMDStatus() const@plt>
    0x28dd838: cmp    eax,0x1aac97de
    0x28dd83d: jne    28dd86c
    0x28dd83f: mov    rdi,r14
    0x28dd842: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd847: mov    ebx,eax
    0x28dd849: mov    rdi,r12
    0x28dd84c: call   1e0f790 <GameCore::Combat::Results::GetWMDType() const@plt>
    0x28dd851: mov    ebp,eax
    0x28dd853: mov    rdi,r12
    0x28dd856: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28dd85b: mov    edi,ebx
    0x28dd85d: mov    esi,ebp
    0x28dd85f: mov    rdx,rax
    0x28dd862: call   1eb7380 <GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)@plt>
    0x28dd867: jmp    28dd90d
    0x28dd86c: mov    rdi,r12
    0x28dd86f: call   1f62c80 <GameCore::Combat::Results::GetWMDStatus() const@plt>
    0x28dd874: cmp    eax,0xf9a6f7ae
    0x28dd879: jne    28dd90d
    0x28dd87f: mov    rdi,r14
    0x28dd882: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd887: mov    edi,eax
    0x28dd889: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dd88e: mov    rdi,rax
    0x28dd891: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x28dd896: mov    rbx,rax
    0x28dd899: mov    rdi,r12
    0x28dd89c: call   1e0f790 <GameCore::Combat::Results::GetWMDType() const@plt>
    0x28dd8a1: mov    edx,0xffffffff
    0x28dd8a6: mov    rdi,rbx
    0x28dd8a9: mov    esi,eax
    0x28dd8ab: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x28dd8b0: lea    rsi,[rip+0x647898]        # 2f2514f <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x65f>
    0x28dd8b7: lea    rdi,[rsp+0x20]
    0x28dd8bc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28dd8c1: lea    rdi,[rsp+0x18]
    0x28dd8c6: mov    esi,0x45b517d6
    0x28dd8cb: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28dd8d0: lea    rdi,[rsp+0x10]
    0x28dd8d5: mov    rsi,r14
    0x28dd8d8: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x28dd8dd: lea    rdi,[rsp+0x8]
    0x28dd8e2: mov    rsi,r15
    0x28dd8e5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28dd8ea: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dd8ef: lea    rsi,[rsp+0x10]
    0x28dd8f4: lea    rdx,[rsp+0x8]
    0x28dd8f9: lea    rcx,[rsp+0x20]
    0x28dd8fe: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x28dd903: lea    rdi,[rsp+0x20]
    0x28dd908: call   1e2f960 <Localization::String::~String()@plt>
    0x28dd90d: mov    rdi,r14
    0x28dd910: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x28dd915: mov    rbx,rax
    0x28dd918: xor    esi,esi
    0x28dd91a: mov    rdi,r12
    0x28dd91d: call   1e05340 <GameCore::Combat::Results::GetExperience(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28dd922: mov    rdi,rbx
    0x28dd925: mov    esi,eax
    0x28dd927: call   1fb92f8 <GameCore::Unit::Experience::ChangeExperience(int)@plt>
    0x28dd92c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x28dd931: mov    rcx,QWORD PTR [rax]
    0x28dd934: mov    rdi,rax
    0x28dd937: mov    rsi,r14
    0x28dd93a: call   QWORD PTR [rcx+0x70]
    0x28dd93d: mov    rdi,r14
    0x28dd940: call   1fb50e0 <GameCore::Unit::Instance::GetHealthModifiers() const@plt>
    0x28dd945: mov    rdi,rax
    0x28dd948: call   1e87c10 <GameCore::Unit::HealthModifiers::CanHealAfterAction() const@plt>
    0x28dd94d: movzx  esi,al
    0x28dd950: mov    rdi,r14
    0x28dd953: call   1f80460 <GameCore::Unit::Instance::SetEligibleToHeal(bool)@plt>
    0x28dd958: add    rsp,0xa0
    0x28dd95f: pop    rbx
    0x28dd960: pop    r12
    0x28dd962: pop    r14
    0x28dd964: pop    r15
    0x28dd966: pop    rbp
    0x28dd967: ret
    0x28dd968: jmp    28dd96a
    0x28dd96a: mov    rbx,rax
    0x28dd96d: lea    rdi,[rsp+0x20]
    0x28dd972: call   1e2f960 <Localization::String::~String()@plt>
    0x28dd977: mov    rdi,rbx
    0x28dd97a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28dd7e0";
}
// XP2 pending 0x28dd980
void c6::ranged_operations::World::ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID) {
    /* XP2 assembly
    0x28dd980: push   rbp
    0x28dd981: push   r15
    0x28dd983: push   r14
    0x28dd985: push   r13
    0x28dd987: push   r12
    0x28dd989: push   rbx
    0x28dd98a: sub    rsp,0x98
    0x28dd991: mov    r13,rdi
    0x28dd994: xor    esi,esi
    0x28dd996: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28dd99b: mov    r15,rax
    0x28dd99e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28dd9a3: mov    rbp,rax
    0x28dd9a6: mov    rax,QWORD PTR [rbp+0x0]
    0x28dd9aa: mov    rbx,QWORD PTR [rax+0x78]
    0x28dd9ae: mov    rdi,r13
    0x28dd9b1: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28dd9b6: mov    rdi,rbp
    0x28dd9b9: mov    rsi,rax
    0x28dd9bc: call   rbx
    0x28dd9be: mov    r14,rax
    0x28dd9c1: test   r15,r15
    0x28dd9c4: je     28dda97
    0x28dd9ca: test   r14,r14
    0x28dd9cd: je     28dda97
    0x28dd9d3: mov    rdi,r13
    0x28dd9d6: call   1f62c80 <GameCore::Combat::Results::GetWMDStatus() const@plt>
    0x28dd9db: mov    ebp,eax
    0x28dd9dd: mov    rdi,r15
    0x28dd9e0: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x28dd9e5: mov    r12d,eax
    0x28dd9e8: cmp    ebp,0x1aac97de
    0x28dd9ee: jne    28dda14
    0x28dd9f0: mov    rdi,r13
    0x28dd9f3: call   1e0f790 <GameCore::Combat::Results::GetWMDType() const@plt>
    0x28dd9f8: mov    ebp,eax
    0x28dd9fa: mov    rdi,r13
    0x28dd9fd: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x28dda02: mov    edi,r12d
    0x28dda05: mov    esi,ebp
    0x28dda07: mov    rdx,rax
    0x28dda0a: call   1eb7380 <GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)@plt>
    0x28dda0f: jmp    28dda97
    0x28dda14: mov    edi,r12d
    0x28dda17: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dda1c: mov    rdi,rax
    0x28dda1f: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x28dda24: mov    rbp,rax
    0x28dda27: mov    rdi,r13
    0x28dda2a: call   1e0f790 <GameCore::Combat::Results::GetWMDType() const@plt>
    0x28dda2f: mov    edx,0xffffffff
    0x28dda34: mov    rdi,rbp
    0x28dda37: mov    esi,eax
    0x28dda39: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x28dda3e: lea    rsi,[rip+0x64770a]        # 2f2514f <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x65f>
    0x28dda45: lea    rdi,[rsp+0x18]
    0x28dda4a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28dda4f: lea    rdi,[rsp+0x10]
    0x28dda54: mov    esi,0x45b517d6
    0x28dda59: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28dda5e: lea    rdi,[rsp+0x8]
    0x28dda63: mov    rsi,r15
    0x28dda66: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x28dda6b: mov    rdi,rsp
    0x28dda6e: mov    rsi,r14
    0x28dda71: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28dda76: mov    rdi,QWORD PTR [rsp+0x10]
    0x28dda7b: lea    rsi,[rsp+0x8]
    0x28dda80: mov    rdx,rsp
    0x28dda83: lea    rcx,[rsp+0x18]
    0x28dda88: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x28dda8d: lea    rdi,[rsp+0x18]
    0x28dda92: call   1e2f960 <Localization::String::~String()@plt>
    0x28dda97: add    rsp,0x98
    0x28dda9e: pop    rbx
    0x28dda9f: pop    r12
    0x28ddaa1: pop    r13
    0x28ddaa3: pop    r14
    0x28ddaa5: pop    r15
    0x28ddaa7: pop    rbp
    0x28ddaa8: ret
    0x28ddaa9: jmp    28ddaab
    0x28ddaab: mov    rbx,rax
    0x28ddaae: lea    rdi,[rsp+0x18]
    0x28ddab3: call   1e2f960 <Localization::String::~String()@plt>
    0x28ddab8: mov    rdi,rbx
    0x28ddabb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28dd980";
}
// XP2 pending 0x28dc990
bool c6::ranged_operations::World::DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x28dc990: push   rbp
    0x28dc991: push   r15
    0x28dc993: push   r14
    0x28dc995: push   r13
    0x28dc997: push   r12
    0x28dc999: push   rbx
    0x28dc99a: sub    rsp,0x4a8
    0x28dc9a1: mov    rbx,rdx
    0x28dc9a4: mov    ebp,esi
    0x28dc9a6: mov    r15d,edi
    0x28dc9a9: mov    rdi,rbx
    0x28dc9ac: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x28dc9b1: test   al,al
    0x28dc9b3: je     28dd691
    0x28dc9b9: mov    edi,r15d
    0x28dc9bc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dc9c1: mov    r13,rax
    0x28dc9c4: mov    rdi,r13
    0x28dc9c7: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x28dc9cc: mov    r14,rax
    0x28dc9cf: cmp    ebp,0xffffffff
    0x28dc9d2: je     28dd691
    0x28dc9d8: mov    rdi,r14
    0x28dc9db: mov    esi,ebp
    0x28dc9dd: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x28dc9e2: test   eax,eax
    0x28dc9e4: jle    28dd691
    0x28dc9ea: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x28dc9ef: mov    rdi,rax
    0x28dc9f2: mov    esi,ebp
    0x28dc9f4: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x28dc9f9: mov    r12,rax
    0x28dc9fc: test   r12,r12
    0x28dc9ff: je     28dd691
    0x28dca05: mov    QWORD PTR [rsp+0x58],r13
    0x28dca0a: mov    QWORD PTR [rsp+0x48],rbx
    0x28dca0f: mov    edx,0xffffffff
    0x28dca14: mov    rdi,r14
    0x28dca17: mov    DWORD PTR [rsp+0x50],ebp
    0x28dca1b: mov    esi,ebp
    0x28dca1d: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x28dca22: mov    rdi,r12
    0x28dca25: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x28dca2a: mov    r13d,eax
    0x28dca2d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28dca32: mov    r14,rax
    0x28dca35: lea    rdi,[rsp+0xb8]
    0x28dca3d: call   1f3d5f0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::Vector()@plt>
    0x28dca42: lea    rsi,[rip+0x554414]        # 2e30e5d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xbd>
    0x28dca49: lea    rbx,[rsp+0x300]
    0x28dca51: mov    rdi,rbx
    0x28dca54: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x28dca59: lea    rdi,[rsp+0x88]
    0x28dca61: mov    rsi,rbx
    0x28dca64: call   1e3f600 <eastl::map<GameCore::PlayerTypes, bool, eastl::less<GameCore::PlayerTypes>, eastl::allocator>::map(eastl::allocator const&)@plt>
    0x28dca69: lea    rbx,[rsp+0x100]
    0x28dca71: lea    rsi,[rsp+0xb8]
    0x28dca79: mov    rdi,rbx
    0x28dca7c: call   28df810 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0, void>(GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0)>
    0x28dca81: mov    QWORD PTR [rsp+0x40],r14
    0x28dca86: mov    rdi,r14
    0x28dca89: mov    r14,QWORD PTR [rsp+0x48]
    0x28dca8e: mov    rsi,r14
    0x28dca91: mov    DWORD PTR [rsp+0x54],r13d
    0x28dca96: mov    edx,r13d
    0x28dca99: mov    rcx,rbx
    0x28dca9c: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x28dcaa1: lea    rdi,[rsp+0x100]
    0x28dcaa9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x28dcaae: lea    rdi,[rsp+0x300]
    0x28dcab6: call   28df830 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::Vector()>
    0x28dcabb: lea    rdi,[rsp+0x130]
    0x28dcac3: call   1f2afc0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::Vector()@plt>
    0x28dcac8: mov    QWORD PTR [rsp+0x18],r12
    0x28dcacd: mov    DWORD PTR [rsp+0x14],r15d
    0x28dcad2: lea    rdi,[rsp+0x218]
    0x28dcada: call   1f2afc0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::Vector()@plt>
    0x28dcadf: mov    r13,QWORD PTR [rsp+0x40]
    0x28dcae4: lea    rdi,[rsp+0xb8]
    0x28dcaec: call   1eee700 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::size() const@plt>
    0x28dcaf1: test   eax,eax
    0x28dcaf3: je     28dd2b5
    0x28dcaf9: xor    r15d,r15d
    0x28dcafc: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x28dcb01: mov    rbx,rax
    0x28dcb04: mov    rax,QWORD PTR [rbx]
    0x28dcb07: mov    rbp,QWORD PTR [rax+0x40]
    0x28dcb0b: lea    rdi,[rsp+0xb8]
    0x28dcb13: mov    rsi,r15
    0x28dcb16: call   1f3d740 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x28dcb1b: mov    esi,DWORD PTR [rax]
    0x28dcb1d: mov    rdi,rbx
    0x28dcb20: call   rbp
    0x28dcb22: mov    r12,rax
    0x28dcb25: mov    rdi,r12
    0x28dcb28: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x28dcb2d: cmp    eax,0xffffffff
    0x28dcb30: je     28dcb53
    0x28dcb32: mov    rdi,r12
    0x28dcb35: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x28dcb3a: mov    DWORD PTR [rsp+0x28],eax
    0x28dcb3e: lea    rdi,[rsp+0x88]
    0x28dcb46: lea    rsi,[rsp+0x28]
    0x28dcb4b: call   1f11cc0 <eastl::map<GameCore::PlayerTypes, bool, eastl::less<GameCore::PlayerTypes>, eastl::allocator>::operator[](GameCore::PlayerTypes const&)@plt>
    0x28dcb50: mov    BYTE PTR [rax],0x1
    0x28dcb53: mov    rdi,r12
    0x28dcb56: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x28dcb5b: test   al,al
    0x28dcb5d: mov    ebp,DWORD PTR [rsp+0x54]
    0x28dcb61: je     28dcbb8
    0x28dcb63: mov    rdi,r12
    0x28dcb66: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x28dcb6b: cmp    eax,DWORD PTR [rsp+0x14]
    0x28dcb6f: je     28dcbb8
    0x28dcb71: cmp    eax,0xffffffff
    0x28dcb74: je     28dcbb8
    0x28dcb76: mov    edi,eax
    0x28dcb78: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dcb7d: mov    rbp,rax
    0x28dcb80: mov    rdi,QWORD PTR [rsp+0x58]
    0x28dcb85: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x28dcb8a: mov    ebx,eax
    0x28dcb8c: mov    rdi,rbp
    0x28dcb8f: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x28dcb94: mov    ebp,DWORD PTR [rsp+0x54]
    0x28dcb98: cmp    ebx,0xffffffff
    0x28dcb9b: je     28dcba1
    0x28dcb9d: cmp    eax,ebx
    0x28dcb9f: je     28dcbb8
    0x28dcba1: mov    rdi,QWORD PTR [rsp+0x58]
    0x28dcba6: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x28dcbab: mov    esi,0x1
    0x28dcbb0: mov    rdi,rax
    0x28dcbb3: call   1e15840 <GameCore::Player::Stats::ChangeWMDCityHits(int)@plt>
    0x28dcbb8: lea    rbx,[rsp+0x28]
    0x28dcbbd: mov    rdi,rbx
    0x28dcbc0: mov    rsi,r12
    0x28dcbc3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28dcbc8: mov    rdi,r13
    0x28dcbcb: mov    rsi,r14
    0x28dcbce: mov    rdx,rbx
    0x28dcbd1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x28dcbd6: cmp    eax,ebp
    0x28dcbd8: jg     28dd299
    0x28dcbde: mov    rdi,r12
    0x28dcbe1: call   1e8b9b0 <GameCore::City::CManager::GetAttributes(GameCore::Map::Plot::Instance const*)@plt>
    0x28dcbe6: lea    rbx,[rsp+0x28]
    0x28dcbeb: mov    rdi,rbx
    0x28dcbee: mov    rsi,rax
    0x28dcbf1: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x28dcbf6: mov    rdi,rbx
    0x28dcbf9: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x28dcbfe: mov    rbp,rax
    0x28dcc01: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dcc06: call   1e76400 <GameCore::Definition::WMD::IsAffectPopulation() const@plt>
    0x28dcc0b: test   rbp,rbp
    0x28dcc0e: je     28dcd1b
    0x28dcc14: test   al,al
    0x28dcc16: je     28dcd1b
    0x28dcc1c: mov    rdi,r12
    0x28dcc1f: call   1fb4e20 <GameCore::Map::Plot::Instance::IsBeingWorked() const@plt>
    0x28dcc24: test   al,al
    0x28dcc26: je     28dcd1b
    0x28dcc2c: mov    rdi,rbp
    0x28dcc2f: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x28dcc34: mov    rdi,rax
    0x28dcc37: mov    rsi,r12
    0x28dcc3a: call   1e2ae90 <GameCore::City::Citizens::GetPlotWorkerCapacity(GameCore::Map::Plot::Instance const*) const@plt>
    0x28dcc3f: test   eax,eax
    0x28dcc41: je     28dcd1b
    0x28dcc47: mov    rdi,rbp
    0x28dcc4a: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x28dcc4f: mov    rdi,rax
    0x28dcc52: mov    rsi,r12
    0x28dcc55: call   1ebcb60 <GameCore::City::Citizens::GetPlotWorkers(GameCore::Map::Plot::Instance const*) const@plt>
    0x28dcc5a: mov    r13d,eax
    0x28dcc5d: mov    QWORD PTR [rsp+0x20],r15
    0x28dcc62: mov    r15,rbp
    0x28dcc65: lea    rbx,[rsp+0x300]
    0x28dcc6d: mov    rdi,rbx
    0x28dcc70: call   28df870 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::begin()>
    0x28dcc75: mov    rbp,rax
    0x28dcc78: mov    rdi,rbx
    0x28dcc7b: jmp    28dcc89
    0x28dcc7d: add    rbp,0x10
    0x28dcc81: lea    rdi,[rsp+0x300]
    0x28dcc89: call   28df880 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::end()>
    0x28dcc8e: cmp    rbp,rax
    0x28dcc91: je     28dccc7
    0x28dcc93: lea    r14,[rsp+0x28]
    0x28dcc98: mov    rdi,r14
    0x28dcc9b: mov    rsi,r15
    0x28dcc9e: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28dcca3: mov    rdi,rbp
    0x28dcca6: mov    rsi,r14
    0x28dcca9: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x28dccae: test   al,al
    0x28dccb0: je     28dcc7d
    0x28dccb2: add    DWORD PTR [rbp+0x8],r13d
    0x28dccb6: mov    r13,QWORD PTR [rsp+0x40]
    0x28dccbb: lea    rbx,[rsp+0x28]
    0x28dccc0: mov    r14,QWORD PTR [rsp+0x48]
    0x28dccc5: jmp    28dcd13
    0x28dccc7: lea    rbp,[rsp+0x28]
    0x28dcccc: mov    rdi,rbp
    0x28dcccf: call   28df8a0 <GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation::cityPopulation()>
    0x28dccd4: lea    rbx,[rsp+0x60]
    0x28dccd9: mov    rdi,rbx
    0x28dccdc: mov    rsi,r15
    0x28dccdf: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28dcce4: mov    rdi,rbp
    0x28dcce7: mov    rsi,rbx
    0x28dccea: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x28dccef: mov    DWORD PTR [rsp+0x30],r13d
    0x28dccf4: lea    rdi,[rsp+0x300]
    0x28dccfc: mov    rsi,rbp
    0x28dccff: call   28df8b0 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::push_back(GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation const&)>
    0x28dcd04: mov    r14,QWORD PTR [rsp+0x48]
    0x28dcd09: mov    r13,QWORD PTR [rsp+0x40]
    0x28dcd0e: lea    rbx,[rsp+0x28]
    0x28dcd13: mov    rbp,r15
    0x28dcd16: mov    r15,QWORD PTR [rsp+0x20]
    0x28dcd1b: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dcd20: call   1fa8270 <GameCore::Definition::WMD::IsAffectBuildings() const@plt>
    0x28dcd25: test   rbp,rbp
    0x28dcd28: je     28dcfc6
    0x28dcd2e: test   al,al
    0x28dcd30: je     28dcfc6
    0x28dcd36: mov    rdi,rbx
    0x28dcd39: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x28dcd3e: mov    rdi,rbp
    0x28dcd41: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x28dcd46: mov    rbx,rax
    0x28dcd49: mov    rdi,r12
    0x28dcd4c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x28dcd51: mov    rdi,rbx
    0x28dcd54: mov    esi,eax
    0x28dcd56: lea    rdx,[rsp+0x28]
    0x28dcd5b: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x28dcd60: mov    r14,rbp
    0x28dcd63: lea    rbx,[rsp+0x28]
    0x28dcd68: mov    rdi,rbx
    0x28dcd6b: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x28dcd70: mov    rbp,rax
    0x28dcd73: mov    rdi,rbx
    0x28dcd76: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x28dcd7b: mov    r13,rax
    0x28dcd7e: cmp    rbp,r13
    0x28dcd81: je     28dcdbf
    0x28dcd83: mov    ebx,DWORD PTR [rbp+0x0]
    0x28dcd86: mov    rdi,r14
    0x28dcd89: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x28dcd8e: mov    edx,0x1
    0x28dcd93: xor    ecx,ecx
    0x28dcd95: mov    rdi,rax
    0x28dcd98: mov    esi,ebx
    0x28dcd9a: mov    r8d,DWORD PTR [rsp+0x14]
    0x28dcd9f: call   1fb8b08 <GameCore::City::Buildings::SetPillaged(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)@plt>
    0x28dcda4: mov    rdi,r14
    0x28dcda7: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcdac: mov    rdi,rax
    0x28dcdaf: mov    esi,ebx
    0x28dcdb1: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x28dcdb6: add    rbp,0x4
    0x28dcdba: cmp    r13,rbp
    0x28dcdbd: jne    28dcd83
    0x28dcdbf: mov    rdi,r14
    0x28dcdc2: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x28dcdc7: mov    rbx,rax
    0x28dcdca: lea    rbp,[rsp+0x60]
    0x28dcdcf: mov    rdi,rbp
    0x28dcdd2: mov    rsi,r12
    0x28dcdd5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28dcdda: mov    rdi,rbx
    0x28dcddd: mov    rsi,rbp
    0x28dcde0: call   1e84470 <GameCore::City::Districts::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x28dcde5: test   rax,rax
    0x28dcde8: mov    rbp,r14
    0x28dcdeb: je     28dcfa2
    0x28dcdf1: mov    rdi,rax
    0x28dcdf4: mov    r13,rax
    0x28dcdf7: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x28dcdfc: test   al,al
    0x28dcdfe: je     28dcf85
    0x28dce04: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x28dce09: mov    rbx,rax
    0x28dce0c: mov    rdi,r13
    0x28dce0f: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28dce14: mov    rdi,rbx
    0x28dce17: mov    esi,eax
    0x28dce19: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x28dce1e: mov    rdi,rax
    0x28dce21: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x28dce26: test   al,al
    0x28dce28: jne    28dcf85
    0x28dce2e: mov    rdi,rbp
    0x28dce31: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x28dce36: mov    edx,0x1
    0x28dce3b: mov    r8d,0xffffffff
    0x28dce41: mov    rdi,rax
    0x28dce44: mov    rsi,r13
    0x28dce47: mov    ecx,DWORD PTR [rsp+0x14]
    0x28dce4b: call   1f19b20 <GameCore::City::Districts::SetPillaged(GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x28dce50: mov    esi,0x5e97d629
    0x28dce55: mov    rdi,r13
    0x28dce58: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x28dce5d: test   eax,eax
    0x28dce5f: jle    28dcea5
    0x28dce61: mov    rdi,r13
    0x28dce64: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x28dce69: test   al,al
    0x28dce6b: je     28dcea5
    0x28dce6d: mov    esi,0x5e97d629
    0x28dce72: mov    rdi,r13
    0x28dce75: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x28dce7a: mov    esi,0x5e97d629
    0x28dce7f: mov    rdi,r13
    0x28dce82: mov    edx,eax
    0x28dce84: call   1fb8818 <GameCore::District::Instance::SetDamage(GameCore::DefenseTypes, int)@plt>
    0x28dce89: mov    esi,0x6da56a3d
    0x28dce8e: mov    rdi,r13
    0x28dce91: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x28dce96: mov    esi,0x6da56a3d
    0x28dce9b: mov    rdi,r13
    0x28dce9e: mov    edx,eax
    0x28dcea0: call   1fb8818 <GameCore::District::Instance::SetDamage(GameCore::DefenseTypes, int)@plt>
    0x28dcea5: mov    rdi,r13
    0x28dcea8: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x28dcead: test   al,al
    0x28dceaf: je     28dcf66
    0x28dceb5: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x28dceba: mov    rbx,rax
    0x28dcebd: mov    rdi,rbx
    0x28dcec0: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x28dcec5: mov    rbp,rax
    0x28dcec8: mov    rdi,rbx
    0x28dcecb: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x28dced0: cmp    rbp,rax
    0x28dced3: mov    QWORD PTR [rsp+0x20],rbx
    0x28dced8: je     28dcf66
    0x28dcede: mov    rdi,QWORD PTR [rbp+0x0]
    0x28dcee2: call   1e542b0 <GameCore::Definition::Project::GetPrereqDistrictReference() const@plt>
    0x28dcee7: test   rax,rax
    0x28dceea: je     28dcf22
    0x28dceec: mov    rdi,rax
    0x28dceef: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x28dcef4: mov    ebx,eax
    0x28dcef6: mov    rdi,r13
    0x28dcef9: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28dcefe: cmp    ebx,eax
    0x28dcf00: jne    28dcf4c
    0x28dcf02: mov    rdi,r14
    0x28dcf05: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcf0a: mov    rbx,rax
    0x28dcf0d: mov    rdi,QWORD PTR [rbp+0x0]
    0x28dcf11: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x28dcf16: mov    rdi,rbx
    0x28dcf19: mov    esi,eax
    0x28dcf1b: call   1f82800 <GameCore::City::BuildQueue::RemoveProject(GameCore::ProjectTypes)@plt>
    0x28dcf20: jmp    28dcf4c
    0x28dcf22: mov    rdi,r13
    0x28dcf25: call   1eb3f80 <GameCore::District::Instance::IsCityCenter() const@plt>
    0x28dcf2a: test   al,al
    0x28dcf2c: je     28dcf4c
    0x28dcf2e: mov    rdi,r14
    0x28dcf31: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcf36: mov    rbx,rax
    0x28dcf39: mov    rdi,QWORD PTR [rbp+0x0]
    0x28dcf3d: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x28dcf42: mov    rdi,rbx
    0x28dcf45: mov    esi,eax
    0x28dcf47: call   1f82800 <GameCore::City::BuildQueue::RemoveProject(GameCore::ProjectTypes)@plt>
    0x28dcf4c: add    rbp,0x8
    0x28dcf50: mov    rbx,QWORD PTR [rsp+0x20]
    0x28dcf55: mov    rdi,rbx
    0x28dcf58: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x28dcf5d: cmp    rbp,rax
    0x28dcf60: jne    28dcede
    0x28dcf66: mov    rdi,r13
    0x28dcf69: call   1eb3f80 <GameCore::District::Instance::IsCityCenter() const@plt>
    0x28dcf6e: mov    rbp,r14
    0x28dcf71: test   al,al
    0x28dcf73: je     28dcf85
    0x28dcf75: mov    rdi,rbp
    0x28dcf78: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcf7d: mov    rdi,rax
    0x28dcf80: call   1f7be90 <GameCore::City::BuildQueue::RemoveAll()@plt>
    0x28dcf85: mov    rdi,rbp
    0x28dcf88: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcf8d: mov    rbx,rax
    0x28dcf90: mov    rdi,r13
    0x28dcf93: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28dcf98: mov    rdi,rbx
    0x28dcf9b: mov    esi,eax
    0x28dcf9d: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x28dcfa2: mov    rdi,rbp
    0x28dcfa5: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28dcfaa: mov    rdi,rax
    0x28dcfad: call   1f96920 <GameCore::City::BuildQueue::CheckActiveProduction()@plt>
    0x28dcfb2: mov    r13,QWORD PTR [rsp+0x40]
    0x28dcfb7: lea    rdi,[rsp+0x28]
    0x28dcfbc: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28dcfc1: mov    r14,QWORD PTR [rsp+0x48]
    0x28dcfc6: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dcfcb: call   1ef77d0 <GameCore::Definition::WMD::IsAffectImprovements() const@plt>
    0x28dcfd0: test   al,al
    0x28dcfd2: je     28dd002
    0x28dcfd4: mov    rdi,r12
    0x28dcfd7: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x28dcfdc: cmp    eax,0xffffffff
    0x28dcfdf: je     28dd002
    0x28dcfe1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x28dcfe6: mov    rdi,rax
    0x28dcfe9: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x28dcfee: mov    edx,0x1
    0x28dcff3: mov    rdi,rax
    0x28dcff6: mov    rsi,r12
    0x28dcff9: mov    ecx,DWORD PTR [rsp+0x14]
    0x28dcffd: call   1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    0x28dd002: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dd007: call   1f1fcc0 <GameCore::Definition::WMD::IsAffectRoutes() const@plt>
    0x28dd00c: test   al,al
    0x28dd00e: je     28dd03a
    0x28dd010: mov    rdi,r12
    0x28dd013: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x28dd018: cmp    eax,0xffffffff
    0x28dd01b: je     28dd03a
    0x28dd01d: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x28dd022: mov    rdi,rax
    0x28dd025: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x28dd02a: mov    edx,0x1
    0x28dd02f: mov    rdi,rax
    0x28dd032: mov    rsi,r12
    0x28dd035: call   1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    0x28dd03a: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dd03f: call   1fa82c0 <GameCore::Definition::WMD::IsAffectUnits() const@plt>
    0x28dd044: test   al,al
    0x28dd046: je     28dd271
    0x28dd04c: mov    rax,QWORD PTR [r13+0x0]
    0x28dd050: mov    rdi,r13
    0x28dd053: call   QWORD PTR [rax+0xc0]
    0x28dd059: mov    rbx,rax
    0x28dd05c: lea    rbp,[rsp+0x28]
    0x28dd061: mov    rdi,rbp
    0x28dd064: mov    rsi,r12
    0x28dd067: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28dd06c: xor    edx,edx
    0x28dd06e: mov    rdi,rbx
    0x28dd071: mov    rsi,rbp
    0x28dd074: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x28dd079: mov    rbp,rax
    0x28dd07c: mov    rdi,rbp
    0x28dd07f: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28dd084: mov    rbx,rax
    0x28dd087: jmp    28dd08d
    0x28dd089: add    rbx,0x8
    0x28dd08d: mov    rdi,rbp
    0x28dd090: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd095: cmp    rbx,rax
    0x28dd098: je     28dd0ac
    0x28dd09a: lea    rdi,[rsp+0x130]
    0x28dd0a2: mov    rsi,rbx
    0x28dd0a5: call   1e192f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::push_back(GameCore::Player::ComponentID const&)@plt>
    0x28dd0aa: jmp    28dd089
    0x28dd0ac: mov    rax,QWORD PTR [r13+0x0]
    0x28dd0b0: mov    rdi,r13
    0x28dd0b3: call   QWORD PTR [rax+0xc0]
    0x28dd0b9: mov    rbx,rax
    0x28dd0bc: mov    rdi,r12
    0x28dd0bf: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28dd0c4: mov    ebp,eax
    0x28dd0c6: mov    rdi,r12
    0x28dd0c9: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28dd0ce: mov    ecx,0x1
    0x28dd0d3: mov    rdi,rbx
    0x28dd0d6: mov    esi,ebp
    0x28dd0d8: mov    edx,eax
    0x28dd0da: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x28dd0df: mov    rbp,rax
    0x28dd0e2: mov    rdi,rbp
    0x28dd0e5: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28dd0ea: mov    rbx,rax
    0x28dd0ed: jmp    28dd0f3
    0x28dd0ef: add    rbx,0x8
    0x28dd0f3: mov    rdi,rbp
    0x28dd0f6: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd0fb: cmp    rbx,rax
    0x28dd0fe: je     28dd112
    0x28dd100: lea    rdi,[rsp+0x130]
    0x28dd108: mov    rsi,rbx
    0x28dd10b: call   1e192f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::push_back(GameCore::Player::ComponentID const&)@plt>
    0x28dd110: jmp    28dd0ef
    0x28dd112: mov    rax,QWORD PTR [r13+0x0]
    0x28dd116: mov    rdi,r13
    0x28dd119: call   QWORD PTR [rax+0xc0]
    0x28dd11f: mov    rbx,rax
    0x28dd122: mov    rdi,r12
    0x28dd125: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28dd12a: mov    ebp,eax
    0x28dd12c: mov    rdi,r12
    0x28dd12f: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28dd134: mov    ecx,0x2
    0x28dd139: mov    rdi,rbx
    0x28dd13c: mov    esi,ebp
    0x28dd13e: mov    edx,eax
    0x28dd140: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x28dd145: mov    rbx,rax
    0x28dd148: mov    QWORD PTR [rsp+0x20],r15
    0x28dd14d: mov    rdi,rbx
    0x28dd150: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28dd155: mov    rbp,rax
    0x28dd158: mov    rdi,rbx
    0x28dd15b: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd160: cmp    rbp,rax
    0x28dd163: je     28dd1fd
    0x28dd169: mov    r15,rbx
    0x28dd16c: mov    rdi,rbp
    0x28dd16f: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28dd174: mov    rbx,rax
    0x28dd177: test   rbx,rbx
    0x28dd17a: je     28dd1e0
    0x28dd17c: mov    rdi,rbx
    0x28dd17f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd184: mov    edi,eax
    0x28dd186: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dd18b: mov    r13,rax
    0x28dd18e: mov    rdi,rbx
    0x28dd191: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd196: cmp    eax,DWORD PTR [rsp+0x14]
    0x28dd19a: je     28dd1be
    0x28dd19c: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x28dd1a1: mov    rbx,rax
    0x28dd1a4: mov    rdi,r13
    0x28dd1a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28dd1ac: mov    rdi,rbx
    0x28dd1af: mov    esi,eax
    0x28dd1b1: mov    edx,DWORD PTR [rsp+0x14]
    0x28dd1b5: call   1f495d0 <GameCore::Game::DiplomaticRelations::IsAllied(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x28dd1ba: test   al,al
    0x28dd1bc: je     28dd1d0
    0x28dd1be: lea    rdi,[rsp+0x218]
    0x28dd1c6: mov    rsi,rbp
    0x28dd1c9: call   1e192f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::push_back(GameCore::Player::ComponentID const&)@plt>
    0x28dd1ce: jmp    28dd1e0
    0x28dd1d0: lea    rdi,[rsp+0x130]
    0x28dd1d8: mov    rsi,rbp
    0x28dd1db: call   1e192f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::push_back(GameCore::Player::ComponentID const&)@plt>
    0x28dd1e0: add    rbp,0x8
    0x28dd1e4: mov    rbx,r15
    0x28dd1e7: mov    rdi,rbx
    0x28dd1ea: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd1ef: cmp    rbp,rax
    0x28dd1f2: mov    r13,QWORD PTR [rsp+0x40]
    0x28dd1f7: jne    28dd169
    0x28dd1fd: mov    rax,QWORD PTR [r13+0x0]
    0x28dd201: mov    rdi,r13
    0x28dd204: call   QWORD PTR [rax+0xc0]
    0x28dd20a: mov    rbx,rax
    0x28dd20d: mov    rdi,r12
    0x28dd210: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x28dd215: mov    ebp,eax
    0x28dd217: mov    rdi,r12
    0x28dd21a: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x28dd21f: mov    ecx,0x3
    0x28dd224: mov    rdi,rbx
    0x28dd227: mov    esi,ebp
    0x28dd229: mov    edx,eax
    0x28dd22b: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x28dd230: mov    rbp,rax
    0x28dd233: mov    rdi,rbp
    0x28dd236: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x28dd23b: mov    rbx,rax
    0x28dd23e: mov    rdi,rbp
    0x28dd241: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd246: cmp    rbx,rax
    0x28dd249: mov    r15,QWORD PTR [rsp+0x20]
    0x28dd24e: je     28dd271
    0x28dd250: lea    rdi,[rsp+0x130]
    0x28dd258: mov    rsi,rbx
    0x28dd25b: call   1e192f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::push_back(GameCore::Player::ComponentID const&)@plt>
    0x28dd260: add    rbx,0x8
    0x28dd264: mov    rdi,rbp
    0x28dd267: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x28dd26c: cmp    rbx,rax
    0x28dd26f: jne    28dd250
    0x28dd271: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dd276: call   1e48220 <GameCore::Definition::WMD::GetFalloutDuration() const@plt>
    0x28dd27b: mov    ebx,eax
    0x28dd27d: call   1f8ec00 <GameCore::Game::Fallout::Manager::GetInstance()@plt>
    0x28dd282: mov    rbp,rax
    0x28dd285: mov    rdi,r12
    0x28dd288: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x28dd28d: mov    rdi,rbp
    0x28dd290: mov    esi,eax
    0x28dd292: mov    edx,ebx
    0x28dd294: call   1f6d020 <GameCore::Game::Fallout::Manager::AddFallout(int, int)@plt>
    0x28dd299: add    r15,0x1
    0x28dd29d: lea    rdi,[rsp+0xb8]
    0x28dd2a5: call   1eee700 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::size() const@plt>
    0x28dd2aa: mov    eax,eax
    0x28dd2ac: cmp    r15,rax
    0x28dd2af: jb     28dcafc
    0x28dd2b5: lea    rbx,[rsp+0x300]
    0x28dd2bd: mov    rdi,rbx
    0x28dd2c0: call   28df870 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::begin()>
    0x28dd2c5: mov    rbp,rax
    0x28dd2c8: mov    rdi,rbx
    0x28dd2cb: call   28df880 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::end()>
    0x28dd2d0: cmp    rbp,rax
    0x28dd2d3: je     28dd30b
    0x28dd2d5: lea    rbx,[rsp+0x300]
    0x28dd2dd: nop    DWORD PTR [rax]
    0x28dd2e0: mov    rdi,rbp
    0x28dd2e3: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x28dd2e8: test   rax,rax
    0x28dd2eb: je     28dd2fa
    0x28dd2ed: mov    esi,DWORD PTR [rbp+0x8]
    0x28dd2f0: neg    esi
    0x28dd2f2: mov    rdi,rax
    0x28dd2f5: call   1fb89e0 <GameCore::City::Instance::ChangePopulation(int)@plt>
    0x28dd2fa: add    rbp,0x10
    0x28dd2fe: mov    rdi,rbx
    0x28dd301: call   28df880 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::end()>
    0x28dd306: cmp    rbp,rax
    0x28dd309: jne    28dd2e0
    0x28dd30b: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x28dd310: mov    QWORD PTR [rsp+0x18],rax
    0x28dd315: lea    rbx,[rsp+0x130]
    0x28dd31d: mov    rdi,rbx
    0x28dd320: call   1e2a560 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::begin()@plt>
    0x28dd325: mov    rbp,rax
    0x28dd328: mov    rdi,rbx
    0x28dd32b: call   1efea90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::end()@plt>
    0x28dd330: cmp    rbp,rax
    0x28dd333: je     28dd46a
    0x28dd339: lea    rbx,[rsp+0x60]
    0x28dd33e: mov    rdi,rbp
    0x28dd341: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x28dd346: mov    r13,rax
    0x28dd349: test   r13,r13
    0x28dd34c: je     28dd44b
    0x28dd352: mov    r14,rbx
    0x28dd355: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x28dd35a: mov    rdi,rax
    0x28dd35d: call   1e96d40 <GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const@plt>
    0x28dd362: mov    r12d,eax
    0x28dd365: mov    rdi,r13
    0x28dd368: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x28dd36d: lea    r15,[rsp+0x28]
    0x28dd372: mov    rdi,rax
    0x28dd375: call   1f27d00 <GameCore::Unit::CombatModifiers::GetWMDBlastResistance() const@plt>
    0x28dd37a: test   eax,eax
    0x28dd37c: jle    28dd3bd
    0x28dd37e: cvtsi2ss xmm0,eax
    0x28dd382: mulss  xmm0,DWORD PTR [rip+0x5207fa]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x28dd38a: lea    rdi,[rsp+0x68]
    0x28dd38f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x28dd394: mov    rbx,r14
    0x28dd397: mov    rdi,rbx
    0x28dd39a: mov    esi,r12d
    0x28dd39d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28dd3a2: mov    rdi,r15
    0x28dd3a5: lea    rsi,[rsp+0x68]
    0x28dd3aa: mov    rdx,rbx
    0x28dd3ad: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x28dd3b2: mov    rdi,r15
    0x28dd3b5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x28dd3ba: sub    r12d,eax
    0x28dd3bd: mov    rdi,QWORD PTR [rsp+0x18]
    0x28dd3c2: mov    rax,QWORD PTR [rdi]
    0x28dd3c5: mov    rsi,r13
    0x28dd3c8: mov    edx,r12d
    0x28dd3cb: mov    ecx,DWORD PTR [rsp+0x14]
    0x28dd3cf: call   QWORD PTR [rax+0x78]
    0x28dd3d2: mov    rdi,r13
    0x28dd3d5: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x28dd3da: test   al,al
    0x28dd3dc: je     28dd40b
    0x28dd3de: mov    esi,0x754cbd1b
    0x28dd3e3: lea    rdi,[rsp+0x80]
    0x28dd3eb: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28dd3f0: mov    rdi,r15
    0x28dd3f3: mov    rsi,r13
    0x28dd3f6: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x28dd3fb: mov    rdi,QWORD PTR [rsp+0x80]
    0x28dd403: mov    rsi,r15
    0x28dd406: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x28dd40b: mov    rdi,r13
    0x28dd40e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd413: cmp    eax,0xffffffff
    0x28dd416: mov    rbx,r14
    0x28dd419: je     28dd44b
    0x28dd41b: mov    rdi,r13
    0x28dd41e: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x28dd423: test   al,al
    0x28dd425: mov    rbx,r14
    0x28dd428: je     28dd44b
    0x28dd42a: mov    rdi,r13
    0x28dd42d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd432: mov    DWORD PTR [rsp+0x28],eax
    0x28dd436: lea    rdi,[rsp+0x88]
    0x28dd43e: lea    rsi,[rsp+0x28]
    0x28dd443: call   1f11cc0 <eastl::map<GameCore::PlayerTypes, bool, eastl::less<GameCore::PlayerTypes>, eastl::allocator>::operator[](GameCore::PlayerTypes const&)@plt>
    0x28dd448: mov    BYTE PTR [rax],0x1
    0x28dd44b: add    rbp,0x8
    0x28dd44f: lea    rdi,[rsp+0x130]
    0x28dd457: call   1efea90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::end()@plt>
    0x28dd45c: cmp    rbp,rax
    0x28dd45f: mov    r14,QWORD PTR [rsp+0x48]
    0x28dd464: jne    28dd33e
    0x28dd46a: lea    rbx,[rsp+0x218]
    0x28dd472: mov    rdi,rbx
    0x28dd475: call   1e2a560 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::begin()@plt>
    0x28dd47a: mov    rbp,rax
    0x28dd47d: mov    rdi,rbx
    0x28dd480: call   1efea90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::end()@plt>
    0x28dd485: cmp    rbp,rax
    0x28dd488: mov    r13,QWORD PTR [rsp+0x58]
    0x28dd48d: je     28dd578
    0x28dd493: mov    rdi,rbp
    0x28dd496: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x28dd49b: mov    r12,rax
    0x28dd49e: test   r12,r12
    0x28dd4a1: je     28dd55e
    0x28dd4a7: mov    rdi,r12
    0x28dd4aa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28dd4af: mov    edi,eax
    0x28dd4b1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28dd4b6: mov    r15,rax
    0x28dd4b9: mov    rdi,r12
    0x28dd4bc: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x28dd4c1: mov    rdi,rax
    0x28dd4c4: call   1fb0a50 <GameCore::Unit::Espionage::GetOperation() const@plt>
    0x28dd4c9: cmp    eax,0xffffffff
    0x28dd4cc: je     28dd4f3
    0x28dd4ce: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x28dd4d3: mov    rbx,rax
    0x28dd4d6: mov    rdi,r12
    0x28dd4d9: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x28dd4de: mov    rdi,rax
    0x28dd4e1: call   1fb0a50 <GameCore::Unit::Espionage::GetOperation() const@plt>
    0x28dd4e6: mov    rdi,rbx
    0x28dd4e9: mov    esi,eax
    0x28dd4eb: mov    rdx,r12
    0x28dd4ee: call   1ea33c0 <GameCore::Rules::Espionage::Instance::AbortMission(GameCore::UnitOperationTypes, GameCore::Unit::Instance*)@plt>
    0x28dd4f3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28dd4f8: mov    rdi,rax
    0x28dd4fb: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x28dd500: mov    r13d,eax
    0x28dd503: mov    rdi,r15
    0x28dd506: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28dd50b: mov    rdi,rax
    0x28dd50e: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x28dd513: mov    rdi,rax
    0x28dd516: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28dd51b: lea    rdi,[rsp+0x28]
    0x28dd520: mov    rsi,rax
    0x28dd523: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28dd528: mov    rdi,r15
    0x28dd52b: call   1e1fa90 <GameCore::Player::Instance::EditEspionage()@plt>
    0x28dd530: mov    rbx,rax
    0x28dd533: lea    rdi,[rsp+0x78]
    0x28dd538: lea    rsi,[rsp+0x28]
    0x28dd53d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28dd542: add    r13d,0x1
    0x28dd546: mov    rdi,rbx
    0x28dd549: mov    rsi,r12
    0x28dd54c: mov    edx,r13d
    0x28dd54f: lea    rcx,[rsp+0x78]
    0x28dd554: call   1f85ef0 <GameCore::Player::Espionage::MoveSpyOffMap(GameCore::Unit::Instance*, int, GameCore::PlotCoord)@plt>
    0x28dd559: mov    r13,QWORD PTR [rsp+0x58]
    0x28dd55e: add    rbp,0x8
    0x28dd562: lea    rdi,[rsp+0x218]
    0x28dd56a: call   1efea90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::end()@plt>
    0x28dd56f: cmp    rbp,rax
    0x28dd572: jne    28dd493
    0x28dd578: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28dd57d: mov    rdi,rax
    0x28dd580: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x28dd585: lea    rdi,[rax+0xf18]
    0x28dd58c: mov    rsi,r13
    0x28dd58f: mov    rdx,r14
    0x28dd592: mov    ecx,DWORD PTR [rsp+0x50]
    0x28dd596: call   1ec3a90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x28dd59b: lea    rdi,[rsp+0x70]
    0x28dd5a0: mov    esi,0x9cc603a8
    0x28dd5a5: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28dd5aa: mov    rdi,QWORD PTR [rsp+0x70]
    0x28dd5af: mov    rsi,r14
    0x28dd5b2: mov    edx,DWORD PTR [rsp+0x14]
    0x28dd5b6: mov    ecx,DWORD PTR [rsp+0x50]
    0x28dd5ba: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x28dd5bf: lea    rdi,[rsp+0x60]
    0x28dd5c4: lea    rsi,[rsp+0x88]
    0x28dd5cc: call   1f2f780 <eastl::rbtree<GameCore::PlayerTypes, eastl::pair<GameCore::PlayerTypes const, bool>, eastl::less<GameCore::PlayerTypes>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::PlayerTypes const, bool> >, true, true>::begin()@plt>
    0x28dd5d1: lea    rbx,[rsp+0x28]
    0x28dd5d6: lea    r15,[rsp+0x60]
    0x28dd5db: mov    rdi,rbx
    0x28dd5de: mov    rsi,r15
    0x28dd5e1: call   1f63de0 <eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&>::rbtree_iterator(eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool>*, eastl::pair<GameCore::PlayerTypes const, bool>&> const&)@plt>
    0x28dd5e6: lea    r14,[rsp+0x88]
    0x28dd5ee: mov    rdi,r15
    0x28dd5f1: mov    rsi,r14
    0x28dd5f4: call   1f32df0 <eastl::rbtree<GameCore::PlayerTypes, eastl::pair<GameCore::PlayerTypes const, bool>, eastl::less<GameCore::PlayerTypes>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::PlayerTypes const, bool> >, true, true>::end()@plt>
    0x28dd5f9: mov    rdi,rbx
    0x28dd5fc: mov    rsi,r15
    0x28dd5ff: call   1ecc720 <bool eastl::operator!=<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&, eastl::pair<GameCore::PlayerTypes const, bool>*, eastl::pair<GameCore::PlayerTypes const, bool>&>(eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&> const&, eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool>*, eastl::pair<GameCore::PlayerTypes const, bool>&> const&)@plt>
    0x28dd604: test   al,al
    0x28dd606: je     28dd6a5
    0x28dd60c: mov    rdi,rbx
    0x28dd60f: call   1f507e0 <eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&>::operator->() const@plt>
    0x28dd614: cmp    BYTE PTR [rax+0x4],0x0
    0x28dd618: je     28dd682
    0x28dd61a: mov    rdi,rbx
    0x28dd61d: call   1f507e0 <eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&>::operator->() const@plt>
    0x28dd622: mov    ebp,DWORD PTR [rax]
    0x28dd624: cmp    ebp,0xffffffff
    0x28dd627: je     28dd682
    0x28dd629: mov    rdi,r13
    0x28dd62c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28dd631: cmp    ebp,eax
    0x28dd633: je     28dd682
    0x28dd635: mov    rdi,r13
    0x28dd638: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x28dd63d: mov    QWORD PTR [rsp],0x0
    0x28dd645: mov    edx,0x4396d725
    0x28dd64a: xor    ecx,ecx
    0x28dd64c: xor    r8d,r8d
    0x28dd64f: mov    r9d,0xffffffff
    0x28dd655: mov    rdi,rax
    0x28dd658: mov    esi,ebp
    0x28dd65a: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x28dd65f: test   al,al
    0x28dd661: je     28dd682
    0x28dd663: mov    rdi,r13
    0x28dd666: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x28dd66b: mov    edx,0x4396d725
    0x28dd670: xor    ecx,ecx
    0x28dd672: xor    r8d,r8d
    0x28dd675: xor    r9d,r9d
    0x28dd678: mov    rdi,rax
    0x28dd67b: mov    esi,ebp
    0x28dd67d: call   1fb8fe0 <GameCore::Player::Diplomacy::DeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)@plt>
    0x28dd682: xor    esi,esi
    0x28dd684: mov    rdi,rbx
    0x28dd687: call   1e2a0b0 <eastl::rbtree_iterator<eastl::pair<GameCore::PlayerTypes const, bool>, eastl::pair<GameCore::PlayerTypes const, bool> const*, eastl::pair<GameCore::PlayerTypes const, bool> const&>::operator++(int)@plt>
    0x28dd68c: jmp    28dd5ee
    0x28dd691: xor    eax,eax
    0x28dd693: add    rsp,0x4a8
    0x28dd69a: pop    rbx
    0x28dd69b: pop    r12
    0x28dd69d: pop    r13
    0x28dd69f: pop    r14
    0x28dd6a1: pop    r15
    0x28dd6a3: pop    rbp
    0x28dd6a4: ret
    0x28dd6a5: lea    rdi,[rsp+0x218]
    0x28dd6ad: call   1e54640 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::~Vector()@plt>
    0x28dd6b2: lea    rdi,[rsp+0x130]
    0x28dd6ba: call   1e54640 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::~Vector()@plt>
    0x28dd6bf: lea    rdi,[rsp+0x300]
    0x28dd6c7: call   28df910 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::~Vector()>
    0x28dd6cc: lea    rdi,[rsp+0x88]
    0x28dd6d4: call   1f272e0 <eastl::rbtree<GameCore::PlayerTypes, eastl::pair<GameCore::PlayerTypes const, bool>, eastl::less<GameCore::PlayerTypes>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::PlayerTypes const, bool> >, true, true>::~rbtree()@plt>
    0x28dd6d9: lea    rdi,[rsp+0xb8]
    0x28dd6e1: call   1efc580 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::~Vector()@plt>
    0x28dd6e6: mov    al,0x1
    0x28dd6e8: jmp    28dd693
    0x28dd6ea: jmp    28dd78c
    0x28dd6ef: jmp    28dd78c
    0x28dd6f4: mov    rbx,rax
    0x28dd6f7: jmp    28dd79c
    0x28dd6fc: mov    rbx,rax
    0x28dd6ff: jmp    28dd7a9
    0x28dd704: mov    rbx,rax
    0x28dd707: lea    rdi,[rsp+0x100]
    0x28dd70f: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x28dd714: jmp    28dd7b6
    0x28dd719: mov    rbx,rax
    0x28dd71c: jmp    28dd7c3
    0x28dd721: jmp    28dd77b
    0x28dd723: jmp    28dd78c
    0x28dd725: jmp    28dd78c
    0x28dd727: jmp    28dd78c
    0x28dd729: jmp    28dd77b
    0x28dd72b: jmp    28dd78c
    0x28dd72d: jmp    28dd78c
    0x28dd72f: jmp    28dd78c
    0x28dd731: jmp    28dd77b
    0x28dd733: jmp    28dd78c
    0x28dd735: jmp    28dd78c
    0x28dd737: jmp    28dd77b
    0x28dd739: jmp    28dd78c
    0x28dd73b: jmp    28dd78c
    0x28dd73d: jmp    28dd78c
    0x28dd73f: jmp    28dd78c
    0x28dd741: jmp    28dd78c
    0x28dd743: jmp    28dd78c
    0x28dd745: jmp    28dd78c
    0x28dd747: jmp    28dd78c
    0x28dd749: jmp    28dd78c
    0x28dd74b: jmp    28dd78c
    0x28dd74d: jmp    28dd78c
    0x28dd74f: jmp    28dd78c
    0x28dd751: jmp    28dd78c
    0x28dd753: jmp    28dd77b
    0x28dd755: jmp    28dd78c
    0x28dd757: jmp    28dd78c
    0x28dd759: jmp    28dd78c
    0x28dd75b: jmp    28dd78c
    0x28dd75d: jmp    28dd78c
    0x28dd75f: jmp    28dd78c
    0x28dd761: jmp    28dd78c
    0x28dd763: jmp    28dd77b
    0x28dd765: jmp    28dd78c
    0x28dd767: jmp    28dd78c
    0x28dd769: jmp    28dd78c
    0x28dd76b: jmp    28dd78c
    0x28dd76d: jmp    28dd78c
    0x28dd76f: jmp    28dd78c
    0x28dd771: jmp    28dd78c
    0x28dd773: jmp    28dd78c
    0x28dd775: jmp    28dd78c
    0x28dd777: jmp    28dd78c
    0x28dd779: jmp    28dd78c
    0x28dd77b: mov    rbx,rax
    0x28dd77e: lea    rdi,[rsp+0x28]
    0x28dd783: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28dd788: jmp    28dd78f
    0x28dd78a: jmp    28dd78c
    0x28dd78c: mov    rbx,rax
    0x28dd78f: lea    rdi,[rsp+0x218]
    0x28dd797: call   1e54640 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::~Vector()@plt>
    0x28dd79c: lea    rdi,[rsp+0x130]
    0x28dd7a4: call   1e54640 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 24u, 51u, 0u> >::~Vector()@plt>
    0x28dd7a9: lea    rdi,[rsp+0x300]
    0x28dd7b1: call   28df910 <Types::Vector<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, Types::LinearAlloc::DefaultInline<GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::cityPopulation, 24u, 51u, 0u> >::~Vector()>
    0x28dd7b6: lea    rdi,[rsp+0x88]
    0x28dd7be: call   1f272e0 <eastl::rbtree<GameCore::PlayerTypes, eastl::pair<GameCore::PlayerTypes const, bool>, eastl::less<GameCore::PlayerTypes>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::PlayerTypes const, bool> >, true, true>::~rbtree()@plt>
    0x28dd7c3: lea    rdi,[rsp+0xb8]
    0x28dd7cb: call   1efc580 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::~Vector()@plt>
    0x28dd7d0: mov    rdi,rbx
    0x28dd7d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28dc990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>
// XP2 pending 0x2247750
c6::ranged_operations::PromotionClasses::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247750: xorps  xmm0,xmm0
    0x2247753: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247757: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224775b: movups XMMWORD PTR [rdi],xmm0
    0x224775e: ret
    */
    throw "TODO: reconstruct 0x2247750";
}
// XP2 pending 0x2247970
c6::ranged_operations::PromotionClasses::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247970: push   rbx
    0x2247971: mov    rbx,rdi
    0x2247974: call   1e1b740 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::clear()@plt>
    0x2247979: lea    rdi,[rbx+0x18]
    0x224797d: call   1ecc6d0 <std::__1::__vector_base<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::~__vector_base()@plt>
    0x2247982: mov    rdi,rbx
    0x2247985: pop    rbx
    0x2247986: jmp    1ecc6d0 <std::__1::__vector_base<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247970";
}
// XP2 pending 0x22a62c0
void c6::ranged_operations::PromotionClasses::clear() {
    /* XP2 assembly
    0x22a62c0: push   r15
    0x22a62c2: push   r14
    0x22a62c4: push   rbx
    0x22a62c5: mov    r14,rdi
    0x22a62c8: mov    rbx,QWORD PTR [r14]
    0x22a62cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a62cf: cmp    rbx,r15
    0x22a62d2: je     22a62f7
    0x22a62d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a62e0: mov    rdi,QWORD PTR [rbx]
    0x22a62e3: test   rdi,rdi
    0x22a62e6: je     22a62ee
    0x22a62e8: mov    rax,QWORD PTR [rdi]
    0x22a62eb: call   QWORD PTR [rax+0x8]
    0x22a62ee: add    rbx,0x8
    0x22a62f2: cmp    r15,rbx
    0x22a62f5: jne    22a62e0
    0x22a62f7: mov    rax,QWORD PTR [r14]
    0x22a62fa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a62fe: mov    QWORD PTR [r14+0x8],rax
    0x22a6302: mov    QWORD PTR [r14+0x20],rcx
    0x22a6306: pop    rbx
    0x22a6307: pop    r14
    0x22a6309: pop    r15
    0x22a630b: ret
    */
    throw "TODO: reconstruct 0x22a62c0";
}
// XP2 pending 0x2315710
void c6::ranged_operations::PromotionClasses::reserve(uint32_t count) {
    /* XP2 assembly
    0x2315710: push   r14
    0x2315712: push   rbx
    0x2315713: push   rax
    0x2315714: mov    rbx,rdi
    0x2315717: mov    r14d,esi
    0x231571a: mov    rsi,r14
    0x231571d: call   1f30690 <std::__1::vector<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::reserve(unsigned long)@plt>
    0x2315722: add    rbx,0x18
    0x2315726: mov    rdi,rbx
    0x2315729: mov    rsi,r14
    0x231572c: add    rsp,0x8
    0x2315730: pop    rbx
    0x2315731: pop    r14
    0x2315733: jmp    1f30690 <std::__1::vector<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2315710";
}
// XP2 pending 0x2315750
void c6::ranged_operations::PromotionClasses::push_back(GameCore::Definition::UnitPromotionClass * value) {
    /* XP2 assembly
    0x2315750: push   r14
    0x2315752: push   rbx
    0x2315753: push   rax
    0x2315754: mov    rbx,rdi
    0x2315757: mov    QWORD PTR [rsp],rsi
    0x231575b: test   rsi,rsi
    0x231575e: je     23157a8
    0x2315760: mov    rax,QWORD PTR [rbx+0x8]
    0x2315764: cmp    rax,QWORD PTR [rbx+0x10]
    0x2315768: jae    2315778
    0x231576a: mov    rcx,QWORD PTR [rsp]
    0x231576e: mov    QWORD PTR [rax],rcx
    0x2315771: add    QWORD PTR [rbx+0x8],0x8
    0x2315776: jmp    2315783
    0x2315778: mov    rsi,rsp
    0x231577b: mov    rdi,rbx
    0x231577e: call   1f58fd0 <void std::__1::vector<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotionClass*&>(GameCore::Definition::UnitPromotionClass*&)@plt>
    0x2315783: mov    rdi,QWORD PTR [rbx+0x18]
    0x2315787: mov    rsi,QWORD PTR [rbx+0x20]
    0x231578b: lea    rbx,[rbx+0x18]
    0x231578f: mov    r14,rsp
    0x2315792: mov    rdx,r14
    0x2315795: call   1f6e160 <std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass**>, GameCore::Definition::UnitPromotionClass*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::push_back(GameCore::Definition::UnitPromotionClass*)::{lambda(GameCore::Definition::UnitPromotionClass const*, GameCore::Definition::UnitPromotionClass const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass**>, std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass**>, GameCore::Definition::UnitPromotionClass* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::push_back(GameCore::Definition::UnitPromotionClass*)::{lambda(GameCore::Definition::UnitPromotionClass const*, GameCore::Definition::UnitPromotionClass const*)#1})@plt>
    0x231579a: mov    rdi,rbx
    0x231579d: mov    rsi,rax
    0x23157a0: mov    rdx,r14
    0x23157a3: call   1e48a20 <std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass**> std::__1::vector<GameCore::Definition::UnitPromotionClass*, std::__1::allocator<GameCore::Definition::UnitPromotionClass*> >::emplace<GameCore::Definition::UnitPromotionClass*&>(std::__1::__wrap_iter<GameCore::Definition::UnitPromotionClass* const*>, GameCore::Definition::UnitPromotionClass*&)@plt>
    0x23157a8: add    rsp,0x8
    0x23157ac: pop    rbx
    0x23157ad: pop    r14
    0x23157af: ret
    */
    throw "TODO: reconstruct 0x2315750";
}
// XP2 pending 0x231f100
c6::ranged_operations::PromotionClasses::iterator c6::ranged_operations::PromotionClasses::begin() {
    /* XP2 assembly
    0x231f100: mov    rax,QWORD PTR [rdi]
    0x231f103: ret
    */
    throw "TODO: reconstruct 0x231f100";
}
// XP2 pending 0x20e31e0
c6::ranged_operations::PromotionClasses::const_iterator c6::ranged_operations::PromotionClasses::begin() const {
    /* XP2 assembly
    0x20e31e0: mov    rax,QWORD PTR [rdi]
    0x20e31e3: ret
    */
    throw "TODO: reconstruct 0x20e31e0";
}
// XP2 pending 0x231f110
c6::ranged_operations::PromotionClasses::iterator c6::ranged_operations::PromotionClasses::end() {
    /* XP2 assembly
    0x231f110: mov    rax,QWORD PTR [rdi+0x8]
    0x231f114: ret
    */
    throw "TODO: reconstruct 0x231f110";
}
// XP2 pending 0x20e31f0
c6::ranged_operations::PromotionClasses::const_iterator c6::ranged_operations::PromotionClasses::end() const {
    /* XP2 assembly
    0x20e31f0: mov    rax,QWORD PTR [rdi+0x8]
    0x20e31f4: ret
    */
    throw "TODO: reconstruct 0x20e31f0";
}
// XP2 pending 0x21107d0
const GameCore::Definition::UnitPromotionClass * c6::ranged_operations::PromotionClasses::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x21107d0: push   rbp
    0x21107d1: push   r15
    0x21107d3: push   r14
    0x21107d5: push   rbx
    0x21107d6: push   rax
    0x21107d7: mov    r15d,esi
    0x21107da: mov    rbx,QWORD PTR [rdi]
    0x21107dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x21107e1: xor    r14d,r14d
    0x21107e4: cmp    rbx,rbp
    0x21107e7: je     211080b
    0x21107e9: nop    DWORD PTR [rax+0x0]
    0x21107f0: mov    rdi,QWORD PTR [rbx]
    0x21107f3: call   1f5c3c0 <GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const@plt>
    0x21107f8: cmp    eax,r15d
    0x21107fb: je     2110808
    0x21107fd: add    rbx,0x8
    0x2110801: cmp    rbp,rbx
    0x2110804: jne    21107f0
    0x2110806: jmp    211080b
    0x2110808: mov    r14,QWORD PTR [rbx]
    0x211080b: mov    rax,r14
    0x211080e: add    rsp,0x8
    0x2110812: pop    rbx
    0x2110813: pop    r14
    0x2110815: pop    r15
    0x2110817: pop    rbp
    0x2110818: ret
    */
    throw "TODO: reconstruct 0x21107d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::AirAttack
// XP2 pending 0x2d95630
c6::ranged_operations::AirAttack::~AirAttack() {
    /* XP2 assembly
    0x2d95630: push   rbx
    0x2d95631: mov    rbx,rdi
    0x2d95634: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d95639: mov    rdi,rbx
    0x2d9563c: pop    rbx
    0x2d9563d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d95630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RangeAttack
// XP2 pending 0x2da77e0
c6::ranged_operations::RangeAttack::~RangeAttack() {
    /* XP2 assembly
    0x2da77e0: push   rbx
    0x2da77e1: mov    rbx,rdi
    0x2da77e4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da77e9: mov    rdi,rbx
    0x2da77ec: pop    rbx
    0x2da77ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da77e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassCombatUnit
// XP2 pending 0x2432c60
c6::ranged_operations::AdjustUnitBypassCombatUnit::~AdjustUnitBypassCombatUnit() {
    /* XP2 assembly
    0x2432c60: push   rbx
    0x2432c61: mov    rbx,rdi
    0x2432c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432c69: mov    rdi,rbx
    0x2432c6c: pop    rbx
    0x2432c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432c60";
}
// XP2 pending 0x24b2160
c6::ranged_operations::AdjustUnitBypassCombatUnit::AdjustUnitBypassCombatUnit() {
    /* XP2 assembly
    0x24b2160: push   rbx
    0x24b2161: mov    rbx,rdi
    0x24b2164: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b2169: mov    rax,QWORD PTR [rip+0x165b9a8]        # 3b0db18 <vtable for GameEffects::Effects::AdjustUnitBypassCombatUnit+0xcbbc0>
    0x24b2170: add    rax,0x10
    0x24b2174: mov    QWORD PTR [rbx],rax
    0x24b2177: pop    rbx
    0x24b2178: ret
    */
    throw "TODO: reconstruct 0x24b2160";
}
// XP2 pending 0x2355950
const char * c6::ranged_operations::AdjustUnitBypassCombatUnit::GetTypeName() {
    /* XP2 assembly
    0x2355950: lea    rax,[rip+0xb43142]        # 2e98a99 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3369>
    0x2355957: ret
    */
    throw "TODO: reconstruct 0x2355950";
}
// XP2 pending 0x2355960
void c6::ranged_operations::AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355960: ret
    */
    throw "TODO: reconstruct 0x2355960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFightWhileEmbarked
// XP2 pending 0x2438590
c6::ranged_operations::AdjustUnitFightWhileEmbarked::~AdjustUnitFightWhileEmbarked() {
    /* XP2 assembly
    0x2438590: push   rbx
    0x2438591: mov    rbx,rdi
    0x2438594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438599: mov    rdi,rbx
    0x243859c: pop    rbx
    0x243859d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438590";
}
// XP2 pending 0x2612de0
c6::ranged_operations::AdjustUnitFightWhileEmbarked::AdjustUnitFightWhileEmbarked() {
    /* XP2 assembly
    0x2612de0: push   rbx
    0x2612de1: mov    rbx,rdi
    0x2612de4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2612de9: mov    rax,QWORD PTR [rip+0x150a720]        # 3b1d510 <vtable for GameEffects::Effects::AdjustUnitFightWhileEmbarked+0xbff88>
    0x2612df0: add    rax,0x10
    0x2612df4: mov    QWORD PTR [rbx],rax
    0x2612df7: pop    rbx
    0x2612df8: ret
    */
    throw "TODO: reconstruct 0x2612de0";
}
// XP2 pending 0x23d7e50
const char * c6::ranged_operations::AdjustUnitFightWhileEmbarked::GetTypeName() {
    /* XP2 assembly
    0x23d7e50: lea    rax,[rip+0xacbe98]        # 2ea3cef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5bf>
    0x23d7e57: ret
    */
    throw "TODO: reconstruct 0x23d7e50";
}
// XP2 pending 0x23d7e60
void c6::ranged_operations::AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7e60: ret
    */
    throw "TODO: reconstruct 0x23d7e60";
}
#endif // XP2 scaffold
