#include "c6/city_transfer.hpp"
#include "c6/roster_lifetime.hpp"
#include "c6/monopolies.hpp"
#include "c6/culture_operations.hpp"
#include "c6/player_events.hpp"
#include "c6/city_commands.hpp"
#include "c6/deal_terms.hpp"
#include "c6/district_placement.hpp"
#include "c6/eras.hpp"
#include "c6/found_city_effects.hpp"
#include "c6/governors.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/player_grants.hpp"
#include "c6/spy_operations.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

namespace c6::found_city {

// Linux XP2 RVA 0x28c65c0
void UninitializeResources(CityResources&) {}

// Partial. Run gameplay teardown while owner services are live. The host
// handles validation and optional component disposal. Native archive wrappers
// are omitted.
// Linux XP2 RVA 0x2893ac0
void ReleaseCity(Record& city) {
    city.UnsubscribeFromSignals(true);
    UninitializeResources(city.resources);
    city.events.Uninitialize();
    city.faith.Uninitialize();
    city.SetModifierObject({});
    if (auto* world = city.districts.world) {
        if (world->check_no_city_references) world->check_no_city_references(city);
        if (world->destroy_city_build_ai) {
            const auto component = city.has_city_build_ai ? std::optional{city.city_build_ai_id} : std::nullopt;
            world->destroy_city_build_ai(city.GetOwner(), component);
        }
    }
    city.has_city_build_ai = false;
    ReleaseBuildQueue(city.queue);
}

} // namespace c6::found_city

namespace c6 {

// Linux XP2 RVA 0x2863db0
void CityBuildings::InitializePostLoad(relics::Buildings& slots, const relics::Culture* culture) {
    for (auto& building : slots.works) {
        for (auto& slot : building.slots) {
            if (slot.work == -1) continue;
            if (!culture) throw std::logic_error("missing post-load Great Work list");
            if (culture->works.at(static_cast<std::uint32_t>(slot.work)).type == -1) slot.work = -1;
        }
    }
}

} // namespace c6

