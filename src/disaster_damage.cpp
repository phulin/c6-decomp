#include "c6/disaster_damage.hpp"
#include "c6/diplomacy_state.hpp"
#include "c6/fallout.hpp"
#include "c6/weather.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::random_events {

// Linux XP2 RVA 0x2a12d70
DamageByPlayer::DamageByPlayer() : counts{} {}

// Maintain the aggregate view used by event history and external damage handlers.
void DamageByPlayer::add_count(Id player, Id slot, Id amount) {
    if (static_cast<Hash>(player) >= counts.size()) return;
    auto& value = counts[player].at(slot);
    value = static_cast<Id>(static_cast<Hash>(value) + amount);
    auto& summary = totals[player];
    summary.tiles = GetAffectedTilesCount(player);
    summary.population = GetKilledPopCount(player);
    summary.units = GetKilledUnitsCount(player);
}

// Linux XP2 RVA 0x2a12ee0
Id DamageByPlayer::GetAffectedTilesCount(Id player) const {
    if (static_cast<Hash>(player) >= counts.size()) return 0;
    Hash sum = 0;
    // Both 0x2a12f66 and 0x2a12fb4 read slot two.
    for (Id slot : {0, 1, 4, 5, 2, 11, 15, 2, 17}) sum += counts[player][slot];
    return static_cast<Id>(sum);
}

// Linux XP2 RVA 0x2a12ff0
Id DamageByPlayer::GetKilledPopCount(Id player) const {
    return static_cast<Hash>(player) < counts.size() ? counts[player][6] : 0;
}

// Linux XP2 RVA 0x2a13020
Id DamageByPlayer::GetKilledUnitsCount(Id player) const {
    if (static_cast<Hash>(player) >= counts.size()) return 0;
    const auto& row = counts[player];
    return static_cast<Id>(static_cast<Hash>(row[8]) + row[9] + row[7] + row[16]);
}

// Linux XP2 RVA 0x2a130b0
void DamageByPlayer::AdjustFertility(Id player, Id amount) {
    if (static_cast<Hash>(player) >= counts.size()) return;
    auto& value = counts[player][13];
    value = static_cast<Id>(static_cast<Hash>(value) + amount);
    totals[player].fertility = value;
}

// Linux XP2 RVA 0x2a130e0
Id DamageByPlayer::GetFertilityAdded(Id player) const {
    return static_cast<Hash>(player) < counts.size() ? counts[player][13] : 0;
}

// Linux XP2 RVA 0x2a13110
const std::vector<Id>& DamageByPlayer::GetDistrictsPillaged() const {
    return districts;
}

// Linux XP2 RVA 0x2a12df0
void DamageByPlayer::SendSignal(const Manager& manager, Id event) const {
    const auto& effects = manager.effects;
    if (effects.damage_signal) effects.damage_signal(event, *this);
    if (!effects.player_damage) return;
    const auto& majors = manager.weather ? manager.weather->alive_majors : manager.alive_majors;
    for (Id player : majors) {
        const auto it = totals.find(player);
        const auto damage = it == totals.end() ? Damage{} : it->second;
        effects.player_damage(event, player, damage.tiles, damage.population, damage.units);
    }
}

} // namespace c6::random_events

