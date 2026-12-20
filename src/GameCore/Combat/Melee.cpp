#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/PlotYield/Plot.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Destroy.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Combat/CityAttack.hpp"
#include "GameCore/Combat/UnitProposal.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::MeleeOperations {

namespace {

const GameCore::City::Instance* owning_city(const GameCore::City::Placement& world, const GameCore::Map::IInstance::Plot& plot) {
    const auto& key = world.plots.at(plot.index).purchased;
    if (!key || key->owner == -1 || key->id == UINT32_MAX) return nullptr;
    const auto player = world.players.find(key->owner);
    if (player == world.players.end()) return nullptr;
    const auto city = player->second.cities.find(key->id);
    return city == player->second.cities.end() ? nullptr : &city->second;
}

// Occupants are pointers into the live roster. Each component ID has one mover.
Id religious_neighbors(const GameCore::Rules::Players::Shared::Instance& rules, const Unit& unit, PlotCoord target, Id percent) {
    Hash count = 0;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* adjacent = rules.map().GetAdjacentPlot(target, direction);
        if (!adjacent) continue;
        for (auto* other : rules.occupants(adjacent->location, 3))
            if (other && other != &unit && other->religion == unit.religion) ++count;
    }
    const auto scale = Id(Hash(percent) << 8) / 100;
    return Id(2u * count * (256u + Hash(scale)));
}

} // namespace

// Linux XP2 RVA 0x2bdb630
Id GetReligiousSupportBonus(const GameCore::Rules::Players::Shared::Instance& rules, const Actor& unit) {
    return religious_neighbors(rules, unit.orders.unit, unit.orders.operations.location,
                               unit.maintenance.unit.health.support_percent);
}

// Linux XP2 RVA 0x2bdde00
Id GetReligiousFlankingBonus(const GameCore::Rules::Players::Shared::Instance& rules, const Actor& unit, const GameCore::Map::IInstance::Plot* target) {
    if (!target) return 0;
    return religious_neighbors(rules, unit.orders.unit, target->location,
                               unit.maintenance.unit.health.flanking_percent);
}

// Linux XP2 RVA 0x2bdd6b0
Id ReligiousCombat::GetReligiousTerrainBonus(const GameCore::Rules::Players::Shared::Instance& rules, const GameCore::Map::IInstance::Plot* plot,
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
    const auto faith = [&](const GameCore::Map::IInstance::Plot* p) -> std::optional<Id> {
        if (!p) return {};
        const auto site = district(p->location);
        if (!site || site->type != holy_city_districts.back() || site->city.GetMajorityReligion() != type)
            return {};
        return site->faith_including_buildings;
    };
    auto best = faith(plot).value_or(0);
    for (Id direction = 0; direction < 6; ++direction) {
        if (const auto value = faith(rules.map().GetAdjacentPlot(plot->location, direction)))
            best = std::max(best, *value);
    }
    return Id(Hash(bonus) + Hash(best));
}

// Linux XP2 RVA 0x2bdadd0
Id ReligiousCombat::GetTerritoryBonus(const Actor& actor, const GameCore::Map::IInstance::Plot* plot, RangedOperations::Type type) const {
    const auto& unit = actor.orders.unit;
    if (!plot) return 0;
    const auto& world = actions.lifetime.world;
    Hash bonus = 0;
    if (type != RangedOperations::Type::air && world.plots.at(plot->index).owner == unit.owner)
        bonus = Hash(actor.maintenance.unit.health.GetFriendlyTerritoryCombatMod());
    if (type == RangedOperations::Type::religious) {
        const auto* city = owning_city(world, *plot);
        if (city && unit.religion == city->faith.GetMajorityReligion())
            bonus += Hash(city->faith.GetReligiousCombatBonus());
    }
    return Id(bonus << 8);
}