namespace c6::city_transfer {

// Linux XP2 RVA 0x28638e0
BuildingEntry::BuildingEntry(const Record& source, const relics::Buildings& slots) {
    buildings.Initialize(source, source.buildings.entries.size());
    buildings.entries = source.buildings.entries;
    works = slots.GetGreatWorkBuildings();
    extra = slots.extra;
    buildings.names = source.buildings.names;
}

Record* World::Find(WorkerCityID key) const {
    const auto p = cities.players.find(key.owner);
    if (p == cities.players.end()) return nullptr;
    auto it = p->second.cities.find(key.id);
    return it == p->second.cities.end() ? nullptr : &it->second;
}

State& World::state(const Record& city) {
    auto [it, added] = states.at(city.key.owner).try_emplace(city.key.id);
    if (added) it->second.activation = {city.key.owner, city.identity.transfer_player};
    return it->second;
}

ActivationCity* World::FindCity(Int owner, Hash id) {
    auto* city = Find({owner, id});
    return city ? &state(*city).activation : nullptr;
}

void World::Signal(Step step, Record& city, Int value) const {
    auto& signals = cities.grants.game.GetSignals();
    if (step == Step::kept) signals.disloyal_city_kept.Emit(value, &city);
    if (step == Step::occupied) signals.city_occupied.Emit(value, &city);
    if (step == Step::last_occupied) signals.last_occupied.Emit(value, &city);
    if (step == Step::razed) signals.city_razed.Emit(value, &city);
    if (effects.signal) effects.signal(step, city, value);
}

void World::RefreshViews() {
    auto& game = cities.grants.game;
    if (cities.identities && cities.identities != &pressure) pressure = *cities.identities;
    std::vector<Int> former;
    for (Int id : game.lists.ever_alive) {
        if (std::ranges::find(game.lists.alive, id) == game.lists.alive.end()) former.push_back(id);
    }
    if (!std::ranges::equal(loyalty, game.lists.alive, {}, &identity::Player::id) ||
        !std::ranges::equal(inactive, former, {}, &identity::Player::id)) {
        if (eras) {
            for (const auto& p : loyalty) {
                auto& binding = eras->players.at(p.id).loyalty;
                if (binding == &p) binding = nullptr;
            }
        }
        const auto lookup = [&](Int id) {
            const auto* existing = pressure.find(id);
            const auto it = std::ranges::find(pressure.inactive, id, &identity::Player::id);
            identity::Player p = existing ? *existing :
                it != pressure.inactive.end() ? *it : identity::Player{id};
            const auto& owner = game.players.at(id);
            if (!existing && it == pressure.inactive.end() && owner.GetID() == id) p.Initialize(owner);
            p.capital = nullptr;
            p.major = game.processor.players.at(id).major;
            const auto level = game.config.slots.at(id).level;
            p.free_cities = level == initialization::free_cities;
            p.minor = level == religion::minor_level;
            return p;
        };
        std::vector<identity::Player> next, previous;
        for (Int id : game.lists.alive) next.push_back(lookup(id));
        for (Int id : former) previous.push_back(lookup(id));
        loyalty = std::move(next);
        inactive = std::move(previous);
    }
    pressure.map = game.map;
    pressure.starting_capital_population = cities.GetStartingCapitalPopulation();
    pressure.starting_other_population = cities.GetStartingOtherPopulation();
    if (game.map && cities.plots.size() == game.map->GetPlotCount()) {
        if (!pressure.coastal_land) pressure.coastal_land = [&world = cities](PlotCoord at) {
            const auto* plot = world.grants.game.map->GetPlot(at);
            return plot && world.IsCoastalLand(*plot, -1);
        };
        if (!pressure.continent) pressure.continent = [&world = cities](PlotCoord at) {
            const auto* plot = world.grants.game.map->GetPlot(at);
            return plot ? world.plots.at(plot->index).continent : -1;
        };
        if (!pressure.plot_owner) pressure.plot_owner = [&world = cities](PlotCoord at) {
            const auto* plot = world.grants.game.map->GetPlot(at);
            return plot ? world.plots.at(plot->index).owner : -1;
        };
    }
    pressure.alive = loyalty;
    pressure.inactive = inactive;
    cities.identities = &pressure;
    cities.transfers = this;
    if (eras) eras->pressure = &pressure;
    identities.clear();
    alive.clear();
    ever_alive.clear();
    for (auto& p : loyalty) {
        p.capital = nullptr;
        if (const auto roster = cities.players.find(p.id); roster != cities.players.end()) {
            p.home_continent = roster->second.home_continent;
            p.extra_starting_population_off_continent = roster->second.GetExtraStartingPopulationOffHomeContinent();
        }
        if (eras) eras->players.at(p.id).loyalty = &p;
        for (Int id : game.players.at(p.id).city_order) {
            auto& city = cities.players.at(p.id).cities.at(id);
            if (city.identity.capital) p.capital = &city.identity;
            city.identity.trade_city = &city.trade;
            if (const auto* production = city.queue.effects.buildings) {
                city.identity.wonders = city.buildings.GetNumWonders(production->definitions);
                city.view.has_wonder = city.buildings.HasAnyWonders(production->definitions);
            }
            identities.push_back(&city.identity);
            alive.push_back(&city.faith);
            if (eras) eras->players.at(p.id).cities.try_emplace(id, city.identity, city.growth);
        }
    }
    for (Int player : game.lists.ever_alive) {
        for (Int id : game.players.at(player).city_order) {
            ever_alive.push_back(&cities.players.at(player).cities.at(id).faith);
        }
    }
    pressure.cities = identities;
    cities.religions.alive_cities = alive;
    cities.religions.ever_alive_cities = ever_alive;
}

// Linux XP2 RVA 0x242a030
bool State::IsTransferring() const {
    return transferring;
}

// Linux XP2 RVA 0x1fe5950
Int GetTurnCityFounded(const Record& city) {
    return city.founded;
}

// Linux XP2 RVA 0x289bd90
void SetTurnCityFounded(Record& city, Int turn) {
    city.founded = turn;
}

// Linux XP2 RVA 0x206e2c0
Int GetOriginalOwner(const Record& city) {
    return city.identity.original_owner;
}

// Linux XP2 RVA 0x2002a40
bool IsOriginalCapital(const Record& city) {
    return city.original_capital;
}

// Linux XP2 RVA 0x2713030
Int GetLiberator(const Record& city) {
    return city.identity.liberator;
}

// Linux XP2 RVA 0x2820620
void SetLiberator(Record& city, Int player) {
    city.identity.liberator = player;
}

// Linux XP2 RVA 0x206e2e0
Int GetOwnerBeforeOccupation(const Record& city) {
    return city.identity.owner_before_occupation;
}

// Linux XP2 RVA 0x281a2d0
void SetOwnerBeforeOccupation(Record& city, Int player) {
    city.identity.owner_before_occupation = player;
}

// Linux XP2 RVA 0x2424f70
Hash GetLastTransferType(const Record& city) {
    return city.transfer;
}

// Linux XP2 RVA 0x289bd60
void SetLastTransferType(Record& city, Hash type) {
    city.transfer = type;
}

// Linux XP2 RVA 0x289be70
bool Diplomacy::IsNoOccupationPenalties() const {
    return no_penalties;
}

// Linux XP2 RVA 0x2894a10
bool World::IsOccupied(const Record& city, bool raw) const {
    if (!raw && diplomacy.at(city.key.owner).IsNoOccupationPenalties()) return false;
    return city.identity.occupied;
}

// Linux XP2 RVA 0x2894a50
void World::SetOccupied(Record& city, bool occupied) {
    const bool before = IsOccupied(city, true);
    city.identity.occupied = occupied;
    if (before != occupied && effects.report) effects.report(0xde2d2813, city, -1);
}

// Linux XP2 RVA 0x2aa7410
bool Diplomacy::IsOccupyingOriginalCity(Int other) const {
    return static_cast<Hash>(other) < occupying.size() && occupying[other];
}

// Linux XP2 RVA 0x2aac210
void Diplomacy::SetOccupyingOriginalCity(Int other, bool value) {
    if (Hash(other) < occupying.size()) occupying[other] = value;
}

// Linux XP2 RVA 0x281a2f0
void Diplomacy::ChangeNumCitiesLiberated(Int other, Int delta) {
    auto& count = liberated.at(other);
    count = Int(Hash(count) + Hash(delta));
}

// Linux XP2 RVA 0x2429b10
Int Diplomacy::GetNumCitiesLiberated(Int other) const {
    return liberated.at(other);
}

// Linux XP2 RVA 0x281a3d0
void Diplomacy::ChangeNumCitiesRazed(Int other, Int delta) {
    auto& count = razed.at(other);
    count = Int(Hash(count) + Hash(delta));
}

// Linux XP2 RVA 0x2429bc0
Int Diplomacy::GetNumCitiesRazed(Int other) const {
    return razed.at(other);
}

// Linux XP2 RVA 0x2166c40
bool Diplomacy::CanEnforceBorders() const {
    return relations && relations->state ? relations->enforce_borders : enforce_borders;
}

// Linux XP2 RVA 0x2aaa5e0
bool World::ExpelForeignUnitsFromTerritory(Int player, Int reason) const {
    if (!diplomacy.at(player).CanEnforceBorders()) return false;
    const auto& game = cities.grants.game;
    bool result = false;
    for (Int other : game.lists.alive) {
        if (other == player || !game.processor.players.at(other).alive) continue;
        const auto& foreign = diplomacy.at(other);
        const auto* relations = foreign.relations;
        if (foreign.permanent.at(player) ||
            (relations && (relations->open_borders_from.at(player) || relations->allied.at(player)))) continue;
        // The native loop returns the last call's result, including false.
        if (effects.expel_territory)
            result = effects.expel_territory(other, player, reason, initialization::invalid);
    }
    return result;
}

// Separate eligibility queries. XP1 Destroy::CanStart calls neither one.
// Linux XP2 RVA 0x2aac450
bool World::CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const {
    if (player == other) return false;
    const auto& game = cities.grants.game;
    const auto& target = game.processor.players.at(other);
    const auto* relations = diplomacy.at(player).relations;
    if (target.valid && target.alive && relations && relations->at_war.at(other)) return false;
    if (!target.major && game.config.slots.at(other).level != religion::minor_level) return false;
    return !play_by_cloud || !target.human || target.alive;
}

// Linux XP2 RVA 0x2bf1820
bool World::CanRaze(const Record& city, Int player) const {
    if (rules.raze_any_city) return true;
    const Int original = GetOriginalOwner(city);
    const Int previous = GetOwnerBeforeOccupation(city);
    if (player == -1) player = city.key.owner;
    if (IsOriginalCapital(city) && cities.grants.game.processor.players.at(original).major) return false;
    if (original == player || previous == player) return false;
    const auto* relations = diplomacy.at(city.key.owner).relations;
    return !relations || (!relations->allied.at(original) && !relations->allied.at(previous));
}

// Linux XP2 RVA 0x2aac240
void World::CheckIfOccupyingCities(Int player, Int other) {
    if (other == -1) return;
    const auto& game = cities.grants.game;
    const auto level = game.config.slots.at(other).level;
    if (level == initialization::free_cities || level == initialization::barbarian) return;
    diplomacy.at(player).SetOccupyingOriginalCity(other,
        std::ranges::any_of(game.players.at(player).city_order, [&](Int id) {
            const auto& city = cities.players.at(player).cities.at(id);
            return IsOccupied(city, true) && GetOwnerBeforeOccupation(city) == other;
        }));
}

relics::Buildings& World::GreatWorks(Record& city) {
    const auto* production = city.queue.effects.buildings;
    if (production && production->great_works) return *production->great_works;
    auto& local = state(city).works;
    if (!local) local.emplace(relics::Buildings{city.identity, city.buildings});
    return *local;
}

// Linux XP2 RVA 0x28bbff0
void World::MoveCapital(Int player, Record* destination) {
    auto owner = cities.players.find(player);
    if (!destination || owner == cities.players.end()) return;
    Int palace = -1;
    for (Int i = 0; i < std::ssize(cities.capital_buildings); ++i)
        if (cities.capital_buildings[i]) palace = i;
    const auto* production = destination->queue.effects.buildings;
    if (production && cities.capital_buildings.empty()) {
        for (Int i = 0; i < std::ssize(production->definitions); ++i)
            if (production->definitions[i].capital) palace = i;
    }
    if (palace == -1) return;
    auto* current = Player{*this, player}.EditCapitalCity();
    if (!current) return;
    auto& source = *current;
    const auto saved = GreatWorks(source).works;
    const auto* original = source.queue.effects.buildings;
    source.buildings.RemoveBuilding(palace, [&](Int building) {
        if (!original || !original->great_works) GreatWorks(source).RemoveGreatWorkSlots(building);
    }, &source.queue);
    cities.SetAsCapital(source, false);
    const auto location = destination->GetLocation();
    const auto& map = *cities.grants.game.map;
    destination->buildings.SetBuildingLocation(palace, location, map, production);
    if (destination->buildings.HasBuilding(palace)) {
        // Isolated city fixtures can supply the capital flags and culture without a production binding.
        if (!production || Hash(palace) >= production->definitions.size())
            cities.SetAsCapital(*destination, true);
        if (culture && (!production || !production->great_works))
            GreatWorks(*destination).AddGreatWorkSlots(palace, culture->rules);
    }
    if (effects.palace_placed) effects.palace_placed(0x07c83dae, location, palace);
    for (const auto& row : saved) {
        const auto index = Hash(row.building);
        const bool capital = index < cities.capital_buildings.size() ? cities.capital_buildings[index] :
            production && index < production->definitions.size() && production->definitions[index].capital;
        if (!capital) continue;
        for (const auto& slot : row.slots) {
            if (slot.work == -1) continue;
            if (!culture) throw std::logic_error("missing Great Work definitions for palace move");
            spy_operations::RemoveGreatWork(GreatWorks(source), slot.work, *culture);
            GreatWorks(*destination).AddGreatWork(slot.work, *culture);
            if (effects.moved_work)
                effects.moved_work(0x9648f000, source.key, destination->key, slot.work, palace);
        }
    }
    for (Int other : cities.grants.game.lists.majors) {
        if (other == player) continue;
        auto* manager = city_rules.at(other).governors;
        if (!manager) continue;
        const auto* governor = manager->GetAssignedGovernor(source.key);
        if (!governor || governor->GetType() == -1) continue;
        if (auto* instance = manager->EditGovernor(governor->GetType()))
            manager->UnassignGovernor(*instance, false, true);
    }
    if (auto* old = cities.EditOriginalCapitalCity(player)) cities.SetAsOriginalCapital(*old, false);
    owner->second.SetHomeContinent(cities.plots.at(map.GetPlotIndex(location)).continent);
    cities.SetAsOriginalCapital(*destination, true);
    RefreshViews();
}

// Linux XP2 RVA 0x28bbdf0
void World::FindandMovetoNewCapital(Int player, std::span<const relics::GreatWorkBuilding> saved,
                                     std::vector<Int>* removed) {
    Record* best = nullptr;
    Int population = 0;
    for (Int id : cities.grants.game.players.at(player).city_order) {
        auto& city = cities.players.at(player).cities.at(id);
        if (city.city.population > population && !IsOccupied(city, false)) {
            best = &city;
            population = city.city.population;
        }
    }
    if (best) {
        cities.SetAsCapital(*best, true);
        if (best->identity.capital) {
            cities.AddPalace(*best);
            const auto* production = best->queue.effects.buildings;
            if (culture && (!production || !production->great_works)) {
                for (Int i = 0; i < std::ssize(cities.capital_buildings); ++i)
                    if (cities.capital_buildings[i] && best->buildings.HasBuilding(i))
                        GreatWorks(*best).AddGreatWorkSlots(i, culture->rules);
            }
        }
    }
    for (const auto& row : saved) {
        if (Hash(row.building) >= cities.capital_buildings.size() || !cities.capital_buildings[row.building])
            continue;
        for (const auto& slot : row.slots) {
            if (slot.work == -1) continue;
            if (best) {
                if (!culture) throw std::logic_error("missing Great Work definitions for palace relocation");
                GreatWorks(*best).AddGreatWork(slot.work, *culture);
            }
            // This list includes unplaced works, even if there was no eligible city.
            if (removed) removed->push_back(slot.work);
        }
    }
}

// Linux XP2 RVA 0x28730f0
void World::DoCityTransferred(Record& city, const std::vector<identity::Presence>& previous,
                              Int from, Hash type, Int previous_loyalty_q8) {
    auto& local = city.identity;
    auto& status = state(city);
    auto& game = cities.grants.game;
    local.transfer_player = status.activation.transfer_player = -1;
    local.ResetAccumulatedIdentity();
    const bool free = game.config.slots.at(city.key.owner).level == initialization::free_cities;
    const bool restore = type == rejected && !free;
    Int loyalty_whole = rules.start;
    if (type == cultural || (type == rejected && free)) {
        local.accumulated = previous;
        if (type == cultural) loyalty_whole = rules.by_culture;
    } else if (type == liberation) {
        loyalty_whole = rules.liberated;
    } else if (type == combat) {
        if (local.owner == local.original_owner) loyalty_whole = rules.original;
        else if (local.owner == GetOwnerBeforeOccupation(city)) loyalty_whole = rules.before_occupation;
        else loyalty_whole = rules.conquered;
    }
    local.loyalty_q8 = restore ? previous_loyalty_q8
                               : static_cast<Int>(static_cast<Hash>(loyalty_whole) << 8);
    if (type == combat && from != -1 && game.processor.players.at(from).major &&
        game.processor.players.at(from).alive) {
        local.BeginMartialLaw(game, from);
    } else if (local.IsMartialLaw()) {
        local.EndMartialLaw();
    }
    if (type == cultural && effects.placement) effects.placement(city.key, 6);
    const auto majors = game.lists.majors;
    for (Int id : majors) {
        if (id != local.owner) Signal(Step::expel, city, id);
    }
    local.RecalculateConversionTrends(pressure);
}

// Linux XP2 RVA 0x2a42110
Hash World::GetPurchasedPlots(WorkerCityID key, std::vector<Int>& result) const {
    for (auto i = cities.plots.size(); i > 0; --i) {
        if (cities.plots[i - 1].purchased == key) result.push_back(static_cast<Int>(i - 1));
    }
    return static_cast<Hash>(result.size());
}

// Linux XP2 RVA 0x2a421b0
void World::SetPurchasedPlots(WorkerCityID key, std::span<const Int> plots) {
    auto* city = Find(key);
    if (!city) return;
    for (Int index : plots) {
        if (static_cast<Hash>(index) >= cities.plots.size()) continue;
        auto& plot = cities.plots[index];
        if (plot.purchased == key) continue;
        const auto& p = *cities.grants.game.map->GetPlot(index);
        cities.SetOwner(p, key.owner, key.id);
        plot.SetWorkingCity(key.owner, key.id);
        cities.ReplacePlotYields(p, *city);
        Signal(Step::plot_yields, *city, index);
        cities.SetValidDomains(p);
        Signal(Step::valid_domains, *city, index);
    }
}

// Linux XP2 RVA 0x2a424a0
bool World::RemovePlotYields(found_city::Plot& plot) {
    if (!plot.yield_effect) return false;
    cities.RemovePlotYields(plot.yield_effect);
    plot.yield_effect = 0;
    return true;
}

// Linux XP2 RVA 0x2a42400
void World::Clear(WorkerCityID key) {
    for (auto i = cities.plots.size(); i > 0; --i) {
        auto& plot = cities.plots[i - 1];
        if (plot.purchased != key) continue;
        RemovePlotYields(plot);
        cities.SetOwner(*cities.grants.game.map->GetPlot(Int(i - 1)), -1, initialization::none);
    }
}

// Linux XP2 RVA 0x2863880
void World::RemoveAllBuildings(Record& city) {
    const auto count = std::ssize(city.buildings.entries);
    const auto* production = city.queue.effects.buildings;
    for (Int i = 0; i < count; ++i) {
        city.buildings.RemoveBuilding(i, [&](Int index) {
            if (!production || !production->great_works)
                GreatWorks(city).RemoveGreatWorkSlots(index);
        }, &city.queue);
    }
}

// Linux XP2 RVA 0x2884cf0
void World::DestroyAll(Record& city) {
    city.center_complete = false;
    auto* work = city.queue.effects.districts;
    if (!work) return;
    const auto* production = city.queue.effects.buildings;
    auto* terrain = work->sites ? &work->sites->world.terrain :
        production && production->wonders ? &production->wonders->world : nullptr;
    if (work->sites) {
        auto& ids = city.districts.ids;
        while (!ids.empty()) {
            if (auto* district = city.districts.EditDistrictByID(ids.back()))
                terrain->DestroyDistrict(city, district);
            else ids.pop_back();
        }
        work->districts.clear();
        return;
    }
    while (!work->districts.empty()) {
        auto* district = work->districts.back();
        if (district && terrain) {
            terrain->DestroyDistrict(city, district);
            continue;
        }
        work->districts.pop_back();
        if (!district) continue;
        // External allocation without a placement manager.
        auto& roster = work->player;
        auto row = std::ranges::find(roster.districts, district, &PlayerDistrictProduction::List::value_type::second);
        if (row != roster.districts.end()) (void)roster.Remove(row->first);
        district->MarkForDelete();
        auto& tile = cities.plots.at(district->plot);
        tile.district = -1;
        tile.SetDistrict(UINT32_MAX);
        if (Hash(district->GetType()) < work->player.definitions.size() &&
            work->player.definitions[district->GetType()].canal) tile.SetDomainValid(1, false);
        work->world.plots.at(district->plot).district = nullptr;
        for (auto& view : work->world.cities)
            if (view.key == city.key) std::erase(view.districts, &district->state);
        if (effects.destroy_district) effects.destroy_district(city, district->plot);
    }
}

namespace {

builder::World* builder_for(World& world) {
    if (world.improvements) return world.improvements;
    if (world.pillage) return &world.pillage->build;
    const auto* entry = world.cities.grants.entry;
    return entry ? &entry->build : nullptr;
}

void clear_improvement(World& world, Int index) {
    if (auto* build = builder_for(world))
        build->SetImprovementType(build->yields.map.GetPlot(index), -1, -1, -1, false);
    else {
        auto& plot = world.cities.plots.at(index);
        plot.improvement = plot.improvement_owner = -1;
    }
}

void remove_governors(World& world, Record& city) {
    const auto majors = world.cities.grants.game.lists.majors;
    for (Int id : majors) {
        if (auto* manager = world.city_rules.at(id).governors)
            manager->RemoveGovernorFromCity({city.key.id, city.identity});
        world.Signal(Step::remove_governor, city, id);
    }
}

NotificationTarget district_id(const World& world, const DistrictProduction& work, const DistrictWork& district) {
    if (district.GetID() != initialization::none) return district.GetComponentID(work.world);
    const auto owner = world.cities.plots.at(district.plot).owner;
    return {static_cast<std::int16_t>(owner), 3, district.combat ? district.combat->id : initialization::none};
}

} // namespace

// Linux XP2 RVA 0x28bd810
void World::Remove(Record& city) {
    const auto location = city.identity.location;
    city.identity.location = city.view.location = initialization::invalid;
    city.trade.plot = -1;
    const auto* map = cities.grants.game.map;
    if (!map) return;
    const auto* center = map->GetPlot(location);
    if (!center || Hash(center->index) >= cities.plots.size()) return;
    city.queue.RemoveAll();
    RemoveAllBuildings(city);
    DestroyAll(city);
    std::vector<Int> purchased;
    GetPurchasedPlots(city.key, purchased);
    for (Int index : purchased) {
        auto& plot = cities.plots.at(index);
        if (plot.improvement == -1) continue;
        clear_improvement(*this, index);
    }
    if (effects.removed) {
        effects.removed(0x1d355e83, city.key, location);
        effects.removed(0x53f22816, city.key, location);
    }
    Clear(city.key);
    if (cities.IsCoastalLand(*center, -1) && cities.plots.at(center->index).HasCityAttributes())
        cities.SetValidDomains(*center);
}

// Linux XP2 RVA 0x2a5b750
void World::CheckSeaDestination(const initialization::StartingUnit& unit, const Map::Plot& plot,
                                PlotCoord& destination) const {
    const auto units = cities.grants.occupants.GetUnits(plot.location, 0);
    if (destination.IsValid() || !cities.plots.at(plot.index).water) return;
    if (!units.empty() && !effects.friendly_count)
        throw std::logic_error("missing friendly unit count for naval displacement");
    const auto count = units.empty() ? 0u : effects.friendly_count(unit, units);
    if (count < rules.plot_unit_limit) destination = plot.location;
}

// Linux XP2 RVA 0x2a591e0
void World::Destroy(Record* city, bool transferring) {
    if (!city) return;
    const auto key = city->key;
    const auto location = city->identity.location;
    auto& grants = cities.grants;
    auto& game = grants.game;
    auto& flags = state(*city);
    city->queue.effects.delayed_death = true;
    flags.destroying = true;
    flags.transferring = transferring;
    Signal(Step::destroying, *city);
    if (!transferring) {
        if (game.operation_worlds && game.operation_worlds->spies)
            game.operation_worlds->spies->DisplaceSpiesOnCityDestroy(city);
        Signal(Step::displace_spies, *city);
    }
    if (world_builder && effects.release_name) effects.release_name(city->name);
    remove_governors(*this, *city);
    for (auto* roster : {&loyalty, &inactive}) {
        for (auto& p : *roster) {
            for (auto& governor : p.governors) {
                if (governor.assigned == &city->identity) governor.assigned = nullptr;
            }
        }
    }
    if (effects.displace) {
        if (const auto* districts = city->queue.effects.districts) {
            for (const auto* district : districts->districts) {
                if (district)
                    effects.displace(district_id(*this, *districts, *district), district->GetLocation(*game.map));
            }
        }
        std::vector<Int> purchased;
        GetPurchasedPlots(key, purchased);
        for (Int index : purchased) {
            const auto& plot = cities.plots.at(index);
            if (plot.improvement == -1 || plot.improvement_owner != key.owner) continue;
            effects.displace(CapturePlot{plot.improvement, key.owner}.GetImprovementID(index),
                             game.map->GetPlotXY(index));
        }
    }
    if (!transferring) {
        auto* parks = game.components ? culture_operations::NationalParks::Edit(*game.components) : nullptr;
        if (parks) parks->RemoveParks(*city);
        else Signal(Step::remove_parks, *city);
    }
    Remove(*city);
    if (eras) eras->players.at(key.owner).cities.erase(static_cast<Int>(key.id));
    std::erase(game.players.at(key.owner).city_order, static_cast<Int>(key.id));
    cities.players.at(key.owner).Remove(key.id);
    states.at(key.owner).erase(key.id);
    RefreshViews();
    if (transferring) return;

    // Placement or delayed death can mutate the layer while iterating.
    const auto occupants = grants.occupants.GetUnits(location, 0);
    const std::vector<initialization::Occupant> units(occupants.begin(), occupants.end());
    for (const auto id : units) {
        const auto owner = grants.players.find(id.owner);
        if (owner == grants.players.end()) continue;
        auto* unit = owner->second.FindByID(id.id);
        if (!unit || unit->operations.IsDelayedDeath() || grants.types.at(unit->type).domain != 0) continue;
        auto destination = initialization::invalid;
        game.map->IterateRing(location.x, location.y, 1, [&](const Map::Plot* p) {
            CheckSeaDestination(*unit, *p, destination);
        });
        if (destination.IsValid()) grants.Set(*unit, destination, true);
        else if (lifetime) lifetime->Kill(unit, true, -1);
        else cities.DelayedDestroy(unit);
    }
}

// City manager dispatches through the owner's cities.
// Linux XP2 RVA 0x28bc380
void World::DestroyCity(Record* city, bool transferring) {
    if (city) Destroy(city, transferring);
}

// Linux XP2 RVA 0x28bc3c0
void World::DestroyDistrict(district_placement::World& sites, DistrictWork* district, bool transferring) {
    if (!district) return;
    const auto owner = district->GetOwner(sites.terrain.builder.yields);
    auto* city = district->EditCity(sites);
    if (district->IsCityCenter(sites)) return DestroyCity(city, transferring);
    if (city) return city->districts.RemoveDistrict(district);
    sites.players.at(owner)->Destroy(district);
}

// Linux XP2 RVA 0x28bc540
bool World::DestroyCityAndMoveCapital(Record* city, bool transferring) {
    if (!city) return false;
    const auto owner = city->GetOwner();
    const auto saved = GreatWorks(*city).works;
    const bool capital = city->IsCapital();
    DestroyCity(city, transferring);
    if (capital) {
        std::vector<Int> removed;
        FindandMovetoNewCapital(owner, saved, &removed);
        RefreshViews();
    }
    return true;
}

// Linux XP2 RVA 0x2a5a200
void CityRules::SetPopulationAfterConquest(Int percent) {
    if (percent) population_after_conquest = percent;
}

// Linux XP2 RVA 0x2a5a120
Int CityRules::CityPopulationAfterConquest(Int population, const Rules& rules) const {
    if (population_after_conquest)
        return std::max(1, Int(Hash(population) * Hash(population_after_conquest)) / 100);
    return std::max(1, Int(float(population) * (1.0f - rules.conquest_population_loss)));
}

namespace {

bool dominant_unit(const World& world, PlotCoord location) {
    auto& grants = world.cities.grants;
    for (Int direction = 0; direction < 6; ++direction) {
        const auto* plot = grants.game.map->GetAdjacentPlot(location, direction);
        if (!plot) continue;
        for (const auto& layer : grants.occupants.layers) {
            const auto* list = layer.Get(plot->location);
            if (!list) continue;
            for (const auto& unit : *list) {
                if (unit.owner == -1 || unit.id == initialization::none) continue;
                if (world.effects.dominant) {
                    if (world.effects.dominant(unit)) return true;
                    continue;
                }
                const auto player = grants.players.find(unit.owner);
                if (player == grants.players.end()) continue;
                const auto* live = player->second.FindByID(unit.id);
                if (live && live->IsDominantOnConquer()) return true;
            }
        }
    }
    return false;
}

const BuildingDefinition* definition(const Record& city, Int type) {
    const auto* buildings = city.queue.effects.buildings;
    if (!buildings || Hash(type) >= buildings->definitions.size()) return nullptr;
    return &buildings->definitions[type];
}

bool wonder_at(const Record& city, Int plot) {
    for (Int i = 0; i < std::ssize(city.buildings.entries); ++i) {
        const auto* def = definition(city, i);
        if (def && def->rules.wonder && city.buildings.GetBuildingLocation(i) == plot) return true;
    }
    return false;
}

TurnDistrict* center_defense(Record& city) {
    const auto* center = city.GetDistrict();
    return center ? center->combat : nullptr;
}

void restore_damage(World& world, TurnDistrict& defense, Int garrison, std::optional<Int> outer) {
    if (world.damage) {
        defense.SetDamage(TurnDistrict::garrison, garrison, *world.damage);
        if (outer) defense.SetDamage(TurnDistrict::outer, *outer, *world.damage);
    } else {
        defense.garrison_damage = std::clamp(garrison, 0, defense.garrison_max);
        if (outer) defense.outer_damage = std::clamp(*outer, 0, defense.outer_max);
    }
}

void restore_district(World& world, Record& city, const DistrictEntry& saved, Hash transfer) {
    auto* work = city.queue.effects.districts;
    if (!work) throw std::logic_error("missing recipient district manager");
    const auto& player = work->player;
    if (Hash(saved.type) >= player.definitions.size() || world.capture_removes_district.contains(saved.type))
        return;
    const auto& def = player.definitions[saved.type];
    if (!def.internal && def.one_per_city && work->GetNumDistrictsOfType(saved.type, false, false)) return;
    Int type = player.GetBuildDistrict(saved.type);
    if (type == -1 && world.base_district.contains(saved.type)) type = world.base_district.at(saved.type);
    if (type == -1 || !player.CanEverZone(type)) return;
    const auto location = saved.location;
    if (!work->sites && !world.effects.create_district)
        throw std::logic_error("missing recipient district allocation");
    auto* district = work->sites ? work->sites->Create(location, type, saved.complete, false) :
        world.effects.create_district(city, location, type, saved.complete, false);
    if (!district) return;
    district->SetCost(saved.cost);
    work->SetPillaged(district, saved.pillaged, -1, Int(transfer), city.queue);
    if (world.effects.place_district) world.effects.place_district(city, *district);
    if (district->combat) restore_damage(world, *district->combat, saved.garrison, saved.outer);
    if (!player.definitions[type].canal || saved.pillaged) return;
    auto& tile = world.cities.plots.at(district->plot);
    if (tile.HasCityAttributes()) tile.SetDomainValid(1, true);
    if (work->sites) work->sites->world.terrain.MarkAdjacentCitiesNavigable(*district->GetPlot(work->world.map));
    else if (world.effects.enable_canal) world.effects.enable_canal(city, district->plot);
}

void receive_work(World& world, Int owner, Int work) {
    auto& grants = world.cities.grants;
    for (Int id : grants.game.players.at(owner).city_order) {
        auto& city = world.cities.players.at(owner).cities.at(id);
        // Each binding owns a separate slot store. Visit them in player order.
        relics::Player player{grants.State(owner).religion, *grants.game.map, *world.culture,
                              {&world.GreatWorks(city), 1}};
        if (deals::ReceiveGreatWork(player, work)) return;
    }
}

void replace_buildings(World& world, Record& city, const std::vector<relics::GreatWorkBuilding>& saved) {
    auto& buildings = city.buildings;
    const auto* production = city.queue.effects.buildings;
    auto* districts = city.queue.effects.districts;
    const auto* player = production && production->player ? production->player :
        world.city_rules.at(city.key.owner).buildings;
    for (Int i = 0; i < std::ssize(buildings.entries); ++i) {
        const auto* def = definition(city, i);
        const Int prerequisite = def ? def->rules.prerequisite_district : -1;
        const bool capital = def ? def->capital : Hash(i) < world.cities.capital_buildings.size() &&
            world.cities.capital_buildings[i];
        if (capital || world.capture_removes_district.contains(prerequisite)) {
            buildings.SetBuildingLocation(i, -1, production);
            continue;
        }
        if (!buildings.HasBuilding(i) || (def && def->rules.wonder)) continue;
        const Int base = def && !def->replaces.empty() ? def->replaces.front() : i;
        const Int replacement = player && !player->build_buildings.empty() ? player->GetBuildBuilding(base) :
            production && production->build_building ? production->build_building(base) : base;
        if (prerequisite != -1 && !(districts ? districts->GetNumDistrictsOfType(prerequisite, true, true) > 0 :
            city.center_complete && prerequisite == world.cities.center_district)) {
            buildings.SetBuildingLocation(replacement, -1, production);
            buildings.SetBuildingLocation(i, -1, production);
            continue;
        }
        if (replacement == i) continue;
        const bool valid = Hash(replacement) < buildings.entries.size();
        if (valid) {
            const auto plot = buildings.GetBuildingLocation(i);
            const bool changed = buildings.GetBuildingLocation(replacement) != plot;
            buildings.SetBuildingLocation(replacement, plot, production);
            if (changed && world.culture && (!production || !production->great_works))
                world.GreatWorks(city).AddGreatWorkSlots(replacement, world.culture->rules);
        }
        buildings.SetBuildingLocation(i, -1, production);
        if (valid) buildings.SetEraCreated(replacement, buildings.GetEraCreated(i));
        buildings.SetEraCreated(i, -1);
        for (const auto& row : saved) {
            if (row.building != i) continue;
            for (const auto& slot : row.slots) {
                if (slot.work == -1) continue;
                spy_operations::RemoveGreatWork(world.GreatWorks(city), slot.work, *world.culture);
                receive_work(world, city.key.owner, slot.work);
            }
        }
    }
}

void publish_buildings(World& world, Record& city) {
    const auto* production = city.queue.effects.buildings;
    auto& buildings = city.buildings;
    const auto& map = *world.cities.grants.game.map;
    for (Int i = 0; i < std::ssize(buildings.entries); ++i) {
        if (!buildings.HasBuilding(i)) continue;
        const auto* def = definition(city, i);
        const auto* work = def && def->completion ? def->completion->work : nullptr;
        if (production)
            production->OnConstructionComplete(city.queue, i, map.GetPlotIndex(city.identity.location), true);
        world.cities.grants.game.GetSignals().building_constructed.Emit(&city, i, buildings.GetBuildingLocation(i), false);
        if (work && work->game_constructed) work->game_constructed(i, buildings.GetBuildingLocation(i), false);
        world.Signal(Step::building, city, i);
        const Int plot = buildings.GetBuildingLocation(i);
        const auto* site = map.GetPlot(plot);
        if (site && work && work->report) {
            work->report(BuildingEvent::started, i, plot, 0);
            work->report(BuildingEvent::plot_progress, i, plot, 100);
            if (const Int revealed = work->revealed ? work->revealed(plot) : 0)
                work->report(BuildingEvent::revealed, i, plot, revealed);
        }
        if (buildings.IsPillaged(i))
            buildings.SetPillaged(i, true, true, -1, city.queue, def ? city.queue.GetBuildingProductionCost(i) : 0);
        if (def && def->rules.wonder && production->wonders)
            production->wonders->world.SetWonderType(site, i, city.key.owner);
    }
}

} // namespace

// Linux XP2 RVA 0x26ac370
void TransferCityProperties(const plot_yield::PropertyMap& saved, Record& city) {
    constexpr Hash key = 0x64a77ab9;
    if (const auto it = saved.find(key); it != saved.end())
        city.EditDynamicProperties().insert_or_assign(key, it->second);
}

// Linux XP2 RVA 0x28bc8e0
DistrictEntry::DistrictEntry() : location(PlotCoord::Default()), id{-1, 0, UINT32_MAX} {}

// Linux XP2 RVA 0x28bc8a0
DistrictEntry::DistrictEntry(DistrictEntry&& source) noexcept
    : location(PlotCoord::Copy(source.location)), type(source.type), complete(source.complete),
      pillaged(source.pillaged), garrison(source.garrison), outer(source.outer), cost(source.cost), id(source.id) {}

// Linux XP2 RVA 0x28bc950
ImprovementEntry::ImprovementEntry() : location(PlotCoord::Default()), id{-1, 0, UINT32_MAX} {}

// Linux XP2 RVA 0x28bca70
ImprovementEntry::ImprovementEntry(ImprovementEntry&& source) noexcept
    : location(PlotCoord::Copy(source.location)), type(source.type), id(source.id), pillaged(source.pillaged) {}

// Linux XP2 RVA 0x28bcac0
ImprovementEntry& ImprovementEntry::operator=(ImprovementEntry&& source) noexcept {
    location = source.location;
    type = source.type;
    id = source.id;
    pillaged = source.pillaged;
    return *this;
}

// Linux XP2 RVA 0x28bcbf0
void ImprovementEntry::MoveBackward(ImprovementEntry* first, ImprovementEntry* last, ImprovementEntry* end) {
    while (first != last) *--end = std::move(*--last);
}

// Linux XP2 RVA 0x28bcb40
ImprovementEntry* ImprovementEntry::UninitializedMove(ImprovementEntry* first, ImprovementEntry* last,
                                                     ImprovementEntry* destination) {
    return std::uninitialized_move(first, last, destination);
}

// Linux XP2 RVA 0x28ba390
Record* World::Transfer(Record& old, Int target, Hash type) {
    if (type != cultural && type != rejected && type != liberation && type != combat)
        throw std::invalid_argument("unsupported city transfer type");
    auto& game = cities.grants.game;
    if (!pressure.find(target) && (type != liberation || !game.processor.players.at(target).valid ||
        std::ranges::find(inactive, target, &identity::Player::id) == inactive.end()))
        throw std::logic_error("missing transfer recipient");
    game.GetSignals().city_transferred.Emit(&old, target, type);
    Signal(Step::transferring, old, target);
    if (free_cities && free_cities->player) {
        FreeCityTransfer view{old.key.owner, old.identity.location};
        if (target == free_cities->player->id && target != old.key.owner) {
            if (effects.free_city) view = effects.free_city(old);
            if ((!view.can_train && !free_cities->player->definitions.empty()) ||
                (!view.can_construct && !view.outer_defense_hp.empty()))
                throw std::logic_error("missing Free Cities build queries");
        }
        view.owner = old.key.owner;
        view.location = old.identity.location;
        free_cities->OnCityTransferred(view, target);
    }
    const auto location = old.GetLocation();
    const Int from = old.key.owner;
    const bool capital = old.IsCapital();
    const bool original_capital = old.original_capital;
    const Int original_owner = GetOriginalOwner(old);
    const auto saved_works = GreatWorks(old).GetGreatWorkBuildings();
    if (!culture) {
        for (const auto& row : saved_works)
            if (std::ranges::any_of(row.slots, [](const auto& slot) { return slot.work != -1; }))
                throw std::logic_error("missing Great Work culture for city transfer");
    }
    std::vector<Int> purchased;
    GetPurchasedPlots(old.key, purchased);
    std::vector<DistrictEntry> districts;
    const auto& roster = old.GetDistricts();
    if (const auto* work = roster.production) {
        districts.reserve(roster.GetList().size());
        const auto save = [&](const DistrictWork* d) {
            if (!d || !d->IsComplete()) return;
            if (work->sites ? d->IsCityCenter(work->sites->world) : d->GetType() == cities.center_district) return;
            if (d->GetTypeHash(work->player.definitions) == 0x62f1b509 && !wonder_at(old, d->plot)) return;
            auto& row = districts.emplace_back();
            row.type = d->GetType();
            row.location = d->GetLocation(*game.map);
            row.complete = d->IsComplete();
            row.pillaged = d->IsPillaged();
            row.garrison = d->combat ? d->combat->GetDamage(TurnDistrict::garrison) : 0;
            row.outer = d->combat ? d->combat->GetDamage(TurnDistrict::outer) : 0;
            row.cost = d->GetCost();
            row.id = district_id(*this, *work, *d);
        };
        if (work->sites) {
            for (Hash id : roster) save(roster.GetDistrictByID(id));
        } else {
            for (const auto* district : work->districts) save(district);
        }
    }
    auto* build = builder_for(*this);
    std::vector<ImprovementEntry> saved_improvements;
    for (Int index : purchased) {
        const auto& plot = cities.plots[index];
        if (plot.improvement == -1 || plot.improvement_owner != from) continue;
        auto& row = saved_improvements.emplace_back();
        row.location = game.map->GetPlotXY(index);
        row.type = plot.improvement;
        row.id = CapturePlot{plot.improvement, from}.GetImprovementID(index);
        row.pillaged = build && build->yields.plots.at(index).IsImprovementPillaged();
        clear_improvement(*this, index);
    }
    const auto saved = old.GetDynamicProperties();
    const auto properties = effects.save_properties ? effects.save_properties(old) : nullptr;
    const Int population = old.city.population;
    const Int loyalty_q8 = old.identity.GetLoyalty();
    const auto* old_defense = center_defense(old);
    const Int garrison = old_defense ? old_defense->GetDamage(TurnDistrict::garrison) : state(old).garrison_damage;
    const Int outer = old_defense ? old_defense->GetDamage(TurnDistrict::outer) : state(old).outer_damage;
    BuildingEntry buildings(old, GreatWorks(old));
    auto faith = old.GetReligion();
    const auto previous = old.GetCulturalIdentity().accumulated;
    if (dominant_unit(*this, location)) {
        const auto religion = cities.grants.State(target).religion
                                  .GetReligionInMajorityOfCities(cities.religions);
        const auto amount = static_cast<Hash>(faith.PressureNeededForMajority(religion)) * 2;
        faith.AddReligiousPressure(religion, static_cast<Int>(amount), -1, cities.religions);
    }

    remove_governors(*this, old);
    found_city::Parameters params{original_owner, game.players.at(target).city_order.empty(),
                                  original_capital, type, GetTurnCityFounded(old), old.name};
    cities.SetAsCapital(old, false);
    Destroy(&old);
    if (effects.displace) {
        for (const auto& improvement : saved_improvements)
            effects.displace(improvement.id, improvement.location);
        for (const auto& d : districts) effects.displace(d.id, d.location);
    }
    std::vector<Int> removed;
    if (capital) {
        if (original_capital && original_owner == from && effects.capital_notice) {
            effects.capital_notice(target, 0xfb03a583, location);
            effects.capital_notice(original_owner, 0xf62e7eab, location);
        }
        FindandMovetoNewCapital(from, saved_works, &removed);
        RefreshViews();
    }
    CheckIfOccupyingCities(from, target);
    auto* city = cities.Create(target, params, location, true);
    if (!city) return nullptr;
    // Initialize copies the new owner to the pre-occupation field (0x28947b6).
    SetOwnerBeforeOccupation(*city, target);
    RefreshViews();
    SetLastTransferType(*city, type);
    auto& status = state(*city);
    const auto& recipient = city_rules.at(target);
    auto* defense = center_defense(*city);
    const auto* production = city->queue.effects.buildings;
    const auto* player = production && production->player ? production->player : recipient.buildings;
    const bool preserve = type == cultural || type == rejected;
    const auto maximum = defense ? defense->garrison_max : rules.center_hit_points;
    const Int damage_value = preserve ? garrison : Int(Hash(maximum) * Hash(rules.captured_damage_percent)) / 100;
    const bool restore_outer = preserve || (player && player->GetCityUrbanDefenses() > 0);
    if (defense) restore_damage(*this, *defense, damage_value, restore_outer ? std::optional{outer} : std::nullopt);
    status.garrison_damage = defense ? defense->garrison_damage : damage_value;
    if (restore_outer) status.outer_damage = defense ? defense->outer_damage : outer;
    SetPurchasedPlots(city->key, purchased);
    for (const auto& d : districts) restore_district(*this, *city, d, type);

    if (effects.report_block) effects.report_block(*city, 0xe05ec908, true);
    auto& slots = GreatWorks(*city);
    city->buildings.CopyBuildings(std::move(buildings), slots, city->yields ? &*city->yields : nullptr);
    if (culture) city->identity.great_works = slots.GetNumGreatWorks(*culture);
    for (Int id : removed) spy_operations::RemoveGreatWork(slots, id, *culture);
    replace_buildings(*this, *city, saved_works);
    publish_buildings(*this, *city);
    PopulationEffects population_effects{city->EditCitizens(), cities.Workers(*city)};
    population_effects.religion = [&](City&, Int delta) {
        city->faith.DoPopulationChange(delta, cities.religions);
    };
    population_effects.signal = [&](const City&, Int) {
        if (cities.dispatch) cities.dispatch(found_city::Step::population, city, nullptr, -1);
    };
    const Int restored = type == combat ? recipient.CityPopulationAfterConquest(population, rules) : population;
    city->city.ChangePopulation(restored - city->city.population, &population_effects);
    DoCityTransferred(*city, previous, from, type, loyalty_q8);
    for (const auto& improvement : saved_improvements) {
        const auto* site = game.map->GetPlot(improvement.location);
        if (build) {
            if (!build->CanBuildImprovement(improvement.type, target, -1, false)) continue;
            build->SetImprovementType(site, improvement.type, target, -1, true);
            if (improvement.pillaged) {
                if (pillage) pillage->SetImprovementPillaged(site, true, -1);
                else if (!build->yields.plots.at(site->index).impassable)
                    build->yields.plots.at(site->index).pillaged = true;
            }
        } else {
            if (effects.can_build && !effects.can_build(improvement.type, target)) continue;
            auto& plot = cities.plots[site->index];
            plot.improvement = improvement.type;
            plot.improvement_owner = target;
        }
    }
    city->faith = std::move(faith);
    const Int majority = city->faith.GetMajorityReligion();
    city->faith.DoConquest(majority, target, city->view, cities.religions);
    city->identity.majority_religion = city->faith.GetMajorityReligion();
    if (game.operation_worlds && game.operation_worlds->spies)
        game.operation_worlds->spies->DisplaceSpiesOnCityCapture(city);
    Signal(Step::spies, *city);
    if (city->has_city_build_ai) Signal(Step::city_ai, *city);
    auto* economy = game.components ? monopolies::Manager::Edit(*game.components) : nullptr;
    if (!economy && build && build->economy) economy = &build->economy->manager;
    if (economy) economy->CalculateResourceMonopolies();
    Signal(Step::monopolies, *city);
    if (type == cultural && effects.report) effects.report(0xcf61eb26, *city, from);
    TransferCityProperties(saved, *city);
    if (properties) properties(*city);
    Signal(Step::properties, *city, from);
    if (effects.report_block) effects.report_block(*city, 0xe05ec908, false);
    if (effects.report) effects.report(0xe05ec908, *city, from);
    return city;
}

// Linux XP2 RVA 0x2063b50
Int Diplomacy::DisposeOfRebelledCity(const ActivationCity& city) const {
    const Int previous = city.GetJustRebelledFrom();
    if (previous == -1) return 0;
    return relations && relations->allied.at(previous) && !permanent.at(previous) ? 4 : 0;
}

std::span<const Int> World::GetAliveFreeCityIDs() const {
    return cities.grants.game.GetAliveFreeCityIDs();
}

// Linux XP2 RVA 0x281a1e0
void Destroy::SetParameters(Int directive, Request& request) {
    request.directive = directive;
}

// Linux XP2 RVA 0x281a200
bool Destroy::MakeRequest(Int directive, Request& request) const {
    if (!handler) return false;
    request.type = *handler;
    SetParameters(directive, request);
    return true;
}

// Linux XP2 RVA 0x281ffc0
bool Destroy::CanStart(const ActivationCity* city, const Request& request) const {
    if (!city || request.directive != 4) return true;
    if (city->GetJustRebelledFrom() == -1) return false;
    const auto free = world.GetAliveFreeCityIDs();
    return !free.empty() && free.front() != -1;
}

// Linux XP2 RVA 0x281a570
bool Destroy::UpdatesEndTurnBlockingState() {
    return true;
}

namespace {

// Both dispatch tables accept indices and hashes. The expansion adds the
// rebellion paths, the liberator field and the loyalty callback on Keep.
void resolve_disposition(World& world, Record& city, const Destroy::Request& request, bool expansion) {
    const Int owner = city.key.owner;
    auto& diplomacy = world.diplomacy.at(owner);
    const auto& game = world.cities.grants.game;
    const Hash directive = Hash(*request.directive);
    switch (directive) {
    case 0: case 0x648b5609: // LIBERATE_FOUNDER
    case 1: case 0x33ada40c: { // LIBERATE_PREVIOUS_OWNER
        const auto recipient = directive == 0 || directive == 0x648b5609
            ? GetOriginalOwner : GetOwnerBeforeOccupation;
        auto* result = world.Transfer(city, recipient(city), liberation);
        if (!result) return;
        const Int target = recipient(*result);
        if (game.processor.players.at(target).major) {
            if (world.effects.expel_territory)
                world.effects.expel_territory(owner, target, 2, std::nullopt);
        } else if (world.effects.expel_tile) {
            world.effects.expel_tile(owner, 2, result->identity.location, false);
        }
        SetOwnerBeforeOccupation(*result, recipient(*result));
        if (expansion) SetLiberator(*result, owner);
        world.SetOccupied(*result, false);
        diplomacy.ChangeNumCitiesLiberated(recipient(*result), 1);
        world.cities.grants.game.GetSignals().city_liberated.Emit(owner, result);
        world.Signal(Step::liberated, *result, owner);
        if (world.effects.report) world.effects.report(0x29115d4a, *result, owner);
        break;
    }
    case 2: case 0x029a5a40: { // Keep
        const Hash type = GetLastTransferType(city);
        if (expansion && type == cultural) {
            city.identity.ResetAccumulatedIdentity();
            world.Signal(Step::kept, city, owner);
        } else if (type != rejected) {
            const Int previous = GetOwnerBeforeOccupation(city);
            const auto& former = game.processor.players.at(previous);
            const bool free = expansion && game.config.slots.at(previous).level == initialization::free_cities;
            if ((former.alive && !free) || world.rules.occupied_forever) {
                world.SetOccupied(city, former.valid && former.alive && diplomacy.relations &&
                    diplomacy.relations->at_war.at(previous));
                // XP2 stores true here even if IsAtWarWith returned false.
                diplomacy.SetOccupyingOriginalCity(GetOwnerBeforeOccupation(city), true);
                world.Signal(Step::occupied, city, GetOwnerBeforeOccupation(city));
            } else {
                world.Signal(Step::last_occupied, city, previous);
            }
            world.ExpelForeignUnitsFromTerritory(owner, 5);
        }
        if (expansion) city.identity.DoCityKept(world.pressure);
        break;
    }
    case 3: case 0x880500fc: // Raze
        diplomacy.ChangeNumCitiesRazed(GetOwnerBeforeOccupation(city), 1);
        world.Signal(Step::razed, city, GetOwnerBeforeOccupation(city));
        world.DestroyCity(&city, false);
        break;
    case 4: case 0xaac25ec0: { // Reject
        if (!expansion) return;
        const auto free = world.GetAliveFreeCityIDs();
        if (free.empty() || free.front() == -1) return;
        if (auto* result = world.Transfer(city, free.front(), rejected))
            result->identity.DoRejectedByPlayer(world.pressure, owner);
        break;
    }
    }
}

} // namespace

// Linux XP2 RVA 0x2819cc0
bool Destroy::BaseCanStart(const ActivationCity*, const Request&) { return true; }

// Linux XP2 RVA 0x2819cd0
void Destroy::BaseStart(Record& city, const Request& request, const CityCommandContext* context) const {
    if (!request.directive) return;
    world.state(city).activation.SetJustConqueredFrom(-1);
    if (context) context->BaseStart(CityCommand::destroy);
    world.Signal(Step::command, city, *request.directive);
    resolve_disposition(world, city, request, false);
}

// Both directive encodings enter the same branches. CanStart only checks
// the numeric Reject. A present but unknown directive still runs the prefix.
// Linux XP2 RVA 0x2820030
void Destroy::Start(Record& city, const Request& request, const CityCommandContext* context) const {
    if (!request.directive) return;
    auto& activation = world.state(city).activation;
    activation.SetJustConqueredFrom(-1);
    activation.SetJustRebelledFrom(-1);
    if (context) context->BaseStart(CityCommand::destroy);
    world.Signal(Step::command, city, *request.directive);
    resolve_disposition(world, city, request, true);
}

// Linux XP2 RVA 0x2ba10b0
void Player::TransferCityByCulturalIdentity(Hash id, Int target) {
    auto* city = world.Find({owner, id});
    if (!city || target == -1 || city->identity.owner == -1) return;
    const Int from = city->identity.owner;
    const bool occupied = world.IsOccupied(*city, true);
    const Int previous = GetOwnerBeforeOccupation(*city);
    const auto& effects = world.effects;
    world.Signal(Step::losing, *city, owner);
    if (effects.notify) effects.notify(from, 0xf44f1408, *city);
    city = world.Transfer(*city, target, cultural);
    if (!city) return; // Guard the native caller's successful placement assumption.
    auto& activation = world.state(*city).activation;
    activation.SetJustRebelledFrom(from);
    if (occupied && previous != -1) world.CheckIfOccupyingCities(from, previous);
    world.Signal(Step::rebelled, *city, owner);

    auto& game = world.cities.grants.game;
    if (game.processor.players.at(target).human) {
        if (effects.notify) effects.notify(target, 0x291bf084, *city);
    } else {
        CityCommandContext context{world, *city};
        CityCommandManager commands{game.processor, nullptr, world.paused, &context};
        Destroy destroy{world, commands.handlers.GetHandlerIDFromHash(CityCommand::destroy)};
        Destroy::Request request;
        const auto choice = world.diplomacy.at(target).DisposeOfRebelledCity(activation);
        if (choice == 0 || choice == 4) destroy.MakeRequest(choice == 0 ? 2 : 4, request);
        CityCommand command{request.type};
        if (request.directive) command.parameters = *request.directive;
        if (commands.CanStart(command)) {
            const auto index = game.map->GetPlotIndex(city->identity.location);
            commands.Start(command);
            const auto key = world.cities.plots.at(index).purchased;
            city = key ? world.Find(*key) : nullptr;
            if (!city) return;
        }
    }
    for (Int observer : game.lists.majors) {
        if (observer == from || observer == target) continue;
        if (!effects.revealed || !effects.revealed(observer, city->identity.location)) continue;
        if (game.config.slots.at(target).level == initialization::free_cities ||
            game.config.slots.at(from).level == initialization::free_cities) {
            if (effects.notify) effects.notify(observer, 0x01084acd, *city);
        }
    }
}

Roster::Roster(Player& owner)
    : player(owner), grants(player.world.cities.grants.State(player.owner)),
      manager(PlayerTurnManager::Initialize(grants.movement, *this)) {
    manager.city_transfers = &player;
    auto& game = player.world.cities.grants.game;
    manager.gameplay = &game.gameplay;
    auto& instance = game.players.at(player.owner);
    auto& cities = player.world.cities.players[player.owner];
    cities.owner = &instance;
    if (instance.districts) instance.districts->owner = &instance;
    instance.roster = this;
}

Roster::~Roster() {
    auto& binding = player.world.cities.grants.game.players.at(player.owner).roster;
    if (binding == this) binding = nullptr;
}

void Roster::Run(ActivationStep step) { if (run) run(step); }
void Roster::CalculateScore(bool value) { if (score) score(value); }
void Roster::ActivateAIControl(bool first) { if (ai) ai(first); }

std::span<const Hash> Roster::CityOrder() const {
    cities.clear();
    const auto& owner = player.world.cities.players.at(player.owner);
    for (auto it = owner.Begin(); it != owner.End(); ++it) cities.push_back(it->second.GetID());
    return cities;
}

ActivationCity* Roster::FindCity(Id key) {
    return player.world.FindCity(player.owner, key);
}

void Roster::ActivateCity(Id key) {
    auto* city = player.world.Find({player.owner,key});
    if (!city) return;
    if (!city_inputs) throw std::logic_error("missing activation inputs for live city");
    auto inputs = city_inputs(*city, player.world.state(*city).activation);
    inputs.growth.housing.owner_fresh_water_bonus =
        player.world.cities.players.at(player.owner).HasCitiesFreshWaterHousingBonus();
    city->EditTurnManager().DoTurnActivate(inputs);
}

void Roster::TransferCityByCulturalIdentity(Id key, Int target) {
    player.TransferCityByCulturalIdentity(key, target);
}

std::span<const Hash> Roster::UnitOrder() const {
    grants.GetUnitIDs(units);
    return units;
}

void Roster::TurnStartCheck(Id key) { if (unit_start) unit_start(key); }
void Roster::CheckPromoteNotification(Id key) { if (promote) promote(key); }
bool& Roster::ProcessedTurn(Id key) { return grants.units.at(key).processed_turn; }
void Roster::ReportAttacksRemaining(Id key, Int value) { if (attacks) attacks(key, value); }
void Roster::ReportProcessedTurn(Id key) { if (processed) processed(key); }

std::span<const Hash> Roster::FormationOrder() const {
    formations.clear();
    for (const auto& [id, group] : grants.movement.formations) formations.push_back(id);
    std::ranges::sort(formations, initialization::SlotOrder{});
    return formations;
}

void Roster::Send(movement::Event event) { player.world.cities.grants.reports.Send(event); }

// Linux XP2 RVA 0x2a5c400
void CityRules::Clear(found_city::Player& manager) {
    while (!manager.cities.empty()) {
        auto it = manager.cities.begin();
        found_city::ReleaseCity(it->second);
        manager.cities.erase(it);
        manager.RefreshQueues();
    }
    manager.free_slots.clear();
    for (Hash i = manager.slot_capacity; i != 0; --i)
        manager.free_slots.push_back(static_cast<std::uint16_t>(i - 1));
    manager.peak_slot = manager.serial = 0;
    manager.RefreshQueues();
    if (manager.owner) manager.owner->city_order.clear();
}

// Linux XP2 RVA 0x2a58a70
void CityRules::Reset(found_city::Player& manager, std::span<const BuildingDefinition> definitions,
                      const BuildingTraits& traits) {
    if (!buildings || !manager.owner || !manager.owner->districts)
        throw std::logic_error("missing city production managers");
    Clear(manager);
    buildings->cities = {};
    buildings->build_buildings.clear();
    buildings->SetCanEverConstruct(definitions, traits);
    manager.fresh_water_housing = false;
    buildings->urban_defenses = 0;
    manager.peak = 0;
    manager.SetHomeContinent(-1);
    manager.continents.clear();
    manager.extra_off_continent = 0;
    population_after_conquest = 0;
    buildings->banned.clear();
    manager.owner->districts->banned_districts.clear();
    buildings->district_bans.clear();
    banned_projects.clear();
}

// Linux XP2 RVA 0x2a58b80
void CityRules::Initialize(initialization::Player& player, found_city::Player& manager,
                           std::span<const BuildingDefinition> definitions, const BuildingTraits& traits,
                           const std::function<Disconnect(LockHandler)>& subscribe) {
    manager.owner = &player;
    archive_id = player.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(manager.GetPlayer().GetID()), 0x15, 0}.GetBits()
        : initialization::none;
    Reset(manager, definitions, traits);
    auto next = subscribe([&manager](bool locked) { OnGameStateLocked(manager, locked); });
    if (unsubscribe) unsubscribe();
    unsubscribe = std::move(next);
    initialized = true;
}

