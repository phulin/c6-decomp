#include "c6/melee_operations/melee_operations.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/heroes.hpp"
#include "c6/city_combat/city_combat.hpp"
#include "c6/diplomacy/diplomacy.hpp"
#include "c6/religion/combat_strength.hpp"
#include "c6/eras/eras.hpp"
#include "c6/espionage.hpp"
#include "c6/visibility/visibility.hpp"
#include "c6/religious_actions/religious_actions.hpp"
#include "c6/relics/relics.hpp"
#include "c6/training.hpp"
#include "c6/terrain/terrain.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::melee_operations {

namespace {

const found_city::Record* owning_city(const found_city::World& world, const Map::Plot& plot) {
    const auto& key = world.plots.at(plot.index).purchased;
    if (!key || key->owner == -1 || key->id == UINT32_MAX) return nullptr;
    const auto player = world.players.find(key->owner);
    if (player == world.players.end()) return nullptr;
    const auto city = player->second.cities.find(key->id);
    return city == player->second.cities.end() ? nullptr : &city->second;
}

// Occupants are pointers into the live roster. Each component ID has one mover.
Id religious_neighbors(const movement::Placement& rules, const Unit& unit, PlotCoord target, Id percent) {
    Hash count = 0;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* adjacent = rules.map.GetAdjacentPlot(target, direction);
        if (!adjacent) continue;
        for (auto* other : rules.occupants(adjacent->location, 3))
            if (other && other != &unit && other->religion == unit.religion) ++count;
    }
    const auto scale = Id(Hash(percent) << 8) / 100;
    return Id(2u * count * (256u + Hash(scale)));
}

} // namespace

// Linux XP2 RVA 0x2bdb630
Id GetReligiousSupportBonus(const movement::Placement& rules, const Actor& unit) {
    return religious_neighbors(rules, unit.orders.unit, unit.orders.operations.location,
                               unit.maintenance.unit.health.support_percent);
}

// Linux XP2 RVA 0x2bdde00
Id GetReligiousFlankingBonus(const movement::Placement& rules, const Actor& unit, const Map::Plot* target) {
    if (!target) return 0;
    return religious_neighbors(rules, unit.orders.unit, target->location,
                               unit.maintenance.unit.health.flanking_percent);
}

// Linux XP2 RVA 0x2bdd6b0
Id ReligiousCombat::GetReligiousTerrainBonus(const movement::Placement& rules, const Map::Plot* plot,
                                             std::span<const Id> layers) const {
    if (!plot) return 0;
    Id type = -1;
    for (const auto layer : layers) {
        for (const auto* unit : rules.occupants(plot->location, layer)) {
            if (unit && unit->religious_strength > 0) {
                type = unit->religion;
                break;
            }
        }
        if (type != -1) break;
    }
    if (type == -1) return 0;
    Id bonus = 0;
    const auto& world = actions.lifetime.world;
    if (const auto* city = owning_city(world, *plot); city && city->faith.GetMajorityReligion() == type) {
        const auto* data = world.religions.GetReligion(type);
        bonus = data && city->view.location == data->holy_city ? 15 : 5;
    }
    // The last definition allowing a holy city wins. The site's own city
    // determines eligibility, independently of the target's owning city.
    if (holy_city_districts.empty() || holy_city_districts.back() == -1) return bonus;
    const auto faith = [&](const Map::Plot* p) -> std::optional<Id> {
        if (!p) return {};
        const auto site = district(p->location);
        if (!site || site->type != holy_city_districts.back() || site->city.GetMajorityReligion() != type)
            return {};
        return site->faith_including_buildings;
    };
    auto best = faith(plot).value_or(0);
    for (Id direction = 0; direction < 6; ++direction) {
        if (const auto value = faith(rules.map.GetAdjacentPlot(plot->location, direction)))
            best = std::max(best, *value);
    }
    return Id(Hash(bonus) + Hash(best));
}

// Linux XP2 RVA 0x2bdadd0
Id ReligiousCombat::GetTerritoryBonus(const Actor& actor, const Map::Plot* plot, ranged_operations::Type type) const {
    const auto& unit = actor.orders.unit;
    if (!plot) return 0;
    const auto& world = actions.lifetime.world;
    Hash bonus = 0;
    if (type != ranged_operations::Type::air && world.plots.at(plot->index).owner == unit.owner)
        bonus = Hash(actor.maintenance.unit.health.GetFriendlyTerritoryCombatMod());
    if (type == ranged_operations::Type::religious) {
        const auto* city = owning_city(world, *plot);
        if (city && unit.religion == city->faith.GetMajorityReligion())
            bonus += Hash(city->faith.GetReligiousCombatBonus());
    }
    return Id(bonus << 8);
}