// Linux XP2 RVA 0x2bdc740
Id ReligiousCombat::GetPlayerReligionSpecificReligionCombatBonus(const Unit& unit, RangedOperations::Type type) const {
    if ((type != RangedOperations::Type::religious && unit.religious_strength > 0) || unit.owner == -1)
        return 0;
    const auto& player = actions.lifetime.world.grants.players.at(unit.owner).religion;
    if (!player.HasReligionStrengthEntries() || unit.religion == -1) return 0;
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
bool IsEnemyDefensibleDistrict(const GameCore::Rules::Players::Shared::Instance& rules, PlotCoord target, Id player) {
    if (!target.IsValid() || player == -1) return false;
    const auto* site = rules.GetEnemyDistrict(target, player);
    return site && site->defensible;
}

// The player argument is unused. XP2 walks all map layers in index order.
// Linux XP2 RVA 0x28ceba0
Hash GetDefenderCount(const GameCore::Rules::Players::Shared::Instance& rules, PlotCoord target, Id, bool religious,
                      std::span<const Id> layers) {
    if (!target.IsValid()) return 0;
    Hash count = 0;
    for (const auto layer : layers) {
        for (const auto* unit : rules.occupants(target, layer)) {
            if (unit && !rules.delayed_death(*unit) &&
                (Fortify::IsCombat(*unit) || (religious && unit->religious_strength > 0))) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28dfc30
void Conquest::KillCaptureGarrisonUnits(const GameCore::Combat::Manager& world, District& d, Id captor, Actor* a,
                                        std::optional<WorkerCityID> city, Id layer) const {
    const auto owner = d.site.owner;
    auto& grants = world.sight.units;
    const auto& occupants = grants.occupants.GetUnits(d.location, layer);
    // Each capture can remove and replace entries in the live layer.
    const std::vector<GameCore::Player::ComponentID> ids(occupants.begin(), occupants.end());
    for (auto it = ids.rbegin(); it != ids.rend(); ++it) {
        const auto player = grants.players.find(int(it->GetOwner()));
        if (player == grants.players.end()) continue;
        auto* victim = player->second.FindByID(it->GetID());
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
void Conquest::KillCaptureGarrisonUnits(const GameCore::Combat::Manager& world, District& d, Id captor, Actor* a,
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
District* Conquest::Capture(const GameCore::Combat::Manager& world, District& d, Id owner, Actor* a) const {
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
    const auto previous = CityTransfer::GetOwnerBeforeOccupation(*city);
    const auto original = CityTransfer::GetOriginalOwner(*city);
    const auto& player = game.processor.players.at(owner);
    if (!player.major) {
        transfers.DestroyCity(city, false);
        return nullptr;
    }
    if (before_transfer) before_transfer(owner, *city, a);
    city = transfers.Transfer(*city, owner, CityTransfer::combat);
    if (!city) return nullptr;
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
            FormationUnit query{unit.type, mover.domain, rank, Fortify::IsCombat(mover),
                                rules.air_slots ? rules.air_slots(*a) : 0, mover.CanMove(), unit.levied};
            if (rules.training->CanFormMilitaryFormation(mover.domain, rank + 1, &query))
                rules.training->creation->SetMilitaryFormation(unit, rank + 1);
        }
    }
    CityTransfer::SetOwnerBeforeOccupation(*city, previous);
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
                CityTransfer::Destroy destroy{transfers, commands.handlers.GetHandlerIDFromHash(CityCommand::destroy)};
                CityTransfer::Destroy::Request request;
                if (destroy.MakeRequest(*directive, request)) {
                    command.type = request.type;
                    command.parameters = *directive;
                }
            }
        }
    } else if (keep_all) {
        transfers.diplomacy.at(owner).SetOccupyingOriginalCity(previous, true);
        transfers.Signal(CityTransfer::Step::occupied, *city, previous);
    }
    if (!occupied) CityTransfer::SetOwnerBeforeOccupation(*city, from);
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
void War::ApplyWarWeariness(const GameCore::Combat::Results& r, const GameCore::Rules::Players::Shared::Instance& rules,
                            const Initialization::Initializer* game) const {
    using RangedOperations::Type;
    const auto side = [](const Actor* unit) -> CityCombat::Side {
        if (!unit) return {};
        const auto& health = unit->maintenance.unit.health;
        return {health.owner, health.major, &health};
    };
    auto a = side(r.attacker), d = side(r.defender);
    if (!r.attacker && r.attacking_district)
        a = {r.attacking_district->site.owner, game && game->IsMajor(r.attacking_district->site.owner)};
    if (r.district)
        d = r.type == Type::melee ? CityCombat::Side{r.defense.GetPlayer(), r.district_major}
            : CityCombat::Side{r.district->site.owner, game ? game->IsMajor(r.district->site.owner) : r.district_major};
    CityCombat::ApplyWarWeariness(weariness, era_warmonger_points, rules, r.location, r.type,
        r.GetVersusType(), r.wmd != UINT32_MAX, a, d, [&](Id id) { return game && game->IsMajor(id); });
}

} // namespace Simulation::MeleeOperations

namespace Simulation::RangedOperations {

// Linux XP2 RVA 0x213ceb0
bool Actor::IsCannotAttack() const {
    return cannot_attack;
}

// Linux XP2 RVA 0x2182390
bool Actor::CanAttack() const {
    return (Fortify::IsCombat(orders.unit) || orders.unit.religious_strength > 0) && !IsCannotAttack();
}

// Linux XP2 RVA 0x28e09a0
bool Actor::IsSuicide() const {
    return false;
}

// Linux XP2 RVA 0x28e11c0
Id Actor::GetPostCombatHeal() const {
    return post_combat_heal;
}

}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28e32b0
Simulation::RangedOperations::Hash Results::GetVersusType() const {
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

void Manager::BindMoveTo(Simulation::SkipTurn::MoveServices& moves) const {
    moves.test_target_attack = [this](const GameCore::Unit::Operations::Manager& m, const GameCore::Map::IInstance::Plot& p) {
        return TestAttackInto(actor(m.unit), &p);
    };
    moves.test_attack = [this](const GameCore::Unit::Operations::Manager& m, Simulation::PlotCoord p) {
        return TestAttackInto(actor(m.unit), p);
    };
    moves.attack = [this](GameCore::Unit::Operations::Manager& m, Simulation::PlotCoord p, bool& teleported) {
        AttackInto(actor(m.unit), p, &teleported);
    };
}

// Linux XP2 RVA 0x28ceef0
const Simulation::RangedOperations::Unit* Manager::GetBestReligiousDefender(const GameCore::Rules::Players::Shared::Instance& rules, Simulation::Movement::Occupants units,
                                           Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Id player, const Simulation::RangedOperations::Unit* a, Simulation::RangedOperations::Hash flags) const {
    const auto* view = player != -1 && rules.players.at(player).visibility
        ? &sight.visibility.GetVisibility(player) : nullptr;
    const Simulation::RangedOperations::Unit* best = nullptr;
    for (const auto* other : units) {
        if (!other || rules.delayed_death(*other) || other->owner == player ||
            (owner != -1 && other->owner != owner) || (!(flags & 8) && !Simulation::Fortify::IsCombat(*other)) ||
            (view && !view->IsVisible(&actor(*other).maintenance.unit)) ||
            ((flags & 4) && (!other->CanMove() || other->IsCargo()))) continue;
        if (Simulation::MeleeOperations::IsBetterReligiousDefenderThan(other, best, a)) best = other;
    }
    return best;
}

// Linux XP2 RVA 0x28c9d30
const Simulation::RangedOperations::Unit* Manager::GetBestReligiousDefender(const GameCore::Rules::Players::Shared::Instance& rules, Simulation::PlotCoord p,
                                           Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Id player, const Simulation::RangedOperations::Unit* a, Simulation::RangedOperations::Hash flags) const {
    return GetBestReligiousDefender(rules, rules.occupants(p, a ? a->layer : 3), owner, player, a, flags);
}

const Simulation::RangedOperations::Unit* Manager::melee_defender(const Simulation::RangedOperations::Actor& a, Simulation::PlotCoord target) const {
    const auto& unit = a.orders.unit;
    const Simulation::RangedOperations::Hash flags = Simulation::RangedOperations::CanAttackDomain(unit, 1) ? 9 : 0x19;
    return placement(a).GetBestDefender(target, -1, unit.owner, &unit, flags);
}

// Linux XP2 RVA 0x28cc330
bool Manager::TestAttackInto(const Simulation::RangedOperations::Actor& a, Simulation::PlotCoord target) const {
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
            return CanAttackTarget(a, actor(*d), Simulation::RangedOperations::Type::religious);
    }
    if (const auto* site = rules.GetEnemyDistrict(target, unit.owner); site && site->defensible)
        return CanAttackTarget(a, *site, Simulation::RangedOperations::Type::melee);
    const auto* defender = melee_defender(a, target);
    return defender && CanAttackTarget(a, actor(*defender), Simulation::RangedOperations::Type::melee);
}

// Linux XP2 RVA 0x28cc530
bool Manager::TestAttackInto(const Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const {
    return TestAttackInto(a, Simulation::PlotCoord{x, y});
}

// Linux XP2 RVA 0x28cc560
bool Manager::TestAttackInto(const Simulation::RangedOperations::Actor& a, const GameCore::Map::IInstance::Plot* plot) const {
    return plot && TestAttackInto(a, plot->location.x, plot->location.y);
}

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

namespace {

Combat::MeleeUnit member(const Actor& actor) {
    auto data = actor.maintenance.unit.health;
    const auto& unit = actor.orders.unit;
    data.remaining_moves_q8 = unit.GetMovesRemaining();
    data.embarked = unit.embarked;
    data.can_fight_embarked = unit.fight_while_embarked;
    data.ignore_rivers = unit.ignore_rivers;
    data.ignore_shores = unit.ignore_shores;
    data.fortify_turns = Fortify::GetFortifyTurns(actor.orders.operations);
    data.delayed_death |= actor.orders.operations.IsDelayedDeath();
    return data;
}

void prepare(Actor& a) {
    Fortify::SetFortifyTurns(a.orders.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.orders.SetAutomateType(-1);
}

} // namespace

}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28cf3f0
bool Manager::GenerateReligiousCombatResults(Results* r, GameCore::Random* random, bool execution) const {
    if (!r || r->GetVersusType() != 0x58e7998b) return false;
    return GenerateReligiousUnitVsUnitCombatResults(*r, random, execution);
}

// Linux XP2 RVA 0x28d5000
bool Manager::GenerateReligiousUnitVsUnitCombatResults(Results& r, GameCore::Random* random, bool execution) const {
    if (!religious) throw std::invalid_argument("missing religious combat rules");
    const auto& rules = placement(*r.attacker);
    const auto ids = layers.empty() ? std::span(&rules.layer, 1) : std::span(layers);
    const auto& attacker = r.attacker->orders.unit;
    const auto& defender = r.defender->orders.unit;
    const auto* target = rules.map().GetPlot(r.location);
    const auto* occupied = rules.map().GetPlot(r.defender->orders.operations.location);
    Simulation::Combat::MemberDamage a{{Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(attacker.religious_strength) << 8)}};
    Simulation::Combat::MemberDamage d{{Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(defender.religious_strength) << 8)}};
    r.type = Simulation::RangedOperations::Type::religious;
    emit(Simulation::RangedOperations::Step::propose, r);
    auto attacking = Simulation::RangedOperations::member(*r.attacker);
    auto defending = Simulation::RangedOperations::member(*r.defender);
    // Reuse common wounds, fuel and unit bonuses. Physical terrain, river,
    // amphibious and adjacency calculations do not enter this exchange.
    attacking.combat_adjacency = defending.combat_adjacency = false;
    Simulation::Combat::MeleeContext context;
    context.pass_results_to_modifiers = !execution;
    if (modifiers) {
        const auto extra = modifiers(r);
        context.other_attack_q8 = extra.other_attack_q8;
        context.other_defense_q8 = extra.other_defense_q8;
    }
    if (!attacking.delayed_death && !defending.delayed_death) {
        Simulation::RangedOperations::Hash bonus = religious->GetTerritoryBonus(*r.attacker, occupied, r.type);
        bonus += Simulation::MeleeOperations::GetReligiousFlankingBonus(rules, *r.attacker, occupied);
        bonus += religious->GetPlayerReligionSpecificReligionCombatBonus(attacker, r.type);
        context.other_attack_q8 = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(context.other_attack_q8) + bonus);
    }
    a.strength.modifier_q8 = Simulation::Combat::GetAttackStrengthModifier(attacking, defending, context);
    if (!(defending.formation_class == Simulation::Combat::FormationClass::support && !defending.GetCombat() &&
          !defending.anti_air_combat) && !(defending.embarked && !defending.can_fight_embarked && !execution)) {
        Simulation::RangedOperations::Hash bonus = religious->GetTerritoryBonus(*r.defender, occupied, r.type);
        context.plot_defense = religious->GetReligiousTerrainBonus(rules, target, ids);
        bonus += Simulation::MeleeOperations::GetReligiousSupportBonus(rules, *r.defender);
        bonus += religious->GetPlayerReligionSpecificReligionCombatBonus(defender, r.type);
        context.other_defense_q8 = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(context.other_defense_q8) + bonus);
    }
    d.strength.modifier_q8 = Simulation::Combat::GetDefenseStrengthModifier(defending, attacking, context);
    emit(Simulation::RangedOperations::Step::forget, r);
    d.damage_to = Simulation::Combat::CalculateUnitVsUnitDamage(d.strength, a.strength, random);
    a.damage_to = Simulation::Combat::CalculateUnitVsUnitDamage(a.strength, d.strength, random);
    const auto& ah = r.attacker->maintenance.unit.health;
    const auto& dh = r.defender->maintenance.unit.health;
    d.final_damage_to = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(dh.damage) + Simulation::RangedOperations::Hash(d.damage_to));
    a.final_damage_to = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(ah.damage) + Simulation::RangedOperations::Hash(a.damage_to));
    if (d.final_damage_to >= dh.max_damage && a.final_damage_to >= ah.max_damage) {
        const bool save_defender = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(a.final_damage_to) - Simulation::RangedOperations::Hash(ah.max_damage)) >
                                   Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(d.final_damage_to) - Simulation::RangedOperations::Hash(dh.max_damage));
        auto& saved = save_defender ? d : a;
        const auto& health = save_defender ? dh : ah;
        saved.final_damage_to = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(health.max_damage) - 1);
        saved.damage_to = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(saved.final_damage_to) - Simulation::RangedOperations::Hash(health.damage));
    }
    // Both rolls use the full Q8 modifier. The stored member gets AsInt.
    a.strength.modifier_q8 &= ~255;
    d.strength.modifier_q8 &= ~255;
    r.attack.StoreHit(a);
    r.defense.StoreHit(d);
    r.attack.maximum = ah.max_damage;
    r.defense.maximum = dh.max_damage;
    r.advances = Simulation::MeleeOperations::GetDefenderCount(rules, r.location, defender.owner, true, ids) < 2;
    r.retaliates = true;
    return true;
}