// Linux XP2 RVA 0x2a58ca0
void CityRules::OnGameStateLocked(found_city::Player& manager, bool locked) {
    for (auto it = manager.Begin(); it != manager.End(); ++it) {
        if (auto& yields = it->second.yields) yields->OnGameStateLocked(locked);
    }
}

// Linux XP2 RVA 0x2a58d30
void CityRules::Uninitialize(found_city::Player& manager, std::span<const BuildingDefinition> definitions,
                             const BuildingTraits& traits, const std::function<void(Record&)>& before_clear) {
    archive_id = initialization::none;
    if (before_clear) {
        for (auto it = manager.Begin(); it != manager.End(); ++it) before_clear(it->second);
    }
    Reset(manager, definitions, traits);
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
    initialized = false;
}

// Linux XP2 RVA 0x2a5b460
void CityRules::SetCityUrbanDefenses(const found_city::Player& manager, Int value) {
    if (!buildings) throw std::logic_error("missing building production manager");
    buildings->urban_defenses = value;
    if (report) report(0x93556d2d, manager.GetPlayer().GetID(), value);
}

namespace {

void unban(std::vector<Int>& entries, Int type) {
    const auto it = std::ranges::find(entries, type);
    if (it != entries.end()) entries.erase(it);
}

} // namespace

