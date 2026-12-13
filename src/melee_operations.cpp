#include "c6/melee_operations.hpp"
#include "c6/diplomacy.hpp"
#include "c6/espionage.hpp"
#include "c6/visibility.hpp"

#include <stdexcept>

namespace c6::melee_operations {

// Linux XP2 RVA 0x2be0120
bool IsBetterReligiousDefenderThan(const Unit* candidate, const Unit* current, const Unit* attacker) {
    if (candidate && attacker && candidate->religion == attacker->religion) return false;
    if (!current) return true;
    return candidate && attacker &&
        Id(Hash(candidate->religious_strength) << 8) > Id(Hash(current->religious_strength) << 8);
}

// Linux XP2 RVA 0x28cf0a0
bool IsEnemyDefensibleDistrict(const movement::Placement& rules, PlotCoord target, Id player) {
    if (!target.IsValid() || player == -1) return false;
    const auto* site = rules.GetEnemyDistrict(target, player);
    return site && site->defensible;
}

// The player argument is unused. XP2 walks all map layers in index order.
// Linux XP2 RVA 0x28ceba0
Hash GetDefenderCount(const movement::Placement& rules, PlotCoord target, Id, bool religious,
                      std::span<const Id> layers) {
    if (!target.IsValid()) return 0;
    Hash count = 0;
    for (const auto layer : layers) {
        for (const auto* unit : rules.occupants(target, layer)) {
            if (unit && !rules.delayed_death(*unit) &&
                (fortify::IsCombat(*unit) || (religious && unit->religious_strength > 0))) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28dfc30
void Conquest::KillCaptureGarrisonUnits(const World& world, District& d, Actor& a,
                                        std::optional<WorkerCityID> city, Id layer) const {
    const auto owner = d.site.owner;
    auto& grants = world.sight.units;
    const auto occupants = grants.occupants.GetUnits(d.location, layer);
    // Each capture can remove and replace entries in the live layer.
    const std::vector<initialization::Occupant> ids(occupants.begin(), occupants.end());
    for (auto it = ids.rbegin(); it != ids.rend(); ++it) {
        const auto player = grants.players.find(it->owner);
        if (player == grants.players.end()) continue;
        auto* victim = player->second.FindByID(it->id);
        if (!victim || victim->owner != owner) continue;
        auto& other = world.actor(player->second.movement.units.at(victim->id));
        if (!try_capture) throw std::logic_error("missing garrison capture service");
        if (try_capture(other, a, victim->operations.location, city)) continue;
        world.health.Kill(victim->health, true, -1);
        if (death_notice) death_notice(other, a, victim->operations.location);
        const auto& unit = other.orders.unit;
        if (unit.religious_strength > 0)
            a.orders.moves->captures.impact(-1, unit.religion, d.location, a.orders.unit.owner, true);
    }
}

// Linux XP2 RVA 0x28df930
void Conquest::KillCaptureGarrisonUnits(const World& world, District& d, Actor& a,
                                        std::optional<WorkerCityID> city) const {
    for (const Id layer : {0, 3, 1}) KillCaptureGarrisonUnits(world, d, a, city, layer);
}

// Linux XP2 RVA 0x28df980
void Conquest::RemoveDefensiveBuildings(City& city, const District& d) const {
    if (!d.capture_removes_defenses) return;
    for (Id i = 0; i < Id(buildings.size()); ++i) {
        if (city.buildings.HasBuilding(i) && buildings[i].outer_hp > 0)
            city.buildings.RemoveBuilding(i, [&](Id id) { if (remove_building) remove_building(city, id); });
    }
}

// Linux XP2 RVA 0x28dfaa0
void Conquest::DestroyBuildingsOnCapture(City& city, const District& d) const {
    if (!d.capture_removes_buildings) return;
    const auto plot = transfers.cities.grants.game.map->GetPlotIndex(d.location);
    std::vector<Id> local;
    for (Id i = 0; i < Id(buildings.size()); ++i)
        if (city.buildings.GetBuildingLocation(i) == Id(plot)) local.push_back(i);
    for (const auto i : local) {
        const auto& def = buildings[i];
        if (def.capital)
            city.buildings.RemoveBuilding(i, [&](Id id) { if (remove_building) remove_building(city, id); });
        else if (!def.wonder && def.pillage)
            city.buildings.SetPillaged(i, true, false, -1, city.queue, def.cost);
    }
}

// Partial, ordinary transfers. The caller supplies the formation upgrade,
// district pillage and any non-human disposition. No strategy runs here.
// Linux XP2 RVA 0x28d8380
void Conquest::Capture(const World& world, District& d, Actor& a) const {
    auto& game = transfers.cities.grants.game;
    const auto index = game.map->GetPlotIndex(d.location);
    const auto key = transfers.cities.plots.at(index).purchased;
    auto* city = key ? transfers.Find(*key) : nullptr;
    if (!city || city->key.owner != d.site.owner) throw std::logic_error("missing captured district city");
    const auto owner = a.orders.unit.owner;
    const bool center = d.damage.city_center;
    KillCaptureGarrisonUnits(world, d, a, center ? key : std::nullopt);
    RemoveDefensiveBuildings(*city, d);
    DestroyBuildingsOnCapture(*city, d);
    if (!center) {
        if (d.site.defensible) {
            if (!pillage) throw std::logic_error("missing district pillage service");
            pillage(d);
        }
        return;
    }
    const auto from = city->key.owner;
    if (districts) {
        for (auto* other : districts(*city)) {
            if (other && other != &d && !other->damage.pillaged && other->damage.garrison_max > 0)
                KillCaptureGarrisonUnits(world, *other, a, key);
        }
    }
    const bool occupied = transfers.IsOccupied(*city, true);
    const auto previous = city_transfer::GetOwnerBeforeOccupation(*city);
    const auto original = city_transfer::GetOriginalOwner(*city);
    const auto& player = game.processor.players.at(owner);
    if (!player.major) {
        transfers.DestroyCity(city, false);
        return;
    }
    if (before_transfer) before_transfer(owner, *city, a);
    city = transfers.Transfer(*city, owner, city_transfer::combat);
    if (!city) return;
    if (after_transfer) after_transfer(from, *city);
    if (upgrade_formation) upgrade_formation(a);
    city_transfer::SetOwnerBeforeOccupation(*city, previous);
    const Id choices = keep_all ? 1 : 2 + (original != owner) - (previous == owner) + transfers.CanRaze(*city, owner);
    std::optional<Id> directive;
    if (!player.human || choices >= 2) {
        transfers.state(*city).activation.SetJustConqueredFrom(from);
        if (player.human) {
            if (transfers.effects.notify) transfers.effects.notify(owner, 0xdac0133b, *city);
        } else if (disposition) directive = disposition(*city);
    } else if (keep_all) {
        transfers.diplomacy.at(owner).SetOccupyingOriginalCity(previous, true);
        transfers.Signal(city_transfer::Step::occupied, *city, previous);
    }
    if (!occupied) city_transfer::SetOwnerBeforeOccupation(*city, from);
    else if (previous == owner) transfers.SetOccupied(*city, false);
    transfers.CheckIfOccupyingCities(owner, previous);
    if (directive) {
        CityCommandContext context{transfers, *city};
        CityCommandManager commands{game.processor, nullptr, transfers.paused, &context};
        city_transfer::Destroy destroy{transfers, commands.handlers.GetHandlerIDFromHash(CityCommand::destroy)};
        city_transfer::Destroy::Request request;
        if (destroy.MakeRequest(*directive, request)) {
            CityCommand command{request.type};
            command.parameters = *directive;
            if (commands.CanStart(command)) commands.Start(command);
        }
    }
}

// Partial, unit combat and district melee. Declaration values and diplomacy modifiers
// are resolved in each direction, with different bases for the two players.
// Linux XP2 RVA 0x28d5eb0
void War::ApplyWarWeariness(const Results& r, const movement::Placement& rules) const {
    using ranged_operations::Type;
    const bool district = r.GetVersusType() == 0xc2f3d823 && r.type == Type::melee;
    if (!district && (r.GetVersusType() != 0x58e7998b ||
        (r.type != Type::melee && r.type != Type::ranged && r.type != Type::bombard))) return;
    const auto& a = r.attacker->maintenance.unit.health;
    const auto* d = district ? nullptr : &r.defender->maintenance.unit.health;
    const Id opponent = d ? d->owner : r.district_owner;
    if (a.owner == -1 || opponent == -1 || !a.major || !(d ? d->major : r.district_major)) return;
    const auto attacker = weariness(a.owner, opponent);
    const auto defender = weariness(opponent, a.owner);
    const auto apply = [&](const combat::MeleeUnit* unit, Id other, const auto& side, Id enemy, Id base) {
        const auto owner = unit ? rules.plot(r.location).owner : -1;
        const bool domestic = unit && (owner == unit->owner ||
            (owner != -1 && rules.relations.IsAllied(unit->owner, owner)));
        const Hash points = (domestic ? 1u : 2u) + (unit && unit->IsDead() ? 3u : 0u);
        const Id modifier = Id(Hash(side.overall_percent) + Hash(enemy) +
                               (domestic ? Hash(side.domestic_percent) : 0u));
        if (modifier <= -100) return;
        const Id amount = Id(Hash(base) * points * (100u + Hash(modifier)));
        if (amount >= 100) side.diplomacy.ChangeWarWearinessFrom(other, amount / 100);
    };
    const Id premium = Id(Hash(era_warmonger_points) * Hash(attacker.declaration_points)) / 100;
    apply(&a, opponent, attacker, defender.enemy_percent, Id(16u + Hash(premium)));
    apply(d, a.owner, defender, attacker.enemy_percent, Id(16u - Hash(defender.declaration_points)));
}

} // namespace c6::melee_operations

namespace c6::ranged_operations {

// Linux XP2 RVA 0x213ceb0
bool Actor::IsCannotAttack() const {
    return cannot_attack;
}

// Linux XP2 RVA 0x2182390
bool Actor::CanAttack() const {
    return (fortify::IsCombat(orders.unit) || orders.unit.religious_strength > 0) && !IsCannotAttack();
}

// Linux XP2 RVA 0x28e09a0
bool Actor::IsSuicide() const {
    return false;
}

// Linux XP2 RVA 0x28e11c0
Id Actor::GetPostCombatHeal() const {
    return post_combat_heal;
}

// Linux XP2 RVA 0x28e32b0
Hash Results::GetVersusType() const {
    if (attacker) {
        if (district) return 0xc2f3d823;
        return defender ? 0x58e7998b : 0xadac056f;
    }
    if (!attacking_district) return 0xc6867715;
    if (district) return 0xc24a4f19;
    return defender ? 0x068286ea : 0xad159255;
}

// Linux XP2 RVA 0x28e09b0
bool Results::GetAttackerAdvances() const {
    return advances;
}

void World::BindMoveTo(ops::MoveServices& moves) const {
    moves.test_target_attack = [this](const ops::Manager& m, const Map::Plot& p) {
        return TestAttackInto(actor(m.unit), &p);
    };
    moves.test_attack = [this](const ops::Manager& m, PlotCoord p) {
        return TestAttackInto(actor(m.unit), p);
    };
    moves.attack = [this](ops::Manager& m, PlotCoord p, bool& teleported) {
        AttackInto(actor(m.unit), p, &teleported);
    };
}

// Linux XP2 RVA 0x28ceef0
const Unit* World::GetBestReligiousDefender(const movement::Placement& rules, movement::Occupants units,
                                           Id owner, Id player, const Unit* a, Hash flags) const {
    const auto* view = player != -1 && rules.players.at(player).visibility
        ? &sight.visibility.GetVisibility(player) : nullptr;
    const Unit* best = nullptr;
    for (const auto* other : units) {
        if (!other || rules.delayed_death(*other) || other->owner == player ||
            (owner != -1 && other->owner != owner) || (!(flags & 8) && !fortify::IsCombat(*other)) ||
            (view && !view->IsVisible(&actor(*other).maintenance.unit)) ||
            ((flags & 4) && (!other->CanMove() || other->IsCargo()))) continue;
        if (melee_operations::IsBetterReligiousDefenderThan(other, best, a)) best = other;
    }
    return best;
}

// Linux XP2 RVA 0x28c9d30
const Unit* World::GetBestReligiousDefender(const movement::Placement& rules, PlotCoord p,
                                           Id owner, Id player, const Unit* a, Hash flags) const {
    return GetBestReligiousDefender(rules, rules.occupants(p, a ? a->layer : 3), owner, player, a, flags);
}

const Unit* World::melee_defender(const Actor& a, PlotCoord target) const {
    const auto& unit = a.orders.unit;
    const Hash flags = CanAttackDomain(unit, 1) ? 9 : 0x19;
    return placement(a).GetBestDefender(target, -1, unit.owner, &unit, flags);
}

// Linux XP2 RVA 0x28cc330
bool World::TestAttackInto(const Actor& a, PlotCoord target) const {
    if (a.GetAttacksRemaining() <= 0 || !a.CanAttack()) return false;
    const auto& m = a.orders;
    if (!m.formation || !m.moves) return false;
    if (m.formation->formation.IsValidLocation(m.moves->player.units, target, 1, nullptr, INT32_MAX,
                                               {}, m.moves->validate) != 1) return false;
    const auto& rules = placement(a);
    const auto& unit = m.unit;
    if (unit.religious_strength > 0) {
        if (auto* d = GetBestReligiousDefender(rules, target, -1, unit.owner, &unit, 8))
            return CanAttackTarget(a, actor(*d), Type::religious);
    }
    if (const auto* site = rules.GetEnemyDistrict(target, unit.owner); site && site->defensible)
        return CanAttackTarget(a, *site, Type::melee);
    const auto* defender = melee_defender(a, target);
    return defender && CanAttackTarget(a, actor(*defender), Type::melee);
}

// Linux XP2 RVA 0x28cc530
bool World::TestAttackInto(const Actor& a, Id x, Id y) const {
    return TestAttackInto(a, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28cc560
bool World::TestAttackInto(const Actor& a, const Map::Plot* plot) const {
    return plot && TestAttackInto(a, plot->location.x, plot->location.y);
}

namespace {

combat::MeleeUnit member(const Actor& actor) {
    auto data = actor.maintenance.unit.health;
    const auto& unit = actor.orders.unit;
    data.remaining_moves_q8 = unit.GetMovesRemaining();
    data.embarked = unit.embarked;
    data.can_fight_embarked = unit.fight_while_embarked;
    data.ignore_rivers = unit.ignore_rivers;
    data.ignore_shores = unit.ignore_shores;
    data.fortify_turns = fortify::GetFortifyTurns(actor.orders.operations);
    data.delayed_death |= actor.orders.operations.IsDelayedDeath();
    return data;
}

void prepare(Actor& a) {
    fortify::SetFortifyTurns(a.orders.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.orders.SetAutomateType(-1);
}

} // namespace

// Partial, non-air gameplay. Capture preview text is omitted.
// Linux XP2 RVA 0x28cf960
void World::GenerateMeleeUnitVsUnitCombatResults(Results& r, Random* random) const {
    r.type = Type::melee;
    const auto a = member(*r.attacker);
    const auto d = member(*r.defender);
    const bool civilian = d.formation_class == combat::FormationClass::civilian;
    if (!civilian) emit(Step::propose, r);
    auto context = !civilian && modifiers ? modifiers(r) : combat::MeleeContext{};
    context.pass_results_to_modifiers = false;
    const auto damage = combat::GenerateMeleeDamage(a, d, context, random);
    if (!civilian) emit(Step::forget, r);
    r.attack = damage.attacker;
    r.defense = damage.defender;
    r.attacker_max = a.max_damage;
    r.defender_max = d.max_damage;
    // Both checks at 0x28cffee and 0x28d003d use the defender's cumulative damage.
    const bool kill = r.defense.final_damage_to >= 100;
    r.defender_xp = CalculateExperienceEarned(r, false, kill);
    r.attacker_xp = CalculateExperienceEarned(r, true, kill);
    const auto& rules = placement(*r.attacker);
    const auto ids = layers.empty() ? std::span(&rules.layer, 1) : std::span(layers);
    r.advances = melee_operations::GetDefenderCount(rules, r.location, d.owner, false, ids) < 2;
    r.retaliates = true;
}

// Linux XP2 RVA 0x28cf1c0
bool World::GenerateMeleeCombatResults(Results* r, Random* random) const {
    if (!r) return false;
    const auto versus = r->GetVersusType();
    if (versus == 0xc2f3d823) GenerateMeleeUnitVsDistrictCombatResults(*r, random);
    else if (versus == 0x58e7998b) GenerateMeleeUnitVsUnitCombatResults(*r, random);
    else return false;
    return true;
}

// Partial, great person points and the effects after healing are supplied.
// Linux XP2 RVA 0x28ca910
void World::AwardPostCombatEffects(const Results& r) const {
    if (r.GetVersusType() == 0x58e7998b) {
        const auto* victor = r.attacker->maintenance.unit.health.IsDead() ? r.defender :
            (r.defender->maintenance.unit.health.IsDead() ? r.attacker : nullptr);
        if (victor) {
            emit(Step::kill_points, r);
            if (const auto heal = victor->GetPostCombatHeal(); heal > 0)
                victor->maintenance.unit.health.ChangeDamage(-heal, health);
        }
    }
    emit(Step::post_combat, r);
}

Id World::melee_move_cost(Actor& a, PlotCoord target) const {
    auto& m = a.orders;
    auto& moves = *m.moves;
    auto& group = *m.formation;
    auto& player = moves.player;
    const auto from = m.operations.location;
    auto step = moves.edge(from, target);
    step.moves = {group.formation.GetBaseMoves(player.units, step.to.water ? 0 : -1),
                  Id(Hash(group.formation.GetMaxMoves(player.units)) << 8), 0};
    return step.MovementCost(moves.slowed_by_zoc(from, target, target));
}

// Placement portion of ResolveMeleeUnitVsUnitCombat. The movement cost is
// evaluated even if the destination remains occupied by another defender.
void World::advance(const Results& r, PlotCoord target, bool captured) const {
    auto& a = *r.attacker;
    auto& m = a.orders;
    ops::MoveExecution execution(m);
    auto& moves = *m.moves;
    auto& group = *m.formation;
    auto& player = moves.player;
    const auto from = m.operations.location;
    const auto delta = Id(0u - Hash(melee_move_cost(a, target)));
    const auto& rules = placement(a);
    const auto list = rules.occupants(target, rules.layer);
    bool obstructs = false;
    if (!r.GetAttackerAdvances() || (rules.HasVisibleEnemyUnit(&group.formation, list, &obstructs) && obstructs) ||
        melee_operations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) {
        player.ChangeUnitMovesRemaining(m.context.unit_id, delta, moves.reports);
        a.SyncMovesRemaining(player, moves.reports);
        return;
    }
    player.ChangeFormationMovesRemaining(m.unit.formation.value(), delta, moves.reports);
    bool stay = false;
    // Capture and Kill may remove occupants. Re-read the live slots in reverse.
    for (auto i = list.size(); i > 0; --i) {
        const auto occupants = rules.occupants(target, rules.layer);
        if (i > occupants.size()) continue;
        const auto* other = occupants[i - 1];
        if (!other) continue;
        if (!rules.delayed_death(*other) && !fortify::IsCombat(*other) &&
            rules.IsAtWarWith(m.unit.owner, other->owner)) {
            auto& victim = actor(*other).orders;
            auto& effects = moves.captures;
            if (!effects.try_capture(victim, m, victim.operations.location)) {
                effects.kill(victim, true, m.unit.owner);
                effects.notify(victim, m, 0x3f11d594, r.location);
                if (other->religious_strength > 0)
                    effects.impact(-1, other->religion, target, m.unit.owner, true);
            }
        }
        if (captured && fortify::IsCombat(*other)) stay = true;
    }
    if (stay || !r.individual_placement) {
        execution.SetFormation(stay ? from : target, 3, 1);
        group.CompleteMovement();
    } else {
        std::vector<ops::Manager*> members;
        (void)group.GetUnits(members);
        for (auto* unit : members) {
            if (unit == &m) execution.SetUnit(m, target, 1, 0);
            else {
                execution.SetUnit(*unit, target, 3, 1);
                group.CompleteMovement();
            }
        }
    }
}

// Linux XP2 RVA 0x28d63e0
void World::ResolveMeleeUnitVsUnitCombat(const Results& r) const {
    auto* a = r.attacker;
    auto* d = r.defender;
    const auto& map = *sight.units.game.map;
    const auto* plot = map.GetPlot(r.location);
    if (!plot && d) plot = map.GetPlot(d->orders.operations.location);
    bool captured = false;
    if (a && d && plot && fortify::IsCombat(d->orders.unit)) {
        auto& attacker = a->maintenance.unit.health;
        auto& defender = d->maintenance.unit.health;
        const auto owner = a->orders.unit.owner;
        const auto enemy = d->orders.unit.owner;
        combat::ChangeDamage(defender, r.defense.damage_to, owner, health);
        combat::ChangeDamage(attacker, r.attack.damage_to, enemy, health);
        d->xp.state.ChangeExperience(r.defender_xp);
        a->xp.state.ChangeExperience(r.attacker_xp);
        if (joint_war_xp) {
            joint_war_xp(enemy, owner, r.location, r.defender_xp);
            joint_war_xp(owner, enemy, r.location, r.attacker_xp);
        }
        if (attacker.IsDead()) {
            if (Hash(a->xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            emit(Step::attacker_defeated, r);
            emit(Step::attacker_death_notice, r);
        } else if (defender.IsDead()) {
            if (Hash(d->xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            emit(Step::defeated, r);
            emit(Step::propose_melee, r);
            captured = capture_allowed && capture_allowed(r) &&
                d->orders.unit.domain == a->orders.unit.domain && try_capture(r) == 1;
            if (!captured) emit(Step::death_notice, r);
            emit(Step::forget_melee, r);
        } else if (sight.units.game.config.IsAnyMultiplayer()) {
            emit(Step::multiplayer_notice, r);
        }
    }
    if (a) a->orders.Clear();
    if (d) d->orders.Clear();
    if (!a || a->maintenance.unit.health.IsDead()) return;
    if (a->IsSuicide()) health.Kill(a->maintenance.unit.health, true, -1);
    else if (plot) advance(r, plot->location, captured);
    a->maintenance.unit.SetEligibleToHeal(a->orders.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x28d75d0
void World::ResolveMeleeUnitVsDistrictCombat(const Results& r) const {
    if (!r.attacker) return;
    auto& a = *r.attacker;
    auto& m = a.orders;
    auto* d = r.district;
    const auto& map = *sight.units.game.map;
    const auto* plot = map.GetPlot(r.location);
    if (!plot && d) plot = map.GetPlot(d->location);
    auto& unit = a.maintenance.unit.health;
    if (d && plot) {
        const auto owner = m.unit.owner;
        const auto enemy = d->site.owner;
        combat::ChangeDamage(unit, r.attack.damage_to, enemy, health);
        if (r.outer > 0 && d->damage.outer_max > 0)
            ChangeDamage(d, r.outer, TurnDistrict::outer, owner, m.context.turn);
        ChangeDamage(d, r.defense.damage_to, TurnDistrict::garrison, owner, m.context.turn);
        a.xp.state.ChangeExperience(r.attacker_xp);
        // The award at 0x28d79f5 passes member one even though the attacker earned XP.
        if (joint_war_xp) joint_war_xp(enemy, owner, r.location, r.defender_xp);
        if (unit.IsDead()) {
            if (Hash(a.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            emit(Step::attacker_defeated, r);
            emit(Step::attacker_death_notice, r);
        } else if (d->HasMaxDamage()) {
            if (!conquest) throw std::logic_error("missing district capture manager");
            conquest->Capture(*this, *d, a);
        }
    }
    m.Clear();
    if (unit.IsDead()) return;
    if (a.IsSuicide()) {
        health.Kill(unit, true, -1);
        return;
    }
    if (!plot) return;
    const auto target = plot->location;
    auto& moves = *m.moves;
    const auto delta = Id(0u - Hash(melee_move_cost(a, target)));
    moves.player.ChangeFormationMovesRemaining(m.unit.formation.value(), delta, moves.reports);
    const auto& rules = placement(a);
    auto& group = *m.formation;
    const auto list = rules.occupants(target, rules.layer);
    if (!r.GetAttackerAdvances() || rules.HasVisibleEnemyUnit(&group.formation, list) ||
        melee_operations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) return;
    ops::MoveExecution execution(m);
    if (r.individual_placement) execution.SetFormation(target, 1, 0);
    else {
        execution.SetFormation(target, 3, 1);
        group.CompleteMovement();
    }
}

// Linux XP2 RVA 0x28d5540
void World::ResolveMeleeCombat(const Results& r) const {
    const auto versus = r.GetVersusType();
    if (versus == 0xc2f3d823) ResolveMeleeUnitVsDistrictCombat(r);
    else if (versus == 0x58e7998b) ResolveMeleeUnitVsUnitCombat(r);
}

// Partial, delegate religious combat.
// Linux XP2 RVA 0x28c9790
bool World::AttackInto(Actor& a, PlotCoord target, bool* teleported) const {
    auto& m = a.orders;
    const auto& rules = placement(a);
    if (m.unit.religious_strength > 0 &&
        !GetBestReligiousDefender(rules, target, -1, m.unit.owner, &m.unit, 8)) return false;
    if (m.unit.religious_strength > 0) {
        if (!other_attack) throw std::invalid_argument("missing religious melee resolver");
        return other_attack(a, target, Type::religious, teleported);
    }
    const auto* site = rules.GetEnemyDistrict(target, m.unit.owner);
    const bool defensible = site && site->defensible;
    const auto* defender = defensible ? nullptr : melee_defender(a, target);
    if (!defensible && !defender) return false;
    if (!m.moves || !m.formation)
        throw std::invalid_argument("melee attack needs the attacker's movement services and formation");
    Results r;
    if (defensible) {
        if (!district) throw std::invalid_argument("missing melee district binding");
        if (!GenerateCombatResults(Type::melee, &a, &district(*site), r)) return false;
    } else {
        auto& d = actor(*defender);
        d.orders.SetAutomateType(-1);
        if (!GenerateCombatResults(Type::melee, &a, &d, r)) return false;
    }
    prepare(a);
    if (defender && !fortify::IsCombat(*defender)) {
        auto& d = *r.defender;
        if (!m.moves->captures.try_capture(d.orders, m, target)) {
            if (Hash(d.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            combat::ChangeDamage(d.maintenance.unit.health, 100, m.unit.owner, health);
            emit(Step::defeated, r);
            emit(Step::death_notice, r);
            AwardPostCombatEffects(r);
        }
        (void)m.formation->formation.IsValidLocation(m.moves->player.units, target, 1, nullptr,
                                                     INT32_MAX, {}, m.moves->validate);
        if (!rules.HasVisibleEnemyUnit(&m.formation->formation, rules.occupants(target, m.unit.layer)))
            ops::MoveExecution(m).MoveTo(target, 0);
        return true;
    }
    m.CompleteMovement();
    ResolveCombat(r);
    if (teleported && r.attacker_retreat) *teleported = true;
    return true;
}

// Linux XP2 RVA 0x28cc2b0
bool World::AttackInto(Actor& a, Id x, Id y, bool* teleported) const {
    return AttackInto(a, PlotCoord{x, y}, teleported);
}

// Linux XP2 RVA 0x28cc2f0
bool World::AttackInto(Actor& a, const Map::Plot* plot, bool* teleported) const {
    return plot && AttackInto(a, plot->location, teleported);
}

} // namespace c6::ranged_operations