// Linux XP2 RVA 0x28d56a0
void Manager::ResolveReligiousCombat(const Results& r) const {
    if (r.GetVersusType() == 0x58e7998b) ResolveReligiousUnitVsUnitCombat(r);
}

// Linux XP2 RVA 0x28ddac0
void Manager::ResolveReligiousUnitVsUnitCombat(const Results& r) const {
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
        Simulation::Combat::ChangeDamage(defender, r.defense.damage_to, a->orders.unit.owner, health);
        Simulation::Combat::ChangeDamage(attacker, r.attack.damage_to, d->orders.unit.owner, health);
        const bool lost = attacker.IsDead();
        if (lost || defender.IsDead()) {
            const auto& victim = (lost ? a : d)->xp.state.unit;
            if (Simulation::RangedOperations::Hash(victim.religion.IsRelicUponDeath()) == Simulation::Relics::martyred_apostle) {
                if (religious && religious->actions.relics)
                    religious->actions.relics(victim.owner).CreateRelic(lost ? source : target, Simulation::Relics::martyred_apostle);
                else emit(Simulation::RangedOperations::Step::create_relic, r);
            }
            emit(lost ? Simulation::RangedOperations::Step::attacker_defeated : Simulation::RangedOperations::Step::defeated, r);
            emit(lost ? Simulation::RangedOperations::Step::attacker_death_notice : Simulation::RangedOperations::Step::death_notice, r);
        } else if (sight.units.game.config.IsAnyMultiplayer()) {
            emit(Simulation::RangedOperations::Step::multiplayer_notice, r);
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
        const auto delta = Simulation::RangedOperations::Id(0u - Simulation::RangedOperations::Hash(melee_move_cost(*a, target)));
        moves.player.ChangeFormationMovesRemaining(m.unit.formation.value(), delta, moves.reports);
        const auto& rules = placement(*a);
        bool obstructs = false;
        const auto units = rules.occupants(target, m.unit.layer);
        if (!rules.HasVisibleEnemyUnit(&group.formation, units, &obstructs) && r.GetAttackerAdvances() &&
            !Simulation::MeleeOperations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) {
            Simulation::SkipTurn::MoveExecution execution(m);
            if (r.individual_placement) execution.SetFormation(target, 1, 0);
            else {
                execution.SetFormation(target, 3, 1);
                group.CompleteMovement();
            }
        }
    }
    a->maintenance.unit.SetEligibleToHeal(m.unit.can_heal_after_action);
}

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