// Linux XP2 RVA 0x2bdc740
Id ReligiousCombat::GetPlayerReligionSpecificReligionCombatBonus(const Unit& unit, ranged_operations::Type type) const {
    if ((type != ranged_operations::Type::religious && unit.religious_strength > 0) || unit.owner == -1)
        return 0;
    const auto& player = actions.lifetime.world.grants.players.at(unit.owner).religion;
    if (player.strength_by_religion.empty() || unit.religion == -1) return 0;
    const auto index = religion_index ? religion_index(unit.religion) : unit.religion;
    return Id(Hash(std::max(0, player.GetUnitsReligionStrengthByReligion(unit.religion, index))) << 8);
}

// Religious pressure portion of AwardPostCombatEffects.
void ReligiousCombat::spread(const Actor& victor, const Actor& loser, PlotCoord origin) const {
    const auto& world = actions.lifetime.world;
    const auto defeated = loser.orders.unit.owner;
    if (!world.grants.game.IsMajor(defeated) && !world.grants.game.IsMinor(defeated)) return;
    const auto owner = victor.orders.unit.owner;
    auto winner_type = victor.orders.unit.religion;
    if (winner_type == -1) {
        const auto& player = world.grants.players.at(owner).religion;
        winner_type = player.GetReligionTypeCreated(world.religions);
        if (winner_type == -1) winner_type = player.GetReligionInMajorityOfCities(world.religions);
    }
    actions.ApplyReligiousCombatImpact(winner_type, loser.orders.unit.religion, origin, owner, false);
}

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
void Conquest::KillCaptureGarrisonUnits(const World& world, District& d, Id captor, Actor* a,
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
        if (unit.religious_strength > 0) {
            if (religious_death) religious_death(captor, unit.religion, d.location);
            else if (a) a->orders.moves->captures.impact(-1, unit.religion, d.location, captor, true);
            else throw std::logic_error("missing religious impact service");
        }
    }
}

// Linux XP2 RVA 0x28df930
void Conquest::KillCaptureGarrisonUnits(const World& world, District& d, Id captor, Actor* a,
                                        std::optional<WorkerCityID> city) const {
    for (const Id layer : {0, 3, 1}) KillCaptureGarrisonUnits(world, d, captor, a, city, layer);
}

// Linux XP2 RVA 0x28df980
void Conquest::RemoveDefensiveBuildings(City& city, const District& d) const {
    if (!d.capture_removes_defenses) return;
    for (Id i = 0; i < Id(buildings.size()); ++i) {
        if (city.buildings.HasBuilding(i) && buildings[i].outer_hp > 0)
            city.buildings.RemoveBuilding(i, [&](Id id) { if (remove_building) remove_building(city, id); }, &city.queue);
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
            city.buildings.RemoveBuilding(i, [&](Id id) { if (remove_building) remove_building(city, id); }, &city.queue);
        else if (!def.wonder && def.pillage)
            city.buildings.SetPillaged(i, true, false, -1, city.queue, def.cost);
    }
}

// Linux XP2 RVA 0x24282c0
void ConquestFormation::ChangeUpgradeMilitaryFormationOnCityConquestCount(Id change) {
    upgrades = static_cast<Id>(static_cast<Hash>(upgrades) + static_cast<Hash>(change));
}

// Linux XP2 RVA 0x28e1160
bool ConquestFormation::IsUpgradeMilitaryFormationOnCityConquest() const {
    return upgrades > 0;
}

// Linux XP2 RVA 0x21a36e0
Id GetMilitaryFormation(const Actor& unit) {
    return unit.xp.state.unit.military_formation;
}

