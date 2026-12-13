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
    if (type < hashes.size()) return &hashes[type];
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
            if (d.site.defensible && d.walls && free_cities) {
                const auto* city = free_cities->GetFreeCityAt(d.walls->city.identity.location);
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
    if (game_stats) game_stats->OnCombatOccuredBeforeSignal(r);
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
    throw "TODO: reconstruct 0x28c9780";
}
// XP2 pending 0x28cca90
bool c6::ranged_operations::World::RangedAttackInto(GameCore::District::Instance * pkDistrict, int iX, int iY) {
    throw "TODO: reconstruct 0x28cca90";
}
// XP2 pending 0x28ccac0
bool c6::ranged_operations::World::RangedAttackInto(GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x28ccac0";
}
// XP2 pending 0x28cd070
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, int iX, int iY) {
    throw "TODO: reconstruct 0x28cd070";
}
// XP2 pending 0x28cd0a0
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x28cd0a0";
}
// XP2 pending 0x28cd0e0
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, int iX, int iY) {
    throw "TODO: reconstruct 0x28cd0e0";
}
// XP2 pending 0x28cd110
bool c6::ranged_operations::World::TestRangedAttackInto(const GameCore::District::Instance * pkDistrict, const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x28cd110";
}
// XP2 pending 0x28ce400
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkAttacker, const GameCore::PlotCoord & kLocation, GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x28ce400";
}
// XP2 pending 0x28ce960
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkUnit, int iX, int iY, GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x28ce960";
}
// XP2 pending 0x28ce990
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x28ce990";
}
// XP2 pending 0x28ce4f0
bool c6::ranged_operations::World::WMDStrikeInto(GameCore::District::Instance * pkDistrict, const GameCore::PlotCoord & kSourceLocation, const GameCore::PlotCoord & kTargetLocation, GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x28ce4f0";
}
// XP2 pending 0x28ce5f0
GameCore::Unit::Instance * c6::ranged_operations::World::GetBestAntiAir(const GameCore::PlotCoord & kLocation, const GameCore::Unit::Instance * pkDefender, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, const GameCore::District::Instance * pkAttacker, uint uiOptions) {
    throw "TODO: reconstruct 0x28ce5f0";
}
// XP2 pending 0x28cedf0
bool c6::ranged_operations::World::HasReligiousDefender(const GameCore::Map::ComponentIDFixedVector & kPlotUnits, GameCore::PlayerTypes eDefendingPlayer, GameCore::PlayerTypes eAttackingPlayer, uint uiOptions) {
    throw "TODO: reconstruct 0x28cedf0";
}
// XP2 pending 0x28cf0e0
GameCore::District::Instance * c6::ranged_operations::World::GetDefensibleDistrict(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x28cf0e0";
}
// XP2 pending 0x28cea90
bool c6::ranged_operations::World::IsEnemyAt(const GameCore::Unit::Instance * pkUnit, int iX, int iY) {
    throw "TODO: reconstruct 0x28cea90";
}
// XP2 pending 0x28ceac0
bool c6::ranged_operations::World::IsEnemyAt(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x28ceac0";
}
// XP2 pending 0x28cf370
bool c6::ranged_operations::World::GenerateICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    throw "TODO: reconstruct 0x28cf370";
}
// XP2 pending 0x28d4a40
bool c6::ranged_operations::World::GenerateUnitICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    throw "TODO: reconstruct 0x28d4a40";
}
// XP2 pending 0x28d4d70
bool c6::ranged_operations::World::GenerateCityICBMCombatResults(GameCore::Combat::Results * pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    throw "TODO: reconstruct 0x28d4d70";
}
// XP2 pending 0x28d5660
void c6::ranged_operations::World::ResolveICBMCombat(const GameCore::Combat::Results & kResults, uint uiParentEventID) {
    throw "TODO: reconstruct 0x28d5660";
}
// XP2 pending 0x28dd7e0
void c6::ranged_operations::World::ResolveUnitICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID) {
    throw "TODO: reconstruct 0x28dd7e0";
}
// XP2 pending 0x28dd980
void c6::ranged_operations::World::ResolveDistrictICBMCombat(const GameCore::Combat::Results & kResults, uint uiPArentEventID) {
    throw "TODO: reconstruct 0x28dd980";
}
// XP2 pending 0x28dc990
bool c6::ranged_operations::World::DetonateWMD(GameCore::PlayerTypes eAttackingPlayer, GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x28dc990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>
// XP2 pending 0x2247750
c6::ranged_operations::PromotionClasses::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247750";
}
// XP2 pending 0x2247970
c6::ranged_operations::PromotionClasses::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247970";
}
// XP2 pending 0x22a62c0
void c6::ranged_operations::PromotionClasses::clear() {
    throw "TODO: reconstruct 0x22a62c0";
}
// XP2 pending 0x2315710
void c6::ranged_operations::PromotionClasses::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x2315710";
}
// XP2 pending 0x2315750
void c6::ranged_operations::PromotionClasses::push_back(GameCore::Definition::UnitPromotionClass * value) {
    throw "TODO: reconstruct 0x2315750";
}
// XP2 pending 0x231f100
c6::ranged_operations::PromotionClasses::iterator c6::ranged_operations::PromotionClasses::begin() {
    throw "TODO: reconstruct 0x231f100";
}
// XP2 pending 0x20e31e0
c6::ranged_operations::PromotionClasses::const_iterator c6::ranged_operations::PromotionClasses::begin() const {
    throw "TODO: reconstruct 0x20e31e0";
}
// XP2 pending 0x231f110
c6::ranged_operations::PromotionClasses::iterator c6::ranged_operations::PromotionClasses::end() {
    throw "TODO: reconstruct 0x231f110";
}
// XP2 pending 0x20e31f0
c6::ranged_operations::PromotionClasses::const_iterator c6::ranged_operations::PromotionClasses::end() const {
    throw "TODO: reconstruct 0x20e31f0";
}
// XP2 pending 0x20e9c30
const GameCore::Definition::UnitPromotionClass * c6::ranged_operations::PromotionClasses::At(uint32_t index) const {
    throw "TODO: reconstruct 0x20e9c30";
}
// XP2 pending 0x21107d0
const GameCore::Definition::UnitPromotionClass * c6::ranged_operations::PromotionClasses::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x21107d0";
}
// XP2 pending 0x20a2f70
uint32_t c6::ranged_operations::PromotionClasses::size() const {
    throw "TODO: reconstruct 0x20a2f70";
}
// XP2 pending 0x20a2f60
uint32_t c6::ranged_operations::PromotionClasses::GetCount() const {
    throw "TODO: reconstruct 0x20a2f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::AirAttack
// XP2 pending 0x2d95630
c6::ranged_operations::AirAttack::~AirAttack() {
    throw "TODO: reconstruct 0x2d95630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RangeAttack
// XP2 pending 0x2da77e0
c6::ranged_operations::RangeAttack::~RangeAttack() {
    throw "TODO: reconstruct 0x2da77e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassCombatUnit
// XP2 pending 0x2432c60
c6::ranged_operations::AdjustUnitBypassCombatUnit::~AdjustUnitBypassCombatUnit() {
    throw "TODO: reconstruct 0x2432c60";
}
// XP2 pending 0x24b2160
c6::ranged_operations::AdjustUnitBypassCombatUnit::AdjustUnitBypassCombatUnit() {
    throw "TODO: reconstruct 0x24b2160";
}
// XP2 pending 0x2355950
const char * c6::ranged_operations::AdjustUnitBypassCombatUnit::GetTypeName() {
    throw "TODO: reconstruct 0x2355950";
}
// XP2 pending 0x2355960
void c6::ranged_operations::AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFightWhileEmbarked
// XP2 pending 0x2438590
c6::ranged_operations::AdjustUnitFightWhileEmbarked::~AdjustUnitFightWhileEmbarked() {
    throw "TODO: reconstruct 0x2438590";
}
// XP2 pending 0x2612de0
c6::ranged_operations::AdjustUnitFightWhileEmbarked::AdjustUnitFightWhileEmbarked() {
    throw "TODO: reconstruct 0x2612de0";
}
// XP2 pending 0x23d7e50
const char * c6::ranged_operations::AdjustUnitFightWhileEmbarked::GetTypeName() {
    throw "TODO: reconstruct 0x23d7e50";
}
// XP2 pending 0x23d7e60
void c6::ranged_operations::AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7e60";
}
#endif // XP2 scaffold