// Linux XP2 RVA 0x2bc95d0
Id PlotDefense::GetDefenseModifier(const PlotYield::Plot& plot) const {
    if (plot.terrain == -1) return 0;
    const auto base = terrains.at(plot.terrain);
    return plot.feature == -1 ? base : Id(Hash(base) + Hash(features.at(plot.feature)));
}

}

namespace GameCore::Combat {

// The capture chance query only supplies localized preview text.
// Linux XP2 RVA 0x28cf960
void Manager::GenerateMeleeUnitVsUnitCombatResults(Results& r, GameCore::Random* random) const {
    r.type = Simulation::RangedOperations::Type::melee;
    auto a = Simulation::RangedOperations::member(*r.attacker);
    auto d = Simulation::RangedOperations::member(*r.defender);
    a.domain = r.attacker->orders.unit.GetDomain();
    d.domain = r.defender->orders.unit.GetDomain();
    const bool civilian = d.formation_class == Simulation::Combat::FormationClass::civilian;
    const auto& rules = placement(*r.attacker);
    auto& units = sight.units;
    Simulation::Combat::CombatMap live{rules.map(), units.occupants, units,
        r.attacker->orders.operations.location, r.defender->orders.operations.location, r.location};
    const auto* target = rules.map().GetPlot(r.location);
    if (!civilian) emit(Simulation::RangedOperations::Step::propose, r);
    auto context = !civilian && modifiers ? modifiers(r) : Simulation::Combat::MeleeContext{};
    context.pass_results_to_modifiers = !r.execution;
    context.has_target_plot = target != nullptr;
    context.has_attacker_plot = rules.map().IsPlot(live.attacker);
    context.has_defender_plot = rules.map().IsPlot(live.defender);
    if (!context.world && context.adjacent_to_attacker.empty() && context.adjacent_to_defender.empty())
        context.world = &live;
    if (auto* service = Simulation::RangedOperations::CombatProposalsFor(*this)) context.proposals = service;
    if (target && a.embarked) {
        const auto* cities = territory ? territory : (conquest ? &conquest->transfers : nullptr);
        if (cities) context.coastal_land = cities->cities.IsCoastalLand(*target, -1);
    }
    if (target && !civilian) {
        if (plot_defense) context.plot_defense = plot_defense->GetDefenseModifier(sight.tiles.plots.at(target->index));
        if (context.has_attacker_plot && !context.river_crossing) {
            const Simulation::Terrain::Edges edges{.river_crossings = rules.plot(r.location).river_crossings};
            context.river_crossing = edges.IsRiverCrossing(rules.map().GetDirectionToPlot(r.location, live.attacker));
        }
    }

    // The operation writes the damage fields before XP and the occupant query.
    const auto damage = Simulation::Combat::GenerateMeleeDamage(a, d, context, random);
    if (!civilian) emit(Simulation::RangedOperations::Step::forget, r);
    r.SetDamageTo(Simulation::RangedOperations::Slot::defender, damage.defender.damage_to);
    r.SetDamageFrom(Simulation::RangedOperations::Slot::defender, damage.attacker.damage_to);
    r.SetFinalDamageTo(Simulation::RangedOperations::Slot::defender, damage.defender.final_damage_to);
    r.SetDamageTo(Simulation::RangedOperations::Slot::attacker, damage.attacker.damage_to);
    r.SetFinalDamageTo(Simulation::RangedOperations::Slot::attacker, damage.attacker.final_damage_to);
    r.SetCombatStrength(Simulation::RangedOperations::Slot::attacker, damage.attacker.strength.base_q8 >> 8);
    r.SetCombatStrength(Simulation::RangedOperations::Slot::defender, damage.defender.strength.base_q8 >> 8);
    r.SetStrengthModifier(Simulation::RangedOperations::Slot::attacker, damage.attacker.strength.modifier_q8 >> 8);
    r.SetStrengthModifier(Simulation::RangedOperations::Slot::defender, damage.defender.strength.modifier_q8 >> 8);
    r.SetMaxHitPoints(Simulation::RangedOperations::Slot::attacker, damage.attacker_max);
    r.SetMaxHitPoints(Simulation::RangedOperations::Slot::defender, damage.defender_max);
    // Both checks at 0x28cffee and 0x28d003d use the defender's full cumulative damage.
    const bool kill = damage.defender.final_damage_to >= 100;
    r.SetExperience(Simulation::RangedOperations::Slot::defender, Simulation::RangedOperations::CalculateExperienceEarned(r, false, kill));
    r.SetExperience(Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::CalculateExperienceEarned(r, true, kill));
    const auto ids = layers.empty() ? std::span(&rules.layer, 1) : std::span(layers);
    r.SetAttackerAdvances(Simulation::MeleeOperations::GetDefenderCount(rules, r.location, d.owner, false, ids) < 2);
    r.SetDefenderRetaliates(damage.retaliates);
}

// Linux XP2 RVA 0x28cf1c0
bool Manager::GenerateMeleeCombatResults(Results* r, GameCore::Random* random) const {
    if (!r) return false;
    const auto versus = r->GetVersusType();
    if (versus == 0xc2f3d823) GenerateMeleeUnitVsDistrictCombatResults(*r, random);
    else if (versus == 0x58e7998b) GenerateMeleeUnitVsUnitCombatResults(*r, random);
    else return false;
    return true;
}

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

// Linux XP2 RVA 0x2c29090
Id Actor::GetBonusPointsPerKill(Id type) const {
    return Hash(type) < points_per_kill.size() ? points_per_kill[type] : 0;
}

// Linux XP2 RVA 0x2c29120
Id Actor::GetBonusPointsPerKillStrength(Id type) const {
    return Hash(type) < points_per_strength.size() ? points_per_strength[type] : 0;
}

// Linux XP2 RVA 0x2c28450
Id Actor::GetEra(const Initialization::StartingGrants& units) const {
    return UnitEra(units, xp.state.unit.type, orders.unit.owner);
}

// Linux XP2 RVA 0x26adee0
Id GetEraOfPrereqs(const Initialization::StartingGrants& units, Id type) {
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

Id UnitEra(const Initialization::StartingGrants& units, Id type, Id owner) {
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

}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28ca910
void Manager::AwardPostCombatEffects(const Results& r) const {
    auto& units = sight.units;
    const bool eligible = r.type == Simulation::RangedOperations::Type::melee || r.type == Simulation::RangedOperations::Type::ranged || r.type == Simulation::RangedOperations::Type::air ||
                        r.type == Simulation::RangedOperations::Type::bombard || r.type == Simulation::RangedOperations::Type::religious;
    const bool pair = eligible && r.GetVersusType() == 0x58e7998b;
    const auto dead = [](const Simulation::RangedOperations::Actor* actor) { return actor->maintenance.unit.health.IsDead(); };
    auto* winner = pair && dead(r.attacker) ? r.defender : pair && dead(r.defender) ? r.attacker : nullptr;
    if (winner) {
        auto* loser = winner == r.attacker ? r.defender : r.attacker;
        const auto origin = winner->orders.operations.location;
        Simulation::RangedOperations::Id strength = Simulation::RangedOperations::member(*loser).GetCombat();
        const Simulation::RangedOperations::Id faith = loser->orders.unit.religious_strength;
        const Simulation::RangedOperations::Id owner = winner->orders.unit.owner;
        const Simulation::RangedOperations::Id defeated = loser->orders.unit.owner;
        const auto bonuses = victory.find(owner);
        const auto* bonus = bonuses == victory.end() ? nullptr : &bonuses->second;
        const auto scaled = [&](Simulation::RangedOperations::Id percent) {
            return units.AdjustForGameSpeed(Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(strength) * Simulation::RangedOperations::Hash(percent)) / 100);
        };
        const auto whole = [](Simulation::RangedOperations::Id amount) { return Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(amount) << 8); };
        if (people && bonus && bonus->points) {
            auto& points = *bonus->points;
            for (Simulation::RangedOperations::Id i = 0; i < Simulation::RangedOperations::Id(people->classes.size()); ++i) {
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
        emit(Simulation::RangedOperations::Step::kill_points, r);
        if (const auto heal = winner->GetPostCombatHeal(); heal > 0)
            winner->maintenance.unit.health.ChangeDamage(-heal, health);

        auto* cities = territory ? territory : (conquest ? &conquest->transfers : nullptr);
        const auto* plot = units.game.map->GetPlot(winner->orders.operations.location);
        const auto* loyalty = cities ? cities->pressure.find(owner) : nullptr;
        if (loyalty && plot) {
            const auto key = cities->cities.plots.at(plot->index).purchased;
            if (auto* city = key ? cities->Find(*key) : nullptr) {
                Simulation::RangedOperations::Id amount = city->key.owner == owner ? loyalty->GetPostCombatLocalLoyalty() :
                    city->key.owner == defeated ? loyalty->GetPostCombatForeignLoyalty() : 0;
                if (amount && cities->eras && GameCore::Player::Eras{*cities->eras, defeated}.HasGoldenAge())
                    amount = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(amount) + Simulation::RangedOperations::Hash(loyalty->GetAdditionalGoldenAgePostCombatLoyalty()));
                if (amount) city->identity.ChangeLoyalty(cities->pressure, whole(amount));
            }
        }
        if (dead(r.attacker) || dead(r.defender)) {
            if (religious && (r.type == Simulation::RangedOperations::Type::religious || r.defender->orders.unit.religious_strength > 0 ||
                              winner->xp.state.unit.religion.IsLandVictorySpread()))
                religious->spread(*winner, *loser, origin);
            if (auto* service = Simulation::RangedOperations::CombatProposalsFor(*this)) {
                const auto id = service->ProposeCombat({r.attacker->maintenance.unit.health,
                    r.defender->maintenance.unit.health, units.game.map->GetPlot(r.location),
                    Simulation::Combat::CombatType(r.type)});
                if (const auto* proposal = service->GetCombatInfo(id)) {
                    const auto& eras = units.techs.eras;
                    const auto chronology = [&](const Simulation::RangedOperations::Actor& a) {
                        const Simulation::RangedOperations::Id era = a.GetEra(units);
                        return Simulation::RangedOperations::Hash(era) < eras.size() ? eras[era].chronology : INT32_MIN;
                    };
                    const bool earlier = chronology(*winner) > chronology(*loser);
                    for (const auto& reward : proposal->GetPostCombatYields(owner)) {
                        // XP2 overwrites the running strength before even testing the era.
                        if (reward.religious) strength = faith > 0 ? faith : -100;
                        if (reward.earlier_era_only && !earlier) continue;
                        const Simulation::RangedOperations::Id amount = scaled(reward.percent_defeated_strength);
                        if (amount > 0) units.GrantYield(owner, reward.yield, whole(amount), sight.tiles.defs.types);
                    }
                }
                service->ForgetCombat(id);
            }
        }
    }
    // Member flag zero requests a second, non-preview search, including air support.
    const auto retreat = [&](Simulation::RangedOperations::Actor* actor, bool flag) {
        if (!actor || !flag) return;
        const auto& key = actor->xp.state.unit;
        auto* unit = units.players.at(key.owner).FindByID(key.id);
        if (!unit) return;
        const auto destination = find_retreat ? find_retreat(*actor, false)
                                              : FindRetreatWhenKilledPlot(actor, false);
        if (destination.IsValid()) units.Set(*unit, destination, 0, 0);
    };
    for (Simulation::RangedOperations::Slot slot : {Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::defender, Simulation::RangedOperations::Slot::interceptor, Simulation::RangedOperations::Slot::anti_air})
        retreat(r.GetUnit(slot), r.GetCombatMember(slot)->GetFlag(0));
    emit(Simulation::RangedOperations::Step::post_combat, r);
}

Simulation::RangedOperations::Id Manager::melee_move_cost(Simulation::RangedOperations::Actor& a, Simulation::PlotCoord target) const {
    auto& m = a.orders;
    auto& moves = *m.moves;
    auto& group = *m.formation;
    auto& player = moves.player;
    const auto from = m.operations.location;
    auto step = moves.edge(from, target);
    step.moves = {group.formation.GetBaseMoves(player.units, step.to.water ? 0 : -1),
                  Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(group.formation.GetMaxMoves(player.units)) << 8), 0};
    return step.MovementCost(moves.slowed_by_zoc(from, target, target));
}