namespace c6::disaster_damage {
namespace {

Id resolve(const std::function<Id(Id)>& index, Id key) {
    return index ? index(key) : key;
}

Id roll(Id low, Id high, Random& random) {
    const auto bound = static_cast<std::uint16_t>(static_cast<Hash>(high) - low);
    return static_cast<Id>(static_cast<Hash>(low) + random.Get(bound));
}

} // namespace

void Manager::Bind() {
    if (events.climate.map != &builder.yields || &builder.game != &lifetime.world)
        throw std::logic_error("disaster damage managers must share the map and roster");
    auto player = [this](Id id) -> const initialization::Player* {
        if (static_cast<Hash>(id) > initialization::Initializer::scratch_id) return nullptr;
        return builder.game.grants.game.GetPlayer(id);
    };
    if (!immune) immune = [this, player](Id owner, Id event) {
        const auto* state = player(owner);
        return state && state->GetRandomEventNoUnitDamage(event, events.event_index);
    };
    if (!opposing_percent) opposing_percent = [this, player](Id owner, Id event) {
        const auto* state = player(owner);
        return state ? state->GetRandomEventModifiedDamageOpposingPlayer(event, events.event_index) : 0;
    };
    if (!events.effects.avoids) events.effects.avoids = [this](Id plot, Id event) {
        return AvoidsRandomEvent(plot, event);
    };
    if (!events.effects.notify_avoided) events.effects.notify_avoided = [this](Id plot, Id event) {
        AvoidsRandomEventNotification(plot, event);
    };
    events.effects.deal_damage = [this](Id rule, Id plot, DamageByPlayer& damage, Random& random) {
        DealEventDamage(rule, plot, damage, random);
    };
}

// Linux XP2 RVA 0x2de5ee0
bool Manager::AvoidsRandomEvent(Id plot, Id event) const {
    if (!random_events::detail::find_event(events, resolve(events.event_index, event))) return false;
    if (!builder.yields.map.GetPlot(plot)) return false;
    const auto& game = builder.game.grants.game;
    for (Id id : game.GetAliveMajors()) {
        if (id == builder.yields.plots.at(plot).owner)
            return game.players.at(id).GetAvoidedRandomEvents(event);
    }
    return false;
}

// Linux XP2 RVA 0x2de9340
void Manager::AvoidsRandomEventNotification(Id plot, Id event) const {
    if (!random_events::detail::find_event(events, resolve(events.event_index, event))) return;
    const auto& game = builder.game.grants.game;
    (void)game.GetCurrentGameTurn();
    const auto* tile = builder.yields.map.GetPlot(plot);
    if (!tile) return;
    for (Id owner : game.GetAliveMajors()) {
        if (owner != builder.yields.plots.at(plot).owner ||
            !game.players.at(owner).GetAvoidedRandomEvents(event)) continue;
        for (Id recipient : game.GetAliveMajors()) {
            if (game.visibility && game.visibility->GetVisibility(recipient).IsRevealed(tile->location)
                && report_avoidance)
                report_avoidance(recipient, 0x2dbbe750, tile->location, event, owner);
        }
    }
}

Record* Manager::city_at(Id plot) const {
    const auto& tile = builder.yields.plots.at(plot);
    auto& players = builder.game.players;
    const auto player = players.find(tile.owner);
    if (player == players.end()) return nullptr;
    auto& cities = player->second.cities;
    const auto city = cities.find(tile.city_id);
    return city == cities.end() ? nullptr : &city->second;
}

bool Manager::protected_city(const Record& city) const {
    const auto* governor = assigned ? assigned(city.key) : nullptr;
    return governor && governor->IsEstablished() && governor->GetPreventStructuralDamage();
}

DistrictWork* Manager::district_at(Id plot) const {
    const auto it = districts.find(plot);
    return it == districts.end() ? nullptr : it->second;
}

Id Manager::change_improvement(Id plot, Id& owner, bool destroy, std::optional<Id> event) {
    auto& tile = builder.yields.plots.at(plot);
    if (tile.owner == -1 || tile.improvement == -1) return 0;
    if (event && !builder.IsDroughtRelatedImprovement(resolve(events.event_index, *event),
                                                      tile.improvement)) return 0;
    const auto* city = city_at(plot);
    if (!city || protected_city(*city)) return 0;
    if (destroy) {
        if (!event) {
            const Id type = builder.GetImprovementReference(tile.improvement);
            if (type == -1) return 0;
            // The one-argument overload discards the owner even on success.
            if (resistant.contains(type)) return PillageImprovement(plot);
        }
        builder.SetImprovementType(builder.yields.map.GetPlot(plot), -1, -1, -1, false);
    } else {
        tile.pillaged = true;
        if (improvement_pillaged) improvement_pillaged(plot);
    }
    owner = tile.owner;
    return 1;
}

// Linux XP2 RVA 0x2a102b0
Id Manager::PillageImprovement(Id plot, Id& owner) {
    return change_improvement(plot, owner, false, {});
}

// Linux XP2 RVA 0x2a103a0
Id Manager::DestroyImprovement(Id plot, Id& owner) {
    return change_improvement(plot, owner, true, {});
}

// Linux XP2 RVA 0x2a10500
Id Manager::PillageSpecifiedImprovement(Id plot, Id event, Id& owner) {
    return change_improvement(plot, owner, false, event);
}

// Linux XP2 RVA 0x2a10e40
Id Manager::DestroySpecifiedImprovement(Id plot, Id event, Id& owner) {
    return change_improvement(plot, owner, true, event);
}

// Linux XP2 RVA 0x2a125c0
Id Manager::PillageImprovement(Id plot) {
    Id owner = -1;
    return PillageImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a125d0
Id Manager::DestroyImprovement(Id plot) {
    Id owner = -1;
    return DestroyImprovement(plot, owner);
}

// Linux XP2 RVA 0x28647f0
Id Manager::GetWonderAtLocation(const CityBuildings& city, Id plot) const {
    for (Id i = 0; i < std::ssize(buildings); ++i) {
        if (buildings[i].wonder && city.HasBuilding(i) && city.GetBuildingLocation(i) == plot)
            return i;
    }
    return -1;
}

// Linux XP2 RVA 0x2920650
Id Manager::GetFirstPillagableBuilding(const Record& city, const DistrictWork& district) const {
    if (district.combat && district.combat->garrison_max > 0) return -1;
    if (builder.yields.defs.districts.at(district.state.type).internal_only) return -1;
    std::vector<Id> local;
    (void)city.buildings.GetBuildingsAtLocation(district.plot, local);
    Id best = -1, cost = -1;
    for (Id type : local) {
        if (city.buildings.IsPillaged(type)) continue;
        const Id candidate = buildings.at(type).cost;
        if (candidate > cost) {
            best = type;
            cost = candidate;
        }
    }
    return best;
}

void Manager::pillage(Record& city, Id building) {
    const Id cost = building_cost ? building_cost(city, building) : buildings.at(building).cost;
    city.buildings.SetPillaged(building, true, false, -1, city.queue, cost);
    if (building_pillaged) building_pillaged(city, building);
}

// Linux XP2 RVA 0x2a10f70
Id Manager::PillageBuilding(Id plot, Id& owner) {
    const auto& tile = builder.yields.plots.at(plot);
    if (tile.owner == -1 || tile.GetDistrictType() == -1 || tile.IsCity(builder.yields.defs))
        return 0;
    auto* city = city_at(plot);
    auto* district = district_at(plot);
    if (!city || !district) return 0;
    const Id type = GetFirstPillagableBuilding(*city, *district);
    if (type == -1 || !buildings.at(type).pillage || protected_city(*city)) return 0;
    pillage(*city, type);
    owner = city->key.owner;
    return 1;
}

// Linux XP2 RVA 0x2a10620
Id Manager::DestroySpecifiedBuilding(Id plot, Id event, Id& owner) {
    const auto& tile = builder.yields.plots.at(plot);
    if (tile.owner == -1 || !tile.IsCity(builder.yields.defs)) return 0;
    auto* city = city_at(plot);
    if (!city || protected_city(*city)) return 0;
    const Id type = resolve(events.event_index, event);
    if (!random_events::detail::find_event(events, type)) return 0;
    if (const auto it = targets.find(type); it != targets.end()) {
        for (Id building : it->second.buildings) {
            if (building == -1 || !city->buildings.HasBuilding(building)) continue;
            city->buildings.RemoveBuilding(building, [&](Id index) {
                if (remove_building) remove_building(*city, index);
            }, &city->queue);
        }
    }
    owner = city->key.owner;
    return 1;
}

Id Manager::pillage_district(Id plot, Id& owner, bool specified) {
    auto* city = city_at(plot);
    if (!city || GetWonderAtLocation(city->buildings, plot) != -1 || protected_city(*city))
        return 0;
    auto* district = district_at(plot);
    if (!district || !district->state.complete ||
        builder.yields.defs.districts.at(district->state.type).hash == 0x62f1b509) return 0;
    for (Id i = 0; i < std::ssize(buildings); ++i) {
        if (city->buildings.HasBuilding(i) && city->buildings.GetBuildingLocation(i) == plot &&
            (specified || buildings[i].pillage)) pillage(*city, i);
    }
    if (auto* production = city->queue.effects.districts)
        production->SetPillaged(district, true, -1, -1, city->queue);
    else district->SetPillaged(true);
    if (district_pillaged) district_pillaged(*city, *district);
    owner = city->key.owner;
    return 1;
}

// Linux XP2 RVA 0x2a110f0
Id Manager::PillageDistrict(Id plot, Id& owner) {
    const auto& tile = builder.yields.plots.at(plot);
    if (tile.owner == -1 || tile.GetDistrictType() == -1 || tile.IsCity(builder.yields.defs))
        return 0;
    return pillage_district(plot, owner, false);
}

// Linux XP2 RVA 0x2a125e0
Id Manager::PillageDistrict(Id plot) {
    Id owner = -1;
    return PillageDistrict(plot, owner);
}

// Linux XP2 RVA 0x2a107f0
Id Manager::PillageSpecifiedDistrict(Id plot, Id event, Id& owner) {
    const Id district = builder.yields.plots.at(plot).GetDistrictType();
    const Id type = resolve(events.event_index, event);
    if (!random_events::detail::find_event(events, type) ||
        static_cast<Hash>(district) >= builder.yields.defs.districts.size()) return 0;
    const auto it = targets.find(type);
    if (it == targets.end()) return 0;
    for (Id target : it->second.districts) {
        if (target == district && pillage_district(plot, owner, true)) return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a11380
Id Manager::DestroyCity(Id plot, Id& owner) {
    if (builder.yields.plots.at(plot).owner == -1) return 0;
    auto* city = city_at(plot);
    if (!city || builder.yields.map.GetPlotIndex(city->identity.location) != plot) return 0;
    if (!destroy_and_move_capital) throw std::logic_error("missing city destruction manager");
    owner = city->key.owner;
    if (city_signal) city_signal(owner, *city);
    destroy_and_move_capital(*city, false);
    return 1;
}

// Linux XP2 RVA 0x2a11440
Id Manager::LosePopulation(Id plot, Id& owner) {
    if (builder.yields.plots.at(plot).owner == -1) return 0;
    auto* city = city_at(plot);
    if (!city || city->city.GetPopulation() < 2) return 0;
    city->city.ChangePopulation(-1, population ? population(*city) : nullptr);
    owner = city->key.owner;
    return 1;
}

TurnDistrict* Manager::defense_at(Id plot) const {
    if (builder.yields.plots.at(plot).GetDistrictType() == -1) return nullptr;
    const auto* city = city_at(plot);
    if (!city || protected_city(*city)) return nullptr;
    auto* district = district_at(plot);
    return district && district->state.complete ? district->combat : nullptr;
}

// Linux XP2 RVA 0x2a11a50
Id Manager::DamageGarrison(Id plot, Id low, Id high, Id, Id&, Random& random) {
    auto* district = defense_at(plot);
    if (!district || district->garrison_max <= 0) return 0;
    district->ChangeDamage(TurnDistrict::garrison, roll(low, high, random), -1,
                           builder.game.grants.game.GetCurrentGameTurn(), defenses);
    return 1;
}

// Linux XP2 RVA 0x2a11bb0
Id Manager::DamageOuterDefenses(Id plot, Id low, Id high, Id, Id&, Random& random) {
    auto* district = defense_at(plot);
    if (!district || district->outer_max <= 0 ||
        district->outer_max <= district->GetDamage(TurnDistrict::outer)) return 0;
    district->ChangeDamage(TurnDistrict::outer, roll(low, high, random), -1,
                           builder.game.grants.game.GetCurrentGameTurn(), defenses);
    return 1;
}

std::span<const initialization::Occupant> Manager::occupants(Id plot) const {
    const auto location = builder.yields.map.GetPlotXY(plot);
    return builder.game.grants.occupants.GetUnits(location, 0);
}

// Linux XP2 RVA 0x2a114d0
Id Manager::KillCivilian(Id plot, Id event, Id& owner) {
    std::vector<initialization::Occupant> victims;
    for (auto key : occupants(plot)) {
        const auto* unit = lifetime.EditUnit(key);
        if (!unit || unit->health.delayed_death ||
            unit->health.formation_class != combat::FormationClass::civilian ||
            retreat_on_capture.contains(unit->type)) continue;
        const Id type = resolve(events.event_index, event);
        if (!random_events::detail::find_event(events, type) ||
            (immune && immune(unit->owner, type))) continue;
        victims.push_back(key);
        owner = unit->owner;
    }
    for (auto key : victims) lifetime.Kill(lifetime.EditUnit(key), true, -1);
    return static_cast<Id>(victims.size());
}

bool Manager::damage_unit(StartingUnit& unit, Id plot, Id event, Id& owner, Id amount,
                          bool specified) {
    if (unit.owner != -1) {
        const Id defender = builder.yields.plots.at(plot).owner;
        if (defender != -1 && lifetime.at_war && lifetime.at_war(unit.owner, defender)) {
            const Id adjustment = opposing_percent ? opposing_percent(defender, event) : 0;
            amount = static_cast<Id>((100u + adjustment) * amount) / 100;
        }
        if (immune && immune(unit.owner, event)) amount = 0;
        if (!specified && (unit.disaster_charges > 0 || retreat_xp1.contains(unit.type)))
            amount = 0;
        owner = unit.owner;
    }
    combat::ChangeDamage(unit.health, amount, -1, health);
    if (unit.health.IsDead()) return true;
    if (!specified) {
        if (!operations) throw std::logic_error("missing unit operations manager");
        auto& manager = operations(unit);
        manager.Clear();
        manager.SetActivityType(skip_turn::awake);
    }
    return false;
}

// Linux XP2 RVA 0x2a116e0
Id Manager::DamageUnit(Id plot, Id domain, Id low, Id high, Id event, Id& owner, Random& random) {
    const auto layer = occupants(plot);
    const std::vector<initialization::Occupant> order(layer.begin(), layer.end());
    Id killed = 0;
    for (auto key : order) {
        auto* unit = lifetime.EditUnit(key);
        if (!unit || unit->health.delayed_death ||
            unit->health.formation_class == combat::FormationClass::civilian) continue;
        const auto& units = builder.game.grants.players.at(key.owner).movement.units;
        if (units.at(unit->id).domain != domain) continue;
        killed += damage_unit(*unit, plot, event, owner, roll(low, high, random), false);
    }
    return killed;
}

// Linux XP2 RVA 0x2a10af0
Id Manager::DamageSpecifiedUnit(Id plot, Id event, Id& owner, Id low, Id high, Random& random) {
    const Id type = resolve(events.event_index, event);
    if (!random_events::detail::find_event(events, type)) return 0;
    const auto it = targets.find(type);
    if (it == targets.end()) return 0;
    const auto layer = occupants(plot);
    const std::vector<initialization::Occupant> order(layer.begin(), layer.end());
    Id killed = 0;
    for (auto key : order) {
        auto* unit = lifetime.EditUnit(key);
        if (!unit || unit->health.delayed_death) continue;
        for (Id target : it->second.units) {
            if (target == -1 || target != unit->type) continue;
            killed += damage_unit(*unit, plot, event, owner, roll(low, high, random), true);
        }
    }
    return killed;
}

// Linux XP2 RVA 0x2bc9930
bool Manager::IsAdjacent(const Map::Plot& plot, const Map::Plot* other) const {
    if (!other) return false;
    for (Id direction = 0; direction < 6; ++direction) {
        if (builder.yields.map.GetAdjacentPlot(plot.location, direction) == other) return true;
    }
    return false;
}

bool Manager::at_war(Id player, Id other) const {
    const auto& game = builder.game.grants.game;
    if (static_cast<Hash>(other) >= game.players.size() || !game.GetPlayer(other) ||
        !game.turn_state(other).IsAlive()) return false;
    auto* table = relations;
    if (!table && game.player_lifecycle.diplomacy)
        table = &game.player_lifecycle.diplomacy->contacts.relations;
    return table && table->IsAtWar(player, other);
}

// Linux XP2 RVA 0x2a12a00
void Manager::GetLocationsForPossibleTriggerableEvents(Id player, std::vector<Id>& plots, Id owner) const {
    if (player == -1) return;
    plots.clear();
    const auto& map = builder.yields.map;
    for (Id plot = 0; plot < static_cast<Id>(map.GetPlotCount()); ++plot) {
        if (!IsPossibleToTriggerEventForTile(player, plot)) continue;
        if (owner != -1 && (!map.GetPlot(plot) || builder.yields.plots.at(plot).owner != owner)) continue;
        plots.push_back(plot);
    }
}

// Linux XP2 RVA 0x2a12ac0
bool Manager::IsPossibleToTriggerEventForTile(Id player, Id plot) const {
    const auto& game = builder.game.grants.game;
    if (static_cast<Hash>(player) >= game.players.size()) return false;
    const auto* instance = game.GetPlayer(player);
    if (!builder.yields.map.GetPlot(plot)) return false;
    const auto& tile = builder.yields.plots.at(plot);
    if (tile.impassable || !instance || !instance->IsValid(game.config) || !game.visibility ||
        instance->GetVisibility(*game.visibility).GetRevealedState(plot) == visibility::State::unknown)
        return false;
    if (!at_war(player, tile.owner) && tile.owner != player && tile.owner != -1) return false;
    for (auto event : events.triggerable)
        if (IsPossibleEventOkayForTile(event, plot)) return true;
    return false;
}

// Linux XP2 RVA 0x2a12c00
std::vector<PossibleEvent> Manager::GetPossibleTriggerableEventsForTile(Id player, Id plot) const {
    std::vector<PossibleEvent> result;
    if (player == -1 || !builder.yields.map.GetPlot(plot)) return result;
    const auto owner = builder.yields.plots.at(plot).owner;
    if (owner != player && owner != -1 && !at_war(player, owner)) return result;
    for (auto event : events.triggerable)
        if (IsPossibleEventOkayForTile(event, plot)) result.push_back(event);
    return result;
}

// Linux XP2 RVA 0x2a12620
bool Manager::IsPossibleEventOkayForTile(PossibleEvent& event, Id plot) const {
    namespace re = random_events;
    event.type = resolve(events.event_index, event.type);
    event.river = resolve(events.river_index, event.river);
    event.volcano = resolve(events.volcano_index, event.volcano);
    event.feature = resolve(events.feature_index, event.feature);
    const auto* row = re::detail::find_event(events, event.type);
    if (!row) return false;
    const auto& map = builder.yields.map;
    const auto* tile = map.GetPlot(plot);
    auto* weather = events.weather;
    switch (row->effect_operator) {
    case re::volcano:
        return event.volcano != -1 && tile && IsAdjacent(*tile,
            map.GetPlot(world.volcanoes.GetVolcanoLocation(event.volcano, map)));
    case re::feature:
        if (event.feature == -1 || !tile) return false;
        for (Id site : world.volcanoes.GetNaturalWonderVolcanoLocation(event.feature)) {
            if (IsAdjacent(*tile, map.GetPlot(site))) return true;
        }
        return false;
    case re::nuclear_accident:
        return event.plot != -1 && event.plot == plot;
    case re::floodplain: {
        if (event.river == -1 || !events.rivers) return false;
        const auto* river = events.rivers->GetRiver(event.river);
        return river && river->IsPlotInFloodplain(plot);
    }
    case re::storm: case re::drought: case re::one_off: case re::fire:
    case re::meteor_shower: case re::solar_flare: case re::comet_strike:
        if (!tile) return false;
        if (!weather) throw std::logic_error("missing event tile scoring manager");
        if (row->effect_operator == re::storm)
            return weather->IsTerrainValid(event.type, builder.yields.plots.at(plot).terrain) &&
                   weather->ScoreStormPlot(event.type, plot, row->hexes, 0) != 0;
        if (row->effect_operator == re::drought)
            return weather->IsValidDroughtTile(event.type, plot) &&
                   weather->ScoreDroughtPlot(event.type, plot, row->hexes, 0) != 0;
        return weather->IsValidOneOffTile(event.type, plot) &&
               weather->ScoreOneOffPlot(event.type, plot, row->hexes) != 0;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2a131f0
void Manager::CollectSpread(std::vector<PossibleEvent>& out, Id event, const Map::Plot& plot) const {
    PossibleEvent candidate{event, -2};
    if (IsPossibleEventOkayForTile(candidate, plot.index)) {
        candidate.plot = plot.index;
        out.push_back(candidate);
    }
}

// Linux XP2 RVA 0x2a11d30
Id Manager::SpreadEvent(Id plot, Id event, Id&, Random& random) {
    if (event == 0) return 0;
    const auto& map = builder.yields.map;
    const auto center = map.GetPlotXY(plot);
    std::vector<PossibleEvent> candidates;
    map.IterateRing(center.x, center.y, 1, [&](const Map::Plot* tile) {
        CollectSpread(candidates, event, *tile);
    });
    for (auto candidate : candidates) {
        const auto* city = city_at(candidate.plot);
        if (city && protected_city(*city)) continue;
        if (IsPossibleEventOkayForTile(candidate, candidate.plot))
            events.ApplyEvent(world, candidate, builder.game.grants.game.GetCurrentGameTurn(), random);
    }
    return static_cast<Id>(candidates.size());
}

// Linux XP2 RVA 0x2a0fcb0
void Manager::DealEventDamage(Hash index, Id plot, DamageByPlayer& damage, Random& random) {
    if (index >= rules.size()) return;
    const auto& rule = rules[index];
    const Id event = rule.event;
    Id owner = -1;
    const auto record = [&](Id slot, Id count) { damage.add_count(owner, slot, count); };
    switch (rule.type) {
    case 0x8400a083: record(0, PillageImprovement(plot, owner)); break;
    case 0x33c793b8: record(1, DestroyImprovement(plot, owner)); break;
    case 0x02593f1f: record(2, PillageSpecifiedImprovement(plot, event, owner)); break;
    case 0xcaf81548: record(3, DestroySpecifiedImprovement(plot, event, owner)); break;
    case 0x940c14e1: record(4, PillageBuilding(plot, owner)); break;
    case 0x17548057:
        record(5, PillageDistrict(plot, owner));
        damage.districts.push_back(plot);
        break;
    case 0x5c2e7a7d: record(6, LosePopulation(plot, owner)); break;
    case 0xb1e8a5d9: record(7, KillCivilian(plot, event, owner)); break;
    case 0xe8571d69: case 0x5e6ed6b7: {
        const bool land = rule.type == 0xe8571d69;
        record(land ? 8 : 9, DamageUnit(plot, land ? 2 : 0, rule.min_hp, rule.max_hp,
                                        resolve(events.event_index, event), owner, random));
        break;
    }
    case 0xef4e980b:
        if (rule.duration > 0) {
            if (!events.fallout) throw std::logic_error("missing fallout manager");
            events.fallout->AddFallout(plot, rule.duration);
        }
        break;
    case 0xd1597c97:
        record(11, DamageGarrison(plot, rule.min_hp, rule.max_hp, event, owner, random));
        break;
    case 0xff852d6c:
        record(12, DamageOuterDefenses(plot, rule.min_hp, rule.max_hp, event, owner, random));
        break;
    case 0x24424839: record(14, DestroyCity(plot, owner)); break;
    case 0x73b29801: record(15, SpreadEvent(plot, event, owner, random)); break;
    case 0xfdf34e62:
        record(16, DamageSpecifiedUnit(plot, event, owner, rule.min_hp, rule.max_hp, random));
        break;
    case 0x94d0056f: record(17, PillageSpecifiedDistrict(plot, event, owner)); break;
    case 0xb8eaa363: record(18, DestroySpecifiedBuilding(plot, event, owner)); break;
    }
}

} // namespace c6::disaster_damage

#if 0 // XP2 scaffold
// GameCore::Game::RandomEvents
// XP2 pending 0x2a0f280
c6::disaster_damage::Manager::~Manager() {
    /* XP2 assembly
    0x2a0f280: push   rbx
    0x2a0f281: mov    rbx,rdi
    0x2a0f284: mov    rax,QWORD PTR [rip+0x110498d]        # 3b13c18 <vtable for GameCore::Game::RandomEvents+0x40718>
    0x2a0f28b: add    rax,0x10
    0x2a0f28f: mov    QWORD PTR [rbx],rax
    0x2a0f292: lea    rdi,[rbx+0x148]
    0x2a0f299: call   1f27690 <GameCore::Utilities::WeightedVector<int, 1>::~WeightedVector()@plt>
    0x2a0f29e: lea    rdi,[rbx+0x128]
    0x2a0f2a5: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2aa: lea    rdi,[rbx+0x108]
    0x2a0f2b1: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2b6: lea    rdi,[rbx+0xe8]
    0x2a0f2bd: call   1e21c90 <eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>::~vector()@plt>
    0x2a0f2c2: lea    rdi,[rbx+0x18]
    0x2a0f2c6: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a0f2cb: mov    rdi,rbx
    0x2a0f2ce: pop    rbx
    0x2a0f2cf: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2a0f280";
}
// XP2 pending 0x2a0f2e0
c6::disaster_damage::Manager::~Manager() {
    /* XP2 assembly
    0x2a0f2e0: push   rbx
    0x2a0f2e1: mov    rbx,rdi
    0x2a0f2e4: call   1fb0660 <GameCore::Game::RandomEvents::~RandomEvents()@plt>
    0x2a0f2e9: mov    rdi,rbx
    0x2a0f2ec: pop    rbx
    0x2a0f2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a0f2e0";
}
// XP2 pending 0x2cb7340
GameCore::FixedPoint c6::disaster_damage::Manager::GetStormPercentChance() const {
    /* XP2 assembly
    0x2cb7340: push   rbx
    0x2cb7341: mov    rbx,rdi
    0x2cb7344: add    rsi,0xb0
    0x2cb734b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7350: mov    rax,rbx
    0x2cb7353: pop    rbx
    0x2cb7354: ret
    */
    throw "TODO: reconstruct 0x2cb7340";
}
// XP2 pending 0x2cb7360
GameCore::FixedPoint c6::disaster_damage::Manager::GetDroughtPercentChance() const {
    /* XP2 assembly
    0x2cb7360: push   rbx
    0x2cb7361: mov    rbx,rdi
    0x2cb7364: add    rsi,0xb4
    0x2cb736b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7370: mov    rax,rbx
    0x2cb7373: pop    rbx
    0x2cb7374: ret
    */
    throw "TODO: reconstruct 0x2cb7360";
}
// XP2 pending 0x2cb73c0
GameCore::FixedPoint c6::disaster_damage::Manager::GetFirePercentChance() const {
    /* XP2 assembly
    0x2cb73c0: push   rbx
    0x2cb73c1: mov    rbx,rdi
    0x2cb73c4: add    rsi,0xb8
    0x2cb73cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73d0: mov    rax,rbx
    0x2cb73d3: pop    rbx
    0x2cb73d4: ret
    */
    throw "TODO: reconstruct 0x2cb73c0";
}
// XP2 pending 0x2cb7380
GameCore::FixedPoint c6::disaster_damage::Manager::GetFloodPercentChance() const {
    /* XP2 assembly
    0x2cb7380: push   rbx
    0x2cb7381: mov    rbx,rdi
    0x2cb7384: add    rsi,0xbc
    0x2cb738b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7390: mov    rax,rbx
    0x2cb7393: pop    rbx
    0x2cb7394: ret
    */
    throw "TODO: reconstruct 0x2cb7380";
}
// XP2 pending 0x2cb73a0
GameCore::FixedPoint c6::disaster_damage::Manager::GetEruptionPercentChance() const {
    /* XP2 assembly
    0x2cb73a0: push   rbx
    0x2cb73a1: mov    rbx,rdi
    0x2cb73a4: add    rsi,0xc4
    0x2cb73ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73b0: mov    rax,rbx
    0x2cb73b3: pop    rbx
    0x2cb73b4: ret
    */
    throw "TODO: reconstruct 0x2cb73a0";
}
// XP2 pending 0x2cb73e0
GameCore::FixedPoint c6::disaster_damage::Manager::GetStormClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb73e0: push   rbx
    0x2cb73e1: mov    rbx,rdi
    0x2cb73e4: add    rsi,0xc8
    0x2cb73eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb73f0: mov    rax,rbx
    0x2cb73f3: pop    rbx
    0x2cb73f4: ret
    */
    throw "TODO: reconstruct 0x2cb73e0";
}
// XP2 pending 0x2cb7400
GameCore::FixedPoint c6::disaster_damage::Manager::GetDroughtClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7400: push   rbx
    0x2cb7401: mov    rbx,rdi
    0x2cb7404: add    rsi,0xcc
    0x2cb740b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7410: mov    rax,rbx
    0x2cb7413: pop    rbx
    0x2cb7414: ret
    */
    throw "TODO: reconstruct 0x2cb7400";
}
// XP2 pending 0x2cb7460
GameCore::FixedPoint c6::disaster_damage::Manager::GetFireClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7460: push   rbx
    0x2cb7461: mov    rbx,rdi
    0x2cb7464: add    rsi,0xd0
    0x2cb746b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7470: mov    rax,rbx
    0x2cb7473: pop    rbx
    0x2cb7474: ret
    */
    throw "TODO: reconstruct 0x2cb7460";
}
// XP2 pending 0x2cb7420
GameCore::FixedPoint c6::disaster_damage::Manager::GetFloodClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7420: push   rbx
    0x2cb7421: mov    rbx,rdi
    0x2cb7424: add    rsi,0xd4
    0x2cb742b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7430: mov    rax,rbx
    0x2cb7433: pop    rbx
    0x2cb7434: ret
    */
    throw "TODO: reconstruct 0x2cb7420";
}
// XP2 pending 0x2cb7440
GameCore::FixedPoint c6::disaster_damage::Manager::GetEruptionClimateIncreasedChance() const {
    /* XP2 assembly
    0x2cb7440: push   rbx
    0x2cb7441: mov    rbx,rdi
    0x2cb7444: add    rsi,0xdc
    0x2cb744b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cb7450: mov    rax,rbx
    0x2cb7453: pop    rbx
    0x2cb7454: ret
    */
    throw "TODO: reconstruct 0x2cb7440";
}
// XP2 pending 0x2a0f720
void c6::disaster_damage::Manager::LogPossibleEvents(GameCore::RealismSettingTypes eRealism) {
    /* XP2 assembly
    0x2a0f720: push   rbp
    0x2a0f721: push   r15
    0x2a0f723: push   r14
    0x2a0f725: push   r13
    0x2a0f727: push   r12
    0x2a0f729: push   rbx
    0x2a0f72a: sub    rsp,0x58
    0x2a0f72e: mov    r14d,esi
    0x2a0f731: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2a0f736: mov    rbp,rax
    0x2a0f739: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2a0f73e: mov    r15,rax
    0x2a0f741: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2a0f746: mov    rcx,QWORD PTR [rax]
    0x2a0f749: mov    esi,0x139cb572
    0x2a0f74e: mov    rdi,rax
    0x2a0f751: call   QWORD PTR [rcx+0x48]
    0x2a0f754: mov    QWORD PTR [rsp+0x10],rax
    0x2a0f759: test   rax,rax
    0x2a0f75c: je     2a0f947
    0x2a0f762: mov    rdi,rsp
    0x2a0f765: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a0f76a: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f76f: mov    rdi,rax
    0x2a0f772: call   1f8c270 <GameCore::Game::Climate::Manager::GetTotalCO2Footprint() const@plt>
    0x2a0f777: mov    r12d,eax
    0x2a0f77a: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f77f: mov    rdi,rax
    0x2a0f782: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f787: mov    rdi,rax
    0x2a0f78a: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f78f: xor    esi,esi
    0x2a0f791: mov    rdi,rax
    0x2a0f794: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f799: mov    r13d,DWORD PTR [rax]
    0x2a0f79c: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7a1: mov    rdi,rax
    0x2a0f7a4: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7a9: mov    rdi,rax
    0x2a0f7ac: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7b1: mov    esi,0x1
    0x2a0f7b6: mov    rdi,rax
    0x2a0f7b9: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f7be: mov    ebx,DWORD PTR [rax]
    0x2a0f7c0: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7c5: mov    rdi,rax
    0x2a0f7c8: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7cd: mov    rdi,rax
    0x2a0f7d0: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7d5: mov    esi,0x2
    0x2a0f7da: mov    rdi,rax
    0x2a0f7dd: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f7e2: mov    eax,DWORD PTR [rax]
    0x2a0f7e4: mov    QWORD PTR [rsp+0x50],rax
    0x2a0f7e9: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f7ee: mov    rdi,rax
    0x2a0f7f1: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2a0f7f6: mov    rdi,rax
    0x2a0f7f9: call   1f2f280 <GameCore::Game::Climate::ResourceModel::GetCO2ByUsageTypeList() const@plt>
    0x2a0f7fe: mov    esi,0x3
    0x2a0f803: mov    rdi,rax
    0x2a0f806: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2a0f80b: mov    eax,DWORD PTR [rax]
    0x2a0f80d: mov    QWORD PTR [rsp+0x48],rax
    0x2a0f812: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f817: mov    rdi,rax
    0x2a0f81a: call   1e9f400 <GameCore::Game::Climate::Manager::GetCO2FootprintModifier() const@plt>
    0x2a0f81f: mov    QWORD PTR [rsp+0x40],rax
    0x2a0f824: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2a0f829: mov    rdi,rax
    0x2a0f82c: call   1e2b860 <GameCore::Game::Climate::Manager::GetClimateChangeLevel() const@plt>
    0x2a0f831: mov    QWORD PTR [rsp+0x38],rax
    0x2a0f836: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f83a: xor    esi,esi
    0x2a0f83c: mov    rdi,rbp
    0x2a0f83f: call   QWORD PTR [rax+0xb8]
    0x2a0f845: mov    QWORD PTR [rsp+0x30],rax
    0x2a0f84a: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f84e: mov    rdi,rbp
    0x2a0f851: call   QWORD PTR [rax+0xf0]
    0x2a0f857: mov    QWORD PTR [rsp+0x28],rax
    0x2a0f85c: mov    DWORD PTR [rsp+0xc],r13d
    0x2a0f861: mov    QWORD PTR [rsp+0x20],rbx
    0x2a0f866: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f86a: mov    rdi,rbp
    0x2a0f86d: call   QWORD PTR [rax+0xa8]
    0x2a0f873: mov    ebx,eax
    0x2a0f875: mov    r13d,r12d
    0x2a0f878: mov    rax,QWORD PTR [rbp+0x0]
    0x2a0f87c: mov    rdi,rbp
    0x2a0f87f: call   QWORD PTR [rax+0xc0]
    0x2a0f885: mov    QWORD PTR [rsp+0x18],rax
    0x2a0f88a: mov    r12,rbx
    0x2a0f88d: mov    rdi,r15
    0x2a0f890: call   1fad700 <GameCore::Map::River::Manager::GetNumFloodableRivers() const@plt>
    0x2a0f895: mov    rdi,r15
    0x2a0f898: mov    r15d,eax
    0x2a0f89b: call   1eecf20 <GameCore::Map::River::Manager::GetNumFloods() const@plt>
    0x2a0f8a0: mov    ebx,eax
    0x2a0f8a2: mov    rdi,rbp
    0x2a0f8a5: call   1ecaf10 <GameCore::Map::Feature::Manager::GetNumNaturalWondersEruptions() const@plt>
    0x2a0f8aa: mov    ebp,eax
    0x2a0f8ac: mov    rdi,rsp
    0x2a0f8af: mov    esi,0x80
    0x2a0f8b4: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2a0f8b9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a0f8be: mov    rdi,rax
    0x2a0f8c1: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a0f8c6: mov    ecx,eax
    0x2a0f8c8: lea    rsi,[rip+0x55867c]        # 2f67f4b <Serialization::CurrentVersion+0x67f>
    0x2a0f8cf: mov    rdi,rsp
    0x2a0f8d2: mov    eax,0x0
    0x2a0f8d7: mov    edx,ecx
    0x2a0f8d9: mov    ecx,r14d
    0x2a0f8dc: mov    r8d,r13d
    0x2a0f8df: mov    r9d,DWORD PTR [rsp+0xc]
    0x2a0f8e4: push   rbp
    0x2a0f8e5: push   rbx
    0x2a0f8e6: push   r15
    0x2a0f8e8: push   QWORD PTR [rsp+0x30]
    0x2a0f8ec: push   r12
    0x2a0f8ee: push   QWORD PTR [rsp+0x50]
    0x2a0f8f2: push   QWORD PTR [rsp+0x60]
    0x2a0f8f6: push   QWORD PTR [rsp+0x70]
    0x2a0f8fa: push   QWORD PTR [rsp+0x80]
    0x2a0f901: push   QWORD PTR [rsp+0x90]
    0x2a0f908: push   QWORD PTR [rsp+0xa0]
    0x2a0f90f: push   QWORD PTR [rsp+0x78]
    0x2a0f913: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2a0f918: add    rsp,0x60
    0x2a0f91c: mov    rax,QWORD PTR [rsp+0x10]
    0x2a0f921: mov    rax,QWORD PTR [rax]
    0x2a0f924: mov    rbx,QWORD PTR [rax+0x10]
    0x2a0f928: mov    rdi,rsp
    0x2a0f92b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a0f930: mov    rcx,rax
    0x2a0f933: xor    eax,eax
    0x2a0f935: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a0f93a: mov    rsi,rcx
    0x2a0f93d: call   rbx
    0x2a0f93f: mov    rdi,rsp
    0x2a0f942: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a0f947: add    rsp,0x58
    0x2a0f94b: pop    rbx
    0x2a0f94c: pop    r12
    0x2a0f94e: pop    r13
    0x2a0f950: pop    r14
    0x2a0f952: pop    r15
    0x2a0f954: pop    rbp
    0x2a0f955: ret
    0x2a0f956: jmp    2a0f970
    0x2a0f958: jmp    2a0f970
    0x2a0f95a: jmp    2a0f970
    0x2a0f95c: jmp    2a0f970
    0x2a0f95e: jmp    2a0f970
    0x2a0f960: jmp    2a0f970
    0x2a0f962: jmp    2a0f970
    0x2a0f964: jmp    2a0f970
    0x2a0f966: jmp    2a0f970
    0x2a0f968: jmp    2a0f970
    0x2a0f96a: jmp    2a0f970
    0x2a0f96c: jmp    2a0f970
    0x2a0f96e: jmp    2a0f970
    0x2a0f970: mov    rbx,rax
    0x2a0f973: mov    rdi,rsp
    0x2a0f976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a0f97b: mov    rdi,rbx
    0x2a0f97e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a0f720";
}
#endif // XP2 scaffold