// Linux XP2 RVA 0x2a5a4f0
void CityRules::SetProjectProductionBanned(found_city::Player& manager, Int project, bool ban) {
    if (project == -1) return;
    if (!ban) return unban(banned_projects, project);
    if (!manager.owner) throw std::logic_error("missing city manager owner");
    banned_projects.push_back(project);
    player_effects::Grants grants{*manager.owner};
    grants.report_order = report_order;
    for (auto it = manager.Begin(); it != manager.End(); ++it) {
        auto& queue = it->second.queue;
        if (queue.GetCurrentProduction(ProductionKind::project) == project)
            grants.RemoveProject(queue, project);
    }
}

// Linux XP2 RVA 0x2a5a6f0
bool CityRules::IsProjectProductionBanned(Int project) const {
    return std::ranges::find(banned_projects, project) != banned_projects.end();
}

// Linux XP2 RVA 0x2a5a390
void CityRules::SetDistrictProductionBanned(found_city::Player& manager, Int district, bool ban) {
    if (district == -1) return;
    if (!manager.owner || !manager.owner->districts) throw std::logic_error("missing district manager");
    auto& entries = manager.owner->districts->banned_districts;
    if (!ban) return unban(entries, district);
    entries.push_back(district);
    for (auto it = manager.Begin(); it != manager.End(); ++it) {
        auto& city = it->second;
        if (city.GetBuildQueue().GetCurrentProduction(ProductionKind::district) == district)
            RemoveDistrict(city, district);
    }
}