// Placement portion of ResolveMeleeUnitVsUnitCombat. The movement cost is
// evaluated even if the destination remains occupied by another defender.
void Manager::advance(const Results& r, Simulation::PlotCoord target, bool captured) const {
    auto& a = *r.attacker;
    auto& m = a.orders;
    Simulation::SkipTurn::MoveExecution execution(m);
    auto& moves = *m.moves;
    auto& group = *m.formation;
    auto& player = moves.player;
    const auto from = m.operations.location;
    const auto delta = Simulation::RangedOperations::Id(0u - Simulation::RangedOperations::Hash(melee_move_cost(a, target)));
    const auto& rules = placement(a);
    const auto list = rules.occupants(target, rules.layer);
    bool obstructs = false;
    if (!r.GetAttackerAdvances() || (rules.HasVisibleEnemyUnit(&group.formation, list, &obstructs) && obstructs) ||
        Simulation::MeleeOperations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) {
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
        if (!rules.delayed_death(*other) && !Simulation::Fortify::IsCombat(*other) &&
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
        if (captured && Simulation::Fortify::IsCombat(*other)) stay = true;
    }
    if (stay || !r.individual_placement) {
        execution.SetFormation(stay ? from : target, 3, 1);
        group.CompleteMovement();
    } else {
        std::vector<GameCore::Unit::Operations::Manager*> members;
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
void Manager::ResolveMeleeUnitVsUnitCombat(const Results& r) const {
    auto* a = r.attacker;
    auto* d = r.defender;
    const auto& map = *sight.units.game.map;
    const auto* plot = map.GetPlot(r.location);
    if (!plot && d) plot = map.GetPlot(d->orders.operations.location);
    bool captured = false;
    if (a && d && plot && Simulation::Fortify::IsCombat(d->orders.unit)) {
        auto& attacker = a->maintenance.unit.health;
        auto& defender = d->maintenance.unit.health;
        const auto owner = a->orders.unit.owner;
        const auto enemy = d->orders.unit.owner;
        Simulation::Combat::ChangeDamage(defender, r.defense.damage_to, owner, health);
        Simulation::Combat::ChangeDamage(attacker, r.attack.damage_to, enemy, health);
        d->xp.state.ChangeExperience(r.defense.xp);
        a->xp.state.ChangeExperience(r.attack.xp);
        if (joint_war_xp) {
            joint_war_xp(enemy, owner, r.location, r.defense.xp);
            joint_war_xp(owner, enemy, r.location, r.attack.xp);
        }
        if (attacker.IsDead()) {
            if (Simulation::RangedOperations::Hash(a->xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Simulation::RangedOperations::Step::create_relic, r);
            emit(Simulation::RangedOperations::Step::attacker_defeated, r);
            emit(Simulation::RangedOperations::Step::attacker_death_notice, r);
        } else if (defender.IsDead()) {
            if (Simulation::RangedOperations::Hash(d->xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Simulation::RangedOperations::Step::create_relic, r);
            emit(Simulation::RangedOperations::Step::defeated, r);
            emit(Simulation::RangedOperations::Step::propose_melee, r);
            captured = capture_allowed && capture_allowed(r) &&
                d->orders.unit.domain == a->orders.unit.domain && try_capture(r) == 1;
            if (!captured) emit(Simulation::RangedOperations::Step::death_notice, r);
            emit(Simulation::RangedOperations::Step::forget_melee, r);
        } else if (sight.units.game.config.IsAnyMultiplayer()) {
            emit(Simulation::RangedOperations::Step::multiplayer_notice, r);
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
void Manager::ResolveMeleeUnitVsDistrictCombat(const Results& r) const {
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
        Simulation::Combat::ChangeDamage(unit, r.attack.damage_to, enemy, health);
        if (r.defense.outer > 0 && d->damage.outer_max > 0)
            Simulation::RangedOperations::ChangeDamage(d, r.defense.outer, Simulation::TurnDistrict::outer, owner, m.context.turn);
        Simulation::RangedOperations::ChangeDamage(d, r.defense.damage_to, Simulation::TurnDistrict::garrison, owner, m.context.turn);
        a.xp.state.ChangeExperience(r.attack.xp);
        // The award at 0x28d79f5 passes member one even though the attacker earned XP.
        if (joint_war_xp) joint_war_xp(enemy, owner, r.location, r.defense.xp);
        if (unit.IsDead()) {
            if (Simulation::RangedOperations::Hash(a.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Simulation::RangedOperations::Step::create_relic, r);
            emit(Simulation::RangedOperations::Step::attacker_defeated, r);
            emit(Simulation::RangedOperations::Step::attacker_death_notice, r);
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
    const auto delta = Simulation::RangedOperations::Id(0u - Simulation::RangedOperations::Hash(melee_move_cost(a, target)));
    moves.player.ChangeFormationMovesRemaining(m.unit.formation.value(), delta, moves.reports);
    const auto& rules = placement(a);
    auto& group = *m.formation;
    const auto list = rules.occupants(target, rules.layer);
    if (!r.GetAttackerAdvances() || rules.HasVisibleEnemyUnit(&group.formation, list) ||
        Simulation::MeleeOperations::IsEnemyDefensibleDistrict(rules, target, m.unit.owner)) return;
    Simulation::SkipTurn::MoveExecution execution(m);
    if (r.individual_placement) execution.SetFormation(target, 1, 0);
    else {
        execution.SetFormation(target, 3, 1);
        group.CompleteMovement();
    }
}

// Linux XP2 RVA 0x28d5540
void Manager::ResolveMeleeCombat(const Results& r) const {
    const auto versus = r.GetVersusType();
    if (versus == 0xc2f3d823) ResolveMeleeUnitVsDistrictCombat(r);
    else if (versus == 0x58e7998b) ResolveMeleeUnitVsUnitCombat(r);
}

// Linux XP2 RVA 0x28c9790
bool Manager::AttackInto(Simulation::RangedOperations::Actor& a, Simulation::PlotCoord target, bool* teleported) const {
    auto& m = a.orders;
    const auto& rules = placement(a);
    const bool theology = m.unit.religious_strength > 0;
    const auto* site = theology ? nullptr : rules.GetEnemyDistrict(target, m.unit.owner);
    const bool defensible = site && site->defensible;
    const auto* defender = theology ? GetBestReligiousDefender(rules, target, -1, m.unit.owner, &m.unit, 8)
                                   : (defensible ? nullptr : melee_defender(a, target));
    if (!defensible && !defender) return false;
    if (theology && other_attack) return other_attack(a, target, Simulation::RangedOperations::Type::religious, teleported);
    if (theology && !religious) throw std::invalid_argument("missing religious combat rules");
    if (!m.moves || !m.formation)
        throw std::invalid_argument("melee attack needs the attacker's movement services and formation");
    Results r;
    if (defensible) {
        if (!district) throw std::invalid_argument("missing melee district binding");
        if (!GenerateCombatResults(Simulation::RangedOperations::Type::melee, &a, &district(*site), r)) return false;
    } else {
        auto& d = actor(*defender);
        d.orders.SetAutomateType(-1);
        if (!GenerateCombatResults(theology ? Simulation::RangedOperations::Type::religious : Simulation::RangedOperations::Type::melee, &a, &d, r)) return false;
    }
    Simulation::RangedOperations::prepare(a);
    if (!theology && defender && !Simulation::Fortify::IsCombat(*defender)) {
        auto& d = *r.defender;
        if (!m.moves->captures.try_capture(d.orders, m, target)) {
            if (Simulation::RangedOperations::Hash(d.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7)
                emit(Simulation::RangedOperations::Step::create_relic, r);
            Simulation::Combat::ChangeDamage(d.maintenance.unit.health, 100, m.unit.owner, health);
            emit(Simulation::RangedOperations::Step::defeated, r);
            emit(Simulation::RangedOperations::Step::death_notice, r);
            AwardPostCombatEffects(r);
        }
        const auto& validator = m.moves->placement_rules
            ? m.moves->placement_rules->Validator() : m.moves->validate;
        (void)m.formation->formation.IsValidLocation(m.moves->player.units, target, 1, nullptr,
                                                     INT32_MAX, {}, validator);
        if (!rules.HasVisibleEnemyUnit(&m.formation->formation, rules.occupants(target, m.unit.layer)))
            Simulation::SkipTurn::MoveExecution(m).MoveTo(target, 0);
        return true;
    }
    m.CompleteMovement();
    ResolveCombat(r);
    if (teleported && r.attack.GetFlag(0)) *teleported = true;
    return true;
}

// Linux XP2 RVA 0x28cc2b0
bool Manager::AttackInto(Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y, bool* teleported) const {
    return AttackInto(a, Simulation::PlotCoord{x, y}, teleported);
}

// Linux XP2 RVA 0x28cc2f0
bool Manager::AttackInto(Simulation::RangedOperations::Actor& a, const GameCore::Map::IInstance::Plot* plot, bool* teleported) const {
    return plot && AttackInto(a, plot->location, teleported);
}

} // namespace GameCore::Combat