// Bind placement, signal subscribers and external disposition decisions.
// Linux XP2 RVA 0x28d8380
District* Conquest::Capture(const World& world, District& d, Id owner, Actor* a) const {
    auto& game = transfers.cities.grants.game;
    const auto index = game.map->GetPlotIndex(d.location);
    const auto key = transfers.cities.plots.at(index).purchased;
    auto* city = key ? transfers.Find(*key) : nullptr;
    if (!city || city->key.owner != d.site.owner) throw std::logic_error("missing captured district city");
    const bool center = d.damage.city_center;
    KillCaptureGarrisonUnits(world, d, owner, a, center ? key : std::nullopt);
    RemoveDefensiveBuildings(*city, d);
    DestroyBuildingsOnCapture(*city, d);
    if (!center) {
        if (d.site.defensible) {
            if (auto* manager = city->queue.effects.districts) {
                const auto* site = manager->EditDistrictAt(d.location);
                if (!site) throw std::logic_error("missing captured district");
                manager->SetPillaged(site->GetType(), d.location, true, -1, -1, city->queue);
            } else if (pillage) pillage(d);
            else throw std::logic_error("missing district pillage service");
        }
        return &d;
    }
    const auto from = city->key.owner;
    if (districts) {
        for (auto* other : districts(*city)) {
            if (other && other != &d && !other->damage.pillaged && other->damage.garrison_max > 0)
                KillCaptureGarrisonUnits(world, *other, owner, a, key);
        }
    }
    const bool occupied = transfers.IsOccupied(*city, true);
    const auto previous = city_transfer::GetOwnerBeforeOccupation(*city);
    const auto original = city_transfer::GetOriginalOwner(*city);
    const auto& player = game.processor.players.at(owner);
    if (!player.major) {
        transfers.DestroyCity(city, false);
        return nullptr;
    }
    if (before_transfer) before_transfer(owner, *city, a);
    city = transfers.Transfer(*city, owner, city_transfer::combat);
    if (!city) return nullptr;
    if (auto* heroes = transfers.cities.grants.hero_manager; heroes && heroes->IsActive())
        heroes->OnCityConquered(city);
    game.GetSignals().city_conquered.Emit(from, city);
    if (after_transfer) after_transfer(from, *city);
    const auto entry = formations.find(owner);
    if (a && entry != formations.end() && entry->second.IsUpgradeMilitaryFormationOnCityConquest()) {
        const Id rank = GetMilitaryFormation(*a);
        if (rank == 0 || rank == 1) {
            const auto& rules = entry->second;
            if (!rules.training || !rules.training->creation)
                throw std::logic_error("missing formation training managers");
            auto& unit = a->xp.state.unit;
            const auto& mover = a->orders.unit;
            FormationUnit query{unit.type, mover.domain, rank, fortify::IsCombat(mover),
                                rules.air_slots ? rules.air_slots(*a) : 0, mover.CanMove(), unit.levied};
            if (rules.training->CanFormMilitaryFormation(mover.domain, rank + 1, &query))
                rules.training->creation->SetMilitaryFormation(unit, rank + 1);
        }
    }
    city_transfer::SetOwnerBeforeOccupation(*city, previous);
    const Id choices = keep_all ? 1 : 2 + (original != owner) - (previous == owner) + transfers.CanRaze(*city, owner);
    CityCommandContext context{transfers, *city};
    CityCommandManager commands{game.processor, nullptr, transfers.paused, &context};
    CityCommand command;

    if (!player.human || choices >= 2) {
        transfers.state(*city).activation.SetJustConqueredFrom(from);
        if (player.human) {
            if (transfers.effects.notify) transfers.effects.notify(owner, 0xdac0133b, *city);
        } else if (disposition) {
            if (const auto directive = disposition(*city); directive && Hash(*directive) <= 3) {
                city_transfer::Destroy destroy{transfers, commands.handlers.GetHandlerIDFromHash(CityCommand::destroy)};
                city_transfer::Destroy::Request request;
                if (destroy.MakeRequest(*directive, request)) {
                    command.type = request.type;
                    command.parameters = *directive;
                }
            }
        }
    } else if (keep_all) {
        transfers.diplomacy.at(owner).SetOccupyingOriginalCity(previous, true);
        transfers.Signal(city_transfer::Step::occupied, *city, previous);
    }
    if (!occupied) city_transfer::SetOwnerBeforeOccupation(*city, from);
    else if (previous == owner) transfers.SetOccupied(*city, false);
    transfers.CheckIfOccupyingCities(owner, previous);
    if (commands.CanStart(command)) {
        const auto location = city->identity.location;
        commands.Start(command);
        // A liberation replaces the recipient again. Razing can leave no city.
        const auto& plot = transfers.cities.plots.at(game.map->GetPlotIndex(location));
        city = plot.city && plot.purchased ? transfers.Find(*plot.purchased) : nullptr;
    }
    if (!city) return nullptr;
    if (a && city->key.owner == a->orders.unit.owner && transfers.IsOccupied(*city, false) &&
        city->has_city_build_ai && assign_defender) assign_defender(*city, *a);
    return center_district ? center_district(*city) : &world.district(d.site);
}