// Linux XP2 RVA 0x285cc60
void CityRules::RemoveDistrict(Record& city, DistrictWork* district) {
    if (!district || district->IsComplete()) return;
    const auto type = district->GetType();
    auto* work = city.queue.effects.districts;
    if (!work || !work->sites) throw std::logic_error("missing placement manager for district removal");
    city.queue.RemoveDistrictProgress(district);
    work->sites->world.terrain.DestroyDistrict(city, district);
    JustRemoveDistrict(city, type);
}

// Linux XP2 RVA 0x285ccc0
void CityRules::OnDistrictRemoved(Record& city, DistrictWork* district) {
    if (!district) return;
    if (!district->IsComplete()) return RemoveDistrict(city, district);
    city.queue.RemoveDistrictBuildings(district);
    city.queue.RemoveDistrictDependentBuildings(district->GetType());
    city.queue.RemoveDistrictProgress(district);
}

// Linux XP2 RVA 0x285ca20
bool CityRules::JustRemoveDistrict(Record& city, Int district) {
    auto& queue = city.queue;
    auto* work = queue.effects.districts;
    if (work) district = work->player.GetDistrictIndex(district);
    if (district == -1) return false;
    auto* instance = work && work->sites ? city.districts.EditDistrict(district) :
        work ? work->GetDistrict(district) : nullptr;
    if (instance && !instance->IsComplete()) {
        if (!work->sites) throw std::logic_error("missing placement manager for district removal");
        queue.RemoveDistrictProgress(instance);
        work->sites->world.terrain.DestroyDistrict(city, instance);
    }
    bool removed = false;
    for (std::size_t i = 0; i < queue.entries.size();) {
        const auto& node = queue.entries[i];
        if (node.item.kind != ProductionKind::district || node.GetDistrictType() != district) {
            ++i;
            continue;
        }
        if (i == 0) queue.JustPopFront();
        else queue.entries.erase(queue.entries.begin() + i);
        if (!queue.effects.delayed_death) {
            if (report_order) report_order(queue, 2, -1);
            if (queue.entries.empty()) {
                if (queue.effects.report) queue.effects.report(QueueChange::cleared);
            } else if (queue.effects.report_removed) queue.effects.report_removed(static_cast<Int>(i));
        }
        removed = true;
        i = 0;
    }
    queue.CheckProduction();
    return removed;
}

// Linux XP2 RVA 0x285cc30
bool CityRules::RemoveDistrict(Record& city, Int district) {
    const auto removed = JustRemoveDistrict(city, district);
    if (removed) city.queue.DoNewFrontCheck();
    return removed;
}

} // namespace c6::city_transfer

#if 0 // XP2 scaffold
// GameCore::AI::Diplomatic
// XP2 pending 0x205d5a0
c6::city_transfer::Diplomacy::Diplomacy() {
    throw "TODO: reconstruct 0x205d5a0";
}
// XP2 pending 0x205e370
c6::city_transfer::Diplomacy::~Diplomacy() {
    throw "TODO: reconstruct 0x205e370";
}
// XP2 pending 0x205e600
c6::city_transfer::Diplomacy::~Diplomacy() {
    throw "TODO: reconstruct 0x205e600";
}
// XP2 pending 0x205e620
void c6::city_transfer::Diplomacy::Initialize(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x205e620";
}
// XP2 pending 0x2063c40
void c6::city_transfer::Diplomacy::InitializePostLoad() {
    throw "TODO: reconstruct 0x2063c40";
}
// XP2 pending 0x2063c90
void c6::city_transfer::Diplomacy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x2063c90";
}
// XP2 pending 0x205eab0
void c6::city_transfer::Diplomacy::Uninitialize() {
    throw "TODO: reconstruct 0x205eab0";
}
// XP2 pending 0x2061330
void c6::city_transfer::Diplomacy::OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
    throw "TODO: reconstruct 0x2061330";
}
// XP2 pending 0x2061510
void c6::city_transfer::Diplomacy::ReinitializeStates(const GameCore::Player::Instance * revivedPlayer) {
    throw "TODO: reconstruct 0x2061510";
}
// XP2 pending 0x206f9e0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetMinimalForceStrengthToWatch() const {
    throw "TODO: reconstruct 0x206f9e0";
}
// XP2 pending 0x206fa00
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetMinimalForceStrengthToWorry() const {
    throw "TODO: reconstruct 0x206fa00";
}
// XP2 pending 0x2062b50
const char * c6::city_transfer::Diplomacy::GetDiplomaticState(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2062b50";
}
// XP2 pending 0x2062b70
int c6::city_transfer::Diplomacy::GetDiplomaticStateIndex(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2062b70";
}
// XP2 pending 0x2062b90
void c6::city_transfer::Diplomacy::AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount) {
    throw "TODO: reconstruct 0x2062b90";
}
// XP2 pending 0x2062c10
void c6::city_transfer::Diplomacy::AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility) {
    throw "TODO: reconstruct 0x2062c10";
}
// XP2 pending 0x206fa20
int c6::city_transfer::Diplomacy::GetDiplomaticScore(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x206fa20";
}
// XP2 pending 0x206f9a0
int c6::city_transfer::Diplomacy::GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const {
    throw "TODO: reconstruct 0x206f9a0";
}
// XP2 pending 0x2112e60
GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference> & c6::city_transfer::Diplomacy::EditAlliancePreferences() {
    throw "TODO: reconstruct 0x2112e60";
}
// XP2 pending 0x208eb70
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    throw "TODO: reconstruct 0x208eb70";
}
// XP2 pending 0x2112ed0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & c6::city_transfer::Diplomacy::EditDiplomaticPreferences() {
    throw "TODO: reconstruct 0x2112ed0";
}
// XP2 pending 0x206d9b0
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetActionDesirability(GameCore::AI::DiplomaticActions action) const {
    throw "TODO: reconstruct 0x206d9b0";
}
// XP2 pending 0x2062ca0
GameCore::PlayerTypes c6::city_transfer::Diplomacy::GetPlayerId() const {
    throw "TODO: reconstruct 0x2062ca0";
}
// XP2 pending 0x206e300
const GameCore::Player::Instance * c6::city_transfer::Diplomacy::GetPlayer() const {
    throw "TODO: reconstruct 0x206e300";
}
// XP2 pending 0x2062cb0
bool c6::city_transfer::Diplomacy::WillUseNukesAgainst(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x2062cb0";
}
// XP2 pending 0x2062d80
void c6::city_transfer::Diplomacy::MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise) {
    throw "TODO: reconstruct 0x2062d80";
}
// XP2 pending 0x2063120
GameCore::FixedPoint c6::city_transfer::Diplomacy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x2063120";
}
// XP2 pending 0x2063190
GameCore::FixedPoint c6::city_transfer::Diplomacy::DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x2063190";
}
// XP2 pending 0x2063230
void c6::city_transfer::Diplomacy::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x2063230";
}
// XP2 pending 0x206f9d0
bool c6::city_transfer::Diplomacy::WantsToBefriend(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x206f9d0";
}
// XP2 pending 0x2060290
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    throw "TODO: reconstruct 0x2060290";
}
// XP2 pending 0x20628c0
void c6::city_transfer::Diplomacy::SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference) {
    throw "TODO: reconstruct 0x20628c0";
}
// XP2 pending 0x2063290
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    throw "TODO: reconstruct 0x2063290";
}
// XP2 pending 0x20629e0
void c6::city_transfer::Diplomacy::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    throw "TODO: reconstruct 0x20629e0";
}
// XP2 pending 0x20632e0
bool c6::city_transfer::Diplomacy::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    throw "TODO: reconstruct 0x20632e0";
}
// XP2 pending 0x2063310
void c6::city_transfer::Diplomacy::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    throw "TODO: reconstruct 0x2063310";
}
// XP2 pending 0x206f370
bool c6::city_transfer::Diplomacy::IsMajorThreat(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x206f370";
}
// XP2 pending 0x208c510
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetThreatValue(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x208c510";
}
// XP2 pending 0x2063350
GameCore::PlayerTypes c6::city_transfer::Diplomacy::GetGreatestThreat() const {
    throw "TODO: reconstruct 0x2063350";
}
// XP2 pending 0x20633f0
int c6::city_transfer::Diplomacy::GetThreatRanking(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x20633f0";
}
// XP2 pending 0x208c540
int c6::city_transfer::Diplomacy::GetNumMajorsMet() const {
    throw "TODO: reconstruct 0x208c540";
}
// XP2 pending 0x206e1c0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetTrustValue(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x206e1c0";
}
// XP2 pending 0x206dcd0
void c6::city_transfer::Diplomacy::AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x206dcd0";
}
// XP2 pending 0x20634c0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetTradeDiscountValue(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x20634c0";
}
// XP2 pending 0x2c70430
void c6::city_transfer::Diplomacy::TrackTradedFavor(int favorAmt) {
    throw "TODO: reconstruct 0x2c70430";
}
// XP2 pending 0x206f310
int c6::city_transfer::Diplomacy::GetFavorTradedThisTurn() const {
    throw "TODO: reconstruct 0x206f310";
}
// XP2 pending 0x20635a0
GameCore::AI::DiplomaticThreat c6::city_transfer::Diplomacy::GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x20635a0";
}
// XP2 pending 0x2063660
GameCore::AI::DiplomaticTrust c6::city_transfer::Diplomacy::GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const {
    throw "TODO: reconstruct 0x2063660";
}
// XP2 pending 0x206de90
const GameCore::AI::ActionEvalVector & c6::city_transfer::Diplomacy::GetDiploActionEvaluators() const {
    throw "TODO: reconstruct 0x206de90";
}
// XP2 pending 0x20a09a0
GameCore::AI::ActionEvalVector & c6::city_transfer::Diplomacy::EditDiploActionEvaluators() {
    throw "TODO: reconstruct 0x20a09a0";
}
// XP2 pending 0x1fe5120
bool c6::city_transfer::Diplomacy::HasAnalyzedDiplomaticRelations() const {
    throw "TODO: reconstruct 0x1fe5120";
}
// XP2 pending 0x208ea70
void c6::city_transfer::Diplomacy::SetTradeWithHuman(bool trade) {
    throw "TODO: reconstruct 0x208ea70";
}
// XP2 pending 0x208ebe0
bool c6::city_transfer::Diplomacy::GetTradeWithHuman() const {
    throw "TODO: reconstruct 0x208ebe0";
}
// XP2 pending 0x208ec00
void c6::city_transfer::Diplomacy::ClearRequestedItems() {
    throw "TODO: reconstruct 0x208ec00";
}
// XP2 pending 0x2063730
bool c6::city_transfer::Diplomacy::IsItemExcluded(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) const {
    throw "TODO: reconstruct 0x2063730";
}
// XP2 pending 0x20637c0
void c6::city_transfer::Diplomacy::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    throw "TODO: reconstruct 0x20637c0";
}
// XP2 pending 0x2063900
void c6::city_transfer::Diplomacy::SetExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    throw "TODO: reconstruct 0x2063900";
}
// XP2 pending 0x2063960
GameCore::AI::CityDisposition c6::city_transfer::Diplomacy::DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const {
    throw "TODO: reconstruct 0x2063960";
}
// XP2 pending 0x2063d50
GameCore::AI::DiplomaticActions c6::city_transfer::Diplomacy::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action) {
    throw "TODO: reconstruct 0x2063d50";
}
// XP2 pending 0x2065eb0
bool c6::city_transfer::Diplomacy::CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> > & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const {
    throw "TODO: reconstruct 0x2065eb0";
}
// XP2 pending 0x2067ec0
bool c6::city_transfer::Diplomacy::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    throw "TODO: reconstruct 0x2067ec0";
}
// XP2 pending 0x2067fd0
GameCore::Diplomacy::Deal::ProposalAction c6::city_transfer::Diplomacy::ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation) {
    throw "TODO: reconstruct 0x2067fd0";
}
// XP2 pending 0x20692e0
GameCore::Diplomacy::Deal::ProposalAction c6::city_transfer::Diplomacy::ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer) {
    throw "TODO: reconstruct 0x20692e0";
}
// XP2 pending 0x2069740
void c6::city_transfer::Diplomacy::ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult) {
    throw "TODO: reconstruct 0x2069740";
}
// XP2 pending 0x208ec30
const Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > & c6::city_transfer::Diplomacy::GetInfluenceModifiers() const {
    throw "TODO: reconstruct 0x208ec30";
}
// XP2 pending 0x2063e00
GameCore::AI::DiplomaticActions c6::city_transfer::Diplomacy::GetBestAction(const Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const {
    throw "TODO: reconstruct 0x2063e00";
}
// XP2 pending 0x2063f10
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int, eastl::allocator> * invalidDealItems) const {
    throw "TODO: reconstruct 0x2063f10";
}
// XP2 pending 0x20641a0
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const {
    throw "TODO: reconstruct 0x20641a0";
}
// XP2 pending 0x20642b0
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, uint & dealSecondParam, bool isEmergency) const {
    throw "TODO: reconstruct 0x20642b0";
}
// XP2 pending 0x2064fb0
GameCore::AI::TradeItemDesirability c6::city_transfer::Diplomacy::EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const {
    throw "TODO: reconstruct 0x2064fb0";
}
// XP2 pending 0x205ef60
void c6::city_transfer::Diplomacy::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x205ef60";
}
// XP2 pending 0x2063bc0
void c6::city_transfer::Diplomacy::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    throw "TODO: reconstruct 0x2063bc0";
}
// XP2 pending 0x20617f0
std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > c6::city_transfer::Diplomacy::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    throw "TODO: reconstruct 0x20617f0";
}
// XP2 pending 0x205d390
void c6::city_transfer::Diplomacy::InitArchive() {
    throw "TODO: reconstruct 0x205d390";
}
// XP2 pending 0x205c360
void c6::city_transfer::Diplomacy::InitializeLists(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x205c360";
}
// XP2 pending 0x2060b70
GameCore::AI::OffTurnProcessingStatus c6::city_transfer::Diplomacy::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x2060b70";
}
// XP2 pending 0x20612d0
bool c6::city_transfer::Diplomacy::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x20612d0";
}
// XP2 pending 0x2060870
void c6::city_transfer::Diplomacy::AnalyzeDiplomaticPartners() {
    throw "TODO: reconstruct 0x2060870";
}
// XP2 pending 0x2060e10
void c6::city_transfer::Diplomacy::CalculateThreatAndTrust() {
    throw "TODO: reconstruct 0x2060e10";
}
// XP2 pending 0x2061e30
void c6::city_transfer::Diplomacy::GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar) {
    throw "TODO: reconstruct 0x2061e30";
}
// XP2 pending 0x2061ef0
void c6::city_transfer::Diplomacy::MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second) {
    throw "TODO: reconstruct 0x2061ef0";
}
// XP2 pending 0x2061fb0
void c6::city_transfer::Diplomacy::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    throw "TODO: reconstruct 0x2061fb0";
}
// XP2 pending 0x2062020
void c6::city_transfer::Diplomacy::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    throw "TODO: reconstruct 0x2062020";
}
// XP2 pending 0x2062070
void c6::city_transfer::Diplomacy::OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    throw "TODO: reconstruct 0x2062070";
}
// XP2 pending 0x20620f0
void c6::city_transfer::Diplomacy::OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    throw "TODO: reconstruct 0x20620f0";
}
// XP2 pending 0x2062170
void c6::city_transfer::Diplomacy::OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    throw "TODO: reconstruct 0x2062170";
}
// XP2 pending 0x2062230
void c6::city_transfer::Diplomacy::OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    throw "TODO: reconstruct 0x2062230";
}
// XP2 pending 0x20622b0
void c6::city_transfer::Diplomacy::OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c) {
    throw "TODO: reconstruct 0x20622b0";
}
// XP2 pending 0x2062330
void c6::city_transfer::Diplomacy::OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c) {
    throw "TODO: reconstruct 0x2062330";
}
// XP2 pending 0x20623f0
void c6::city_transfer::Diplomacy::OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState) {
    throw "TODO: reconstruct 0x20623f0";
}
// XP2 pending 0x2062500
void c6::city_transfer::Diplomacy::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    throw "TODO: reconstruct 0x2062500";
}
// XP2 pending 0x2062510
void c6::city_transfer::Diplomacy::OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    throw "TODO: reconstruct 0x2062510";
}
// XP2 pending 0x2062670
void c6::city_transfer::Diplomacy::OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    throw "TODO: reconstruct 0x2062670";
}
// XP2 pending 0x2062a30
void c6::city_transfer::Diplomacy::OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    throw "TODO: reconstruct 0x2062a30";
}
// XP2 pending 0x205fd60
void c6::city_transfer::Diplomacy::AdjustAllianceCosts() {
    throw "TODO: reconstruct 0x205fd60";
}
// XP2 pending 0x2065630
GameCore::Diplomacy::Deal::ItemArray c6::city_transfer::Diplomacy::GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const {
    throw "TODO: reconstruct 0x2065630";
}
// XP2 pending 0x20602e0
void c6::city_transfer::Diplomacy::LogDiplomaticScores() {
    throw "TODO: reconstruct 0x20602e0";
}
// XP2 pending 0x20605d0
void c6::city_transfer::Diplomacy::LogActionScores() {
    throw "TODO: reconstruct 0x20605d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy
// XP2 pending 0x281a550
c6::city_transfer::Destroy::~Destroy() {
    throw "TODO: reconstruct 0x281a550";
}
// XP2 pending 0x2819af0
void c6::city_transfer::Destroy::Register() {
    throw "TODO: reconstruct 0x2819af0";
}
// XP2 pending 0x2819b20
GameCore::City::Commands::Destroy * c6::city_transfer::Destroy::Create() {
    throw "TODO: reconstruct 0x2819b20";
}
// XP2 pending 0x2819b60
c6::city_transfer::Destroy::Destroy() {
    throw "TODO: reconstruct 0x2819b60";
}
// XP2 pending 0x281a580
c6::city_transfer::Destroy::ClassParameters * c6::city_transfer::Destroy::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281a580";
}
// XP2 pending 0x281a590
const c6::city_transfer::Destroy::ClassParameters * c6::city_transfer::Destroy::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Destroy
// XP2 pending 0x2820640
GameCore::City::Commands::XP1::Destroy::~Destroy() {
    throw "TODO: reconstruct 0x2820640";
}
// XP2 pending 0x281ff30
GameCore::City::Commands::XP1::Destroy * GameCore::City::Commands::XP1::Destroy::Create() {
    throw "TODO: reconstruct 0x281ff30";
}
// XP2 pending 0x281ffa0
GameCore::City::Commands::XP1::Destroy::Destroy() {
    throw "TODO: reconstruct 0x281ffa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Manager
// XP2 pending 0x28bc470
FAutoArchive * GameCore::City::Manager::CreateCity(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x28bc470";
}
// XP2 pending 0x28bc500
bool GameCore::City::Manager::DestroyCity(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x28bc500";
}
// XP2 pending 0x28bc600
FAutoArchive * GameCore::City::Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x28bc600";
}
// XP2 pending 0x28bc690
bool GameCore::City::Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x28bc690";
}
// XP2 pending 0x28ba220
uint GameCore::City::Manager::GetNumOriginalAICities(bool neverHuman) {
    throw "TODO: reconstruct 0x28ba220";
}
#endif // XP2 scaffold