// Linux XP2 RVA 0x28d5eb0
void War::ApplyWarWeariness(const Results& r, const movement::Placement& rules,
                            const initialization::Initializer* game) const {
    using ranged_operations::Type;
    const auto side = [](const Actor* unit) -> city_combat::Side {
        if (!unit) return {};
        const auto& health = unit->maintenance.unit.health;
        return {health.owner, health.major, &health};
    };
    auto a = side(r.attacker), d = side(r.defender);
    if (!r.attacker && r.attacking_district)
        a = {r.attacking_district->site.owner, game && game->IsMajor(r.attacking_district->site.owner)};
    if (r.district)
        d = r.type == Type::melee ? city_combat::Side{r.defense.GetPlayer(), r.district_major}
            : city_combat::Side{r.district->site.owner, game ? game->IsMajor(r.district->site.owner) : r.district_major};
    city_combat::ApplyWarWeariness(weariness, era_warmonger_points, rules, r.location, r.type,
        r.GetVersusType(), r.wmd != UINT32_MAX, a, d, [&](Id id) { return game && game->IsMajor(id); });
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
    const auto& validator = m.moves->placement_rules
        ? m.moves->placement_rules->Validator() : m.moves->validate;
    if (m.formation->formation.IsValidLocation(m.moves->player.units, target, 1, nullptr, INT32_MAX,
                                               {}, validator) != 1) return false;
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

// Linux XP2 RVA 0x28cf3f0
bool World::GenerateReligiousCombatResults(Results* r, Random* random, bool execution) const {
    if (!r || r->GetVersusType() != 0x58e7998b) return false;
    return GenerateReligiousUnitVsUnitCombatResults(*r, random, execution);
}

// Linux XP2 RVA 0x28d5000
bool World::GenerateReligiousUnitVsUnitCombatResults(Results& r, Random* random, bool execution) const {
    if (!religious) throw std::invalid_argument("missing religious combat rules");
    const auto& rules = placement(*r.attacker);
    const auto ids = layers.empty() ? std::span(&rules.layer, 1) : std::span(layers);
    const auto& attacker = r.attacker->orders.unit;
    const auto& defender = r.defender->orders.unit;
    const auto* target = rules.map.GetPlot(r.location);
    const auto* occupied = rules.map.GetPlot(r.defender->orders.operations.location);
    combat::MemberDamage a{{Id(Hash(attacker.religious_strength) << 8)}};
    combat::MemberDamage d{{Id(Hash(defender.religious_strength) << 8)}};
    r.type = Type::religious;
    emit(Step::propose, r);
    auto attacking = member(*r.attacker);
    auto defending = member(*r.defender);
    // Reuse common wounds, fuel and unit bonuses. Physical terrain, river,
    // amphibious and adjacency calculations do not enter this exchange.
    attacking.combat_adjacency = defending.combat_adjacency = false;
    combat::MeleeContext context;
    context.pass_results_to_modifiers = !execution;
    if (modifiers) {
        const auto extra = modifiers(r);
        context.other_attack_q8 = extra.other_attack_q8;
        context.other_defense_q8 = extra.other_defense_q8;
    }
    if (!attacking.delayed_death && !defending.delayed_death) {
        Hash bonus = religious->GetTerritoryBonus(*r.attacker, occupied, r.type);
        bonus += melee_operations::GetReligiousFlankingBonus(rules, *r.attacker, occupied);
        bonus += religious->GetPlayerReligionSpecificReligionCombatBonus(attacker, r.type);
        context.other_attack_q8 = Id(Hash(context.other_attack_q8) + bonus);
    }
    a.strength.modifier_q8 = combat::GetAttackStrengthModifier(attacking, defending, context);
    if (!(defending.formation_class == combat::FormationClass::support && !defending.GetCombat() &&
          !defending.anti_air_combat) && !(defending.embarked && !defending.can_fight_embarked && !execution)) {
        Hash bonus = religious->GetTerritoryBonus(*r.defender, occupied, r.type);
        context.plot_defense = religious->GetReligiousTerrainBonus(rules, target, ids);
        bonus += melee_operations::GetReligiousSupportBonus(rules, *r.defender);
        bonus += religious->GetPlayerReligionSpecificReligionCombatBonus(defender, r.type);
        context.other_defense_q8 = Id(Hash(context.other_defense_q8) + bonus);
    }
    d.strength.modifier_q8 = combat::GetDefenseStrengthModifier(defending, attacking, context);
    emit(Step::forget, r);
    d.damage_to = combat::CalculateUnitVsUnitDamage(d.strength, a.strength, random);
    a.damage_to = combat::CalculateUnitVsUnitDamage(a.strength, d.strength, random);
    const auto& ah = r.attacker->maintenance.unit.health;
    const auto& dh = r.defender->maintenance.unit.health;
    d.final_damage_to = Id(Hash(dh.damage) + Hash(d.damage_to));
    a.final_damage_to = Id(Hash(ah.damage) + Hash(a.damage_to));
    if (d.final_damage_to >= dh.max_damage && a.final_damage_to >= ah.max_damage) {
        const bool save_defender = Id(Hash(a.final_damage_to) - Hash(ah.max_damage)) >
                                   Id(Hash(d.final_damage_to) - Hash(dh.max_damage));
        auto& saved = save_defender ? d : a;
        const auto& health = save_defender ? dh : ah;
        saved.final_damage_to = Id(Hash(health.max_damage) - 1);
        saved.damage_to = Id(Hash(saved.final_damage_to) - Hash(health.damage));
    }
    // Both rolls use the full Q8 modifier. The stored member gets AsInt.
    a.strength.modifier_q8 &= ~255;
    d.strength.modifier_q8 &= ~255;
    r.attack.StoreHit(a);
    r.defense.StoreHit(d);
    r.attack.maximum = ah.max_damage;
    r.defense.maximum = dh.max_damage;
    r.advances = melee_operations::GetDefenderCount(rules, r.location, defender.owner, true, ids) < 2;
    r.retaliates = true;
    return true;
}

// Linux XP2 RVA 0x28d56a0
void World::ResolveReligiousCombat(const Results& r) const {
    if (r.GetVersusType() == 0x58e7998b) ResolveReligiousUnitVsUnitCombat(r);
}

// Linux XP2 RVA 0x28ddac0
void World::ResolveReligiousUnitVsUnitCombat(const Results& r) const {
    auto* a = r.attacker;
    auto* d = r.defender;
    const auto& map = *sight.units.game.map;
    const auto* plot = map.GetPlot(r.location);
    if (!plot && d) plot = map.GetPlot(d->orders.operations.location);
    if (a && d && plot && d->orders.unit.religious_strength > 0) {
        const auto source = a->orders.operations.location;
        const auto target = d->orders.operations.location;
        auto& attacker = a->maintenance.unit.health;
        auto& defender = d->maintenance.unit.health;
        combat::ChangeDamage(defender, r.defense.damage_to, a->orders.unit.owner, health);
        combat::ChangeDamage(attacker, r.attack.damage_to, d->orders.unit.owner, health);
        const bool lost = attacker.IsDead();
        if (lost || defender.IsDead()) {
            const auto& victim = (lost ? a : d)->xp.state.unit;
            if (Hash(victim.religion.IsRelicUponDeath()) == relics::martyred_apostle) {
                if (religious && religious->actions.relics)
                    religious->actions.relics(victim.owner).CreateRelic(lost ? source : target, relics::martyred_apostle);
                else emit(Step::create_relic, r);
            }
            emit(lost ? Step::attacker_defeated : Step::defeated, r);
            emit(lost ? Step::attacker_death_notice : Step::death_notice, r);
        } else if (sight.units.game.config.IsAnyMultiplayer()) {
            emit(Step::multiplayer_notice, r);
        }
    }
    if (a) a->orders.Clear();
    if (d) d->orders.Clear();
    if (!a || a->maintenance.unit.health.IsDead()) return;
    auto& m = a->orders;
    if (plot) {
        auto& moves = *m.moves;
        auto& group = *m.formation;
        const auto target = plot->location;
        const auto delta = Id(0u - Hash(melee_move_cost(*a, target)));
        moves.player.ChangeFormationMovesRemaining(m.unit.formation.value(), delta, moves.reports);
        const auto& rules = placement(*a);
        bool obstructs = false;
        const auto units = rules.occupants(target, m.unit.layer);
        if (!rules.HasVisibleEnemyUnit(&group.formation, units, &obstructs) && r.GetAttackerAdvances() &&
            !melee_operations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) {
            ops::MoveExecution execution(m);
            if (r.individual_placement) execution.SetFormation(target, 1, 0);
            else {
                execution.SetFormation(target, 3, 1);
                group.CompleteMovement();
            }
        }
    }
    a->maintenance.unit.SetEligibleToHeal(m.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x2bc95d0
Id PlotDefense::GetDefenseModifier(const plot_yield::Plot& plot) const {
    if (plot.terrain == -1) return 0;
    const auto base = terrains.at(plot.terrain);
    return plot.feature == -1 ? base : Id(Hash(base) + Hash(features.at(plot.feature)));
}

// The capture chance query only supplies localized preview text.
// Linux XP2 RVA 0x28cf960
void World::GenerateMeleeUnitVsUnitCombatResults(Results& r, Random* random) const {
    r.type = Type::melee;
    auto a = member(*r.attacker);
    auto d = member(*r.defender);
    a.domain = r.attacker->orders.unit.GetDomain();
    d.domain = r.defender->orders.unit.GetDomain();
    const bool civilian = d.formation_class == combat::FormationClass::civilian;
    const auto& rules = placement(*r.attacker);
    auto& units = sight.units;
    combat::CombatMap live{rules.map, units.occupants, units,
        r.attacker->orders.operations.location, r.defender->orders.operations.location, r.location};
    const auto* target = rules.map.GetPlot(r.location);
    if (!civilian) emit(Step::propose, r);
    auto context = !civilian && modifiers ? modifiers(r) : combat::MeleeContext{};
    context.pass_results_to_modifiers = !r.execution;
    context.has_target_plot = target != nullptr;
    context.has_attacker_plot = rules.map.IsPlot(live.attacker);
    context.has_defender_plot = rules.map.IsPlot(live.defender);
    if (!context.world && context.adjacent_to_attacker.empty() && context.adjacent_to_defender.empty())
        context.world = &live;
    if (proposals) context.proposals = proposals;
    if (target && a.embarked) {
        const auto* cities = territory ? territory : (conquest ? &conquest->transfers : nullptr);
        if (cities) context.coastal_land = cities->cities.IsCoastalLand(*target, -1);
    }
    if (target && !civilian) {
        if (plot_defense) context.plot_defense = plot_defense->GetDefenseModifier(sight.tiles.plots.at(target->index));
        if (context.has_attacker_plot && !context.river_crossing) {
            const terrain::Edges edges{.river_crossings = rules.plot(r.location).river_crossings};
            context.river_crossing = edges.IsRiverCrossing(rules.map.GetDirectionToPlot(r.location, live.attacker));
        }
    }

    // The operation writes the damage fields before XP and the occupant query.
    const auto damage = combat::GenerateMeleeDamage(a, d, context, random);
    if (!civilian) emit(Step::forget, r);
    r.SetDamageTo(Slot::defender, damage.defender.damage_to);
    r.SetDamageFrom(Slot::defender, damage.attacker.damage_to);
    r.SetFinalDamageTo(Slot::defender, damage.defender.final_damage_to);
    r.SetDamageTo(Slot::attacker, damage.attacker.damage_to);
    r.SetFinalDamageTo(Slot::attacker, damage.attacker.final_damage_to);
    r.SetCombatStrength(Slot::attacker, damage.attacker.strength.base_q8 >> 8);
    r.SetCombatStrength(Slot::defender, damage.defender.strength.base_q8 >> 8);
    r.SetStrengthModifier(Slot::attacker, damage.attacker.strength.modifier_q8 >> 8);
    r.SetStrengthModifier(Slot::defender, damage.defender.strength.modifier_q8 >> 8);
    r.SetMaxHitPoints(Slot::attacker, damage.attacker_max);
    r.SetMaxHitPoints(Slot::defender, damage.defender_max);
    // Both checks at 0x28cffee and 0x28d003d use the defender's full cumulative damage.
    const bool kill = damage.defender.final_damage_to >= 100;
    r.SetExperience(Slot::defender, CalculateExperienceEarned(r, false, kill));
    r.SetExperience(Slot::attacker, CalculateExperienceEarned(r, true, kill));
    const auto ids = layers.empty() ? std::span(&rules.layer, 1) : std::span(layers);
    r.SetAttackerAdvances(melee_operations::GetDefenderCount(rules, r.location, d.owner, false, ids) < 2);
    r.SetDefenderRetaliates(damage.retaliates);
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

// Linux XP2 RVA 0x2c29090
Id Actor::GetBonusPointsPerKill(Id type) const {
    return Hash(type) < points_per_kill.size() ? points_per_kill[type] : 0;
}

// Linux XP2 RVA 0x2c29120
Id Actor::GetBonusPointsPerKillStrength(Id type) const {
    return Hash(type) < points_per_strength.size() ? points_per_strength[type] : 0;
}

// Linux XP2 RVA 0x2c28450
Id Actor::GetEra(const initialization::StartingGrants& units) const {
    return UnitEra(units, xp.state.unit.type, orders.unit.owner);
}

// Linux XP2 RVA 0x26adee0
Id GetEraOfPrereqs(const initialization::StartingGrants& units, Id type) {
    if (Hash(type) >= units.types.size()) return -1;
    const auto& definition = units.types[type];
    const auto& eras = units.techs.eras;
    Id result = -1, latest = INT32_MIN;
    const auto consider = [&](const auto& definitions, Id index) {
        if (Hash(index) >= definitions.size() || !definitions[index].present) return;
        const auto era = definitions[index].era;
        if (Hash(era) < eras.size() && eras[era].chronology > latest) {
            latest = eras[era].chronology;
            result = era;
        }
    };
    consider(units.techs.definitions, definition.tech);
    consider(units.civics.definitions, definition.civic);
    return result;
}

Id UnitEra(const initialization::StartingGrants& units, Id type, Id owner) {
    if (Hash(type) >= units.types.size()) return -1;
    auto result = GetEraOfPrereqs(units, type);
    if (result != -1) return result;
    const auto& definition = units.types[type];
    const auto& eras = units.techs.eras;
    if (definition.class_all_eras) {
        const auto current = units.game.players.at(owner).era;
        if (current != -1) return current;
    }
    Id earliest = INT32_MAX;
    for (Id i = 0; i < Id(eras.size()); ++i) {
        if (eras[i].chronology < earliest) {
            earliest = eras[i].chronology;
            result = i;
        }
    }
    return result;
}

// Linux XP2 RVA 0x28ca910
void World::AwardPostCombatEffects(const Results& r) const {
    auto& units = sight.units;
    const bool eligible = r.type == Type::melee || r.type == Type::ranged || r.type == Type::air ||
                        r.type == Type::bombard || r.type == Type::religious;
    const bool pair = eligible && r.GetVersusType() == 0x58e7998b;
    const auto dead = [](const Actor* actor) { return actor->maintenance.unit.health.IsDead(); };
    auto* winner = pair && dead(r.attacker) ? r.defender : pair && dead(r.defender) ? r.attacker : nullptr;
    if (winner) {
        auto* loser = winner == r.attacker ? r.defender : r.attacker;
        const auto origin = winner->orders.operations.location;
        Id strength = member(*loser).GetCombat();
        const Id faith = loser->orders.unit.religious_strength;
        const Id owner = winner->orders.unit.owner;
        const Id defeated = loser->orders.unit.owner;
        const auto bonuses = victory.find(owner);
        const auto* bonus = bonuses == victory.end() ? nullptr : &bonuses->second;
        const auto scaled = [&](Id percent) {
            return units.AdjustForGameSpeed(Id(Hash(strength) * Hash(percent)) / 100);
        };
        const auto whole = [](Id amount) { return Id(Hash(amount) << 8); };
        if (people && bonus && bonus->points) {
            auto& points = *bonus->points;
            for (Id i = 0; i < Id(people->classes.size()); ++i) {
                const auto flat = points.IsGreatPersonClassNoPoints(i) ? 0 : winner->GetBonusPointsPerKill(i);
                // The defender's flat award allows negative values and skips the spawn check.
                if (winner == r.defender ? flat != 0 :
                    (flat > 0 && people->has_game && people->CanEverEarnClass(points, i, true)))
                    points.ChangePointsTotal(i, whole(flat));
                const auto extra = scaled(winner->GetBonusPointsPerKillStrength(i));
                if (extra > 0 && people->CanEverEarnClass(points, i, true) &&
                    (units.game.IsMajor(defeated) || units.game.IsMinor(defeated)))
                    points.ChangePointsTotal(i, whole(extra));
            }
        }
        emit(Step::kill_points, r);
        if (const auto heal = winner->GetPostCombatHeal(); heal > 0)
            winner->maintenance.unit.health.ChangeDamage(-heal, health);

        auto* cities = territory ? territory : (conquest ? &conquest->transfers : nullptr);
        const auto* plot = units.game.map->GetPlot(winner->orders.operations.location);
        const auto* loyalty = cities ? cities->pressure.find(owner) : nullptr;
        if (loyalty && plot) {
            const auto key = cities->cities.plots.at(plot->index).purchased;
            if (auto* city = key ? cities->Find(*key) : nullptr) {
                Id amount = city->key.owner == owner ? loyalty->GetPostCombatLocalLoyalty() :
                    city->key.owner == defeated ? loyalty->GetPostCombatForeignLoyalty() : 0;
                if (amount && cities->eras && eras::PlayerEras{*cities->eras, defeated}.HasGoldenAge())
                    amount = Id(Hash(amount) + Hash(loyalty->GetAdditionalGoldenAgePostCombatLoyalty()));
                if (amount) city->identity.ChangeLoyalty(cities->pressure, whole(amount));
            }
        }
        if (dead(r.attacker) || dead(r.defender)) {
            if (religious && (r.type == Type::religious || r.defender->orders.unit.religious_strength > 0 ||
                              winner->xp.state.unit.religion.IsLandVictorySpread()))
                religious->spread(*winner, *loser, origin);
            if (proposals) {
                const auto id = proposals->ProposeCombat({r.attacker->maintenance.unit.health,
                    r.defender->maintenance.unit.health, units.game.map->GetPlot(r.location),
                    combat::CombatType(r.type)});
                if (const auto* proposal = proposals->GetCombatInfo(id)) {
                    const auto& eras = units.techs.eras;
                    const auto chronology = [&](const Actor& a) {
                        const Id era = a.GetEra(units);
                        return Hash(era) < eras.size() ? eras[era].chronology : INT32_MIN;
                    };
                    const bool earlier = chronology(*winner) > chronology(*loser);
                    for (const auto& reward : proposal->GetPostCombatYields(owner)) {
                        // XP2 overwrites the running strength before even testing the era.
                        if (reward.religious) strength = faith > 0 ? faith : -100;
                        if (reward.earlier_era_only && !earlier) continue;
                        const Id amount = scaled(reward.percent_defeated_strength);
                        if (amount > 0) units.GrantYield(owner, reward.yield, whole(amount), sight.tiles.defs.types);
                    }
                }
                proposals->ForgetCombat(id);
            }
        }
    }
    // Member flag zero requests a second, non-preview search, including air support.
    const auto retreat = [&](Actor* actor, bool flag) {
        if (!actor || !flag) return;
        const auto& key = actor->xp.state.unit;
        auto* unit = units.players.at(key.owner).FindByID(key.id);
        if (!unit) return;
        const auto destination = find_retreat ? find_retreat(*actor, false)
                                              : FindRetreatWhenKilledPlot(actor, false);
        if (destination.IsValid()) units.Set(*unit, destination, 0, 0);
    };
    for (Slot slot : {Slot::attacker, Slot::defender, Slot::interceptor, Slot::anti_air})
        retreat(r.GetUnit(slot), r.GetCombatMember(slot)->GetFlag(0));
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
        d->xp.state.ChangeExperience(r.defense.xp);
        a->xp.state.ChangeExperience(r.attack.xp);
        if (joint_war_xp) {
            joint_war_xp(enemy, owner, r.location, r.defense.xp);
            joint_war_xp(owner, enemy, r.location, r.attack.xp);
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
        if (r.defense.outer > 0 && d->damage.outer_max > 0)
            ChangeDamage(d, r.defense.outer, TurnDistrict::outer, owner, m.context.turn);
        ChangeDamage(d, r.defense.damage_to, TurnDistrict::garrison, owner, m.context.turn);
        a.xp.state.ChangeExperience(r.attack.xp);
        // The award at 0x28d79f5 passes member one even though the attacker earned XP.
        if (joint_war_xp) joint_war_xp(enemy, owner, r.location, r.defense.xp);
        if (unit.IsDead()) {
            if (Hash(a.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            emit(Step::attacker_defeated, r);
            emit(Step::attacker_death_notice, r);
        } else if (d->HasMaxDamage()) {
            if (!conquest) throw std::logic_error("missing district capture manager");
            conquest->Capture(*this, *d, owner, &a);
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

// Linux XP2 RVA 0x28c9790
bool World::AttackInto(Actor& a, PlotCoord target, bool* teleported) const {
    auto& m = a.orders;
    const auto& rules = placement(a);
    const bool theology = m.unit.religious_strength > 0;
    const auto* site = theology ? nullptr : rules.GetEnemyDistrict(target, m.unit.owner);
    const bool defensible = site && site->defensible;
    const auto* defender = theology ? GetBestReligiousDefender(rules, target, -1, m.unit.owner, &m.unit, 8)
                                   : (defensible ? nullptr : melee_defender(a, target));
    if (!defensible && !defender) return false;
    if (theology && other_attack) return other_attack(a, target, Type::religious, teleported);
    if (theology && !religious) throw std::invalid_argument("missing religious combat rules");
    if (!m.moves || !m.formation)
        throw std::invalid_argument("melee attack needs the attacker's movement services and formation");
    Results r;
    if (defensible) {
        if (!district) throw std::invalid_argument("missing melee district binding");
        if (!GenerateCombatResults(Type::melee, &a, &district(*site), r)) return false;
    } else {
        auto& d = actor(*defender);
        d.orders.SetAutomateType(-1);
        if (!GenerateCombatResults(theology ? Type::religious : Type::melee, &a, &d, r)) return false;
    }
    prepare(a);
    if (!theology && defender && !fortify::IsCombat(*defender)) {
        auto& d = *r.defender;
        if (!m.moves->captures.try_capture(d.orders, m, target)) {
            if (Hash(d.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Step::create_relic, r);
            combat::ChangeDamage(d.maintenance.unit.health, 100, m.unit.owner, health);
            emit(Step::defeated, r);
            emit(Step::death_notice, r);
            AwardPostCombatEffects(r);
        }
        const auto& validator = m.moves->placement_rules
            ? m.moves->placement_rules->Validator() : m.moves->validate;
        (void)m.formation->formation.IsValidLocation(m.moves->player.units, target, 1, nullptr,
                                                     INT32_MAX, {}, validator);
        if (!rules.HasVisibleEnemyUnit(&m.formation->formation, rules.occupants(target, m.unit.layer)))
            ops::MoveExecution(m).MoveTo(target, 0);
        return true;
    }
    m.CompleteMovement();
    ResolveCombat(r);
    if (teleported && r.attack.GetFlag(0)) *teleported = true;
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
