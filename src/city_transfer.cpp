#include "c6/city_command_requests.hpp"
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

// Release the live bindings before the roster erases the C++ storage.
// Linux XP2 RVA 0x2893ac0
void ReleaseCity(Record& city) {
    city.UnsubscribeFromSignals(true);
    UninitializeResources(city.EditResources());
    city.events.Uninitialize();
    city.EditReligion().Uninitialize();
    city.SetModifierObject({});
    if (auto* world = city.districts.world) {
        if (world->check_no_city_references) world->check_no_city_references(city);
        if (world->destroy_city_build_ai) {
            const auto component = city.has_city_build_ai ? std::optional{city.city_build_ai_id} : std::nullopt;
            world->destroy_city_build_ai(city.GetOwner(), component);
        }
    }
    city.has_city_build_ai = false;
    // FAutoVariable removes itself before destroying its contained value.
    // The queue destructor can notify live gameplay observers at that point.
    city.archive.ReleasePowerAndIdentity();
    while (!city.archive.variables.empty()) {
        const bool queue = city.archive.variables.back().value == &city.queue;
        city.archive.ReleaseLast();
        if (queue) ReleaseBuildQueue(city.queue);
    }
    city.archive.Close();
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
BuildingEntry::BuildingEntry(Record& source, const relics::Buildings& slots) {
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
                it != pressure.inactive.end() ? *it : identity::Player{{}, id};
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

// Linux XP2 RVA 0x2421780
void Diplomacy::SetNoOccupationPenalties(bool value) { no_penalties = value; }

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
    auto* free_cities = game.components ? FreeCitiesManager::Edit(*game.components) : this->free_cities;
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
    auto& cities = player.world.cities.players.try_emplace(player.owner, &instance).first->second;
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

namespace c6 {

// Linux XP2 RVA 0x281a580
city_command_requests::Destroy* city_transfer::Destroy::EditParameters(city_command_requests::Parameters* parameters) {
    return static_cast<city_command_requests::Destroy*>(parameters);
}

// Linux XP2 RVA 0x281a590
const city_command_requests::Destroy* city_transfer::Destroy::GetParameters(const city_command_requests::Parameters* parameters) {
    return static_cast<const city_command_requests::Destroy*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::AI::Diplomatic
// XP2 pending 0x205d5a0
c6::city_transfer::Diplomacy::Diplomacy() {
    /* XP2 assembly
    0x205d5a0: push   rbp
    0x205d5a1: push   r15
    0x205d5a3: push   r14
    0x205d5a5: push   r13
    0x205d5a7: push   r12
    0x205d5a9: push   rbx
    0x205d5aa: sub    rsp,0x188
    0x205d5b1: mov    rbx,rdi
    0x205d5b4: call   1ea4a10 <GameCore::AI::IDiplomatic::IDiplomatic()@plt>
    0x205d5b9: mov    rax,QWORD PTR [rip+0x1ab2268]        # 3b0f828 <vtable for GameCore::AI::Diplomatic+0x106928>
    0x205d5c0: add    rax,0x10
    0x205d5c4: mov    QWORD PTR [rbx],rax
    0x205d5c7: lea    rsi,[rip+0xda6639]        # 2e03c07 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x67>
    0x205d5ce: lea    rdi,[rsp+0x10]
    0x205d5d3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d5d8: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x205d5dd: lea    r14,[rbx+0x8]
    0x205d5e1: lea    rdx,[rsp+0x10]
    0x205d5e6: mov    rdi,r14
    0x205d5e9: mov    rsi,rbx
    0x205d5ec: mov    rcx,rax
    0x205d5ef: call   1f5b1e0 <FAutoArchiveClassContainer<GameCore::AI::Diplomatic>::FAutoArchiveClassContainer(GameCore::AI::Diplomatic&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x205d5f4: lea    rdi,[rsp+0x10]
    0x205d5f9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d5fe: mov    QWORD PTR [rbx+0xa0],0x0
    0x205d609: lea    rsi,[rip+0xd9f2ac]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x205d610: lea    rdi,[rsp+0x10]
    0x205d615: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d61a: lea    r15,[rbx+0xa8]
    0x205d621: mov    DWORD PTR [rsp+0x8],0x3
    0x205d629: lea    rsi,[rsp+0x10]
    0x205d62e: lea    rcx,[rsp+0x8]
    0x205d633: xor    r8d,r8d
    0x205d636: mov    rdi,r15
    0x205d639: mov    rdx,r14
    0x205d63c: call   1e7ca80 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x205d641: lea    rdi,[rsp+0x10]
    0x205d646: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d64b: lea    r12,[rbx+0xc0]
    0x205d652: mov    rdi,r12
    0x205d655: mov    QWORD PTR [rsp+0x180],r15
    0x205d65d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d662: lea    r13,[rbx+0xd0]
    0x205d669: mov    rdi,r13
    0x205d66c: mov    QWORD PTR [rsp+0x178],r12
    0x205d674: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d679: lea    rbp,[rbx+0xe0]
    0x205d680: mov    rdi,rbp
    0x205d683: mov    QWORD PTR [rsp+0x170],r13
    0x205d68b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d690: lea    rdi,[rbx+0xf0]
    0x205d697: mov    QWORD PTR [rsp+0x160],rdi
    0x205d69f: mov    QWORD PTR [rsp+0x168],rbp
    0x205d6a7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d6ac: lea    rdi,[rbx+0x100]
    0x205d6b3: mov    QWORD PTR [rsp+0x158],rdi
    0x205d6bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d6c0: lea    rdi,[rbx+0x110]
    0x205d6c7: mov    QWORD PTR [rsp+0x150],rdi
    0x205d6cf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d6d4: lea    rdi,[rbx+0x120]
    0x205d6db: mov    QWORD PTR [rsp+0x148],rdi
    0x205d6e3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d6e8: lea    rdi,[rbx+0x130]
    0x205d6ef: mov    QWORD PTR [rsp+0x140],rdi
    0x205d6f7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d6fc: lea    rdi,[rbx+0x140]
    0x205d703: mov    QWORD PTR [rsp+0x138],rdi
    0x205d70b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d710: lea    rdi,[rbx+0x150]
    0x205d717: mov    QWORD PTR [rsp+0x130],rdi
    0x205d71f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d724: lea    rdi,[rbx+0x160]
    0x205d72b: mov    QWORD PTR [rsp+0x128],rdi
    0x205d733: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d738: lea    rdi,[rbx+0x170]
    0x205d73f: mov    QWORD PTR [rsp+0x120],rdi
    0x205d747: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d74c: lea    rdi,[rbx+0x180]
    0x205d753: mov    QWORD PTR [rsp+0x118],rdi
    0x205d75b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d760: lea    rdi,[rbx+0x190]
    0x205d767: mov    QWORD PTR [rsp+0x110],rdi
    0x205d76f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d774: lea    rdi,[rbx+0x1a0]
    0x205d77b: mov    QWORD PTR [rsp+0x108],rdi
    0x205d783: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d788: lea    rdi,[rbx+0x1b0]
    0x205d78f: mov    QWORD PTR [rsp+0x100],rdi
    0x205d797: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d79c: lea    rdi,[rbx+0x1c0]
    0x205d7a3: mov    QWORD PTR [rsp+0xf8],rdi
    0x205d7ab: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d7b0: lea    rdi,[rbx+0x1d0]
    0x205d7b7: mov    QWORD PTR [rsp+0xf0],rdi
    0x205d7bf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d7c4: lea    rdi,[rbx+0x1e0]
    0x205d7cb: mov    QWORD PTR [rsp+0xe8],rdi
    0x205d7d3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d7d8: lea    rdi,[rbx+0x1f0]
    0x205d7df: mov    QWORD PTR [rsp+0xe0],rdi
    0x205d7e7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d7ec: lea    rdi,[rbx+0x200]
    0x205d7f3: mov    QWORD PTR [rsp+0xd8],rdi
    0x205d7fb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d800: lea    rdi,[rbx+0x210]
    0x205d807: mov    QWORD PTR [rsp+0xd0],rdi
    0x205d80f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d814: lea    rdi,[rbx+0x220]
    0x205d81b: mov    QWORD PTR [rsp+0xc8],rdi
    0x205d823: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x205d828: lea    rsi,[rip+0xd9f098]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x205d82f: lea    rdi,[rsp+0x10]
    0x205d834: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d839: lea    rdi,[rbx+0x230]
    0x205d840: mov    BYTE PTR [rsp+0x8],0x0
    0x205d845: lea    rsi,[rsp+0x10]
    0x205d84a: lea    rcx,[rsp+0x8]
    0x205d84f: xor    r8d,r8d
    0x205d852: mov    QWORD PTR [rsp+0xc0],rdi
    0x205d85a: mov    rdx,r14
    0x205d85d: call   1edc250 <FAutoVariable<bool, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x205d862: lea    rdi,[rsp+0x10]
    0x205d867: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d86c: lea    rsi,[rip+0xda63a3]        # 2e03c16 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x76>
    0x205d873: lea    rdi,[rsp+0x10]
    0x205d878: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d87d: lea    rdi,[rbx+0x248]
    0x205d884: lea    rsi,[rsp+0x10]
    0x205d889: mov    QWORD PTR [rsp+0xb8],rdi
    0x205d891: mov    rdx,r14
    0x205d894: call   1e67670 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d899: lea    rdi,[rsp+0x10]
    0x205d89e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d8a3: lea    rsi,[rip+0xda637f]        # 2e03c29 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x89>
    0x205d8aa: lea    rdi,[rsp+0x10]
    0x205d8af: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d8b4: lea    rdi,[rbx+0x380]
    0x205d8bb: lea    rsi,[rsp+0x10]
    0x205d8c0: mov    QWORD PTR [rsp+0xb0],rdi
    0x205d8c8: mov    rdx,r14
    0x205d8cb: call   1e67670 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d8d0: lea    rdi,[rsp+0x10]
    0x205d8d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d8da: lea    rsi,[rip+0xda635a]        # 2e03c3b <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x9b>
    0x205d8e1: lea    rdi,[rsp+0x10]
    0x205d8e6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d8eb: lea    rdi,[rbx+0x4b8]
    0x205d8f2: lea    rsi,[rsp+0x10]
    0x205d8f7: mov    QWORD PTR [rsp+0xa8],rdi
    0x205d8ff: mov    rdx,r14
    0x205d902: call   1e02110 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d907: lea    rdi,[rsp+0x10]
    0x205d90c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d911: mov    QWORD PTR [rbx+0xab8],0x0
    0x205d91c: lea    rsi,[rip+0xda6328]        # 2e03c4b <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0xab>
    0x205d923: lea    rdi,[rsp+0x10]
    0x205d928: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d92d: lea    rdi,[rbx+0xac0]
    0x205d934: lea    rsi,[rsp+0x10]
    0x205d939: mov    QWORD PTR [rsp+0xa0],rdi
    0x205d941: mov    rdx,r14
    0x205d944: call   1e06770 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d949: lea    rdi,[rsp+0x10]
    0x205d94e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d953: lea    rsi,[rip+0xda6308]        # 2e03c62 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0xc2>
    0x205d95a: lea    rdi,[rsp+0x10]
    0x205d95f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d964: lea    rdi,[rbx+0x2d28]
    0x205d96b: lea    rsi,[rsp+0x10]
    0x205d970: mov    QWORD PTR [rsp+0x98],rdi
    0x205d978: mov    rdx,r14
    0x205d97b: call   1f4bda0 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d980: lea    rdi,[rsp+0x10]
    0x205d985: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d98a: lea    rsi,[rip+0xda62e4]        # 2e03c75 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0xd5>
    0x205d991: lea    rdi,[rsp+0x10]
    0x205d996: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d99b: lea    rdi,[rbx+0x5f90]
    0x205d9a2: mov    BYTE PTR [rsp+0x8],0x1
    0x205d9a7: lea    rsi,[rsp+0x10]
    0x205d9ac: lea    rcx,[rsp+0x8]
    0x205d9b1: xor    r8d,r8d
    0x205d9b4: mov    QWORD PTR [rsp+0x90],rdi
    0x205d9bc: mov    rdx,r14
    0x205d9bf: call   1edc250 <FAutoVariable<bool, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x205d9c4: lea    rdi,[rsp+0x10]
    0x205d9c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205d9ce: lea    rsi,[rip+0xda62b1]        # 2e03c86 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0xe6>
    0x205d9d5: lea    rdi,[rsp+0x10]
    0x205d9da: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205d9df: lea    rdi,[rbx+0x5fa8]
    0x205d9e6: lea    rsi,[rsp+0x10]
    0x205d9eb: mov    QWORD PTR [rsp+0x88],rdi
    0x205d9f3: mov    rdx,r14
    0x205d9f6: call   1f24f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205d9fb: lea    rdi,[rsp+0x10]
    0x205da00: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205da05: lea    rsi,[rip+0xda628d]        # 2e03c99 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0xf9>
    0x205da0c: lea    rdi,[rsp+0x10]
    0x205da11: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205da16: lea    rdi,[rbx+0x5fd0]
    0x205da1d: lea    rsi,[rsp+0x10]
    0x205da22: mov    QWORD PTR [rsp+0x80],rdi
    0x205da2a: mov    rdx,r14
    0x205da2d: call   1f7bde0 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205da32: lea    rdi,[rsp+0x10]
    0x205da37: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205da3c: lea    rsi,[rip+0xda6270]        # 2e03cb3 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x113>
    0x205da43: lea    rdi,[rsp+0x10]
    0x205da48: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205da4d: lea    rdi,[rbx+0x5ff8]
    0x205da54: lea    rsi,[rsp+0x10]
    0x205da59: mov    QWORD PTR [rsp+0x78],rdi
    0x205da5e: mov    rdx,r14
    0x205da61: call   1eeb9c0 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205da66: lea    rdi,[rsp+0x10]
    0x205da6b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205da70: lea    rsi,[rip+0xda6251]        # 2e03cc8 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x128>
    0x205da77: lea    rdi,[rsp+0x10]
    0x205da7c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205da81: lea    rdi,[rbx+0x6020]
    0x205da88: lea    rsi,[rsp+0x10]
    0x205da8d: mov    QWORD PTR [rsp+0x70],rdi
    0x205da92: mov    rdx,r14
    0x205da95: call   1f989d0 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205da9a: lea    rdi,[rsp+0x10]
    0x205da9f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205daa4: lea    rdi,[rbx+0x6048]
    0x205daab: mov    DWORD PTR [rsp+0x10],0x0
    0x205dab3: lea    rsi,[rsp+0x10]
    0x205dab8: mov    QWORD PTR [rsp+0x68],rdi
    0x205dabd: call   1f33180 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::IndexList(GameCore::AI::DiplomaticPreference const&)@plt>
    0x205dac2: lea    rsi,[rip+0xda6215]        # 2e03cde <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x13e>
    0x205dac9: lea    rdi,[rsp+0x10]
    0x205dace: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dad3: lea    rdi,[rbx+0x6068]
    0x205dada: mov    DWORD PTR [rsp+0x8],0x0
    0x205dae2: lea    rsi,[rsp+0x10]
    0x205dae7: lea    rcx,[rsp+0x8]
    0x205daec: xor    r8d,r8d
    0x205daef: mov    QWORD PTR [rsp+0x60],rdi
    0x205daf4: mov    rdx,r14
    0x205daf7: call   1e4ca40 <FAutoVariable<int, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x205dafc: lea    rdi,[rsp+0x10]
    0x205db01: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205db06: lea    rsi,[rip+0xda61e0]        # 2e03ced <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x14d>
    0x205db0d: lea    rdi,[rsp+0x10]
    0x205db12: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205db17: lea    rdi,[rbx+0x6080]
    0x205db1e: lea    rsi,[rsp+0x10]
    0x205db23: mov    QWORD PTR [rsp+0x58],rdi
    0x205db28: mov    rdx,r14
    0x205db2b: call   1e6d7d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205db30: lea    rdi,[rsp+0x10]
    0x205db35: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205db3a: lea    rsi,[rip+0xda61bc]        # 2e03cfd <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x15d>
    0x205db41: lea    rdi,[rsp+0x10]
    0x205db46: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205db4b: lea    rdi,[rbx+0x60a8]
    0x205db52: lea    rsi,[rsp+0x10]
    0x205db57: mov    QWORD PTR [rsp+0x50],rdi
    0x205db5c: mov    rdx,r14
    0x205db5f: call   1e998b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205db64: lea    rdi,[rsp+0x10]
    0x205db69: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205db6e: lea    rsi,[rip+0xda619d]        # 2e03d12 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x172>
    0x205db75: lea    rdi,[rsp+0x10]
    0x205db7a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205db7f: lea    rdi,[rbx+0x60d0]
    0x205db86: lea    rsi,[rsp+0x10]
    0x205db8b: mov    QWORD PTR [rsp+0x48],rdi
    0x205db90: mov    rdx,r14
    0x205db93: call   1e6d7d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205db98: lea    rdi,[rsp+0x10]
    0x205db9d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dba2: lea    rsi,[rip+0xda6178]        # 2e03d21 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x181>
    0x205dba9: lea    rdi,[rsp+0x10]
    0x205dbae: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dbb3: lea    rdi,[rbx+0x60f8]
    0x205dbba: lea    rsi,[rsp+0x10]
    0x205dbbf: mov    QWORD PTR [rsp+0x40],rdi
    0x205dbc4: mov    rdx,r14
    0x205dbc7: call   1f3d180 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205dbcc: lea    rdi,[rsp+0x10]
    0x205dbd1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dbd6: lea    rsi,[rip+0xda6155]        # 2e03d32 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x192>
    0x205dbdd: lea    rdi,[rsp+0x10]
    0x205dbe2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dbe7: lea    rdi,[rbx+0x6120]
    0x205dbee: lea    rsi,[rsp+0x10]
    0x205dbf3: mov    QWORD PTR [rsp+0x38],rdi
    0x205dbf8: mov    rdx,r14
    0x205dbfb: call   1f3d180 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205dc00: lea    rdi,[rsp+0x10]
    0x205dc05: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dc0a: lea    rsi,[rip+0xda6131]        # 2e03d42 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x1a2>
    0x205dc11: lea    rdi,[rsp+0x10]
    0x205dc16: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dc1b: lea    rdi,[rbx+0x6148]
    0x205dc22: mov    DWORD PTR [rsp+0x8],0x0
    0x205dc2a: lea    rsi,[rsp+0x10]
    0x205dc2f: lea    rcx,[rsp+0x8]
    0x205dc34: xor    r8d,r8d
    0x205dc37: mov    QWORD PTR [rsp+0x30],rdi
    0x205dc3c: mov    rdx,r14
    0x205dc3f: call   1e4ca40 <FAutoVariable<int, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x205dc44: lea    rdi,[rsp+0x10]
    0x205dc49: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dc4e: lea    rsi,[rip+0xd9ec54]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x205dc55: lea    rdi,[rsp+0x10]
    0x205dc5a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dc5f: lea    rbp,[rbx+0x6160]
    0x205dc66: lea    rsi,[rsp+0x10]
    0x205dc6b: mov    rdi,rbp
    0x205dc6e: mov    rdx,r14
    0x205dc71: call   1e88b70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x205dc76: lea    rdi,[rsp+0x10]
    0x205dc7b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dc80: lea    rsi,[rip+0xda60d1]        # 2e03d58 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x1b8>
    0x205dc87: lea    rdi,[rsp+0x10]
    0x205dc8c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dc91: lea    r15,[rbx+0x6188]
    0x205dc98: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x205dca0: lea    rsi,[rsp+0x10]
    0x205dca5: lea    rcx,[rsp+0x8]
    0x205dcaa: xor    r8d,r8d
    0x205dcad: mov    rdi,r15
    0x205dcb0: mov    rdx,r14
    0x205dcb3: call   1e6c3a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlayerTypes&&, bool)@plt>
    0x205dcb8: lea    rdi,[rsp+0x10]
    0x205dcbd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dcc2: xorps  xmm0,xmm0
    0x205dcc5: movups XMMWORD PTR [rbx+0x61a0],xmm0
    0x205dccc: mov    QWORD PTR [rbx+0x61b0],0x0
    0x205dcd7: lea    rsi,[rip+0xda6090]        # 2e03d6e <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x1ce>
    0x205dcde: lea    rdi,[rsp+0x10]
    0x205dce3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dce8: lea    rdi,[rsp+0x8]
    0x205dced: xor    esi,esi
    0x205dcef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205dcf4: lea    r12,[rbx+0x61b8]
    0x205dcfb: lea    rsi,[rsp+0x10]
    0x205dd00: lea    rcx,[rsp+0x8]
    0x205dd05: xor    r8d,r8d
    0x205dd08: mov    rdi,r12
    0x205dd0b: mov    rdx,r14
    0x205dd0e: call   1f6cc10 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x205dd13: lea    rdi,[rsp+0x10]
    0x205dd18: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dd1d: lea    rsi,[rip+0xda605d]        # 2e03d81 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x1e1>
    0x205dd24: lea    rdi,[rsp+0x10]
    0x205dd29: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x205dd2e: lea    rdi,[rsp+0x8]
    0x205dd33: xor    esi,esi
    0x205dd35: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205dd3a: lea    r13,[rbx+0x61d0]
    0x205dd41: lea    rsi,[rsp+0x10]
    0x205dd46: lea    rcx,[rsp+0x8]
    0x205dd4b: xor    r8d,r8d
    0x205dd4e: mov    rdi,r13
    0x205dd51: mov    rdx,r14
    0x205dd54: call   1f6cc10 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x205dd59: lea    rdi,[rsp+0x10]
    0x205dd5e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dd63: mov    BYTE PTR [rbx+0x61e8],0x0
    0x205dd6a: lea    rdi,[rbx+0x61f0]
    0x205dd71: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205dd76: add    rsp,0x188
    0x205dd7d: pop    rbx
    0x205dd7e: pop    r12
    0x205dd80: pop    r13
    0x205dd82: pop    r14
    0x205dd84: pop    r15
    0x205dd86: pop    rbp
    0x205dd87: ret
    0x205dd88: mov    QWORD PTR [rsp],rax
    0x205dd8c: mov    rdi,r13
    0x205dd8f: call   1e62080 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205dd94: jmp    205e0e6
    0x205dd99: mov    QWORD PTR [rsp],rax
    0x205dd9d: jmp    205e0e6
    0x205dda2: mov    QWORD PTR [rsp],rax
    0x205dda6: jmp    205e0fe
    0x205ddab: mov    QWORD PTR [rsp],rax
    0x205ddaf: lea    rdi,[rsp+0x10]
    0x205ddb4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205ddb9: jmp    205e112
    0x205ddbe: mov    QWORD PTR [rsp],rax
    0x205ddc2: jmp    205e112
    0x205ddc7: mov    QWORD PTR [rsp],rax
    0x205ddcb: lea    rdi,[rsp+0x10]
    0x205ddd0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205ddd5: jmp    205e11a
    0x205ddda: mov    QWORD PTR [rsp],rax
    0x205ddde: jmp    205e11a
    0x205dde3: mov    QWORD PTR [rsp],rax
    0x205dde7: lea    rdi,[rsp+0x10]
    0x205ddec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205ddf1: jmp    205e124
    0x205ddf6: mov    QWORD PTR [rsp],rax
    0x205ddfa: jmp    205e124
    0x205ddff: mov    QWORD PTR [rsp],rax
    0x205de03: lea    rdi,[rsp+0x10]
    0x205de08: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de0d: jmp    205e12e
    0x205de12: mov    QWORD PTR [rsp],rax
    0x205de16: jmp    205e12e
    0x205de1b: mov    QWORD PTR [rsp],rax
    0x205de1f: lea    rdi,[rsp+0x10]
    0x205de24: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de29: jmp    205e138
    0x205de2e: mov    QWORD PTR [rsp],rax
    0x205de32: jmp    205e138
    0x205de37: mov    QWORD PTR [rsp],rax
    0x205de3b: lea    rdi,[rsp+0x10]
    0x205de40: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de45: jmp    205e142
    0x205de4a: mov    QWORD PTR [rsp],rax
    0x205de4e: jmp    205e142
    0x205de53: mov    QWORD PTR [rsp],rax
    0x205de57: lea    rdi,[rsp+0x10]
    0x205de5c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de61: jmp    205e14c
    0x205de66: mov    QWORD PTR [rsp],rax
    0x205de6a: jmp    205e14c
    0x205de6f: mov    QWORD PTR [rsp],rax
    0x205de73: lea    rdi,[rsp+0x10]
    0x205de78: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de7d: jmp    205e156
    0x205de82: mov    QWORD PTR [rsp],rax
    0x205de86: jmp    205e156
    0x205de8b: mov    QWORD PTR [rsp],rax
    0x205de8f: lea    rdi,[rsp+0x10]
    0x205de94: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205de99: jmp    205e160
    0x205de9e: mov    QWORD PTR [rsp],rax
    0x205dea2: jmp    205e160
    0x205dea7: mov    QWORD PTR [rsp],rax
    0x205deab: jmp    205e16a
    0x205deb0: mov    QWORD PTR [rsp],rax
    0x205deb4: lea    rdi,[rsp+0x10]
    0x205deb9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205debe: jmp    205e174
    0x205dec3: mov    QWORD PTR [rsp],rax
    0x205dec7: jmp    205e174
    0x205decc: mov    QWORD PTR [rsp],rax
    0x205ded0: lea    rdi,[rsp+0x10]
    0x205ded5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205deda: jmp    205e17e
    0x205dedf: mov    QWORD PTR [rsp],rax
    0x205dee3: jmp    205e17e
    0x205dee8: mov    QWORD PTR [rsp],rax
    0x205deec: lea    rdi,[rsp+0x10]
    0x205def1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205def6: jmp    205e18b
    0x205defb: mov    QWORD PTR [rsp],rax
    0x205deff: jmp    205e18b
    0x205df04: mov    QWORD PTR [rsp],rax
    0x205df08: lea    rdi,[rsp+0x10]
    0x205df0d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df12: jmp    205e198
    0x205df17: mov    QWORD PTR [rsp],rax
    0x205df1b: jmp    205e198
    0x205df20: mov    QWORD PTR [rsp],rax
    0x205df24: lea    rdi,[rsp+0x10]
    0x205df29: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df2e: jmp    205e1a5
    0x205df33: mov    QWORD PTR [rsp],rax
    0x205df37: jmp    205e1a5
    0x205df3c: mov    QWORD PTR [rsp],rax
    0x205df40: lea    rdi,[rsp+0x10]
    0x205df45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df4a: jmp    205e1b2
    0x205df4f: mov    QWORD PTR [rsp],rax
    0x205df53: jmp    205e1b2
    0x205df58: mov    QWORD PTR [rsp],rax
    0x205df5c: lea    rdi,[rsp+0x10]
    0x205df61: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df66: jmp    205e1bf
    0x205df6b: mov    QWORD PTR [rsp],rax
    0x205df6f: jmp    205e1bf
    0x205df74: mov    QWORD PTR [rsp],rax
    0x205df78: lea    rdi,[rsp+0x10]
    0x205df7d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df82: jmp    205e1e8
    0x205df87: mov    QWORD PTR [rsp],rax
    0x205df8b: jmp    205e1e8
    0x205df90: mov    QWORD PTR [rsp],rax
    0x205df94: lea    rdi,[rsp+0x10]
    0x205df99: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205df9e: jmp    205e1f5
    0x205dfa3: mov    QWORD PTR [rsp],rax
    0x205dfa7: jmp    205e1f5
    0x205dfac: mov    QWORD PTR [rsp],rax
    0x205dfb0: lea    rdi,[rsp+0x10]
    0x205dfb5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dfba: jmp    205e202
    0x205dfbf: mov    QWORD PTR [rsp],rax
    0x205dfc3: jmp    205e202
    0x205dfc8: mov    QWORD PTR [rsp],rax
    0x205dfcc: lea    rdi,[rsp+0x10]
    0x205dfd1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205dfd6: jmp    205e20f
    0x205dfdb: mov    QWORD PTR [rsp],rax
    0x205dfdf: jmp    205e20f
    0x205dfe4: mov    QWORD PTR [rsp],rax
    0x205dfe8: jmp    205e21c
    0x205dfed: mov    QWORD PTR [rsp],rax
    0x205dff1: jmp    205e229
    0x205dff6: mov    QWORD PTR [rsp],rax
    0x205dffa: jmp    205e236
    0x205dfff: mov    QWORD PTR [rsp],rax
    0x205e003: jmp    205e243
    0x205e008: mov    QWORD PTR [rsp],rax
    0x205e00c: jmp    205e250
    0x205e011: mov    QWORD PTR [rsp],rax
    0x205e015: jmp    205e25d
    0x205e01a: mov    QWORD PTR [rsp],rax
    0x205e01e: jmp    205e26a
    0x205e023: mov    QWORD PTR [rsp],rax
    0x205e027: jmp    205e277
    0x205e02c: mov    QWORD PTR [rsp],rax
    0x205e030: jmp    205e284
    0x205e035: mov    QWORD PTR [rsp],rax
    0x205e039: jmp    205e291
    0x205e03e: mov    QWORD PTR [rsp],rax
    0x205e042: jmp    205e29e
    0x205e047: mov    QWORD PTR [rsp],rax
    0x205e04b: jmp    205e2ab
    0x205e050: mov    QWORD PTR [rsp],rax
    0x205e054: jmp    205e2b8
    0x205e059: mov    QWORD PTR [rsp],rax
    0x205e05d: jmp    205e2c5
    0x205e062: mov    QWORD PTR [rsp],rax
    0x205e066: jmp    205e2d2
    0x205e06b: mov    QWORD PTR [rsp],rax
    0x205e06f: jmp    205e2df
    0x205e074: mov    QWORD PTR [rsp],rax
    0x205e078: jmp    205e2ec
    0x205e07d: mov    QWORD PTR [rsp],rax
    0x205e081: jmp    205e2f9
    0x205e086: mov    QWORD PTR [rsp],rax
    0x205e08a: jmp    205e306
    0x205e08f: mov    QWORD PTR [rsp],rax
    0x205e093: jmp    205e313
    0x205e098: mov    QWORD PTR [rsp],rax
    0x205e09c: jmp    205e320
    0x205e0a1: mov    QWORD PTR [rsp],rax
    0x205e0a5: jmp    205e32d
    0x205e0aa: mov    QWORD PTR [rsp],rax
    0x205e0ae: jmp    205e33a
    0x205e0b3: mov    QWORD PTR [rsp],rax
    0x205e0b7: lea    rdi,[rsp+0x10]
    0x205e0bc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205e0c1: jmp    205e347
    0x205e0c6: mov    QWORD PTR [rsp],rax
    0x205e0ca: jmp    205e347
    0x205e0cf: mov    QWORD PTR [rsp],rax
    0x205e0d3: jmp    205e34f
    0x205e0d8: mov    QWORD PTR [rsp],rax
    0x205e0dc: lea    rdi,[rsp+0x10]
    0x205e0e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205e0e6: mov    rdi,r12
    0x205e0e9: call   1e62080 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e0ee: jmp    205e0fe
    0x205e0f0: mov    QWORD PTR [rsp],rax
    0x205e0f4: lea    rdi,[rsp+0x10]
    0x205e0f9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205e0fe: lea    rdi,[rbx+0x61a0]
    0x205e105: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x205e10a: mov    rdi,r15
    0x205e10d: call   1ed6fb0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e112: mov    rdi,rbp
    0x205e115: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x205e11a: mov    rdi,QWORD PTR [rsp+0x30]
    0x205e11f: call   1f9ad40 <FAutoVariable<int, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e124: mov    rdi,QWORD PTR [rsp+0x38]
    0x205e129: call   1e2de70 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e12e: mov    rdi,QWORD PTR [rsp+0x40]
    0x205e133: call   1e2de70 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e138: mov    rdi,QWORD PTR [rsp+0x48]
    0x205e13d: call   1eab250 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e142: mov    rdi,QWORD PTR [rsp+0x50]
    0x205e147: call   1ea60a0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e14c: mov    rdi,QWORD PTR [rsp+0x58]
    0x205e151: call   1eab250 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e156: mov    rdi,QWORD PTR [rsp+0x60]
    0x205e15b: call   1f9ad40 <FAutoVariable<int, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e160: mov    rdi,QWORD PTR [rsp+0x68]
    0x205e165: call   1e2ff90 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::~IndexList()@plt>
    0x205e16a: mov    rdi,QWORD PTR [rsp+0x70]
    0x205e16f: call   1f9ec80 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e174: mov    rdi,QWORD PTR [rsp+0x78]
    0x205e179: call   1e14c60 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e17e: mov    rdi,QWORD PTR [rsp+0x80]
    0x205e186: call   1f8b8f0 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e18b: mov    rdi,QWORD PTR [rsp+0x88]
    0x205e193: call   1e4fce0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e198: mov    rdi,QWORD PTR [rsp+0x90]
    0x205e1a0: call   1e3f9d0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e1a5: mov    rdi,QWORD PTR [rsp+0x98]
    0x205e1ad: call   1e22e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e1b2: mov    rdi,QWORD PTR [rsp+0xa0]
    0x205e1ba: call   1e4ebf0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e1bf: mov    rdi,QWORD PTR [rbx+0xab8]
    0x205e1c6: mov    QWORD PTR [rbx+0xab8],0x0
    0x205e1d1: test   rdi,rdi
    0x205e1d4: je     205e1db
    0x205e1d6: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x205e1db: mov    rdi,QWORD PTR [rsp+0xa8]
    0x205e1e3: call   1f30a40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e1e8: mov    rdi,QWORD PTR [rsp+0xb0]
    0x205e1f0: call   1efd8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e1f5: mov    rdi,QWORD PTR [rsp+0xb8]
    0x205e1fd: call   1efd8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e202: mov    rdi,QWORD PTR [rsp+0xc0]
    0x205e20a: call   1e3f9d0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e20f: mov    rdi,QWORD PTR [rsp+0xc8]
    0x205e217: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e21c: mov    rdi,QWORD PTR [rsp+0xd0]
    0x205e224: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e229: mov    rdi,QWORD PTR [rsp+0xd8]
    0x205e231: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e236: mov    rdi,QWORD PTR [rsp+0xe0]
    0x205e23e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e243: mov    rdi,QWORD PTR [rsp+0xe8]
    0x205e24b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e250: mov    rdi,QWORD PTR [rsp+0xf0]
    0x205e258: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e25d: mov    rdi,QWORD PTR [rsp+0xf8]
    0x205e265: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e26a: mov    rdi,QWORD PTR [rsp+0x100]
    0x205e272: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e277: mov    rdi,QWORD PTR [rsp+0x108]
    0x205e27f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e284: mov    rdi,QWORD PTR [rsp+0x110]
    0x205e28c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e291: mov    rdi,QWORD PTR [rsp+0x118]
    0x205e299: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e29e: mov    rdi,QWORD PTR [rsp+0x120]
    0x205e2a6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2ab: mov    rdi,QWORD PTR [rsp+0x128]
    0x205e2b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2b8: mov    rdi,QWORD PTR [rsp+0x130]
    0x205e2c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2c5: mov    rdi,QWORD PTR [rsp+0x138]
    0x205e2cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2d2: mov    rdi,QWORD PTR [rsp+0x140]
    0x205e2da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2df: mov    rdi,QWORD PTR [rsp+0x148]
    0x205e2e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2ec: mov    rdi,QWORD PTR [rsp+0x150]
    0x205e2f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e2f9: mov    rdi,QWORD PTR [rsp+0x158]
    0x205e301: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e306: mov    rdi,QWORD PTR [rsp+0x160]
    0x205e30e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e313: mov    rdi,QWORD PTR [rsp+0x168]
    0x205e31b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e320: mov    rdi,QWORD PTR [rsp+0x170]
    0x205e328: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e32d: mov    rdi,QWORD PTR [rsp+0x178]
    0x205e335: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e33a: mov    rdi,QWORD PTR [rsp+0x180]
    0x205e342: call   1f452a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e347: mov    rdi,r14
    0x205e34a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x205e34f: mov    rdi,rbx
    0x205e352: call   1ed7e00 <GameCore::AI::IDiplomatic::~IDiplomatic()@plt>
    0x205e357: mov    rdi,QWORD PTR [rsp]
    0x205e35b: call   1f76d40 <_Unwind_Resume@plt>
    0x205e360: mov    QWORD PTR [rsp],rax
    0x205e364: lea    rdi,[rsp+0x10]
    0x205e369: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x205e36e: jmp    205e34f
    */
    throw "TODO: reconstruct 0x205d5a0";
}
// XP2 pending 0x205e370
c6::city_transfer::Diplomacy::~Diplomacy() {
    /* XP2 assembly
    0x205e370: push   rbx
    0x205e371: mov    rbx,rdi
    0x205e374: mov    rax,QWORD PTR [rip+0x1ab14ad]        # 3b0f828 <vtable for GameCore::AI::Diplomatic+0x106928>
    0x205e37b: add    rax,0x10
    0x205e37f: mov    QWORD PTR [rbx],rax
    0x205e382: lea    rdi,[rbx+0x61f0]
    0x205e389: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205e38e: lea    rdi,[rbx+0x61d0]
    0x205e395: call   1e62080 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e39a: lea    rdi,[rbx+0x61b8]
    0x205e3a1: call   1e62080 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3a6: lea    rdi,[rbx+0x61a0]
    0x205e3ad: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x205e3b2: lea    rdi,[rbx+0x6188]
    0x205e3b9: call   1ed6fb0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3be: lea    rdi,[rbx+0x6160]
    0x205e3c5: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x205e3ca: lea    rdi,[rbx+0x6148]
    0x205e3d1: call   1f9ad40 <FAutoVariable<int, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3d6: lea    rdi,[rbx+0x6120]
    0x205e3dd: call   1e2de70 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3e2: lea    rdi,[rbx+0x60f8]
    0x205e3e9: call   1e2de70 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3ee: lea    rdi,[rbx+0x60d0]
    0x205e3f5: call   1eab250 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e3fa: lea    rdi,[rbx+0x60a8]
    0x205e401: call   1ea60a0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e406: lea    rdi,[rbx+0x6080]
    0x205e40d: call   1eab250 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e412: lea    rdi,[rbx+0x6068]
    0x205e419: call   1f9ad40 <FAutoVariable<int, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e41e: lea    rdi,[rbx+0x6048]
    0x205e425: call   1e2ff90 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::~IndexList()@plt>
    0x205e42a: lea    rdi,[rbx+0x6020]
    0x205e431: call   1f9ec80 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e436: lea    rdi,[rbx+0x5ff8]
    0x205e43d: call   1e14c60 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e442: lea    rdi,[rbx+0x5fd0]
    0x205e449: call   1f8b8f0 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e44e: lea    rdi,[rbx+0x5fa8]
    0x205e455: call   1e4fce0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e45a: lea    rdi,[rbx+0x5f90]
    0x205e461: call   1e3f9d0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e466: lea    rdi,[rbx+0x2d28]
    0x205e46d: call   1e22e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e472: lea    rdi,[rbx+0xac0]
    0x205e479: call   1e4ebf0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e47e: mov    rdi,QWORD PTR [rbx+0xab8]
    0x205e485: mov    QWORD PTR [rbx+0xab8],0x0
    0x205e490: test   rdi,rdi
    0x205e493: je     205e49a
    0x205e495: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x205e49a: lea    rdi,[rbx+0x4b8]
    0x205e4a1: call   1f30a40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e4a6: lea    rdi,[rbx+0x380]
    0x205e4ad: call   1efd8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e4b2: lea    rdi,[rbx+0x248]
    0x205e4b9: call   1efd8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e4be: lea    rdi,[rbx+0x230]
    0x205e4c5: call   1e3f9d0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e4ca: lea    rdi,[rbx+0x220]
    0x205e4d1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e4d6: lea    rdi,[rbx+0x210]
    0x205e4dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e4e2: lea    rdi,[rbx+0x200]
    0x205e4e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e4ee: lea    rdi,[rbx+0x1f0]
    0x205e4f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e4fa: lea    rdi,[rbx+0x1e0]
    0x205e501: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e506: lea    rdi,[rbx+0x1d0]
    0x205e50d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e512: lea    rdi,[rbx+0x1c0]
    0x205e519: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e51e: lea    rdi,[rbx+0x1b0]
    0x205e525: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e52a: lea    rdi,[rbx+0x1a0]
    0x205e531: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e536: lea    rdi,[rbx+0x190]
    0x205e53d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e542: lea    rdi,[rbx+0x180]
    0x205e549: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e54e: lea    rdi,[rbx+0x170]
    0x205e555: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e55a: lea    rdi,[rbx+0x160]
    0x205e561: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e566: lea    rdi,[rbx+0x150]
    0x205e56d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e572: lea    rdi,[rbx+0x140]
    0x205e579: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e57e: lea    rdi,[rbx+0x130]
    0x205e585: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e58a: lea    rdi,[rbx+0x120]
    0x205e591: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e596: lea    rdi,[rbx+0x110]
    0x205e59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5a2: lea    rdi,[rbx+0x100]
    0x205e5a9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5ae: lea    rdi,[rbx+0xf0]
    0x205e5b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5ba: lea    rdi,[rbx+0xe0]
    0x205e5c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5c6: lea    rdi,[rbx+0xd0]
    0x205e5cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5d2: lea    rdi,[rbx+0xc0]
    0x205e5d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205e5de: lea    rdi,[rbx+0xa8]
    0x205e5e5: call   1f452a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>::~FAutoVariable()@plt>
    0x205e5ea: lea    rdi,[rbx+0x8]
    0x205e5ee: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x205e5f3: mov    rdi,rbx
    0x205e5f6: pop    rbx
    0x205e5f7: jmp    1ed7e00 <GameCore::AI::IDiplomatic::~IDiplomatic()@plt>
    */
    throw "TODO: reconstruct 0x205e370";
}
// XP2 pending 0x205e600
c6::city_transfer::Diplomacy::~Diplomacy() {
    /* XP2 assembly
    0x205e600: push   rbx
    0x205e601: mov    rbx,rdi
    0x205e604: call   1e31500 <GameCore::AI::Diplomatic::~Diplomatic()@plt>
    0x205e609: mov    rdi,rbx
    0x205e60c: pop    rbx
    0x205e60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x205e600";
}
// XP2 pending 0x205e620
void c6::city_transfer::Diplomacy::Initialize(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x205e620: push   rbp
    0x205e621: push   r15
    0x205e623: push   r14
    0x205e625: push   r13
    0x205e627: push   r12
    0x205e629: push   rbx
    0x205e62a: sub    rsp,0x28
    0x205e62e: mov    r12,rdi
    0x205e631: mov    QWORD PTR [rsp+0x8],rsi
    0x205e636: mov    QWORD PTR [r12+0xa0],rsi
    0x205e63e: call   1f9e170 <GameCore::AI::Diplomatic::InitArchive()@plt>
    0x205e643: lea    rbx,[r12+0x248]
    0x205e64b: mov    rdi,rbx
    0x205e64e: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e653: mov    rdi,rax
    0x205e656: call   1f852c0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::clear()@plt>
    0x205e65b: mov    rdi,rbx
    0x205e65e: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e663: mov    rbx,rax
    0x205e666: mov    r14,rsp
    0x205e669: xor    ebp,ebp
    0x205e66b: xor    esi,esi
    0x205e66d: mov    rdi,r14
    0x205e670: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e675: mov    esi,0x40
    0x205e67a: mov    rdi,rbx
    0x205e67d: mov    rdx,r14
    0x205e680: call   1e87b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x205e685: lea    rbx,[r12+0x380]
    0x205e68d: mov    rdi,rbx
    0x205e690: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e695: mov    rdi,rax
    0x205e698: call   1f852c0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::clear()@plt>
    0x205e69d: mov    rdi,rbx
    0x205e6a0: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e6a5: mov    rbx,rax
    0x205e6a8: mov    r15,rsp
    0x205e6ab: xor    esi,esi
    0x205e6ad: mov    rdi,r15
    0x205e6b0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e6b5: mov    esi,0x40
    0x205e6ba: mov    rdi,rbx
    0x205e6bd: mov    rdx,r15
    0x205e6c0: call   1e87b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x205e6c5: lea    r15,[r12+0x4b8]
    0x205e6cd: mov    rdi,r15
    0x205e6d0: call   1f0cb40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e6d5: mov    rdi,rax
    0x205e6d8: call   1ebef90 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::clear()@plt>
    0x205e6dd: mov    rdi,r15
    0x205e6e0: call   1f0cb40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e6e5: mov    esi,0x5
    0x205e6ea: mov    rdi,rax
    0x205e6ed: call   1ec1280 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::resize(unsigned long)@plt>
    0x205e6f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205e700: mov    rdi,r15
    0x205e703: call   1f0cb40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e708: mov    rdi,rax
    0x205e70b: mov    rsi,rbp
    0x205e70e: call   1f4c930 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x205e713: mov    rbx,rax
    0x205e716: xor    esi,esi
    0x205e718: mov    rdi,r14
    0x205e71b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e720: mov    esi,0x40
    0x205e725: mov    rdi,rbx
    0x205e728: mov    rdx,r14
    0x205e72b: call   1e87b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x205e730: add    rbp,0x1
    0x205e734: cmp    rbp,0x5
    0x205e738: jne    205e700
    0x205e73a: lea    rdi,[r12+0xac0]
    0x205e742: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e747: mov    esi,0x40
    0x205e74c: mov    rdi,rax
    0x205e74f: call   1e694c0 <GameCore::AI::ActionEvalVector::Initialize(int)@plt>
    0x205e754: lea    rdi,[r12+0x2d28]
    0x205e75c: mov    QWORD PTR [rsp+0x20],rdi
    0x205e761: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e766: mov    esi,0x40
    0x205e76b: mov    rdi,rax
    0x205e76e: call   1e187e0 <GameCore::AI::StateVector::Initialize(int)@plt>
    0x205e773: lea    rbx,[r12+0x5fd0]
    0x205e77b: mov    rdi,rbx
    0x205e77e: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e783: mov    rdi,rax
    0x205e786: call   1e0cdf0 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e78b: mov    QWORD PTR [rsp+0x18],rbx
    0x205e790: mov    rdi,rbx
    0x205e793: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e798: mov    esi,0x40
    0x205e79d: mov    rdi,rax
    0x205e7a0: call   1f1e860 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x205e7a5: lea    rbx,[r12+0x5ff8]
    0x205e7ad: mov    rdi,rbx
    0x205e7b0: call   1e2f640 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e7b5: mov    rdi,rax
    0x205e7b8: call   1ed8780 <Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e7bd: mov    QWORD PTR [rsp+0x10],rbx
    0x205e7c2: mov    rdi,rbx
    0x205e7c5: call   1e2f640 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e7ca: mov    esi,0x40
    0x205e7cf: mov    rdi,rax
    0x205e7d2: call   1eb61a0 <Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x205e7d7: lea    rbp,[r12+0x6020]
    0x205e7df: mov    rdi,rbp
    0x205e7e2: call   1f33930 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e7e7: mov    rdi,rax
    0x205e7ea: call   1f1a6a0 <Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e7ef: mov    rdi,rbp
    0x205e7f2: call   1f33930 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e7f7: mov    esi,0x40
    0x205e7fc: mov    rdi,rax
    0x205e7ff: call   1f25e10 <Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x205e804: lea    rdi,[r12+0x6048]
    0x205e80c: mov    DWORD PTR [rsp],0x0
    0x205e813: mov    r14,rsp
    0x205e816: mov    rsi,r14
    0x205e819: call   1ef06e0 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::Initialize(GameCore::AI::DiplomaticPreference const&)@plt>
    0x205e81e: mov    DWORD PTR [rsp],0x0
    0x205e825: lea    rdi,[r12+0x6068]
    0x205e82d: mov    rsi,rsp
    0x205e830: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x205e835: lea    r15,[r12+0x6080]
    0x205e83d: mov    rdi,r15
    0x205e840: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e845: mov    rdi,rax
    0x205e848: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e84d: mov    rdi,r15
    0x205e850: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e855: mov    rbx,rax
    0x205e858: mov    r13,rsp
    0x205e85b: xor    r15d,r15d
    0x205e85e: xor    esi,esi
    0x205e860: mov    rdi,r13
    0x205e863: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e868: mov    esi,0x40
    0x205e86d: mov    rdi,rbx
    0x205e870: mov    rdx,r13
    0x205e873: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x205e878: lea    rdi,[r12+0x60a8]
    0x205e880: call   1f9f460 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e885: mov    BYTE PTR [rsp],0x0
    0x205e889: mov    rdx,rsp
    0x205e88c: mov    esi,0x40
    0x205e891: mov    rdi,rax
    0x205e894: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x205e899: lea    rbx,[r12+0x60d0]
    0x205e8a1: mov    rdi,rbx
    0x205e8a4: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e8a9: mov    rdi,rax
    0x205e8ac: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e8b1: mov    rdi,rbx
    0x205e8b4: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e8b9: mov    rbx,rax
    0x205e8bc: mov    r13,rsp
    0x205e8bf: xor    esi,esi
    0x205e8c1: mov    rdi,r13
    0x205e8c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e8c9: mov    esi,0x40
    0x205e8ce: mov    rdi,rbx
    0x205e8d1: mov    rdx,r13
    0x205e8d4: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x205e8d9: lea    rdi,[r12+0x60f8]
    0x205e8e1: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e8e6: mov    rdi,rax
    0x205e8e9: call   1e2ec30 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e8ee: lea    rdi,[r12+0x6120]
    0x205e8f6: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e8fb: mov    rdi,rax
    0x205e8fe: call   1e2ec30 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205e903: mov    DWORD PTR [rsp],0x0
    0x205e90a: lea    rdi,[r12+0x6148]
    0x205e912: mov    rsi,rsp
    0x205e915: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x205e91a: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x205e91f: mov    rdi,rax
    0x205e922: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x205e927: mov    r13,r12
    0x205e92a: nop    WORD PTR [rax+rax*1+0x0]
    0x205e930: mov    rdi,QWORD PTR [rsp+0x20]
    0x205e935: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e93a: mov    rdi,rax
    0x205e93d: mov    esi,r15d
    0x205e940: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x205e945: mov    r12,rax
    0x205e948: mov    rdi,QWORD PTR [r13+0xa0]
    0x205e94f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205e954: mov    ecx,0x1
    0x205e959: mov    rdi,r12
    0x205e95c: mov    esi,eax
    0x205e95e: mov    edx,r15d
    0x205e961: call   1f265b0 <GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x205e966: mov    rdi,QWORD PTR [rsp+0x18]
    0x205e96b: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e970: mov    rdi,rax
    0x205e973: mov    rsi,r15
    0x205e976: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205e97b: mov    DWORD PTR [rsp],0x0
    0x205e982: mov    rdi,rax
    0x205e985: mov    rsi,r14
    0x205e988: call   1e49230 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::Reset(int const&)@plt>
    0x205e98d: mov    rdi,QWORD PTR [rsp+0x10]
    0x205e992: call   1e2f640 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e997: mov    rdi,rax
    0x205e99a: mov    rsi,r15
    0x205e99d: call   1ecdcf0 <Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205e9a2: mov    rbx,rax
    0x205e9a5: xor    esi,esi
    0x205e9a7: mov    rdi,r14
    0x205e9aa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205e9af: mov    rdi,rbx
    0x205e9b2: mov    rsi,r14
    0x205e9b5: call   1e59b00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x205e9ba: mov    rdi,rbp
    0x205e9bd: call   1f33930 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205e9c2: mov    rdi,rax
    0x205e9c5: mov    rsi,r15
    0x205e9c8: call   1f1fc40 <Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205e9cd: mov    BYTE PTR [rsp],0x0
    0x205e9d1: mov    rdi,rax
    0x205e9d4: mov    rsi,r14
    0x205e9d7: call   1f3efd0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::Reset(bool const&)@plt>
    0x205e9dc: add    r15,0x1
    0x205e9e0: cmp    r15,0x40
    0x205e9e4: jne    205e930
    0x205e9ea: mov    rbx,QWORD PTR [rsp+0x8]
    0x205e9ef: mov    rdi,rbx
    0x205e9f2: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x205e9f7: test   al,al
    0x205e9f9: jne    205ea12
    0x205e9fb: mov    rdi,rbx
    0x205e9fe: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x205ea03: test   al,al
    0x205ea05: je     205ea12
    0x205ea07: mov    rdi,r13
    0x205ea0a: mov    rsi,rbx
    0x205ea0d: call   1eacab0 <GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x205ea12: mov    BYTE PTR [r13+0x61e8],0x0
    0x205ea1a: mov    BYTE PTR [rsp],0x0
    0x205ea1e: lea    rdi,[r13+0x230]
    0x205ea25: mov    rsi,rsp
    0x205ea28: call   1f124e0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::operator=(bool&&)@plt>
    0x205ea2d: mov    BYTE PTR [rsp],0x1
    0x205ea31: lea    rdi,[r13+0x5f90]
    0x205ea38: mov    rsi,rsp
    0x205ea3b: call   1f124e0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::operator=(bool&&)@plt>
    0x205ea40: mov    DWORD PTR [rsp],0xffffffff
    0x205ea47: lea    rdi,[r13+0x6188]
    0x205ea4e: mov    rsi,rsp
    0x205ea51: call   1fa40a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::operator=(GameCore::PlayerTypes&&)@plt>
    0x205ea56: mov    rbx,rsp
    0x205ea59: xor    esi,esi
    0x205ea5b: mov    rdi,rbx
    0x205ea5e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205ea63: lea    rdi,[r13+0x61b8]
    0x205ea6a: mov    rsi,rbx
    0x205ea6d: call   1f96930 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::operator=(FixedPointT<8u>&&)@plt>
    0x205ea72: mov    rbx,rsp
    0x205ea75: xor    esi,esi
    0x205ea77: mov    rdi,rbx
    0x205ea7a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205ea7f: lea    rdi,[r13+0x61d0]
    0x205ea86: mov    rsi,rbx
    0x205ea89: call   1f96930 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::operator=(FixedPointT<8u>&&)@plt>
    0x205ea8e: add    r13,0x8
    0x205ea92: mov    esi,0x1
    0x205ea97: mov    rdi,r13
    0x205ea9a: call   1f61e10 <FAutoArchive::SetDebugFullPayloadDeltaUnion(bool)@plt>
    0x205ea9f: add    rsp,0x28
    0x205eaa3: pop    rbx
    0x205eaa4: pop    r12
    0x205eaa6: pop    r13
    0x205eaa8: pop    r14
    0x205eaaa: pop    r15
    0x205eaac: pop    rbp
    0x205eaad: ret
    */
    throw "TODO: reconstruct 0x205e620";
}
// XP2 pending 0x2063c40
void c6::city_transfer::Diplomacy::InitializePostLoad() {
    /* XP2 assembly
    0x2063c40: push   r14
    0x2063c42: push   rbx
    0x2063c43: push   rax
    0x2063c44: add    rdi,0x6160
    0x2063c4b: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2063c50: mov    r14,rax
    0x2063c53: mov    rdi,r14
    0x2063c56: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2063c5b: mov    rbx,rax
    0x2063c5e: mov    rdi,r14
    0x2063c61: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2063c66: mov    r14,rax
    0x2063c69: cmp    rbx,r14
    0x2063c6c: je     2063c81
    0x2063c6e: xchg   ax,ax
    0x2063c70: mov    rdi,rbx
    0x2063c73: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x2063c78: add    rbx,0x10
    0x2063c7c: cmp    r14,rbx
    0x2063c7f: jne    2063c70
    0x2063c81: add    rsp,0x8
    0x2063c85: pop    rbx
    0x2063c86: pop    r14
    0x2063c88: ret
    */
    throw "TODO: reconstruct 0x2063c40";
}
// XP2 pending 0x2063c90
void c6::city_transfer::Diplomacy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2063c90: push   rbp
    0x2063c91: push   r15
    0x2063c93: push   r14
    0x2063c95: push   r12
    0x2063c97: push   rbx
    0x2063c98: mov    r15d,esi
    0x2063c9b: mov    rbx,rdi
    0x2063c9e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2063ca3: mov    rdi,rax
    0x2063ca6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2063cab: mov    rdi,rax
    0x2063cae: call   1f46b90 <GameCore::AI::GlobalAi::GetAllianceHandler()@plt>
    0x2063cb3: mov    r12,rax
    0x2063cb6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2063cbb: mov    rdi,rax
    0x2063cbe: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2063cc3: mov    rdi,rax
    0x2063cc6: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x2063ccb: mov    r14,rax
    0x2063cce: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2063cd3: mov    rdi,rax
    0x2063cd6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2063cdb: mov    rdi,rax
    0x2063cde: call   1e82b50 <GameCore::AI::GlobalAi::GetPoliciesHandler()@plt>
    0x2063ce3: lea    rdi,[rbx+0x6048]
    0x2063cea: call   1ec5e40 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::edit()@plt>
    0x2063cef: mov    rbp,rax
    0x2063cf2: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2063cf9: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2063cfe: mov    rdi,r12
    0x2063d01: mov    rsi,rbp
    0x2063d04: mov    edx,r15d
    0x2063d07: mov    ecx,eax
    0x2063d09: call   1e5ffc0 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2063d0e: lea    rdi,[rbx+0x5fa8]
    0x2063d15: call   1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2063d1a: mov    rbp,rax
    0x2063d1d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2063d24: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2063d29: mov    rdi,r14
    0x2063d2c: mov    rsi,rbp
    0x2063d2f: mov    edx,r15d
    0x2063d32: mov    ecx,eax
    0x2063d34: pop    rbx
    0x2063d35: pop    r12
    0x2063d37: pop    r14
    0x2063d39: pop    r15
    0x2063d3b: pop    rbp
    0x2063d3c: jmp    1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    throw "TODO: reconstruct 0x2063c90";
}
// XP2 pending 0x205eab0
void c6::city_transfer::Diplomacy::Uninitialize() {
    /* XP2 assembly
    0x205eab0: push   r15
    0x205eab2: push   r14
    0x205eab4: push   r12
    0x205eab6: push   rbx
    0x205eab7: push   rax
    0x205eab8: mov    r12,rdi
    0x205eabb: lea    rdi,[r12+0x8]
    0x205eac0: mov    esi,0xffffffff
    0x205eac5: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x205eaca: lea    r14,[r12+0xac0]
    0x205ead2: mov    rdi,r14
    0x205ead5: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eada: mov    r15,rax
    0x205eadd: mov    rdi,r15
    0x205eae0: call   1fa9b50 <GameCore::AI::ActionEvalVector::begin()@plt>
    0x205eae5: mov    rbx,rax
    0x205eae8: mov    rdi,r15
    0x205eaeb: call   1f10dd0 <GameCore::AI::ActionEvalVector::end()@plt>
    0x205eaf0: mov    r15,rax
    0x205eaf3: cmp    rbx,r15
    0x205eaf6: je     205eb14
    0x205eaf8: nop    DWORD PTR [rax+rax*1+0x0]
    0x205eb00: mov    rdi,rbx
    0x205eb03: call   1ea2f20 <GameCore::AI::DiplomaticActionHandler::Uninitialize()@plt>
    0x205eb08: add    rbx,0x88
    0x205eb0f: cmp    r15,rbx
    0x205eb12: jne    205eb00
    0x205eb14: lea    r15,[r12+0x2d28]
    0x205eb1c: mov    rdi,r15
    0x205eb1f: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eb24: mov    rdi,rax
    0x205eb27: call   1f221b0 <GameCore::AI::StateVector::Uninitialize()@plt>
    0x205eb2c: mov    rdi,r14
    0x205eb2f: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eb34: mov    rdi,rax
    0x205eb37: call   1f06590 <GameCore::AI::ActionEvalVector::Uninitialize()@plt>
    0x205eb3c: lea    rdi,[r12+0x61f0]
    0x205eb44: call   1ea4120 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205eb49: lea    rdi,[r12+0x6160]
    0x205eb51: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205eb56: mov    rdi,rax
    0x205eb59: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205eb5e: lea    rdi,[r12+0x60f8]
    0x205eb66: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eb6b: mov    rdi,rax
    0x205eb6e: call   1e2ec30 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205eb73: lea    rdi,[r12+0x6120]
    0x205eb7b: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eb80: mov    rdi,rax
    0x205eb83: call   1e2ec30 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x205eb88: mov    DWORD PTR [rsp+0x4],0x0
    0x205eb90: lea    rdi,[r12+0x6148]
    0x205eb98: lea    rsi,[rsp+0x4]
    0x205eb9d: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x205eba2: cmp    QWORD PTR [r12+0xa0],0x0
    0x205ebab: je     205ef50
    0x205ebb1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x205ebb6: mov    rdi,rax
    0x205ebb9: call   1f7a5c0 <GameCore::Context::Instance::GetWorldBuilder()@plt>
    0x205ebbe: mov    rdi,rax
    0x205ebc1: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x205ebc6: test   al,al
    0x205ebc8: jne    205eec5
    0x205ebce: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ebd3: mov    rdi,rax
    0x205ebd6: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ebdb: lea    rdi,[rax+0xc78]
    0x205ebe2: lea    rsi,[r12+0xc0]
    0x205ebea: call   1e034c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ebef: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ebf4: mov    rdi,rax
    0x205ebf7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ebfc: lea    rdi,[rax+0xcc0]
    0x205ec03: lea    rsi,[r12+0x120]
    0x205ec0b: call   1f96ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ec10: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ec15: mov    rdi,rax
    0x205ec18: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ec1d: lea    rdi,[rax+0xcd8]
    0x205ec24: lea    rsi,[r12+0x130]
    0x205ec2c: call   1e034c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ec31: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ec36: mov    rdi,rax
    0x205ec39: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ec3e: lea    rdi,[rax+0x5a0]
    0x205ec45: lea    rsi,[r12+0x140]
    0x205ec4d: call   1f5af00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ec52: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ec57: mov    rdi,rax
    0x205ec5a: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ec5f: lea    rdi,[rax+0x5d0]
    0x205ec66: lea    rsi,[r12+0x150]
    0x205ec6e: call   1ecac80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ec73: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ec78: mov    rdi,rax
    0x205ec7b: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ec80: lea    rdi,[rax+0xcf0]
    0x205ec87: lea    rsi,[r12+0x160]
    0x205ec8f: call   1f26e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ec94: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ec99: mov    rdi,rax
    0x205ec9c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205eca1: lea    rdi,[rax+0xd08]
    0x205eca8: lea    rsi,[r12+0x170]
    0x205ecb0: call   1f26e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ecb5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ecba: mov    rdi,rax
    0x205ecbd: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ecc2: lea    rdi,[rax+0xd20]
    0x205ecc9: lea    rsi,[r12+0x180]
    0x205ecd1: call   1e034c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ecd6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ecdb: mov    rdi,rax
    0x205ecde: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ece3: lea    rdi,[rax+0xd38]
    0x205ecea: lea    rsi,[r12+0x190]
    0x205ecf2: call   1f26e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ecf7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ecfc: mov    rdi,rax
    0x205ecff: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ed04: lea    rdi,[rax+0xd50]
    0x205ed0b: lea    rsi,[r12+0x1a0]
    0x205ed13: call   1eaf500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ed18: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ed1d: mov    rdi,rax
    0x205ed20: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ed25: lea    rdi,[rax+0xd68]
    0x205ed2c: lea    rsi,[r12+0x1b0]
    0x205ed34: call   1eaf500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ed39: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ed3e: mov    rdi,rax
    0x205ed41: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ed46: lea    rdi,[rax+0x918]
    0x205ed4d: lea    rsi,[r12+0x1d0]
    0x205ed55: call   1ea6fd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ed5a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ed5f: mov    rdi,rax
    0x205ed62: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ed67: lea    rdi,[rax+0x930]
    0x205ed6e: lea    rsi,[r12+0x1e0]
    0x205ed76: call   1eb5dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ed7b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ed80: mov    rdi,rax
    0x205ed83: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ed88: lea    rdi,[rax+0xa98]
    0x205ed8f: lea    rsi,[r12+0x200]
    0x205ed97: call   1f0a200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ed9c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205eda1: mov    rdi,rax
    0x205eda4: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205eda9: lea    rdi,[rax+0xab0]
    0x205edb0: lea    rsi,[r12+0x210]
    0x205edb8: call   1f0a200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205edbd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205edc2: mov    rdi,rax
    0x205edc5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205edca: lea    rdi,[rax+0xac8]
    0x205edd1: lea    rsi,[r12+0x220]
    0x205edd9: call   1f0a200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205edde: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ede6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205edeb: lea    rdi,[rax+0x1f8]
    0x205edf2: lea    rsi,[r12+0xd0]
    0x205edfa: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205edff: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ee07: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ee0c: lea    rdi,[rax+0x1e0]
    0x205ee13: lea    rsi,[r12+0xe0]
    0x205ee1b: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ee20: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ee28: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ee2d: lea    rdi,[rax+0x258]
    0x205ee34: lea    rsi,[r12+0xf0]
    0x205ee3c: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ee41: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ee49: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ee4e: lea    rdi,[rax+0x120]
    0x205ee55: lea    rsi,[r12+0x100]
    0x205ee5d: call   1e6cfa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ee62: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ee6a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ee6f: lea    rdi,[rax+0x138]
    0x205ee76: lea    rsi,[r12+0x110]
    0x205ee7e: call   1e6cfa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205ee83: mov    rdi,QWORD PTR [r12+0xa0]
    0x205ee8b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ee90: lea    rdi,[rax+0x270]
    0x205ee97: lea    rsi,[r12+0x1c0]
    0x205ee9f: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205eea4: mov    rdi,QWORD PTR [r12+0xa0]
    0x205eeac: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205eeb1: lea    rdi,[rax+0x2a0]
    0x205eeb8: lea    rsi,[r12+0x1f0]
    0x205eec0: call   1e789e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x205eec5: mov    rdi,r15
    0x205eec8: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205eecd: mov    r15,rax
    0x205eed0: mov    rdi,r15
    0x205eed3: call   1e6fc70 <GameCore::AI::StateVector::begin()@plt>
    0x205eed8: mov    rbx,rax
    0x205eedb: mov    rdi,r15
    0x205eede: call   1f78290 <GameCore::AI::StateVector::end()@plt>
    0x205eee3: mov    r15,rax
    0x205eee6: cmp    rbx,r15
    0x205eee9: je     205ef07
    0x205eeeb: nop    DWORD PTR [rax+rax*1+0x0]
    0x205eef0: mov    rdi,rbx
    0x205eef3: mov    rsi,r12
    0x205eef6: call   1fa1380 <GameCore::AI::DiplomaticState::Uninitialize(GameCore::AI::Diplomatic*)@plt>
    0x205eefb: add    rbx,0xc8
    0x205ef02: cmp    r15,rbx
    0x205ef05: jne    205eef0
    0x205ef07: mov    rdi,r14
    0x205ef0a: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205ef0f: mov    r14,rax
    0x205ef12: mov    rdi,r14
    0x205ef15: call   1fa9b50 <GameCore::AI::ActionEvalVector::begin()@plt>
    0x205ef1a: mov    rbx,rax
    0x205ef1d: mov    rdi,r14
    0x205ef20: call   1f10dd0 <GameCore::AI::ActionEvalVector::end()@plt>
    0x205ef25: mov    r14,rax
    0x205ef28: cmp    rbx,r14
    0x205ef2b: je     205ef44
    0x205ef2d: nop    DWORD PTR [rax]
    0x205ef30: mov    rdi,rbx
    0x205ef33: call   1ea2f20 <GameCore::AI::DiplomaticActionHandler::Uninitialize()@plt>
    0x205ef38: add    rbx,0x88
    0x205ef3f: cmp    r14,rbx
    0x205ef42: jne    205ef30
    0x205ef44: mov    QWORD PTR [r12+0xa0],0x0
    0x205ef50: add    rsp,0x8
    0x205ef54: pop    rbx
    0x205ef55: pop    r12
    0x205ef57: pop    r14
    0x205ef59: pop    r15
    0x205ef5b: ret
    */
    throw "TODO: reconstruct 0x205eab0";
}
// XP2 pending 0x2061330
void c6::city_transfer::Diplomacy::OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2061330: push   r15
    0x2061332: push   r14
    0x2061334: push   r13
    0x2061336: push   r12
    0x2061338: push   rbx
    0x2061339: mov    r15,rdx
    0x206133c: mov    r14,rsi
    0x206133f: mov    rbx,rdi
    0x2061342: cmp    QWORD PTR [rbx+0xa0],r14
    0x2061349: jne    2061370
    0x206134b: lea    r12,[rbx+0x2d38]
    0x2061352: mov    rdi,r15
    0x2061355: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206135a: mov    rdi,r12
    0x206135d: mov    esi,eax
    0x206135f: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2061364: mov    rdi,rax
    0x2061367: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x206136c: test   al,al
    0x206136e: je     20613ac
    0x2061370: cmp    QWORD PTR [rbx+0xa0],r15
    0x2061377: jne    20613a2
    0x2061379: lea    r15,[rbx+0x2d38]
    0x2061380: mov    rdi,r14
    0x2061383: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061388: mov    rdi,r15
    0x206138b: mov    esi,eax
    0x206138d: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2061392: mov    rdi,rax
    0x2061395: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x206139a: test   al,al
    0x206139c: je     206144e
    0x20613a2: pop    rbx
    0x20613a3: pop    r12
    0x20613a5: pop    r13
    0x20613a7: pop    r14
    0x20613a9: pop    r15
    0x20613ab: ret
    0x20613ac: lea    r14,[rbx+0x2d28]
    0x20613b3: mov    rdi,r15
    0x20613b6: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20613bb: test   al,al
    0x20613bd: jne    206143b
    0x20613bf: mov    rdi,r15
    0x20613c2: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x20613c7: test   al,al
    0x20613c9: jne    206143b
    0x20613cb: lea    r12,[rbx+0xac0]
    0x20613d2: mov    rdi,r12
    0x20613d5: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20613da: mov    r13,rax
    0x20613dd: mov    rdi,r15
    0x20613e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20613e5: mov    rdi,r13
    0x20613e8: mov    esi,eax
    0x20613ea: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x20613ef: mov    r13,rax
    0x20613f2: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20613f9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20613fe: mov    ebx,eax
    0x2061400: mov    rdi,r15
    0x2061403: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061408: mov    rdi,r13
    0x206140b: mov    esi,ebx
    0x206140d: mov    edx,eax
    0x206140f: call   1fb5a30 <GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2061414: mov    rdi,r12
    0x2061417: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206141c: mov    rbx,rax
    0x206141f: mov    rdi,r15
    0x2061422: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061427: mov    rdi,rbx
    0x206142a: mov    esi,eax
    0x206142c: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2061431: xor    esi,esi
    0x2061433: mov    rdi,rax
    0x2061436: call   1f71ff0 <GameCore::AI::DiplomaticActionHandler::Execute(unsigned int)@plt>
    0x206143b: mov    rdi,r14
    0x206143e: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061443: mov    rbx,rax
    0x2061446: mov    rdi,r15
    0x2061449: jmp    20614eb
    0x206144e: lea    r15,[rbx+0x2d28]
    0x2061455: mov    rdi,r14
    0x2061458: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x206145d: test   al,al
    0x206145f: jne    20614dd
    0x2061461: mov    rdi,r14
    0x2061464: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x2061469: test   al,al
    0x206146b: jne    20614dd
    0x206146d: lea    r12,[rbx+0xac0]
    0x2061474: mov    rdi,r12
    0x2061477: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206147c: mov    r13,rax
    0x206147f: mov    rdi,r14
    0x2061482: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061487: mov    rdi,r13
    0x206148a: mov    esi,eax
    0x206148c: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2061491: mov    r13,rax
    0x2061494: mov    rdi,QWORD PTR [rbx+0xa0]
    0x206149b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20614a0: mov    ebx,eax
    0x20614a2: mov    rdi,r14
    0x20614a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20614aa: mov    rdi,r13
    0x20614ad: mov    esi,ebx
    0x20614af: mov    edx,eax
    0x20614b1: call   1fb5a30 <GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x20614b6: mov    rdi,r12
    0x20614b9: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20614be: mov    rbx,rax
    0x20614c1: mov    rdi,r14
    0x20614c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20614c9: mov    rdi,rbx
    0x20614cc: mov    esi,eax
    0x20614ce: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x20614d3: xor    esi,esi
    0x20614d5: mov    rdi,rax
    0x20614d8: call   1f71ff0 <GameCore::AI::DiplomaticActionHandler::Execute(unsigned int)@plt>
    0x20614dd: mov    rdi,r15
    0x20614e0: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20614e5: mov    rbx,rax
    0x20614e8: mov    rdi,r14
    0x20614eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20614f0: mov    rdi,rbx
    0x20614f3: mov    esi,eax
    0x20614f5: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20614fa: mov    esi,0x1
    0x20614ff: mov    rdi,rax
    0x2061502: pop    rbx
    0x2061503: pop    r12
    0x2061505: pop    r13
    0x2061507: pop    r14
    0x2061509: pop    r15
    0x206150b: jmp    1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    */
    throw "TODO: reconstruct 0x2061330";
}
// XP2 pending 0x2061510
void c6::city_transfer::Diplomacy::ReinitializeStates(const GameCore::Player::Instance * revivedPlayer) {
    /* XP2 assembly
    0x2061510: push   rbp
    0x2061511: push   r15
    0x2061513: push   r14
    0x2061515: push   r13
    0x2061517: push   r12
    0x2061519: push   rbx
    0x206151a: sub    rsp,0x18
    0x206151e: mov    rbx,rsi
    0x2061521: mov    r14,rdi
    0x2061524: mov    rdi,QWORD PTR [r14+0xa0]
    0x206152b: cmp    rdi,rbx
    0x206152e: je     2061608
    0x2061534: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2061539: test   al,al
    0x206153b: jne    20617df
    0x2061541: mov    rdi,QWORD PTR [r14+0xa0]
    0x2061548: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206154d: mov    rbp,rax
    0x2061550: mov    rdi,rbx
    0x2061553: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061558: mov    rdi,rbp
    0x206155b: mov    esi,eax
    0x206155d: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2061562: test   al,al
    0x2061564: je     20617df
    0x206156a: mov    rdi,rbx
    0x206156d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061572: mov    ebx,eax
    0x2061574: lea    rdi,[r14+0xac0]
    0x206157b: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061580: mov    rdi,rax
    0x2061583: mov    esi,ebx
    0x2061585: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x206158a: mov    rbp,rax
    0x206158d: mov    rdi,QWORD PTR [r14+0xa0]
    0x2061594: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061599: mov    rdi,rbp
    0x206159c: mov    esi,eax
    0x206159e: mov    edx,ebx
    0x20615a0: call   1fb5a30 <GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x20615a5: lea    rbp,[r14+0x2d28]
    0x20615ac: mov    rdi,rbp
    0x20615af: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20615b4: mov    rdi,rax
    0x20615b7: mov    esi,ebx
    0x20615b9: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20615be: mov    r15,rax
    0x20615c1: mov    rdi,QWORD PTR [r14+0xa0]
    0x20615c8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20615cd: xor    ecx,ecx
    0x20615cf: mov    rdi,r15
    0x20615d2: mov    esi,eax
    0x20615d4: mov    edx,ebx
    0x20615d6: call   1f265b0 <GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x20615db: mov    rdi,rbp
    0x20615de: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20615e3: mov    rdi,rax
    0x20615e6: mov    esi,ebx
    0x20615e8: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20615ed: mov    esi,0x1
    0x20615f2: mov    rdi,rax
    0x20615f5: add    rsp,0x18
    0x20615f9: pop    rbx
    0x20615fa: pop    r12
    0x20615fc: pop    r13
    0x20615fe: pop    r14
    0x2061600: pop    r15
    0x2061602: pop    rbp
    0x2061603: jmp    1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    0x2061608: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x206160d: mov    rdi,rax
    0x2061610: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2061615: mov    rbp,rax
    0x2061618: mov    rdi,rbp
    0x206161b: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2061620: mov    rbx,rax
    0x2061623: mov    rdi,rbp
    0x2061626: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x206162b: mov    QWORD PTR [rsp+0x10],rax
    0x2061630: cmp    rbx,rax
    0x2061633: je     20617df
    0x2061639: lea    rax,[r14+0xac0]
    0x2061640: mov    QWORD PTR [rsp+0x8],rax
    0x2061645: lea    rax,[r14+0x2d28]
    0x206164c: mov    QWORD PTR [rsp],rax
    0x2061650: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2061655: mov    esi,DWORD PTR [rbx]
    0x2061657: mov    rdi,rax
    0x206165a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x206165f: mov    rdi,rax
    0x2061662: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2061667: test   al,al
    0x2061669: jne    20617d0
    0x206166f: mov    rdi,QWORD PTR [r14+0xa0]
    0x2061676: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206167b: mov    esi,DWORD PTR [rbx]
    0x206167d: mov    rdi,rax
    0x2061680: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2061685: test   al,al
    0x2061687: je     20617d0
    0x206168d: mov    rdi,QWORD PTR [rsp+0x8]
    0x2061692: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061697: mov    esi,DWORD PTR [rbx]
    0x2061699: mov    rdi,rax
    0x206169c: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x20616a1: mov    rbp,rax
    0x20616a4: mov    rdi,QWORD PTR [r14+0xa0]
    0x20616ab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20616b0: mov    edx,DWORD PTR [rbx]
    0x20616b2: mov    rdi,rbp
    0x20616b5: mov    esi,eax
    0x20616b7: call   1fb5a30 <GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x20616bc: mov    rbp,QWORD PTR [rsp]
    0x20616c0: mov    rdi,rbp
    0x20616c3: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20616c8: mov    esi,DWORD PTR [rbx]
    0x20616ca: mov    rdi,rax
    0x20616cd: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20616d2: mov    r15,rax
    0x20616d5: mov    rdi,QWORD PTR [r14+0xa0]
    0x20616dc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20616e1: mov    edx,DWORD PTR [rbx]
    0x20616e3: xor    ecx,ecx
    0x20616e5: mov    rdi,r15
    0x20616e8: mov    esi,eax
    0x20616ea: call   1f265b0 <GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x20616ef: mov    rdi,rbp
    0x20616f2: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20616f7: mov    esi,DWORD PTR [rbx]
    0x20616f9: mov    rdi,rax
    0x20616fc: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2061701: mov    esi,0x1
    0x2061706: mov    rdi,rax
    0x2061709: call   1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    0x206170e: mov    rdi,QWORD PTR [r14+0xa0]
    0x2061715: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206171a: mov    esi,DWORD PTR [rbx]
    0x206171c: mov    rdi,rax
    0x206171f: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x2061724: test   al,al
    0x2061726: je     20617d0
    0x206172c: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2061731: mov    rbp,rax
    0x2061734: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2061739: mov    rdi,rax
    0x206173c: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2061741: mov    r13,rax
    0x2061744: mov    rdi,r13
    0x2061747: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x206174c: mov    r12,rax
    0x206174f: mov    rdi,r13
    0x2061752: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2061757: mov    r13,rax
    0x206175a: cmp    r12,r13
    0x206175d: je     20617d0
    0x206175f: nop
    0x2061760: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2061765: mov    esi,DWORD PTR [r12]
    0x2061769: mov    rdi,rax
    0x206176c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2061771: mov    rdi,rax
    0x2061774: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2061779: test   al,al
    0x206177b: jne    20617c3
    0x206177d: mov    esi,DWORD PTR [rbx]
    0x206177f: mov    edx,DWORD PTR [r12]
    0x2061783: mov    rdi,rbp
    0x2061786: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x206178b: test   al,al
    0x206178d: je     20617c3
    0x206178f: mov    esi,DWORD PTR [rbx]
    0x2061791: mov    edx,DWORD PTR [r12]
    0x2061795: mov    rdi,rbp
    0x2061798: call   1e251a0 <GameCore::Game::DiplomaticRelations::GetWarType(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x206179d: mov    r15d,eax
    0x20617a0: mov    rdi,QWORD PTR [r14+0xa0]
    0x20617a7: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20617ac: mov    esi,DWORD PTR [r12]
    0x20617b0: mov    ecx,0x1
    0x20617b5: xor    r8d,r8d
    0x20617b8: mov    rdi,rax
    0x20617bb: mov    edx,r15d
    0x20617be: call   1e5d160 <GameCore::Player::Diplomacy::IndividualDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool)@plt>
    0x20617c3: add    r12,0x4
    0x20617c7: cmp    r13,r12
    0x20617ca: jne    2061760
    0x20617cc: nop    DWORD PTR [rax+0x0]
    0x20617d0: add    rbx,0x4
    0x20617d4: cmp    rbx,QWORD PTR [rsp+0x10]
    0x20617d9: jne    2061650
    0x20617df: add    rsp,0x18
    0x20617e3: pop    rbx
    0x20617e4: pop    r12
    0x20617e6: pop    r13
    0x20617e8: pop    r14
    0x20617ea: pop    r15
    0x20617ec: pop    rbp
    0x20617ed: ret
    */
    throw "TODO: reconstruct 0x2061510";
}
// XP2 pending 0x206f9e0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetMinimalForceStrengthToWatch() const {
    /* XP2 assembly
    0x206f9e0: push   rbx
    0x206f9e1: mov    rbx,rdi
    0x206f9e4: add    rsi,0x61c8
    0x206f9eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206f9f0: mov    rax,rbx
    0x206f9f3: pop    rbx
    0x206f9f4: ret
    */
    throw "TODO: reconstruct 0x206f9e0";
}
// XP2 pending 0x206fa00
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetMinimalForceStrengthToWorry() const {
    /* XP2 assembly
    0x206fa00: push   rbx
    0x206fa01: mov    rbx,rdi
    0x206fa04: add    rsi,0x61e0
    0x206fa0b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206fa10: mov    rax,rbx
    0x206fa13: pop    rbx
    0x206fa14: ret
    */
    throw "TODO: reconstruct 0x206fa00";
}
// XP2 pending 0x2062b50
const char * c6::city_transfer::Diplomacy::GetDiplomaticState(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2062b50: push   rax
    0x2062b51: add    rdi,0x2d38
    0x2062b58: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2062b5d: mov    rdi,rax
    0x2062b60: pop    rax
    0x2062b61: jmp    1f43ac0 <GameCore::AI::DiplomaticState::GetStateName() const@plt>
    */
    throw "TODO: reconstruct 0x2062b50";
}
// XP2 pending 0x2062b70
int c6::city_transfer::Diplomacy::GetDiplomaticStateIndex(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2062b70: push   rax
    0x2062b71: add    rdi,0x2d38
    0x2062b78: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2062b7d: mov    rdi,rax
    0x2062b80: pop    rax
    0x2062b81: jmp    1f1e480 <GameCore::AI::DiplomaticState::GetStateIndex() const@plt>
    */
    throw "TODO: reconstruct 0x2062b70";
}
// XP2 pending 0x2062b90
void c6::city_transfer::Diplomacy::AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount) {
    /* XP2 assembly
    0x2062b90: push   rbp
    0x2062b91: push   r15
    0x2062b93: push   r14
    0x2062b95: push   r12
    0x2062b97: push   rbx
    0x2062b98: sub    rsp,0x10
    0x2062b9c: mov    r12d,edx
    0x2062b9f: mov    r14d,esi
    0x2062ba2: mov    rbx,rdi
    0x2062ba5: lea    r15,[rsp+0x8]
    0x2062baa: mov    rdi,r15
    0x2062bad: mov    esi,r12d
    0x2062bb0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062bb5: lea    rdi,[rbx+0x380]
    0x2062bbc: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2062bc1: movsxd rbp,r14d
    0x2062bc4: mov    rdi,rax
    0x2062bc7: mov    rsi,rbp
    0x2062bca: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2062bcf: mov    rdi,rax
    0x2062bd2: mov    rsi,r15
    0x2062bd5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2062bda: mov    rax,QWORD PTR [rbx]
    0x2062bdd: mov    r15,QWORD PTR [rax+0x28]
    0x2062be1: mov    r14,rsp
    0x2062be4: mov    rdi,r14
    0x2062be7: mov    esi,r12d
    0x2062bea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062bef: mov    ecx,0x5
    0x2062bf4: mov    rdi,rbx
    0x2062bf7: mov    rsi,r14
    0x2062bfa: mov    edx,ebp
    0x2062bfc: call   r15
    0x2062bff: add    rsp,0x10
    0x2062c03: pop    rbx
    0x2062c04: pop    r12
    0x2062c06: pop    r14
    0x2062c08: pop    r15
    0x2062c0a: pop    rbp
    0x2062c0b: ret
    */
    throw "TODO: reconstruct 0x2062b90";
}
// XP2 pending 0x2062c10
void c6::city_transfer::Diplomacy::AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility) {
    /* XP2 assembly
    0x2062c10: push   rbp
    0x2062c11: push   r15
    0x2062c13: push   r14
    0x2062c15: push   r12
    0x2062c17: push   rbx
    0x2062c18: mov    ebx,ecx
    0x2062c1a: mov    ebp,edx
    0x2062c1c: mov    r14,rsi
    0x2062c1f: mov    r15,rdi
    0x2062c22: lea    rdi,[r15+0x248]
    0x2062c29: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2062c2e: movsxd r12,ebp
    0x2062c31: mov    rdi,rax
    0x2062c34: mov    rsi,r12
    0x2062c37: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2062c3c: mov    rdi,rax
    0x2062c3f: mov    rsi,r14
    0x2062c42: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2062c47: cmp    ebx,0x4
    0x2062c4a: jg     2062c93
    0x2062c4c: add    r15,0x4b8
    0x2062c53: movsxd rbx,ebx
    0x2062c56: add    rbx,0xffffffffffffffff
    0x2062c5a: nop    WORD PTR [rax+rax*1+0x0]
    0x2062c60: add    rbx,0x1
    0x2062c64: mov    rdi,r15
    0x2062c67: call   1f0cb40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2062c6c: mov    rdi,rax
    0x2062c6f: mov    rsi,rbx
    0x2062c72: call   1f4c930 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2062c77: mov    rdi,rax
    0x2062c7a: mov    rsi,r12
    0x2062c7d: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2062c82: mov    rdi,rax
    0x2062c85: mov    rsi,r14
    0x2062c88: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2062c8d: cmp    rbx,0x4
    0x2062c91: jl     2062c60
    0x2062c93: pop    rbx
    0x2062c94: pop    r12
    0x2062c96: pop    r14
    0x2062c98: pop    r15
    0x2062c9a: pop    rbp
    0x2062c9b: ret
    */
    throw "TODO: reconstruct 0x2062c10";
}
// XP2 pending 0x206fa20
int c6::city_transfer::Diplomacy::GetDiplomaticScore(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x206fa20: push   rax
    0x206fa21: add    rdi,0x258
    0x206fa28: movsxd rsi,esi
    0x206fa2b: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206fa30: mov    rdi,rax
    0x206fa33: pop    rax
    0x206fa34: jmp    1edd680 <FixedPointT<8u>::AsInt() const@plt>
    */
    throw "TODO: reconstruct 0x206fa20";
}
// XP2 pending 0x206f9a0
int c6::city_transfer::Diplomacy::GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const {
    /* XP2 assembly
    0x206f9a0: push   rbx
    0x206f9a1: mov    ebx,esi
    0x206f9a3: add    rdi,0x4c8
    0x206f9aa: movsxd rsi,edx
    0x206f9ad: call   1e04ff0 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206f9b2: movsxd rsi,ebx
    0x206f9b5: mov    rdi,rax
    0x206f9b8: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206f9bd: mov    rdi,rax
    0x206f9c0: pop    rbx
    0x206f9c1: jmp    1edd680 <FixedPointT<8u>::AsInt() const@plt>
    */
    throw "TODO: reconstruct 0x206f9a0";
}
// XP2 pending 0x2112e60
GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference> & c6::city_transfer::Diplomacy::EditAlliancePreferences() {
    /* XP2 assembly
    0x2112e60: lea    rax,[rdi+0x6048]
    0x2112e67: ret
    */
    throw "TODO: reconstruct 0x2112e60";
}
// XP2 pending 0x208eb70
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    /* XP2 assembly
    0x208eb70: push   rax
    0x208eb71: cmp    esi,0xffffffff
    0x208eb74: je     208eb86
    0x208eb76: add    rdi,0x6048
    0x208eb7d: call   1f24630 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::operator[](int) const@plt>
    0x208eb82: mov    eax,DWORD PTR [rax]
    0x208eb84: pop    rcx
    0x208eb85: ret
    0x208eb86: xor    eax,eax
    0x208eb88: pop    rcx
    0x208eb89: ret
    */
    throw "TODO: reconstruct 0x208eb70";
}
// XP2 pending 0x2112ed0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & c6::city_transfer::Diplomacy::EditDiplomaticPreferences() {
    /* XP2 assembly
    0x2112ed0: add    rdi,0x5fa8
    0x2112ed7: jmp    1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    */
    throw "TODO: reconstruct 0x2112ed0";
}
// XP2 pending 0x206d9b0
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetActionDesirability(GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x206d9b0: push   r14
    0x206d9b2: push   rbx
    0x206d9b3: push   rax
    0x206d9b4: mov    rbx,rdi
    0x206d9b7: cmp    esi,0xffffffff
    0x206d9ba: je     206d9f0
    0x206d9bc: add    rbx,0x5fb8
    0x206d9c3: movsxd r14,esi
    0x206d9c6: mov    rdi,rbx
    0x206d9c9: mov    rsi,r14
    0x206d9cc: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x206d9d1: mov    rcx,rax
    0x206d9d4: mov    eax,0x1
    0x206d9d9: cmp    DWORD PTR [rcx],0x0
    0x206d9dc: jg     206d9f2
    0x206d9de: mov    rdi,rbx
    0x206d9e1: mov    rsi,r14
    0x206d9e4: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x206d9e9: mov    eax,DWORD PTR [rax]
    0x206d9eb: sar    eax,0x1f
    0x206d9ee: jmp    206d9f2
    0x206d9f0: xor    eax,eax
    0x206d9f2: add    rsp,0x8
    0x206d9f6: pop    rbx
    0x206d9f7: pop    r14
    0x206d9f9: ret
    */
    throw "TODO: reconstruct 0x206d9b0";
}
// XP2 pending 0x2062ca0
GameCore::PlayerTypes c6::city_transfer::Diplomacy::GetPlayerId() const {
    /* XP2 assembly
    0x2062ca0: mov    rdi,QWORD PTR [rdi+0xa0]
    0x2062ca7: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2062ca0";
}
// XP2 pending 0x206e300
const GameCore::Player::Instance * c6::city_transfer::Diplomacy::GetPlayer() const {
    /* XP2 assembly
    0x206e300: mov    rax,QWORD PTR [rdi+0xa0]
    0x206e307: ret
    */
    throw "TODO: reconstruct 0x206e300";
}
// XP2 pending 0x2062cb0
bool c6::city_transfer::Diplomacy::WillUseNukesAgainst(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2062cb0: push   rbp
    0x2062cb1: push   r14
    0x2062cb3: push   rbx
    0x2062cb4: sub    rsp,0x10
    0x2062cb8: mov    r14d,esi
    0x2062cbb: mov    rbx,rdi
    0x2062cbe: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062cc5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2062cca: mov    rdi,rax
    0x2062ccd: mov    esi,r14d
    0x2062cd0: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2062cd5: test   al,al
    0x2062cd7: je     2062d0a
    0x2062cd9: mov    rbp,QWORD PTR [rip+0x1aa79d8]        # 3b0a6b8 <GameCore::AI::INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON-0xf6308>
    0x2062ce0: mov    esi,DWORD PTR [rbp+0x0]
    0x2062ce3: mov    rdi,rbx
    0x2062ce6: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x2062ceb: test   eax,eax
    0x2062ced: jne    2062cfd
    0x2062cef: mov    edx,DWORD PTR [rbp+0x0]
    0x2062cf2: mov    rdi,rbx
    0x2062cf5: mov    esi,r14d
    0x2062cf8: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x2062cfd: mov    bpl,0x1
    0x2062d00: cmp    eax,0x1
    0x2062d03: je     2062d0c
    0x2062d05: cmp    eax,0xffffffff
    0x2062d08: jne    2062d17
    0x2062d0a: xor    ebp,ebp
    0x2062d0c: mov    eax,ebp
    0x2062d0e: add    rsp,0x10
    0x2062d12: pop    rbx
    0x2062d13: pop    r14
    0x2062d15: pop    rbp
    0x2062d16: ret
    0x2062d17: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062d1e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2062d23: mov    rdi,rax
    0x2062d26: mov    esi,r14d
    0x2062d29: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x2062d2e: test   eax,eax
    0x2062d30: jg     2062d0c
    0x2062d32: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062d39: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2062d3e: mov    rdi,rax
    0x2062d41: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2062d46: mov    rdi,rax
    0x2062d49: mov    esi,r14d
    0x2062d4c: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2062d51: lea    rbx,[rsp+0x8]
    0x2062d56: mov    rdi,rbx
    0x2062d59: mov    rsi,rax
    0x2062d5c: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x2062d61: mov    rbp,rsp
    0x2062d64: xor    esi,esi
    0x2062d66: mov    rdi,rbp
    0x2062d69: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062d6e: mov    rdi,rbx
    0x2062d71: mov    rsi,rbp
    0x2062d74: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2062d79: mov    ebp,eax
    0x2062d7b: jmp    2062d0c
    */
    throw "TODO: reconstruct 0x2062cb0";
}
// XP2 pending 0x2062d80
void c6::city_transfer::Diplomacy::MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2062d80: push   rbp
    0x2062d81: push   r15
    0x2062d83: push   r14
    0x2062d85: push   r13
    0x2062d87: push   r12
    0x2062d89: push   rbx
    0x2062d8a: sub    rsp,0x28
    0x2062d8e: mov    ebx,edx
    0x2062d90: mov    r12d,esi
    0x2062d93: mov    r13,rdi
    0x2062d96: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2062d9b: mov    rbp,rax
    0x2062d9e: cmp    ebx,0xc298a89c
    0x2062da4: je     2062f60
    0x2062daa: cmp    ebx,0x1347b09f
    0x2062db0: je     206302c
    0x2062db6: cmp    ebx,0xfadf5055
    0x2062dbc: jne    206310b
    0x2062dc2: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062dc7: mov    rdi,rax
    0x2062dca: call   1e9a190 <GameCore::Game::GlobalParameters::CITY_MIN_DISTANCE_FOR_INCURSION() const@plt>
    0x2062dcf: mov    DWORD PTR [rsp+0x14],eax
    0x2062dd3: mov    QWORD PTR [rsp+0x18],r13
    0x2062dd8: mov    rdi,QWORD PTR [r13+0xa0]
    0x2062ddf: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2062de4: mov    rbx,rax
    0x2062de7: mov    rdi,rbx
    0x2062dea: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2062def: mov    QWORD PTR [rsp+0x8],rax
    0x2062df4: mov    rdi,rbx
    0x2062df7: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2062dfc: mov    QWORD PTR [rsp],rax
    0x2062e00: lea    rdi,[rsp+0x8]
    0x2062e05: mov    rsi,rsp
    0x2062e08: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2062e0d: test   al,al
    0x2062e0f: je     206310b
    0x2062e15: lea    r15,[rsp+0x8]
    0x2062e1a: nop    WORD PTR [rax+rax*1+0x0]
    0x2062e20: mov    rdi,r15
    0x2062e23: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2062e28: mov    rbx,rax
    0x2062e2b: mov    rdi,rbx
    0x2062e2e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2062e33: mov    rdi,rax
    0x2062e36: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x2062e3b: test   al,al
    0x2062e3d: je     2062f40
    0x2062e43: mov    rax,QWORD PTR [rsp+0x18]
    0x2062e48: mov    rdi,QWORD PTR [rax+0xa0]
    0x2062e4f: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2062e54: mov    r14,rbp
    0x2062e57: mov    rbp,rax
    0x2062e5a: mov    rdi,rbx
    0x2062e5d: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x2062e62: mov    rdi,rbp
    0x2062e65: mov    rbp,r14
    0x2062e68: mov    esi,eax
    0x2062e6a: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2062e6f: mov    r13,rax
    0x2062e72: test   r13,r13
    0x2062e75: je     2062f40
    0x2062e7b: mov    rdi,r13
    0x2062e7e: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x2062e83: test   rax,rax
    0x2062e86: je     2062f40
    0x2062e8c: mov    rdi,r13
    0x2062e8f: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x2062e94: mov    rdi,rax
    0x2062e97: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2062e9c: lea    rbx,[rsp+0x20]
    0x2062ea1: mov    rdi,rbx
    0x2062ea4: mov    rsi,rax
    0x2062ea7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2062eac: mov    rdi,rbx
    0x2062eaf: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2062eb4: test   al,al
    0x2062eb6: je     2062f40
    0x2062ebc: mov    rax,QWORD PTR [rsp+0x18]
    0x2062ec1: mov    rdi,QWORD PTR [rax+0xa0]
    0x2062ec8: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2062ecd: mov    rdi,rax
    0x2062ed0: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2062ed5: mov    rdi,rax
    0x2062ed8: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2062edd: mov    rbx,rax
    0x2062ee0: mov    rdi,rbx
    0x2062ee3: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2062ee8: mov    r14,rax
    0x2062eeb: mov    rdi,rbx
    0x2062eee: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2062ef3: mov    rbx,rax
    0x2062ef6: cmp    r14,rbx
    0x2062ef9: je     2062f40
    0x2062efb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2062f00: mov    rdi,r14
    0x2062f03: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2062f08: cmp    eax,r12d
    0x2062f0b: jne    2062f33
    0x2062f0d: mov    rdi,r14
    0x2062f10: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2062f15: mov    rdi,rbp
    0x2062f18: mov    rsi,rax
    0x2062f1b: lea    rdx,[rsp+0x20]
    0x2062f20: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2062f25: cmp    eax,DWORD PTR [rsp+0x14]
    0x2062f29: jg     2062f33
    0x2062f2b: mov    rdi,r13
    0x2062f2e: call   1f19110 <GameCore::AI::BehaviorTree::BehaviorTree::MarkForDestroy()@plt>
    0x2062f33: add    r14,0xe0
    0x2062f3a: cmp    rbx,r14
    0x2062f3d: jne    2062f00
    0x2062f3f: nop
    0x2062f40: mov    rdi,r15
    0x2062f43: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2062f48: mov    rdi,r15
    0x2062f4b: mov    rsi,rsp
    0x2062f4e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2062f53: test   al,al
    0x2062f55: jne    2062e20
    0x2062f5b: jmp    206310b
    0x2062f60: mov    rdi,QWORD PTR [r13+0xa0]
    0x2062f67: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2062f6c: mov    rbx,rax
    0x2062f6f: mov    rdi,rbx
    0x2062f72: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x2062f77: mov    QWORD PTR [rsp+0x8],rax
    0x2062f7c: mov    rdi,rbx
    0x2062f7f: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x2062f84: mov    QWORD PTR [rsp],rax
    0x2062f88: lea    rdi,[rsp+0x8]
    0x2062f8d: mov    rsi,rsp
    0x2062f90: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2062f95: test   al,al
    0x2062f97: je     206310b
    0x2062f9d: lea    rbp,[rsp+0x8]
    0x2062fa2: mov    r14,rsp
    0x2062fa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2062fb0: mov    rdi,rbp
    0x2062fb3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2062fb8: mov    rbx,rax
    0x2062fbb: mov    rdi,rbx
    0x2062fbe: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2062fc3: mov    rdi,rax
    0x2062fc6: call   1fb0a50 <GameCore::Unit::Espionage::GetOperation() const@plt>
    0x2062fcb: cmp    eax,0xffffffff
    0x2062fce: je     2063010
    0x2062fd0: mov    rdi,rbx
    0x2062fd3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2062fd8: test   rax,rax
    0x2062fdb: je     2063010
    0x2062fdd: mov    rdi,rbx
    0x2062fe0: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2062fe5: mov    rdi,rax
    0x2062fe8: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2062fed: cmp    eax,r12d
    0x2062ff0: jne    2063010
    0x2062ff2: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2062ff7: mov    rcx,QWORD PTR [rax]
    0x2062ffa: mov    rdi,rax
    0x2062ffd: mov    rsi,rbx
    0x2063000: call   QWORD PTR [rcx+0x70]
    0x2063003: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2063010: mov    rdi,rbp
    0x2063013: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2063018: mov    rdi,rbp
    0x206301b: mov    rsi,r14
    0x206301e: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2063023: test   al,al
    0x2063025: jne    2062fb0
    0x2063027: jmp    206310b
    0x206302c: mov    rdi,QWORD PTR [r13+0xa0]
    0x2063033: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2063038: mov    rbx,rax
    0x206303b: mov    rdi,rbx
    0x206303e: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2063043: mov    QWORD PTR [rsp+0x8],rax
    0x2063048: mov    rdi,rbx
    0x206304b: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2063050: mov    QWORD PTR [rsp],rax
    0x2063054: lea    rdi,[rsp+0x8]
    0x2063059: mov    rsi,rsp
    0x206305c: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2063061: test   al,al
    0x2063063: je     206310b
    0x2063069: lea    r14,[rsp+0x8]
    0x206306e: mov    r15,rsp
    0x2063071: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2063080: mov    rdi,r14
    0x2063083: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2063088: mov    rbx,rax
    0x206308b: mov    rdi,rbx
    0x206308e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2063093: mov    rdi,rax
    0x2063096: call   1e317e0 <GameCore::Definition::Unit::IsExtractsArtifacts() const@plt>
    0x206309b: test   al,al
    0x206309d: je     20630f0
    0x206309f: mov    rdi,QWORD PTR [r13+0xa0]
    0x20630a6: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x20630ab: mov    rbp,rax
    0x20630ae: mov    rdi,rbx
    0x20630b1: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20630b6: mov    rdi,rbp
    0x20630b9: mov    esi,eax
    0x20630bb: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x20630c0: mov    rbx,rax
    0x20630c3: test   rbx,rbx
    0x20630c6: je     20630f0
    0x20630c8: mov    rdi,rbx
    0x20630cb: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x20630d0: mov    rdi,QWORD PTR [rax+0x88]
    0x20630d7: test   rdi,rdi
    0x20630da: je     20630f0
    0x20630dc: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x20630e1: cmp    eax,r12d
    0x20630e4: jne    20630f0
    0x20630e6: mov    rdi,rbx
    0x20630e9: call   1f19110 <GameCore::AI::BehaviorTree::BehaviorTree::MarkForDestroy()@plt>
    0x20630ee: xchg   ax,ax
    0x20630f0: mov    rdi,r14
    0x20630f3: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20630f8: mov    rdi,r14
    0x20630fb: mov    rsi,r15
    0x20630fe: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2063103: test   al,al
    0x2063105: jne    2063080
    0x206310b: add    rsp,0x28
    0x206310f: pop    rbx
    0x2063110: pop    r12
    0x2063112: pop    r13
    0x2063114: pop    r14
    0x2063116: pop    r15
    0x2063118: pop    rbp
    0x2063119: ret
    */
    throw "TODO: reconstruct 0x2062d80";
}
// XP2 pending 0x2063120
GameCore::FixedPoint c6::city_transfer::Diplomacy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x2063120: push   rbp
    0x2063121: push   r14
    0x2063123: push   rbx
    0x2063124: mov    ebp,ecx
    0x2063126: mov    rbx,rsi
    0x2063129: mov    r14,rdi
    0x206312c: cmp    ebp,0xffffffff
    0x206312f: je     2063170
    0x2063131: mov    rax,QWORD PTR [rip+0x1abeb68]        # 3b21ca0 <GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS-0xdeab8>
    0x2063138: cmp    DWORD PTR [rax],edx
    0x206313a: jne    2063170
    0x206313c: add    rbx,0x2d38
    0x2063143: mov    rdi,rbx
    0x2063146: mov    esi,ebp
    0x2063148: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x206314d: mov    rdi,rax
    0x2063150: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x2063155: test   al,al
    0x2063157: je     2063170
    0x2063159: mov    rdi,rbx
    0x206315c: mov    esi,ebp
    0x206315e: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2063163: mov    rdi,r14
    0x2063166: mov    rsi,rax
    0x2063169: call   1e9e1b0 <GameCore::AI::DiplomaticState::GetDiplomaticBonus() const@plt>
    0x206316e: jmp    206317a
    0x2063170: xor    esi,esi
    0x2063172: mov    rdi,r14
    0x2063175: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206317a: mov    rax,r14
    0x206317d: pop    rbx
    0x206317e: pop    r14
    0x2063180: pop    rbp
    0x2063181: ret
    */
    throw "TODO: reconstruct 0x2063120";
}
// XP2 pending 0x2063190
GameCore::FixedPoint c6::city_transfer::Diplomacy::DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x2063190: push   rbp
    0x2063191: push   r15
    0x2063193: push   r14
    0x2063195: push   r12
    0x2063197: push   rbx
    0x2063198: mov    ebx,ecx
    0x206319a: mov    r14d,edx
    0x206319d: mov    rbp,rsi
    0x20631a0: mov    r12,rdi
    0x20631a3: mov    edi,ebx
    0x20631a5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20631aa: mov    r15,rax
    0x20631ad: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20631b4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20631b9: mov    ecx,0x0
    0x20631be: mov    r8d,0x1
    0x20631c4: mov    r9d,0x1
    0x20631ca: mov    rdi,rax
    0x20631cd: mov    esi,r14d
    0x20631d0: mov    edx,ebx
    0x20631d2: push   0x1
    0x20631d4: push   0x0
    0x20631d6: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20631db: add    rsp,0x10
    0x20631df: test   al,al
    0x20631e1: je     2063214
    0x20631e3: add    rbp,0xad0
    0x20631ea: mov    rdi,r15
    0x20631ed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20631f2: mov    rdi,rbp
    0x20631f5: mov    esi,eax
    0x20631f7: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x20631fc: xor    ecx,ecx
    0x20631fe: xor    r8d,r8d
    0x2063201: xor    r9d,r9d
    0x2063204: mov    rdi,r12
    0x2063207: mov    rsi,rax
    0x206320a: mov    edx,r14d
    0x206320d: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2063212: jmp    206321e
    0x2063214: xor    esi,esi
    0x2063216: mov    rdi,r12
    0x2063219: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206321e: mov    rax,r12
    0x2063221: pop    rbx
    0x2063222: pop    r12
    0x2063224: pop    r14
    0x2063226: pop    r15
    0x2063228: pop    rbp
    0x2063229: ret
    */
    throw "TODO: reconstruct 0x2063190";
}
// XP2 pending 0x2063230
void c6::city_transfer::Diplomacy::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2063230: push   rbp
    0x2063231: push   r15
    0x2063233: push   r14
    0x2063235: push   rbx
    0x2063236: push   rax
    0x2063237: mov    r14,rcx
    0x206323a: mov    ebp,edx
    0x206323c: mov    ebx,esi
    0x206323e: cmp    ebx,0xffffffff
    0x2063241: je     2063277
    0x2063243: add    rdi,0xac0
    0x206324a: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206324f: mov    rdi,rax
    0x2063252: mov    esi,ebp
    0x2063254: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2063259: mov    rbp,rax
    0x206325c: mov    r15,rsp
    0x206325f: mov    rdi,r15
    0x2063262: mov    rsi,r14
    0x2063265: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206326a: mov    rdi,rbp
    0x206326d: mov    esi,ebx
    0x206326f: mov    rdx,r15
    0x2063272: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2063277: add    rsp,0x8
    0x206327b: pop    rbx
    0x206327c: pop    r14
    0x206327e: pop    r15
    0x2063280: pop    rbp
    0x2063281: ret
    */
    throw "TODO: reconstruct 0x2063230";
}
// XP2 pending 0x206f9d0
bool c6::city_transfer::Diplomacy::WantsToBefriend(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x206f9d0: cmp    DWORD PTR [rdi+0x6198],esi
    0x206f9d6: sete   al
    0x206f9d9: ret
    */
    throw "TODO: reconstruct 0x206f9d0";
}
// XP2 pending 0x2060290
GameCore::AI::DiplomaticPreference c6::city_transfer::Diplomacy::GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x2060290: push   rbx
    0x2060291: mov    ebx,edx
    0x2060293: cmp    ebx,0xffffffff
    0x2060296: je     20602ca
    0x2060298: add    rdi,0x5fe0
    0x206029f: movsxd rsi,esi
    0x20602a2: call   1fb2940 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20602a7: mov    rdi,rax
    0x20602aa: mov    esi,ebx
    0x20602ac: call   1e204e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int) const@plt>
    0x20602b1: mov    eax,DWORD PTR [rax]
    0x20602b3: xor    ecx,ecx
    0x20602b5: cmp    eax,0x0
    0x20602b8: setne  cl
    0x20602bb: neg    ecx
    0x20602bd: cmp    eax,0x0
    0x20602c0: mov    eax,0x1
    0x20602c5: cmovle eax,ecx
    0x20602c8: pop    rbx
    0x20602c9: ret
    0x20602ca: mov    eax,0xffffffff
    0x20602cf: pop    rbx
    0x20602d0: ret
    */
    throw "TODO: reconstruct 0x2060290";
}
// XP2 pending 0x20628c0
void c6::city_transfer::Diplomacy::SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference) {
    /* XP2 assembly
    0x20628c0: push   rbp
    0x20628c1: push   r15
    0x20628c3: push   r14
    0x20628c5: push   r12
    0x20628c7: push   rbx
    0x20628c8: mov    ebx,edx
    0x20628ca: mov    ebp,esi
    0x20628cc: cmp    ecx,0xffffffff
    0x20628cf: je     2062907
    0x20628d1: test   ecx,ecx
    0x20628d3: je     2062930
    0x20628d5: cmp    ecx,0x1
    0x20628d8: jne    20629d1
    0x20628de: add    rdi,0x5fd0
    0x20628e5: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20628ea: movsxd rsi,ebp
    0x20628ed: mov    rdi,rax
    0x20628f0: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20628f5: mov    rdi,rax
    0x20628f8: mov    esi,ebx
    0x20628fa: call   1f58f40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x20628ff: add    DWORD PTR [rax],0x1
    0x2062902: jmp    20629d1
    0x2062907: add    rdi,0x5fd0
    0x206290e: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2062913: movsxd rsi,ebp
    0x2062916: mov    rdi,rax
    0x2062919: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206291e: mov    rdi,rax
    0x2062921: mov    esi,ebx
    0x2062923: call   1f58f40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x2062928: add    DWORD PTR [rax],0xffffffff
    0x206292b: jmp    20629d1
    0x2062930: lea    r15,[rdi+0x5fd0]
    0x2062937: add    rdi,0x5fe0
    0x206293e: movsxd r14,ebp
    0x2062941: mov    rsi,r14
    0x2062944: call   1fb2940 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2062949: mov    rdi,rax
    0x206294c: mov    esi,ebx
    0x206294e: call   1e204e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int) const@plt>
    0x2062953: mov    r12d,DWORD PTR [rax]
    0x2062956: mov    rdi,r15
    0x2062959: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x206295e: mov    rdi,rax
    0x2062961: mov    rsi,r14
    0x2062964: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2062969: mov    rdi,rax
    0x206296c: mov    esi,ebx
    0x206296e: call   1f58f40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x2062973: mov    ebp,DWORD PTR [rax]
    0x2062975: cmp    r12d,0x0
    0x2062979: jle    20629a4
    0x206297b: xor    eax,eax
    0x206297d: add    ebp,0xffffffff
    0x2062980: cmovs  ebp,eax
    0x2062983: mov    rdi,r15
    0x2062986: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x206298b: mov    rdi,rax
    0x206298e: mov    rsi,r14
    0x2062991: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2062996: mov    rdi,rax
    0x2062999: mov    esi,ebx
    0x206299b: call   1f58f40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x20629a0: mov    DWORD PTR [rax],ebp
    0x20629a2: jmp    20629d1
    0x20629a4: add    ebp,0x1
    0x20629a7: mov    r12d,ebp
    0x20629aa: sar    r12d,0x1f
    0x20629ae: and    r12d,ebp
    0x20629b1: mov    rdi,r15
    0x20629b4: call   1e22220 <FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20629b9: mov    rdi,rax
    0x20629bc: mov    rsi,r14
    0x20629bf: call   1e19f50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20629c4: mov    rdi,rax
    0x20629c7: mov    esi,ebx
    0x20629c9: call   1f58f40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x20629ce: mov    DWORD PTR [rax],r12d
    0x20629d1: pop    rbx
    0x20629d2: pop    r12
    0x20629d4: pop    r14
    0x20629d6: pop    r15
    0x20629d8: pop    rbp
    0x20629d9: ret
    */
    throw "TODO: reconstruct 0x20628c0";
}
// XP2 pending 0x2063290
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x2063290: push   rbp
    0x2063291: push   rbx
    0x2063292: push   rax
    0x2063293: mov    ebp,ecx
    0x2063295: mov    rbx,rdi
    0x2063298: cmp    ebp,0xffffffff
    0x206329b: je     20632c9
    0x206329d: add    rsi,0x6008
    0x20632a4: movsxd rax,edx
    0x20632a7: mov    rdi,rsi
    0x20632aa: mov    rsi,rax
    0x20632ad: call   1e17770 <Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20632b2: mov    rdi,rax
    0x20632b5: mov    esi,ebp
    0x20632b7: call   1f321a0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int) const@plt>
    0x20632bc: mov    rdi,rbx
    0x20632bf: mov    rsi,rax
    0x20632c2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20632c7: jmp    20632d3
    0x20632c9: xor    esi,esi
    0x20632cb: mov    rdi,rbx
    0x20632ce: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20632d3: mov    rax,rbx
    0x20632d6: add    rsp,0x8
    0x20632da: pop    rbx
    0x20632db: pop    rbp
    0x20632dc: ret
    */
    throw "TODO: reconstruct 0x2063290";
}
// XP2 pending 0x20629e0
void c6::city_transfer::Diplomacy::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    /* XP2 assembly
    0x20629e0: push   rbp
    0x20629e1: push   r14
    0x20629e3: push   rbx
    0x20629e4: mov    r14,rcx
    0x20629e7: mov    ebp,edx
    0x20629e9: mov    ebx,esi
    0x20629eb: cmp    ebp,0xffffffff
    0x20629ee: je     2062a1c
    0x20629f0: add    rdi,0x5ff8
    0x20629f7: call   1e2f640 <FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20629fc: movsxd rsi,ebx
    0x20629ff: mov    rdi,rax
    0x2062a02: call   1ecdcf0 <Types::Vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2062a07: mov    rdi,rax
    0x2062a0a: mov    esi,ebp
    0x2062a0c: call   1f20360 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x2062a11: mov    rdi,rax
    0x2062a14: mov    rsi,r14
    0x2062a17: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2062a1c: pop    rbx
    0x2062a1d: pop    r14
    0x2062a1f: pop    rbp
    0x2062a20: ret
    */
    throw "TODO: reconstruct 0x20629e0";
}
// XP2 pending 0x20632e0
bool c6::city_transfer::Diplomacy::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x20632e0: push   rbx
    0x20632e1: mov    ebx,edx
    0x20632e3: cmp    ebx,0xffffffff
    0x20632e6: je     2063309
    0x20632e8: add    rdi,0x6030
    0x20632ef: movsxd rsi,esi
    0x20632f2: call   1e0ef20 <Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20632f7: mov    rdi,rax
    0x20632fa: mov    esi,ebx
    0x20632fc: call   1f1b330 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int) const@plt>
    0x2063301: cmp    BYTE PTR [rax],0x0
    0x2063304: setne  al
    0x2063307: jmp    206330b
    0x2063309: xor    eax,eax
    0x206330b: pop    rbx
    0x206330c: ret
    */
    throw "TODO: reconstruct 0x20632e0";
}
// XP2 pending 0x2063310
void c6::city_transfer::Diplomacy::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    /* XP2 assembly
    0x2063310: push   rbp
    0x2063311: push   r14
    0x2063313: push   rbx
    0x2063314: mov    r14d,ecx
    0x2063317: mov    ebp,edx
    0x2063319: mov    ebx,esi
    0x206331b: cmp    ebp,0xffffffff
    0x206331e: je     2063344
    0x2063320: add    rdi,0x6020
    0x2063327: call   1f33930 <FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x206332c: movsxd rsi,ebx
    0x206332f: mov    rdi,rax
    0x2063332: call   1f1fc40 <Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2063337: mov    rdi,rax
    0x206333a: mov    esi,ebp
    0x206333c: call   1ee2480 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::operator[](int)@plt>
    0x2063341: mov    BYTE PTR [rax],r14b
    0x2063344: pop    rbx
    0x2063345: pop    r14
    0x2063347: pop    rbp
    0x2063348: ret
    */
    throw "TODO: reconstruct 0x2063310";
}
// XP2 pending 0x206f370
bool c6::city_transfer::Diplomacy::IsMajorThreat(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x206f370: push   rax
    0x206f371: add    rdi,0x60b8
    0x206f378: movsxd rsi,esi
    0x206f37b: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x206f380: mov    al,BYTE PTR [rax]
    0x206f382: pop    rcx
    0x206f383: ret
    */
    throw "TODO: reconstruct 0x206f370";
}
// XP2 pending 0x208c510
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetThreatValue(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x208c510: push   rbx
    0x208c511: mov    rbx,rdi
    0x208c514: lea    rdi,[rsi+0x6090]
    0x208c51b: movsxd rsi,edx
    0x208c51e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x208c523: mov    rdi,rbx
    0x208c526: mov    rsi,rax
    0x208c529: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208c52e: mov    rax,rbx
    0x208c531: pop    rbx
    0x208c532: ret
    */
    throw "TODO: reconstruct 0x208c510";
}
// XP2 pending 0x2063350
GameCore::PlayerTypes c6::city_transfer::Diplomacy::GetGreatestThreat() const {
    /* XP2 assembly
    0x2063350: push   r15
    0x2063352: push   r14
    0x2063354: push   r13
    0x2063356: push   r12
    0x2063358: push   rbx
    0x2063359: mov    r14,rdi
    0x206335c: add    r14,0x6090
    0x2063363: mov    rdi,r14
    0x2063366: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x206336b: mov    rbx,rax
    0x206336e: mov    r12,rbx
    0x2063371: mov    rdi,r14
    0x2063374: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063379: mov    r13,rax
    0x206337c: cmp    rbx,r13
    0x206337f: je     20633b3
    0x2063381: add    rbx,0x4
    0x2063385: cmp    rbx,r13
    0x2063388: je     20633b3
    0x206338a: nop    WORD PTR [rax+rax*1+0x0]
    0x2063390: mov    rdi,r12
    0x2063393: mov    rsi,rbx
    0x2063396: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206339b: mov    r15,rbx
    0x206339e: test   al,al
    0x20633a0: jne    20633a5
    0x20633a2: mov    r15,r12
    0x20633a5: add    rbx,0x4
    0x20633a9: mov    r12,r15
    0x20633ac: cmp    r13,rbx
    0x20633af: jne    2063390
    0x20633b1: jmp    20633b6
    0x20633b3: mov    r15,r12
    0x20633b6: mov    rdi,r14
    0x20633b9: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20633be: cmp    r15,rax
    0x20633c1: je     20633d4
    0x20633c3: mov    rdi,r14
    0x20633c6: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20633cb: sub    r15,rax
    0x20633ce: shr    r15,0x2
    0x20633d2: jmp    20633da
    0x20633d4: mov    r15d,0xffffffff
    0x20633da: mov    eax,r15d
    0x20633dd: pop    rbx
    0x20633de: pop    r12
    0x20633e0: pop    r13
    0x20633e2: pop    r14
    0x20633e4: pop    r15
    0x20633e6: ret
    */
    throw "TODO: reconstruct 0x2063350";
}
// XP2 pending 0x20633f0
int c6::city_transfer::Diplomacy::GetThreatRanking(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x20633f0: push   r15
    0x20633f2: push   r14
    0x20633f4: push   r12
    0x20633f6: push   rbx
    0x20633f7: sub    rsp,0x18
    0x20633fb: mov    r14,rdi
    0x20633fe: add    r14,0x6090
    0x2063405: movsxd rsi,esi
    0x2063408: mov    rdi,r14
    0x206340b: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2063410: lea    r15,[rsp+0x8]
    0x2063415: mov    rdi,r15
    0x2063418: mov    rsi,rax
    0x206341b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2063420: lea    rbx,[rsp+0x10]
    0x2063425: xor    esi,esi
    0x2063427: mov    rdi,rbx
    0x206342a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206342f: mov    rdi,r15
    0x2063432: mov    rsi,rbx
    0x2063435: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x206343a: mov    r15d,0xffffffff
    0x2063440: test   al,al
    0x2063442: je     20634a6
    0x2063444: mov    rdi,r14
    0x2063447: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x206344c: mov    rbx,rax
    0x206344f: mov    rdi,r14
    0x2063452: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063457: mov    r14,rax
    0x206345a: mov    rdi,rsp
    0x206345d: lea    rsi,[rsp+0x8]
    0x2063462: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2063467: cmp    rbx,r14
    0x206346a: je     20634a0
    0x206346c: xor    r15d,r15d
    0x206346f: mov    r12,rsp
    0x2063472: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2063480: mov    rdi,r12
    0x2063483: mov    rsi,rbx
    0x2063486: call   20698f0 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const::$_2::operator()(FixedPointT<8u> const&) const>
    0x206348b: movzx  eax,al
    0x206348e: add    r15,rax
    0x2063491: add    rbx,0x4
    0x2063495: cmp    r14,rbx
    0x2063498: jne    2063480
    0x206349a: add    r15d,0x1
    0x206349e: jmp    20634a6
    0x20634a0: mov    r15d,0x1
    0x20634a6: mov    eax,r15d
    0x20634a9: add    rsp,0x18
    0x20634ad: pop    rbx
    0x20634ae: pop    r12
    0x20634b0: pop    r14
    0x20634b2: pop    r15
    0x20634b4: ret
    */
    throw "TODO: reconstruct 0x20633f0";
}
// XP2 pending 0x208c540
int c6::city_transfer::Diplomacy::GetNumMajorsMet() const {
    /* XP2 assembly
    0x208c540: mov    eax,DWORD PTR [rdi+0x6078]
    0x208c546: ret
    */
    throw "TODO: reconstruct 0x208c540";
}
// XP2 pending 0x206e1c0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetTrustValue(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x206e1c0: push   rbx
    0x206e1c1: mov    rbx,rdi
    0x206e1c4: lea    rdi,[rsi+0x60e0]
    0x206e1cb: movsxd rsi,edx
    0x206e1ce: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x206e1d3: mov    rdi,rbx
    0x206e1d6: mov    rsi,rax
    0x206e1d9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206e1de: mov    rax,rbx
    0x206e1e1: pop    rbx
    0x206e1e2: ret
    */
    throw "TODO: reconstruct 0x206e1c0";
}
// XP2 pending 0x206dcd0
void c6::city_transfer::Diplomacy::AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x206dcd0: push   rbp
    0x206dcd1: push   rbx
    0x206dcd2: push   rax
    0x206dcd3: mov    rbx,rdx
    0x206dcd6: mov    ebp,esi
    0x206dcd8: add    rdi,0x60d0
    0x206dcdf: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x206dce4: movsxd rsi,ebp
    0x206dce7: mov    rdi,rax
    0x206dcea: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206dcef: mov    rdi,rax
    0x206dcf2: mov    rsi,rbx
    0x206dcf5: add    rsp,0x8
    0x206dcf9: pop    rbx
    0x206dcfa: pop    rbp
    0x206dcfb: jmp    1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x206dcd0";
}
// XP2 pending 0x20634c0
GameCore::FixedPoint c6::city_transfer::Diplomacy::GetTradeDiscountValue(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x20634c0: push   rbp
    0x20634c1: push   r15
    0x20634c3: push   r14
    0x20634c5: push   r13
    0x20634c7: push   r12
    0x20634c9: push   rbx
    0x20634ca: sub    rsp,0x38
    0x20634ce: mov    ebp,edx
    0x20634d0: mov    rbx,rsi
    0x20634d3: mov    r15,rdi
    0x20634d6: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20634dd: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20634e2: lea    r14,[rsp+0x30]
    0x20634e7: mov    rdi,r14
    0x20634ea: mov    rsi,rax
    0x20634ed: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20634f2: lea    r12,[rsp+0x20]
    0x20634f7: mov    esi,0x3
    0x20634fc: mov    rdi,r12
    0x20634ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063504: lea    r13,[rsp+0x10]
    0x2063509: mov    rdi,r13
    0x206350c: mov    rsi,rbx
    0x206350f: mov    edx,ebp
    0x2063511: call   1f2ab10 <GameCore::AI::Diplomatic::GetTrustValue(GameCore::PlayerTypes) const@plt>
    0x2063516: lea    rbx,[rsp+0x8]
    0x206351b: movss  xmm0,DWORD PTR [rip+0xda03a5]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x2063523: mov    rdi,rbx
    0x2063526: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x206352b: lea    rbp,[rsp+0x18]
    0x2063530: mov    rdi,rbp
    0x2063533: mov    rsi,r13
    0x2063536: mov    rdx,rbx
    0x2063539: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x206353e: lea    rbx,[rsp+0x28]
    0x2063543: mov    rdi,rbx
    0x2063546: mov    rsi,r12
    0x2063549: mov    rdx,rbp
    0x206354c: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2063551: mov    rbp,rsp
    0x2063554: mov    esi,0x1
    0x2063559: mov    rdi,rbp
    0x206355c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063561: mov    rdi,rbx
    0x2063564: mov    rsi,rbp
    0x2063567: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206356c: test   al,al
    0x206356e: cmovne rbx,rbp
    0x2063572: mov    rdi,r15
    0x2063575: mov    rsi,r14
    0x2063578: mov    rdx,rbx
    0x206357b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2063580: mov    rax,r15
    0x2063583: add    rsp,0x38
    0x2063587: pop    rbx
    0x2063588: pop    r12
    0x206358a: pop    r13
    0x206358c: pop    r14
    0x206358e: pop    r15
    0x2063590: pop    rbp
    0x2063591: ret
    */
    throw "TODO: reconstruct 0x20634c0";
}
// XP2 pending 0x2c70430
void c6::city_transfer::Diplomacy::TrackTradedFavor(int favorAmt) {
    /* XP2 assembly
    0x2c70430: push   rax
    0x2c70431: add    esi,DWORD PTR [rdi+0x6158]
    0x2c70437: add    rdi,0x6148
    0x2c7043e: mov    DWORD PTR [rsp+0x4],esi
    0x2c70442: lea    rsi,[rsp+0x4]
    0x2c70447: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x2c7044c: pop    rax
    0x2c7044d: ret
    */
    throw "TODO: reconstruct 0x2c70430";
}
// XP2 pending 0x206f310
int c6::city_transfer::Diplomacy::GetFavorTradedThisTurn() const {
    /* XP2 assembly
    0x206f310: mov    eax,DWORD PTR [rdi+0x6158]
    0x206f316: ret
    */
    throw "TODO: reconstruct 0x206f310";
}
// XP2 pending 0x20635a0
GameCore::AI::DiplomaticThreat c6::city_transfer::Diplomacy::GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x20635a0: push   rbp
    0x20635a1: push   r14
    0x20635a3: push   rbx
    0x20635a4: sub    rsp,0x10
    0x20635a8: mov    ebp,esi
    0x20635aa: mov    r14,rdi
    0x20635ad: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20635b2: mov    rdi,rax
    0x20635b5: call   1f5cad0 <GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const@plt>
    0x20635ba: mov    ebx,eax
    0x20635bc: mov    rdi,QWORD PTR [r14+0xa0]
    0x20635c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20635c8: mov    rdi,rax
    0x20635cb: mov    esi,ebp
    0x20635cd: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20635d2: mov    ecx,eax
    0x20635d4: mov    eax,0xffffffff
    0x20635d9: cmp    ecx,ebx
    0x20635db: jl     2063654
    0x20635dd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20635e2: mov    rdi,rax
    0x20635e5: mov    esi,ebp
    0x20635e7: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20635ec: mov    rdi,rax
    0x20635ef: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x20635f4: mov    rbx,rax
    0x20635f7: mov    rdi,QWORD PTR [r14+0xa0]
    0x20635fe: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063603: mov    rdi,rbx
    0x2063606: mov    esi,eax
    0x2063608: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x206360d: cvtsi2ss xmm0,eax
    0x2063611: movss  DWORD PTR [rsp+0xc],xmm0
    0x2063617: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x206361c: mov    rdi,rax
    0x206361f: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2063624: xorps  xmm0,xmm0
    0x2063627: cvtsi2ss xmm0,eax
    0x206362b: movss  xmm1,DWORD PTR [rsp+0xc]
    0x2063631: divss  xmm1,xmm0
    0x2063635: mulss  xmm1,DWORD PTR [rip+0xda028f]        # 2e038cc <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x3c>
    0x206363d: movaps xmm0,xmm1
    0x2063640: call   1e1c460 <ceilf@plt>
    0x2063645: cvttss2si ecx,xmm0
    0x2063649: cmp    ecx,0x5
    0x206364c: mov    eax,0x4
    0x2063651: cmovl  eax,ecx
    0x2063654: add    rsp,0x10
    0x2063658: pop    rbx
    0x2063659: pop    r14
    0x206365b: pop    rbp
    0x206365c: ret
    */
    throw "TODO: reconstruct 0x20635a0";
}
// XP2 pending 0x2063660
GameCore::AI::DiplomaticTrust c6::city_transfer::Diplomacy::GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x2063660: push   rbp
    0x2063661: push   r15
    0x2063663: push   r14
    0x2063665: push   rbx
    0x2063666: sub    rsp,0x18
    0x206366a: mov    ebp,esi
    0x206366c: mov    r14,rdi
    0x206366f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2063674: mov    rdi,rax
    0x2063677: call   1f3ae80 <GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const@plt>
    0x206367c: mov    ebx,eax
    0x206367e: mov    rdi,QWORD PTR [r14+0xa0]
    0x2063685: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206368a: mov    rdi,rax
    0x206368d: mov    esi,ebp
    0x206368f: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x2063694: mov    ecx,eax
    0x2063696: mov    eax,0xffffffff
    0x206369b: cmp    ecx,ebx
    0x206369d: jl     2063719
    0x206369f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20636a4: mov    rdi,rax
    0x20636a7: mov    esi,ebp
    0x20636a9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20636ae: mov    rdi,rax
    0x20636b1: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x20636b6: mov    rbx,rax
    0x20636b9: mov    rdi,QWORD PTR [r14+0xa0]
    0x20636c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20636c5: lea    r15,[rsp+0x10]
    0x20636ca: mov    rdi,r15
    0x20636cd: mov    rsi,rbx
    0x20636d0: mov    edx,eax
    0x20636d2: call   1ef8e60 <GameCore::AI::Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes) const@plt>
    0x20636d7: mov    rdi,QWORD PTR [r14+0xa0]
    0x20636de: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20636e3: lea    rbx,[rsp+0x8]
    0x20636e8: mov    rdi,rbx
    0x20636eb: mov    rsi,rax
    0x20636ee: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20636f3: mov    rbp,rsp
    0x20636f6: mov    rdi,rbp
    0x20636f9: mov    rsi,r15
    0x20636fc: mov    rdx,rbx
    0x20636ff: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2063704: mov    rdi,rbp
    0x2063707: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206370c: mov    ecx,eax
    0x206370e: cmp    ecx,0x7
    0x2063711: mov    eax,0x6
    0x2063716: cmovl  eax,ecx
    0x2063719: add    rsp,0x18
    0x206371d: pop    rbx
    0x206371e: pop    r14
    0x2063720: pop    r15
    0x2063722: pop    rbp
    0x2063723: ret
    */
    throw "TODO: reconstruct 0x2063660";
}
// XP2 pending 0x206de90
const GameCore::AI::ActionEvalVector & c6::city_transfer::Diplomacy::GetDiploActionEvaluators() const {
    /* XP2 assembly
    0x206de90: lea    rax,[rdi+0xad0]
    0x206de97: ret
    */
    throw "TODO: reconstruct 0x206de90";
}
// XP2 pending 0x20a09a0
GameCore::AI::ActionEvalVector & c6::city_transfer::Diplomacy::EditDiploActionEvaluators() {
    /* XP2 assembly
    0x20a09a0: add    rdi,0xac0
    0x20a09a7: jmp    1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    */
    throw "TODO: reconstruct 0x20a09a0";
}
// XP2 pending 0x1fe5120
bool c6::city_transfer::Diplomacy::HasAnalyzedDiplomaticRelations() const {
    /* XP2 assembly
    0x1fe5120: mov    al,BYTE PTR [rdi+0x240]
    0x1fe5126: ret
    */
    throw "TODO: reconstruct 0x1fe5120";
}
// XP2 pending 0x208ea70
void c6::city_transfer::Diplomacy::SetTradeWithHuman(bool trade) {
    /* XP2 assembly
    0x208ea70: mov    BYTE PTR [rdi+0x61e8],sil
    0x208ea77: ret
    */
    throw "TODO: reconstruct 0x208ea70";
}
// XP2 pending 0x208ebe0
bool c6::city_transfer::Diplomacy::GetTradeWithHuman() const {
    /* XP2 assembly
    0x208ebe0: mov    al,BYTE PTR [rdi+0x61e8]
    0x208ebe6: ret
    */
    throw "TODO: reconstruct 0x208ebe0";
}
// XP2 pending 0x208ec00
void c6::city_transfer::Diplomacy::ClearRequestedItems() {
    /* XP2 assembly
    0x208ec00: push   rax
    0x208ec01: add    rdi,0x60f8
    0x208ec08: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x208ec0d: mov    rdi,rax
    0x208ec10: pop    rax
    0x208ec11: jmp    1e2ec30 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x208ec00";
}
// XP2 pending 0x2063730
bool c6::city_transfer::Diplomacy::IsItemExcluded(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) const {
    /* XP2 assembly
    0x2063730: push   rbp
    0x2063731: push   r15
    0x2063733: push   r14
    0x2063735: push   r12
    0x2063737: push   rbx
    0x2063738: sub    rsp,0x10
    0x206373c: mov    r12d,ecx
    0x206373f: mov    ebp,edx
    0x2063741: mov    r15d,esi
    0x2063744: mov    r14,rdi
    0x2063747: add    r14,0x6130
    0x206374e: mov    rdi,r14
    0x2063751: call   1f89b60 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2063756: mov    rbx,rax
    0x2063759: mov    rdi,r14
    0x206375c: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063761: mov    ecx,r15d
    0x2063764: shl    rbp,0x20
    0x2063768: or     rbp,rcx
    0x206376b: mov    QWORD PTR [rsp],rbp
    0x206376f: mov    r15,rax
    0x2063772: mov    DWORD PTR [rsp+0x8],r12d
    0x2063777: cmp    rbx,r15
    0x206377a: je     2063798
    0x206377c: mov    r12,rsp
    0x206377f: nop
    0x2063780: mov    rdi,r12
    0x2063783: mov    rsi,rbx
    0x2063786: call   2069900 <GameCore::AI::Diplomatic::IsItemExcluded(GameCore::PlayerTypes, unsigned int, unsigned int) const::$_3::operator()(GameCore::AI::TradeItem const&) const>
    0x206378b: test   al,al
    0x206378d: jne    2063798
    0x206378f: add    rbx,0x14
    0x2063793: cmp    r15,rbx
    0x2063796: jne    2063780
    0x2063798: mov    rdi,r14
    0x206379b: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20637a0: cmp    rbx,rax
    0x20637a3: setne  al
    0x20637a6: add    rsp,0x10
    0x20637aa: pop    rbx
    0x20637ab: pop    r12
    0x20637ad: pop    r14
    0x20637af: pop    r15
    0x20637b1: pop    rbp
    0x20637b2: ret
    */
    throw "TODO: reconstruct 0x2063730";
}
// XP2 pending 0x20637c0
void c6::city_transfer::Diplomacy::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    /* XP2 assembly
    0x20637c0: push   rbp
    0x20637c1: push   r15
    0x20637c3: push   r14
    0x20637c5: push   r13
    0x20637c7: push   r12
    0x20637c9: push   rbx
    0x20637ca: push   rax
    0x20637cb: mov    r15d,ecx
    0x20637ce: mov    ebp,edx
    0x20637d0: mov    r12d,esi
    0x20637d3: mov    rbx,rdi
    0x20637d6: add    rbx,0x6120
    0x20637dd: mov    rdi,rbx
    0x20637e0: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20637e5: mov    r14,rax
    0x20637e8: mov    rdi,rbx
    0x20637eb: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20637f0: mov    rdi,rax
    0x20637f3: call   1e90c40 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20637f8: mov    r13,rax
    0x20637fb: mov    rdi,rbx
    0x20637fe: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2063803: mov    rdi,rax
    0x2063806: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x206380b: mov    ecx,r12d
    0x206380e: shl    rbp,0x20
    0x2063812: or     rbp,rcx
    0x2063815: mov    rdi,r13
    0x2063818: mov    rsi,rax
    0x206381b: mov    rdx,rbp
    0x206381e: mov    ecx,r15d
    0x2063821: call   2063860 <GameCore::AI::TradeItem* std::__1::remove_if<GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::ClearExcludedItem(GameCore::PlayerTypes, unsigned int, unsigned int)::$_4>(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::ClearExcludedItem(GameCore::PlayerTypes, unsigned int, unsigned int)::$_4)>
    0x2063826: mov    rbp,rax
    0x2063829: mov    rdi,rbx
    0x206382c: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2063831: mov    rdi,rax
    0x2063834: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2063839: mov    rdi,r14
    0x206383c: mov    rsi,rbp
    0x206383f: mov    rdx,rax
    0x2063842: add    rsp,0x8
    0x2063846: pop    rbx
    0x2063847: pop    r12
    0x2063849: pop    r13
    0x206384b: pop    r14
    0x206384d: pop    r15
    0x206384f: pop    rbp
    0x2063850: jmp    1f3dca0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*)@plt>
    */
    throw "TODO: reconstruct 0x20637c0";
}
// XP2 pending 0x2063900
void c6::city_transfer::Diplomacy::SetExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    /* XP2 assembly
    0x2063900: push   rbp
    0x2063901: push   r15
    0x2063903: push   r14
    0x2063905: push   r12
    0x2063907: push   rbx
    0x2063908: sub    rsp,0x20
    0x206390c: mov    r14d,ecx
    0x206390f: mov    r15d,edx
    0x2063912: mov    ebx,esi
    0x2063914: mov    rbp,rdi
    0x2063917: lea    r12,[rsp+0x8]
    0x206391c: mov    rdi,r12
    0x206391f: call   1fa3bf0 <GameCore::AI::TradeItem::TradeItem()@plt>
    0x2063924: mov    DWORD PTR [rsp+0xc],ebx
    0x2063928: mov    DWORD PTR [rsp+0x10],r15d
    0x206392d: mov    DWORD PTR [rsp+0x14],r14d
    0x2063932: add    rbp,0x6120
    0x2063939: mov    rdi,rbp
    0x206393c: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2063941: mov    rdi,rax
    0x2063944: mov    rsi,r12
    0x2063947: call   1f2d660 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TradeItem const&)@plt>
    0x206394c: add    rsp,0x20
    0x2063950: pop    rbx
    0x2063951: pop    r12
    0x2063953: pop    r14
    0x2063955: pop    r15
    0x2063957: pop    rbp
    0x2063958: ret
    */
    throw "TODO: reconstruct 0x2063900";
}
// XP2 pending 0x2063960
GameCore::AI::CityDisposition c6::city_transfer::Diplomacy::DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const {
    /* XP2 assembly
    0x2063960: push   rbp
    0x2063961: push   r15
    0x2063963: push   r14
    0x2063965: push   r13
    0x2063967: push   r12
    0x2063969: push   rbx
    0x206396a: sub    rsp,0x28
    0x206396e: mov    r15,rsi
    0x2063971: mov    r14,rdi
    0x2063974: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x2063979: mov    rbx,rax
    0x206397c: mov    rdi,QWORD PTR [r14+0xa0]
    0x2063983: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063988: mov    rdi,rbx
    0x206398b: mov    rsi,r15
    0x206398e: mov    edx,eax
    0x2063990: call   1e3a160 <GameCore::Rules::Players::Instance::CanRaze(GameCore::City::Instance const*, GameCore::PlayerTypes)@plt>
    0x2063995: xor    r13d,r13d
    0x2063998: test   al,al
    0x206399a: je     2063a59
    0x20639a0: mov    rdi,QWORD PTR [r14+0xa0]
    0x20639a7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20639ac: mov    rdi,rax
    0x20639af: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x20639b4: cmp    eax,0x3
    0x20639b7: jb     2063a59
    0x20639bd: mov    rdi,QWORD PTR [r14+0xa0]
    0x20639c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20639c9: mov    ebx,eax
    0x20639cb: mov    rdi,r15
    0x20639ce: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20639d3: lea    rbp,[rsp+0x20]
    0x20639d8: mov    rdi,rbp
    0x20639db: mov    rsi,rax
    0x20639de: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20639e3: lea    r12,[rsp+0x18]
    0x20639e8: mov    ecx,0x1
    0x20639ed: mov    rdi,r12
    0x20639f0: mov    esi,ebx
    0x20639f2: mov    rdx,rbp
    0x20639f5: call   1f516a0 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(GameCore::PlayerTypes, GameCore::PlotCoord, bool)@plt>
    0x20639fa: lea    rbx,[rsp+0x10]
    0x20639ff: mov    esi,0xfffffff6
    0x2063a04: mov    rdi,rbx
    0x2063a07: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063a0c: mov    rdi,r12
    0x2063a0f: mov    rsi,rbx
    0x2063a12: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2063a17: mov    r13d,0x3
    0x2063a1d: test   al,al
    0x2063a1f: jne    2063a59
    0x2063a21: mov    rdi,r15
    0x2063a24: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2063a29: mov    rdi,rax
    0x2063a2c: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x2063a31: mov    r13d,0x0
    0x2063a37: test   al,al
    0x2063a39: jne    2063a59
    0x2063a3b: mov    rdi,r15
    0x2063a3e: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2063a43: mov    esi,0xffffffff
    0x2063a48: mov    rdi,rax
    0x2063a4b: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2063a50: xor    al,0x1
    0x2063a52: movzx  eax,al
    0x2063a55: lea    r13d,[rax+rax*2]
    0x2063a59: mov    rax,QWORD PTR [rip+0x1aab4d0]        # 3b0ef30 <GameCore::AI::INDEX_DIPLOACTION_LIBERATE_CITY-0xf1a94>
    0x2063a60: mov    esi,DWORD PTR [rax]
    0x2063a62: mov    rdi,r14
    0x2063a65: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x2063a6a: mov    ebp,eax
    0x2063a6c: cmp    ebp,0xffffffff
    0x2063a6f: je     2063a9d
    0x2063a71: mov    rdi,r15
    0x2063a74: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2063a79: mov    ebx,eax
    0x2063a7b: mov    rdi,r15
    0x2063a7e: call   1e33870 <GameCore::City::Instance::GetJustConqueredFrom() const@plt>
    0x2063a83: cmp    ebx,eax
    0x2063a85: jne    2063aa5
    0x2063a87: mov    rdi,r15
    0x2063a8a: call   1f13960 <GameCore::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x2063a8f: mov    ebx,eax
    0x2063a91: mov    rdi,r15
    0x2063a94: call   1e33870 <GameCore::City::Instance::GetJustConqueredFrom() const@plt>
    0x2063a99: cmp    ebx,eax
    0x2063a9b: jne    2063b03
    0x2063a9d: mov    ebx,r13d
    0x2063aa0: jmp    2063b36
    0x2063aa5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2063aaa: mov    rbx,rax
    0x2063aad: mov    rdi,r15
    0x2063ab0: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2063ab5: mov    rdi,rbx
    0x2063ab8: mov    esi,eax
    0x2063aba: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2063abf: mov    r12,rax
    0x2063ac2: mov    ebx,0x2
    0x2063ac7: cmp    ebp,0x1
    0x2063aca: je     2063b36
    0x2063acc: mov    rdi,r12
    0x2063acf: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2063ad4: test   al,al
    0x2063ad6: je     2063b36
    0x2063ad8: mov    rdi,QWORD PTR [r14+0xa0]
    0x2063adf: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2063ae4: mov    QWORD PTR [rsp+0x8],rax
    0x2063ae9: mov    rdi,r12
    0x2063aec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063af1: mov    rdi,QWORD PTR [rsp+0x8]
    0x2063af6: mov    esi,eax
    0x2063af8: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2063afd: test   al,al
    0x2063aff: je     2063a87
    0x2063b01: jmp    2063b36
    0x2063b03: mov    ebx,0x1
    0x2063b08: cmp    ebp,0x1
    0x2063b0b: je     2063b36
    0x2063b0d: mov    rdi,QWORD PTR [r14+0xa0]
    0x2063b14: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2063b19: mov    rbp,rax
    0x2063b1c: mov    rdi,r15
    0x2063b1f: call   1f13960 <GameCore::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x2063b24: mov    rdi,rbp
    0x2063b27: mov    esi,eax
    0x2063b29: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2063b2e: test   al,al
    0x2063b30: je     2063a9d
    0x2063b36: mov    eax,ebx
    0x2063b38: add    rsp,0x28
    0x2063b3c: pop    rbx
    0x2063b3d: pop    r12
    0x2063b3f: pop    r13
    0x2063b41: pop    r14
    0x2063b43: pop    r15
    0x2063b45: pop    rbp
    0x2063b46: ret
    */
    throw "TODO: reconstruct 0x2063960";
}
// XP2 pending 0x2063d50
GameCore::AI::DiplomaticActions c6::city_transfer::Diplomacy::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action) {
    /* XP2 assembly
    0x2063d50: mov    eax,0xffffffff
    0x2063d55: cmp    edi,0x236dda89
    0x2063d5b: jg     2063d82
    0x2063d5d: cmp    edi,0xf18dfd99
    0x2063d63: jg     2063da3
    0x2063d65: cmp    edi,0xb4f62da2
    0x2063d6b: je     2063dd5
    0x2063d6d: cmp    edi,0xd836ccfc
    0x2063d73: jne    2063df9
    0x2063d79: mov    rax,QWORD PTR [rip+0x1aa5e78]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2063d80: jmp    2063df7
    0x2063d82: cmp    edi,0x607fb414
    0x2063d88: jg     2063dbc
    0x2063d8a: cmp    edi,0x236dda8a
    0x2063d90: je     2063dde
    0x2063d92: cmp    edi,0x580f9d64
    0x2063d98: jne    2063df9
    0x2063d9a: mov    rax,QWORD PTR [rip+0x1aa881f]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2063da1: jmp    2063df7
    0x2063da3: cmp    edi,0xf18dfd9a
    0x2063da9: je     2063de7
    0x2063dab: cmp    edi,0x209afa81
    0x2063db1: jne    2063df9
    0x2063db3: mov    rax,QWORD PTR [rip+0x1aaaa96]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2063dba: jmp    2063df7
    0x2063dbc: cmp    edi,0x607fb415
    0x2063dc2: je     2063df0
    0x2063dc4: cmp    edi,0x6932036b
    0x2063dca: jne    2063df9
    0x2063dcc: mov    rax,QWORD PTR [rip+0x1abe0ed]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2063dd3: jmp    2063df7
    0x2063dd5: mov    rax,QWORD PTR [rip+0x1aa6cac]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x2063ddc: jmp    2063df7
    0x2063dde: mov    rax,QWORD PTR [rip+0x1aaf6db]        # 3b134c0 <GameCore::AI::INDEX_DIPLOACTION_JOINT_WAR-0xed4d4>
    0x2063de5: jmp    2063df7
    0x2063de7: mov    rax,QWORD PTR [rip+0x1ab8fa2]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x2063dee: jmp    2063df7
    0x2063df0: mov    rax,QWORD PTR [rip+0x1aaf771]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x2063df7: mov    eax,DWORD PTR [rax]
    0x2063df9: ret
    */
    throw "TODO: reconstruct 0x2063d50";
}
// XP2 pending 0x2065eb0
bool c6::city_transfer::Diplomacy::CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> > & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const {
    /* XP2 assembly
    0x2065eb0: push   rbp
    0x2065eb1: push   r15
    0x2065eb3: push   r14
    0x2065eb5: push   r13
    0x2065eb7: push   r12
    0x2065eb9: push   rbx
    0x2065eba: sub    rsp,0x198
    0x2065ec1: mov    r14d,r9d
    0x2065ec4: mov    r13,r8
    0x2065ec7: mov    rbx,rcx
    0x2065eca: mov    QWORD PTR [rsp+0xb8],rdx
    0x2065ed2: mov    rbp,rsi
    0x2065ed5: mov    r12,rdi
    0x2065ed8: lea    rdi,[rsp+0x130]
    0x2065ee0: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2065ee5: lea    rdi,[rsp+0xf8]
    0x2065eed: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2065ef2: mov    QWORD PTR [rsp+0x10],rbx
    0x2065ef7: mov    rdi,QWORD PTR [r12+0xa0]
    0x2065eff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2065f04: mov    r15d,eax
    0x2065f07: mov    rdi,rbp
    0x2065f0a: mov    esi,r15d
    0x2065f0d: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2065f12: mov    ebx,eax
    0x2065f14: mov    rdi,rbp
    0x2065f17: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2065f1c: cmp    r15d,eax
    0x2065f1f: je     2065f32
    0x2065f21: mov    rdi,rbp
    0x2065f24: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2065f29: cmp    r15d,eax
    0x2065f2c: jne    206607e
    0x2065f32: lea    rdi,[rsp+0xf0]
    0x2065f3a: xor    ecx,ecx
    0x2065f3c: mov    rsi,r12
    0x2065f3f: mov    rdx,rbp
    0x2065f42: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x2065f47: lea    rdi,[rsp+0x48]
    0x2065f4c: lea    rsi,[rsp+0xf0]
    0x2065f54: mov    rdx,r13
    0x2065f57: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2065f5c: lea    rdi,[rsp+0x50]
    0x2065f61: xor    esi,esi
    0x2065f63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065f68: mov    QWORD PTR [rsp+0x30],rbp
    0x2065f6d: mov    QWORD PTR [rsp+0x20],r12
    0x2065f72: mov    QWORD PTR [rsp+0x150],r13
    0x2065f7a: lea    rdi,[rsp+0xa0]
    0x2065f82: call   1e58000 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2065f87: mov    r13b,BYTE PTR [rsp+0x1d8]
    0x2065f8f: mov    ebp,DWORD PTR [rsp+0x1d0]
    0x2065f96: cmp    ebx,ebp
    0x2065f98: mov    DWORD PTR [rsp+0x7c],r15d
    0x2065f9d: mov    r12d,r14d
    0x2065fa0: mov    DWORD PTR [rsp+0x54],r12d
    0x2065fa5: je     20667e3
    0x2065fab: test   r13b,r13b
    0x2065fae: jne    20667e3
    0x2065fb4: lea    r8,[rsp+0xf8]
    0x2065fbc: mov    ecx,0xc4facbf2
    0x2065fc1: mov    rdi,QWORD PTR [rsp+0x30]
    0x2065fc6: mov    esi,ebx
    0x2065fc8: mov    edx,r15d
    0x2065fcb: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2065fd0: lea    rdi,[rsp+0xf8]
    0x2065fd8: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2065fdd: mov    esi,eax
    0x2065fdf: lea    rdi,[rsp+0xa0]
    0x2065fe7: call   1f072f0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2065fec: lea    rdi,[rsp+0xf8]
    0x2065ff4: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2065ff9: mov    esi,eax
    0x2065ffb: mov    rdi,QWORD PTR [rsp+0x10]
    0x2066000: call   1e45b50 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2066005: lea    rdi,[rsp+0x58]
    0x206600a: xor    esi,esi
    0x206600c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066011: lea    rdi,[rsp+0x48]
    0x2066016: lea    rsi,[rsp+0x58]
    0x206601b: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2066020: test   al,al
    0x2066022: je     20667e3
    0x2066028: mov    DWORD PTR [rsp+0x18],ebx
    0x206602c: lea    rdi,[rsp+0xf8]
    0x2066034: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2066039: test   eax,eax
    0x206603b: mov    r14,QWORD PTR [rsp+0x10]
    0x2066040: jle    20666b5
    0x2066046: mov    rax,QWORD PTR [rsp+0x20]
    0x206604b: lea    rcx,[rax+0x6108]
    0x2066052: mov    QWORD PTR [rsp+0x128],rcx
    0x206605a: lea    rax,[rax+0x6130]
    0x2066061: mov    QWORD PTR [rsp+0x120],rax
    0x2066069: lea    rbp,[rsp+0xf8]
    0x2066071: lea    r15,[rsp+0x58]
    0x2066076: xor    r12d,r12d
    0x2066079: jmp    2066520
    0x206607e: xor    ebx,ebx
    0x2066080: jmp    20675e1
    0x2066085: xor    esi,esi
    0x2066087: lea    rdi,[rsp+0x80]
    0x206608f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066094: mov    rax,QWORD PTR [rsp+0x28]
    0x2066099: mov    rdi,QWORD PTR [rax]
    0x206609c: mov    rax,QWORD PTR [rdi]
    0x206609f: call   QWORD PTR [rax+0x10]
    0x20660a2: cmp    eax,0xd384eeb6
    0x20660a7: jg     206624f
    0x20660ad: cmp    eax,0x89431d84
    0x20660b2: je     20662ce
    0x20660b8: cmp    eax,0x8bbf84cc
    0x20660bd: je     206631c
    0x20660c3: cmp    eax,0xc03f9783
    0x20660c8: jne    206643e
    0x20660ce: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20660d3: mov    rdi,rax
    0x20660d6: mov    esi,DWORD PTR [rsp+0x18]
    0x20660da: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20660df: mov    rdi,rax
    0x20660e2: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20660e7: mov    rbx,rax
    0x20660ea: mov    rax,QWORD PTR [rsp+0x28]
    0x20660ef: mov    rdi,QWORD PTR [rax]
    0x20660f2: mov    rax,QWORD PTR [rdi]
    0x20660f5: call   QWORD PTR [rax+0x58]
    0x20660f8: mov    rdi,rax
    0x20660fb: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066100: xor    edx,edx
    0x2066102: mov    ecx,0x1
    0x2066107: mov    rdi,rbx
    0x206610a: mov    esi,eax
    0x206610c: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2066111: cmp    eax,0x2
    0x2066114: jl     2066468
    0x206611a: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x206611f: mov    esi,0x14
    0x2066124: mov    rdi,rax
    0x2066127: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x206612c: mov    DWORD PTR [rsp+0x11c],eax
    0x2066133: mov    DWORD PTR [rsp+0x58],eax
    0x2066137: mov    rax,QWORD PTR [rsp+0x28]
    0x206613c: mov    rdi,QWORD PTR [rax]
    0x206613f: mov    rax,QWORD PTR [rdi]
    0x2066142: call   QWORD PTR [rax+0x58]
    0x2066145: mov    rdi,rax
    0x2066148: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x206614d: mov    r13d,eax
    0x2066150: mov    rbp,QWORD PTR [rsp+0x20]
    0x2066155: mov    rdi,QWORD PTR [rbp+0xa0]
    0x206615c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2066161: mov    rdi,rax
    0x2066164: mov    esi,r13d
    0x2066167: call   1f60be0 <GameCore::Player::Resources::GetResourceStockpileCap(GameCore::ResourceTypes) const@plt>
    0x206616c: mov    ebx,eax
    0x206616e: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2066175: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x206617a: xor    edx,edx
    0x206617c: mov    ecx,0x1
    0x2066181: mov    rdi,rax
    0x2066184: mov    esi,r13d
    0x2066187: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x206618c: mov    DWORD PTR [rsp+0x118],r13d
    0x2066194: sub    ebx,eax
    0x2066196: mov    eax,0x0
    0x206619b: cmovs  ebx,eax
    0x206619e: cmp    ebx,DWORD PTR [rsp+0x11c]
    0x20661a5: jl     20661ab
    0x20661a7: mov    ebx,DWORD PTR [rsp+0x58]
    0x20661ab: mov    DWORD PTR [rsp+0x58],ebx
    0x20661af: mov    rax,QWORD PTR [rsp+0x28]
    0x20661b4: mov    rbp,QWORD PTR [rax]
    0x20661b7: mov    rax,QWORD PTR [rbp+0x0]
    0x20661bb: mov    r13,QWORD PTR [rax+0x40]
    0x20661bf: mov    rdi,rbp
    0x20661c2: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x20661c7: mov    ecx,eax
    0x20661c9: mov    eax,0x1
    0x20661ce: test   ecx,ecx
    0x20661d0: jne    20661e5
    0x20661d2: mov    rax,QWORD PTR [rsp+0x28]
    0x20661d7: mov    rdi,QWORD PTR [rax]
    0x20661da: mov    rax,QWORD PTR [rdi]
    0x20661dd: call   QWORD PTR [rax+0x38]
    0x20661e0: cmp    ebx,eax
    0x20661e2: cmovle eax,ebx
    0x20661e5: mov    rdi,rbp
    0x20661e8: mov    esi,eax
    0x20661ea: call   r13
    0x20661ed: mov    edi,DWORD PTR [rsp+0x118]
    0x20661f4: call   1e2c590 <GameCore::Definition::Utility::IsResourceStrategic(GameCore::ResourceTypes)@plt>
    0x20661f9: test   al,al
    0x20661fb: lea    rbp,[rsp+0xf8]
    0x2066203: je     20664cb
    0x2066209: mov    rax,QWORD PTR [rsp+0x28]
    0x206620e: mov    rdx,QWORD PTR [rax]
    0x2066211: xor    ecx,ecx
    0x2066213: lea    rdi,[rsp+0x38]
    0x2066218: mov    rsi,QWORD PTR [rsp+0x20]
    0x206621d: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066222: lea    r13,[rsp+0x8]
    0x2066227: mov    esi,0x2ee
    0x206622c: mov    rdi,r13
    0x206622f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066234: mov    rdi,r13
    0x2066237: lea    rbx,[rsp+0x38]
    0x206623c: mov    rsi,rbx
    0x206623f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2066244: test   al,al
    0x2066246: cmovne rbx,r13
    0x206624a: jmp    2066458
    0x206624f: cmp    eax,0xd384eeb7
    0x2066254: je     2066468
    0x206625a: cmp    eax,0x5eb0df7
    0x206625f: je     2066468
    0x2066265: cmp    eax,0x7b595c2d
    0x206626a: jne    206643e
    0x2066270: mov    rax,QWORD PTR [rsp+0x28]
    0x2066275: mov    rdi,QWORD PTR [rax]
    0x2066278: mov    rax,QWORD PTR [rdi]
    0x206627b: call   QWORD PTR [rax+0x58]
    0x206627e: mov    rdi,rax
    0x2066281: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2066286: mov    ebx,eax
    0x2066288: mov    rax,QWORD PTR [rsp+0x20]
    0x206628d: mov    rdi,QWORD PTR [rax+0xa0]
    0x2066294: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2066299: xor    edx,edx
    0x206629b: xor    ecx,ecx
    0x206629d: mov    rdi,rax
    0x20662a0: mov    esi,ebx
    0x20662a2: call   1ed55f0 <GameCore::Player::Culture::HasSlotForGreatWork(GameCore::GreatWorkListIndex, GameCore::Player::CityID*, GameCore::BuildingTypes*) const@plt>
    0x20662a7: test   al,al
    0x20662a9: je     2066468
    0x20662af: mov    rax,QWORD PTR [rsp+0x28]
    0x20662b4: mov    rdx,QWORD PTR [rax]
    0x20662b7: xor    ecx,ecx
    0x20662b9: mov    rbx,r15
    0x20662bc: mov    rdi,rbx
    0x20662bf: mov    rsi,QWORD PTR [rsp+0x20]
    0x20662c4: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x20662c9: jmp    2066458
    0x20662ce: mov    rax,QWORD PTR [rsp+0x28]
    0x20662d3: mov    rbx,QWORD PTR [rax]
    0x20662d6: mov    rax,QWORD PTR [rbx]
    0x20662d9: mov    rbp,QWORD PTR [rax+0x40]
    0x20662dd: mov    rdi,rbx
    0x20662e0: call   QWORD PTR [rax+0x38]
    0x20662e3: cmp    eax,0x1f
    0x20662e6: mov    ecx,0x1e
    0x20662eb: cmovge eax,ecx
    0x20662ee: mov    rdi,rbx
    0x20662f1: mov    esi,eax
    0x20662f3: call   rbp
    0x20662f5: mov    rax,QWORD PTR [rsp+0x28]
    0x20662fa: mov    rdx,QWORD PTR [rax]
    0x20662fd: xor    ecx,ecx
    0x20662ff: mov    rbx,r15
    0x2066302: mov    rdi,rbx
    0x2066305: mov    rsi,QWORD PTR [rsp+0x20]
    0x206630a: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x206630f: lea    rbp,[rsp+0xf8]
    0x2066317: jmp    2066458
    0x206631c: mov    rbx,QWORD PTR [rsp+0x30]
    0x2066321: mov    rdi,rbx
    0x2066324: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066329: mov    rdi,rax
    0x206632c: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2066331: mov    r13,rax
    0x2066334: mov    rdi,rbx
    0x2066337: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x206633c: mov    rdi,rax
    0x206633f: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066344: mov    rcx,r13
    0x2066347: mov    rbx,rax
    0x206634a: mov    rax,QWORD PTR [rsp+0x28]
    0x206634f: mov    QWORD PTR [rsp+0x58],rax
    0x2066354: cmp    rcx,rbx
    0x2066357: je     2066379
    0x2066359: lea    rdi,[rsp+0x58]
    0x206635e: mov    r13,rcx
    0x2066361: mov    rsi,rcx
    0x2066364: call   2069db0 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_11::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x2066369: mov    rcx,r13
    0x206636c: test   al,al
    0x206636e: jne    2066379
    0x2066370: add    rcx,0x8
    0x2066374: cmp    rbx,rcx
    0x2066377: jne    2066359
    0x2066379: mov    rdi,QWORD PTR [rsp+0x30]
    0x206637e: mov    rbx,rcx
    0x2066381: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066386: mov    rdi,rax
    0x2066389: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x206638e: mov    r13,rbx
    0x2066391: cmp    rbx,rax
    0x2066394: jne    206640b
    0x2066396: mov    rax,QWORD PTR [rsp+0x28]
    0x206639b: mov    rdi,QWORD PTR [rax]
    0x206639e: mov    rax,QWORD PTR [rdi]
    0x20663a1: call   QWORD PTR [rax+0x80]
    0x20663a7: test   al,al
    0x20663a9: je     206640b
    0x20663ab: mov    rbx,QWORD PTR [rsp+0x30]
    0x20663b0: mov    rdi,rbx
    0x20663b3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x20663b8: mov    rdi,rax
    0x20663bb: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x20663c0: mov    r13,rax
    0x20663c3: mov    rdi,rbx
    0x20663c6: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x20663cb: mov    rdi,rax
    0x20663ce: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x20663d3: mov    rcx,r13
    0x20663d6: mov    rbx,rax
    0x20663d9: mov    rax,QWORD PTR [rsp+0x28]
    0x20663de: mov    QWORD PTR [rsp+0x58],rax
    0x20663e3: cmp    rcx,rbx
    0x20663e6: je     2066408
    0x20663e8: lea    rdi,[rsp+0x58]
    0x20663ed: mov    r13,rcx
    0x20663f0: mov    rsi,rcx
    0x20663f3: call   2069e30 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_12::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x20663f8: mov    rcx,r13
    0x20663fb: test   al,al
    0x20663fd: jne    2066408
    0x20663ff: add    rcx,0x8
    0x2066403: cmp    rbx,rcx
    0x2066406: jne    20663e8
    0x2066408: mov    r13,rcx
    0x206640b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2066410: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066415: mov    rdi,rax
    0x2066418: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x206641d: cmp    r13,rax
    0x2066420: jne    2066468
    0x2066422: mov    rax,QWORD PTR [rsp+0x28]
    0x2066427: mov    rdx,QWORD PTR [rax]
    0x206642a: xor    ecx,ecx
    0x206642c: mov    rbx,r15
    0x206642f: mov    rdi,rbx
    0x2066432: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066437: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x206643c: jmp    2066458
    0x206643e: mov    rax,QWORD PTR [rsp+0x28]
    0x2066443: mov    rdx,QWORD PTR [rax]
    0x2066446: xor    ecx,ecx
    0x2066448: mov    rbx,r15
    0x206644b: mov    rdi,rbx
    0x206644e: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066453: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066458: lea    rdi,[rsp+0x80]
    0x2066460: mov    rsi,rbx
    0x2066463: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2066468: mov    esi,0x19
    0x206646d: mov    rbx,r15
    0x2066470: mov    rdi,rbx
    0x2066473: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066478: lea    rdi,[rsp+0x80]
    0x2066480: mov    rsi,rbx
    0x2066483: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2066488: test   al,al
    0x206648a: je     20666a0
    0x2066490: lea    r13,[rsp+0x190]
    0x2066498: mov    rdi,r13
    0x206649b: lea    rsi,[rsp+0x80]
    0x20664a3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20664a8: mov    rdi,rbx
    0x20664ab: mov    esi,r12d
    0x20664ae: mov    rdx,r13
    0x20664b1: call   1e0c160 <GameCore::AI::DealItemEval::DealItemEval(int, FixedPointT<8u>)@plt>
    0x20664b6: lea    rdi,[rsp+0xa0]
    0x20664be: mov    rsi,rbx
    0x20664c1: call   1ec5060 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DealItemEval&&)@plt>
    0x20664c6: jmp    20666a0
    0x20664cb: mov    rax,QWORD PTR [rsp+0x28]
    0x20664d0: mov    rdx,QWORD PTR [rax]
    0x20664d3: xor    ecx,ecx
    0x20664d5: lea    rdi,[rsp+0x38]
    0x20664da: mov    rsi,QWORD PTR [rsp+0x20]
    0x20664df: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x20664e4: lea    r13,[rsp+0x8]
    0x20664e9: mov    esi,0xc8
    0x20664ee: mov    rdi,r13
    0x20664f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20664f6: mov    rdi,r13
    0x20664f9: lea    rbx,[rsp+0x38]
    0x20664fe: mov    rsi,rbx
    0x2066501: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2066506: test   al,al
    0x2066508: cmovne rbx,r13
    0x206650c: jmp    2066458
    0x2066511: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2066520: mov    rdi,rbp
    0x2066523: mov    esi,r12d
    0x2066526: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x206652b: mov    r13,rax
    0x206652e: cmp    QWORD PTR [r13+0x0],0x0
    0x2066533: je     20666a0
    0x2066539: mov    rbp,QWORD PTR [rsp+0x30]
    0x206653e: mov    rdi,rbp
    0x2066541: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066546: mov    rdi,rax
    0x2066549: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x206654e: mov    rbx,rax
    0x2066551: mov    rdi,rbp
    0x2066554: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066559: mov    rdi,rax
    0x206655c: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066561: mov    rbp,rax
    0x2066564: mov    QWORD PTR [rsp+0x28],r13
    0x2066569: mov    QWORD PTR [rsp+0x58],r13
    0x206656e: cmp    rbx,rbp
    0x2066571: je     2066598
    0x2066573: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2066580: mov    rdi,r15
    0x2066583: mov    rsi,rbx
    0x2066586: call   2069ca0 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_8::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x206658b: test   al,al
    0x206658d: jne    2066598
    0x206658f: add    rbx,0x8
    0x2066593: cmp    rbp,rbx
    0x2066596: jne    2066580
    0x2066598: mov    rdi,QWORD PTR [rsp+0x30]
    0x206659d: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x20665a2: mov    rdi,rax
    0x20665a5: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x20665aa: cmp    rbx,rax
    0x20665ad: lea    rbp,[rsp+0xf8]
    0x20665b5: mov    r13,QWORD PTR [rsp+0x28]
    0x20665ba: jne    20666a0
    0x20665c0: mov    rbp,QWORD PTR [rsp+0x128]
    0x20665c8: mov    rdi,rbp
    0x20665cb: call   1f89b60 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20665d0: mov    rbx,rax
    0x20665d3: mov    rdi,rbp
    0x20665d6: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20665db: mov    ecx,DWORD PTR [rsp+0x18]
    0x20665df: mov    DWORD PTR [rsp+0x58],ecx
    0x20665e3: mov    rbp,rax
    0x20665e6: mov    QWORD PTR [rsp+0x60],r13
    0x20665eb: cmp    rbx,rbp
    0x20665ee: je     2066608
    0x20665f0: mov    rdi,r15
    0x20665f3: mov    rsi,rbx
    0x20665f6: call   2069cf0 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_9::operator()(GameCore::AI::TradeItem const&) const>
    0x20665fb: test   al,al
    0x20665fd: jne    2066608
    0x20665ff: add    rbx,0x14
    0x2066603: cmp    rbp,rbx
    0x2066606: jne    20665f0
    0x2066608: mov    rdi,QWORD PTR [rsp+0x128]
    0x2066610: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2066615: cmp    rbx,rax
    0x2066618: lea    rbp,[rsp+0xf8]
    0x2066620: mov    r13,QWORD PTR [rsp+0x28]
    0x2066625: jne    20666a0
    0x2066627: mov    rbp,QWORD PTR [rsp+0x120]
    0x206662f: mov    rdi,rbp
    0x2066632: call   1f89b60 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2066637: mov    rbx,rax
    0x206663a: mov    rdi,rbp
    0x206663d: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2066642: mov    ecx,DWORD PTR [rsp+0x18]
    0x2066646: mov    DWORD PTR [rsp+0x58],ecx
    0x206664a: mov    rbp,rax
    0x206664d: mov    QWORD PTR [rsp+0x60],r13
    0x2066652: cmp    rbx,rbp
    0x2066655: je     2066678
    0x2066657: nop    WORD PTR [rax+rax*1+0x0]
    0x2066660: mov    rdi,r15
    0x2066663: mov    rsi,rbx
    0x2066666: call   2069d60 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_10::operator()(GameCore::AI::TradeItem const&) const>
    0x206666b: test   al,al
    0x206666d: jne    2066678
    0x206666f: add    rbx,0x14
    0x2066673: cmp    rbp,rbx
    0x2066676: jne    2066660
    0x2066678: mov    rdi,QWORD PTR [rsp+0x120]
    0x2066680: call   1e6f560 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2066685: cmp    rbx,rax
    0x2066688: lea    rbp,[rsp+0xf8]
    0x2066690: je     2066085
    0x2066696: cs nop WORD PTR [rax+rax*1+0x0]
    0x20666a0: add    r12d,0x1
    0x20666a4: mov    rdi,rbp
    0x20666a7: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x20666ac: cmp    r12d,eax
    0x20666af: jl     2066520
    0x20666b5: lea    rbx,[rsp+0xa0]
    0x20666bd: mov    rdi,rbx
    0x20666c0: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20666c5: mov    rbp,rax
    0x20666c8: mov    rdi,rbx
    0x20666cb: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20666d0: mov    rdi,rbp
    0x20666d3: mov    rsi,rax
    0x20666d6: call   20677f0 <GameCore::AI::DealItemEval* GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack<GameCore::AI::DealItemEval*, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_13, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_14>(GameCore::AI::DealItemEval*, GameCore::AI::DealItemEval*, unsigned int, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_13, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_14)>
    0x20666db: mov    r13,rax
    0x20666de: lea    rdi,[rsp+0xa0]
    0x20666e6: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20666eb: mov    rbx,rax
    0x20666ee: cmp    rbx,r13
    0x20666f1: je     20667a8
    0x20666f7: lea    r15,[rsp+0xf8]
    0x20666ff: nop
    0x2066700: mov    esi,DWORD PTR [rbx]
    0x2066702: mov    rdi,r15
    0x2066705: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x206670a: mov    r12,rax
    0x206670d: add    rbx,0x4
    0x2066711: lea    rdi,[rsp+0x50]
    0x2066716: mov    rsi,rbx
    0x2066719: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x206671e: mov    rdi,r14
    0x2066721: call   1fb3230 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2066726: mov    rdi,r14
    0x2066729: call   1e00d00 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x206672e: mov    ecx,DWORD PTR [rsp+0x18]
    0x2066732: mov    DWORD PTR [rax+0x4],ecx
    0x2066735: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206673a: mov    rdi,rax
    0x206673d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2066742: mov    ebp,eax
    0x2066744: mov    rdi,r14
    0x2066747: call   1e00d00 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x206674c: mov    DWORD PTR [rax],ebp
    0x206674e: mov    rdi,QWORD PTR [r12]
    0x2066752: mov    rax,QWORD PTR [rdi]
    0x2066755: call   QWORD PTR [rax+0x10]
    0x2066758: mov    ebp,eax
    0x206675a: mov    rdi,r14
    0x206675d: call   1e00d00 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2066762: mov    DWORD PTR [rax+0x8],ebp
    0x2066765: mov    rdi,QWORD PTR [r12]
    0x2066769: mov    rax,QWORD PTR [rdi]
    0x206676c: call   QWORD PTR [rax+0x18]
    0x206676f: mov    ebp,eax
    0x2066771: mov    rdi,r14
    0x2066774: call   1e00d00 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2066779: mov    DWORD PTR [rax+0xc],ebp
    0x206677c: mov    rdi,QWORD PTR [r12]
    0x2066780: mov    rax,QWORD PTR [rdi]
    0x2066783: call   QWORD PTR [rax+0x58]
    0x2066786: mov    rdi,rax
    0x2066789: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x206678e: mov    ebp,eax
    0x2066790: mov    rdi,r14
    0x2066793: call   1e00d00 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2066798: mov    DWORD PTR [rax+0x10],ebp
    0x206679b: add    rbx,0x8
    0x206679f: cmp    rbx,r13
    0x20667a2: jne    2066700
    0x20667a8: lea    rbx,[rsp+0xa0]
    0x20667b0: mov    rdi,rbx
    0x20667b3: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20667b8: mov    rdi,rbx
    0x20667bb: mov    rsi,r13
    0x20667be: mov    rdx,rax
    0x20667c1: call   1fa99f0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::DealItemEval*, GameCore::AI::DealItemEval*)@plt>
    0x20667c6: mov    r12d,DWORD PTR [rsp+0x54]
    0x20667cb: mov    ebx,DWORD PTR [rsp+0x18]
    0x20667cf: mov    r15d,DWORD PTR [rsp+0x7c]
    0x20667d4: mov    r13b,BYTE PTR [rsp+0x1d8]
    0x20667dc: mov    ebp,DWORD PTR [rsp+0x1d0]
    0x20667e3: lea    rdi,[rsp+0x80]
    0x20667eb: call   1e58000 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20667f0: lea    rdi,[rsp+0x38]
    0x20667f5: xor    esi,esi
    0x20667f7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20667fc: cmp    r15d,ebp
    0x20667ff: je     206710b
    0x2066805: test   r13b,r13b
    0x2066808: jne    206710b
    0x206680e: lea    r8,[rsp+0x130]
    0x2066816: mov    ecx,0xc4facbf2
    0x206681b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2066820: mov    esi,r15d
    0x2066823: mov    edx,ebx
    0x2066825: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x206682a: lea    rdi,[rsp+0x130]
    0x2066832: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2066837: mov    esi,eax
    0x2066839: lea    rdi,[rsp+0x80]
    0x2066841: call   1f072f0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2066846: lea    rdi,[rsp+0xe8]
    0x206684e: lea    rsi,[rsp+0x48]
    0x2066853: lea    rdx,[rsp+0x50]
    0x2066858: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x206685d: lea    rdi,[rsp+0x58]
    0x2066862: xor    esi,esi
    0x2066864: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066869: lea    rdi,[rsp+0xe8]
    0x2066871: lea    rsi,[rsp+0x58]
    0x2066876: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x206687b: test   al,al
    0x206687d: je     206710b
    0x2066883: mov    DWORD PTR [rsp+0x18],ebx
    0x2066887: lea    rdi,[rsp+0x130]
    0x206688f: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2066894: test   eax,eax
    0x2066896: lea    r14,[rsp+0x58]
    0x206689b: jle    2066fe3
    0x20668a1: lea    r12,[rsp+0x130]
    0x20668a9: xor    ebp,ebp
    0x20668ab: jmp    2066eb0
    0x20668b0: xor    esi,esi
    0x20668b2: lea    rdi,[rsp+0x8]
    0x20668b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20668bc: mov    rdi,QWORD PTR [rbx]
    0x20668bf: mov    rax,QWORD PTR [rdi]
    0x20668c2: call   QWORD PTR [rax+0x10]
    0x20668c5: cmp    eax,0xd384eeb6
    0x20668ca: jg     206693c
    0x20668cc: cmp    eax,0x89431d84
    0x20668d1: je     20669ce
    0x20668d7: cmp    eax,0x8bbf84cc
    0x20668dc: je     2066a2e
    0x20668e2: cmp    eax,0xc03f9783
    0x20668e7: jne    2066b26
    0x20668ed: mov    rdi,QWORD PTR [rbx]
    0x20668f0: mov    rax,QWORD PTR [rdi]
    0x20668f3: call   QWORD PTR [rax+0x58]
    0x20668f6: mov    rdi,rax
    0x20668f9: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x20668fe: mov    edi,eax
    0x2066900: call   1f419c0 <GameCore::Definition::Utility::IsResourceBonus(GameCore::ResourceTypes)@plt>
    0x2066905: test   al,al
    0x2066907: je     2066bae
    0x206690d: mov    rax,QWORD PTR [rsp+0x10]
    0x2066912: mov    rdx,QWORD PTR [rax]
    0x2066915: xor    ecx,ecx
    0x2066917: lea    rbx,[rsp+0x168]
    0x206691f: mov    rdi,rbx
    0x2066922: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066927: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x206692c: mov    rdi,r14
    0x206692f: mov    rsi,rbx
    0x2066932: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066937: jmp    2066b4b
    0x206693c: cmp    eax,0xd384eeb7
    0x2066941: je     2066af8
    0x2066947: cmp    eax,0x5eb0df7
    0x206694c: je     2066b58
    0x2066952: cmp    eax,0x7b595c2d
    0x2066957: jne    2066b26
    0x206695d: mov    rdi,QWORD PTR [rbx]
    0x2066960: mov    rax,QWORD PTR [rdi]
    0x2066963: call   QWORD PTR [rax+0x58]
    0x2066966: mov    rdi,rax
    0x2066969: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x206696e: mov    ebx,eax
    0x2066970: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2066975: mov    rdi,rax
    0x2066978: mov    esi,DWORD PTR [rsp+0x18]
    0x206697c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2066981: mov    rdi,rax
    0x2066984: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2066989: xor    edx,edx
    0x206698b: xor    ecx,ecx
    0x206698d: mov    rdi,rax
    0x2066990: mov    esi,ebx
    0x2066992: call   1ed55f0 <GameCore::Player::Culture::HasSlotForGreatWork(GameCore::GreatWorkListIndex, GameCore::Player::CityID*, GameCore::BuildingTypes*) const@plt>
    0x2066997: test   al,al
    0x2066999: mov    rax,QWORD PTR [rsp+0x10]
    0x206699e: je     2066b58
    0x20669a4: mov    rdx,QWORD PTR [rax]
    0x20669a7: xor    ecx,ecx
    0x20669a9: lea    rbx,[rsp+0x178]
    0x20669b1: mov    rdi,rbx
    0x20669b4: mov    rsi,QWORD PTR [rsp+0x20]
    0x20669b9: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x20669be: mov    rdi,r14
    0x20669c1: mov    rsi,rbx
    0x20669c4: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x20669c9: jmp    2066b4b
    0x20669ce: mov    rdi,QWORD PTR [rbx]
    0x20669d1: mov    rax,QWORD PTR [rdi]
    0x20669d4: call   QWORD PTR [rax+0x38]
    0x20669d7: cmp    eax,0xa
    0x20669da: jl     2066b58
    0x20669e0: mov    rbx,QWORD PTR [rbx]
    0x20669e3: mov    rax,QWORD PTR [rbx]
    0x20669e6: mov    rbp,QWORD PTR [rax+0x40]
    0x20669ea: mov    rdi,rbx
    0x20669ed: call   QWORD PTR [rax+0x38]
    0x20669f0: cmp    eax,0x1a
    0x20669f3: mov    ecx,0x19
    0x20669f8: cmovge eax,ecx
    0x20669fb: mov    rdi,rbx
    0x20669fe: mov    esi,eax
    0x2066a00: call   rbp
    0x2066a02: mov    rax,QWORD PTR [rsp+0x10]
    0x2066a07: mov    rdx,QWORD PTR [rax]
    0x2066a0a: xor    ecx,ecx
    0x2066a0c: mov    rdi,r14
    0x2066a0f: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066a14: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066a19: lea    rdi,[rsp+0x8]
    0x2066a1e: mov    rsi,r14
    0x2066a21: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2066a26: mov    ebp,r13d
    0x2066a29: jmp    2066b58
    0x2066a2e: mov    r15,rbx
    0x2066a31: mov    r13,QWORD PTR [rsp+0x30]
    0x2066a36: mov    rdi,r13
    0x2066a39: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066a3e: mov    rdi,rax
    0x2066a41: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2066a46: mov    rbx,rax
    0x2066a49: mov    rdi,r13
    0x2066a4c: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066a51: mov    rdi,rax
    0x2066a54: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066a59: mov    r13,rax
    0x2066a5c: mov    QWORD PTR [rsp+0x58],r15
    0x2066a61: cmp    rbx,r13
    0x2066a64: je     2066a7e
    0x2066a66: mov    rdi,r14
    0x2066a69: mov    rsi,rbx
    0x2066a6c: call   206aaf0 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_17::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x2066a71: test   al,al
    0x2066a73: jne    2066a7e
    0x2066a75: add    rbx,0x8
    0x2066a79: cmp    r13,rbx
    0x2066a7c: jne    2066a66
    0x2066a7e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2066a83: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066a88: mov    rdi,rax
    0x2066a8b: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066a90: cmp    rbx,rax
    0x2066a93: je     2066dcd
    0x2066a99: mov    r15,QWORD PTR [rsp+0x10]
    0x2066a9e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2066aa3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066aa8: mov    rdi,rax
    0x2066aab: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066ab0: cmp    rbx,rax
    0x2066ab3: jne    2066b58
    0x2066ab9: mov    rdi,QWORD PTR [r15]
    0x2066abc: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2066ac1: mov    edi,eax
    0x2066ac3: call   1ec0d60 <GameCore::AI::Diplomatic::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes)@plt>
    0x2066ac8: cmp    eax,0xffffffff
    0x2066acb: je     2066b58
    0x2066ad1: mov    rdx,QWORD PTR [r15]
    0x2066ad4: xor    ecx,ecx
    0x2066ad6: lea    rbx,[rsp+0x188]
    0x2066ade: mov    rdi,rbx
    0x2066ae1: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066ae6: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066aeb: mov    rdi,r14
    0x2066aee: mov    rsi,rbx
    0x2066af1: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066af6: jmp    2066b4b
    0x2066af8: cmp    BYTE PTR [rsp+0x54],0x0
    0x2066afd: je     2066b58
    0x2066aff: mov    rdx,QWORD PTR [rbx]
    0x2066b02: xor    ecx,ecx
    0x2066b04: lea    rbx,[rsp+0x180]
    0x2066b0c: mov    rdi,rbx
    0x2066b0f: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066b14: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066b19: mov    rdi,r14
    0x2066b1c: mov    rsi,rbx
    0x2066b1f: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066b24: jmp    2066b4b
    0x2066b26: mov    rdx,QWORD PTR [rbx]
    0x2066b29: xor    ecx,ecx
    0x2066b2b: lea    rbx,[rsp+0x160]
    0x2066b33: mov    rdi,rbx
    0x2066b36: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066b3b: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066b40: mov    rdi,r14
    0x2066b43: mov    rsi,rbx
    0x2066b46: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066b4b: lea    rdi,[rsp+0x8]
    0x2066b50: mov    rsi,r14
    0x2066b53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2066b58: xor    esi,esi
    0x2066b5a: mov    rdi,r14
    0x2066b5d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066b62: lea    rdi,[rsp+0x8]
    0x2066b67: mov    rsi,r14
    0x2066b6a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2066b6f: test   al,al
    0x2066b71: je     2066fd0
    0x2066b77: lea    rbx,[rsp+0x158]
    0x2066b7f: mov    rdi,rbx
    0x2066b82: lea    rsi,[rsp+0x8]
    0x2066b87: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2066b8c: mov    rdi,r14
    0x2066b8f: mov    esi,ebp
    0x2066b91: mov    rdx,rbx
    0x2066b94: call   1e0c160 <GameCore::AI::DealItemEval::DealItemEval(int, FixedPointT<8u>)@plt>
    0x2066b99: lea    rdi,[rsp+0x80]
    0x2066ba1: mov    rsi,r14
    0x2066ba4: call   1ec5060 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DealItemEval&&)@plt>
    0x2066ba9: jmp    2066fd0
    0x2066bae: mov    rax,QWORD PTR [rsp+0x10]
    0x2066bb3: mov    rdi,QWORD PTR [rax]
    0x2066bb6: mov    rax,QWORD PTR [rdi]
    0x2066bb9: call   QWORD PTR [rax+0x58]
    0x2066bbc: mov    rdi,rax
    0x2066bbf: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066bc4: mov    edi,eax
    0x2066bc6: call   1e0df30 <GameCore::Definition::Utility::IsResourceLuxury(GameCore::ResourceTypes)@plt>
    0x2066bcb: test   al,al
    0x2066bcd: je     2066c18
    0x2066bcf: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2066bd4: mov    rdi,rax
    0x2066bd7: mov    esi,DWORD PTR [rsp+0x18]
    0x2066bdb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2066be0: mov    rdi,rax
    0x2066be3: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2066be8: mov    rbx,rax
    0x2066beb: mov    rax,QWORD PTR [rsp+0x10]
    0x2066bf0: mov    rdi,QWORD PTR [rax]
    0x2066bf3: mov    rax,QWORD PTR [rdi]
    0x2066bf6: call   QWORD PTR [rax+0x58]
    0x2066bf9: mov    rdi,rax
    0x2066bfc: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066c01: mov    edx,0x1
    0x2066c06: mov    rdi,rbx
    0x2066c09: mov    esi,eax
    0x2066c0b: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x2066c10: test   eax,eax
    0x2066c12: je     2066e40
    0x2066c18: mov    rax,QWORD PTR [rsp+0x10]
    0x2066c1d: mov    rdi,QWORD PTR [rax]
    0x2066c20: mov    rax,QWORD PTR [rdi]
    0x2066c23: call   QWORD PTR [rax+0x58]
    0x2066c26: mov    rdi,rax
    0x2066c29: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066c2e: mov    edi,eax
    0x2066c30: call   1e2c590 <GameCore::Definition::Utility::IsResourceStrategic(GameCore::ResourceTypes)@plt>
    0x2066c35: test   al,al
    0x2066c37: je     2066b58
    0x2066c3d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2066c42: mov    rdi,rax
    0x2066c45: mov    esi,DWORD PTR [rsp+0x18]
    0x2066c49: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2066c4e: mov    rdi,rax
    0x2066c51: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2066c56: mov    rbx,rax
    0x2066c59: mov    rax,QWORD PTR [rsp+0x10]
    0x2066c5e: mov    rdi,QWORD PTR [rax]
    0x2066c61: mov    rax,QWORD PTR [rdi]
    0x2066c64: call   QWORD PTR [rax+0x58]
    0x2066c67: mov    rdi,rax
    0x2066c6a: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066c6f: xor    edx,edx
    0x2066c71: mov    ecx,0x1
    0x2066c76: mov    rdi,rbx
    0x2066c79: mov    esi,eax
    0x2066c7b: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2066c80: cmp    eax,0x1
    0x2066c83: mov    rbx,QWORD PTR [rsp+0x10]
    0x2066c88: jg     2066b58
    0x2066c8e: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2066c93: mov    esi,0x14
    0x2066c98: mov    rdi,rax
    0x2066c9b: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2066ca0: mov    r15d,eax
    0x2066ca3: mov    DWORD PTR [rsp+0x58],r15d
    0x2066ca8: mov    rdi,QWORD PTR [rbx]
    0x2066cab: mov    rax,QWORD PTR [rdi]
    0x2066cae: call   QWORD PTR [rax+0x58]
    0x2066cb1: mov    rdi,rax
    0x2066cb4: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2066cb9: mov    r12d,eax
    0x2066cbc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2066cc1: mov    rdi,rax
    0x2066cc4: mov    esi,DWORD PTR [rsp+0x18]
    0x2066cc8: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2066ccd: mov    rbp,rax
    0x2066cd0: mov    rdi,rbp
    0x2066cd3: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2066cd8: mov    rdi,rax
    0x2066cdb: mov    esi,r12d
    0x2066cde: call   1f60be0 <GameCore::Player::Resources::GetResourceStockpileCap(GameCore::ResourceTypes) const@plt>
    0x2066ce3: mov    ebx,eax
    0x2066ce5: mov    rdi,rbp
    0x2066ce8: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2066ced: xor    edx,edx
    0x2066cef: mov    ecx,0x1
    0x2066cf4: mov    rdi,rax
    0x2066cf7: mov    esi,r12d
    0x2066cfa: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2066cff: sub    ebx,eax
    0x2066d01: mov    eax,0x0
    0x2066d06: cmovs  ebx,eax
    0x2066d09: cmp    ebx,r15d
    0x2066d0c: jl     2066d12
    0x2066d0e: mov    ebx,DWORD PTR [rsp+0x58]
    0x2066d12: mov    DWORD PTR [rsp+0x58],ebx
    0x2066d16: mov    rax,QWORD PTR [rsp+0x10]
    0x2066d1b: mov    rbp,QWORD PTR [rax]
    0x2066d1e: mov    rax,QWORD PTR [rbp+0x0]
    0x2066d22: mov    r12,QWORD PTR [rax+0x40]
    0x2066d26: mov    rdi,rbp
    0x2066d29: call   QWORD PTR [rax+0x38]
    0x2066d2c: cmp    ebx,eax
    0x2066d2e: cmovle eax,ebx
    0x2066d31: mov    rdi,rbp
    0x2066d34: mov    esi,eax
    0x2066d36: call   r12
    0x2066d39: mov    rax,QWORD PTR [rsp+0x10]
    0x2066d3e: mov    rdx,QWORD PTR [rax]
    0x2066d41: xor    ecx,ecx
    0x2066d43: lea    rbx,[rsp+0x40]
    0x2066d48: mov    rdi,rbx
    0x2066d4b: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066d50: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066d55: mov    rdi,rbx
    0x2066d58: mov    rsi,QWORD PTR [rip+0x1aa5629]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2066d5f: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2066d64: test   al,al
    0x2066d66: lea    r12,[rsp+0x130]
    0x2066d6e: je     2066a26
    0x2066d74: lea    rdi,[rsp+0x78]
    0x2066d79: lea    rsi,[rsp+0x40]
    0x2066d7e: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066d83: mov    esi,0x5
    0x2066d88: lea    rbp,[rsp+0x98]
    0x2066d90: mov    rdi,rbp
    0x2066d93: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066d98: lea    rbx,[rsp+0x78]
    0x2066d9d: mov    rdi,rbx
    0x2066da0: mov    rsi,rbp
    0x2066da3: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2066da8: test   al,al
    0x2066daa: cmovne rbx,rbp
    0x2066dae: lea    rdi,[rsp+0x8]
    0x2066db3: mov    rsi,rbx
    0x2066db6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2066dbb: lea    r14,[rsp+0x58]
    0x2066dc0: lea    r12,[rsp+0x130]
    0x2066dc8: jmp    2066a26
    0x2066dcd: mov    r15,QWORD PTR [rsp+0x10]
    0x2066dd2: mov    rdi,QWORD PTR [r15]
    0x2066dd5: mov    rax,QWORD PTR [rdi]
    0x2066dd8: call   QWORD PTR [rax+0x80]
    0x2066dde: test   al,al
    0x2066de0: je     2066a9e
    0x2066de6: mov    r13,QWORD PTR [rsp+0x30]
    0x2066deb: mov    rdi,r13
    0x2066dee: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066df3: mov    rdi,rax
    0x2066df6: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2066dfb: mov    rbx,rax
    0x2066dfe: mov    rdi,r13
    0x2066e01: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066e06: mov    rdi,rax
    0x2066e09: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066e0e: mov    r13,rax
    0x2066e11: mov    QWORD PTR [rsp+0x58],r15
    0x2066e16: cmp    rbx,r13
    0x2066e19: je     2066a99
    0x2066e1f: mov    rdi,r14
    0x2066e22: mov    rsi,rbx
    0x2066e25: call   206ab50 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_18::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x2066e2a: test   al,al
    0x2066e2c: jne    2066a99
    0x2066e32: add    rbx,0x8
    0x2066e36: cmp    r13,rbx
    0x2066e39: jne    2066e1f
    0x2066e3b: jmp    2066a99
    0x2066e40: mov    rax,QWORD PTR [rsp+0x10]
    0x2066e45: mov    rdi,QWORD PTR [rax]
    0x2066e48: mov    rax,QWORD PTR [rdi]
    0x2066e4b: mov    esi,0x1
    0x2066e50: call   QWORD PTR [rax+0x40]
    0x2066e53: mov    rax,QWORD PTR [rsp+0x10]
    0x2066e58: mov    rdx,QWORD PTR [rax]
    0x2066e5b: xor    ecx,ecx
    0x2066e5d: lea    rbx,[rsp+0x170]
    0x2066e65: mov    rdi,rbx
    0x2066e68: mov    rsi,QWORD PTR [rsp+0x20]
    0x2066e6d: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2066e72: mov    rdi,r14
    0x2066e75: mov    rsi,rbx
    0x2066e78: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2066e7d: mov    esi,0x64
    0x2066e82: lea    rbx,[rsp+0x40]
    0x2066e87: mov    rdi,rbx
    0x2066e8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2066e8f: mov    rdi,r14
    0x2066e92: mov    rsi,rbx
    0x2066e95: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2066e9a: test   al,al
    0x2066e9c: mov    rsi,r14
    0x2066e9f: cmovne rsi,rbx
    0x2066ea3: lea    rdi,[rsp+0x8]
    0x2066ea8: jmp    2066b53
    0x2066ead: nop    DWORD PTR [rax]
    0x2066eb0: mov    rdi,r12
    0x2066eb3: mov    esi,ebp
    0x2066eb5: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x2066eba: mov    r15,rax
    0x2066ebd: cmp    QWORD PTR [r15],0x0
    0x2066ec1: je     2066fd0
    0x2066ec7: mov    r13d,ebp
    0x2066eca: mov    rbp,QWORD PTR [rsp+0x30]
    0x2066ecf: mov    rdi,rbp
    0x2066ed2: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066ed7: mov    rdi,rax
    0x2066eda: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2066edf: mov    rbx,rax
    0x2066ee2: mov    rdi,rbp
    0x2066ee5: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066eea: mov    rdi,rax
    0x2066eed: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066ef2: mov    r12,rax
    0x2066ef5: mov    QWORD PTR [rsp+0x10],r15
    0x2066efa: mov    QWORD PTR [rsp+0x58],r15
    0x2066eff: mov    ebp,r13d
    0x2066f02: cmp    rbx,r12
    0x2066f05: je     2066f28
    0x2066f07: nop    WORD PTR [rax+rax*1+0x0]
    0x2066f10: mov    rdi,r14
    0x2066f13: mov    rsi,rbx
    0x2066f16: call   206aa40 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_15::operator()(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> > const&) const>
    0x2066f1b: test   al,al
    0x2066f1d: jne    2066f28
    0x2066f1f: add    rbx,0x8
    0x2066f23: cmp    r12,rbx
    0x2066f26: jne    2066f10
    0x2066f28: mov    rdi,QWORD PTR [rsp+0x30]
    0x2066f2d: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2066f32: mov    rdi,rax
    0x2066f35: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2066f3a: cmp    rbx,rax
    0x2066f3d: lea    r12,[rsp+0x130]
    0x2066f45: mov    r15,QWORD PTR [rsp+0x10]
    0x2066f4a: jne    2066fd0
    0x2066f50: lea    rbp,[rsp+0xa0]
    0x2066f58: mov    rdi,rbp
    0x2066f5b: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2066f60: mov    rbx,rax
    0x2066f63: mov    rdi,rbp
    0x2066f66: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2066f6b: mov    QWORD PTR [rsp+0x58],r15
    0x2066f70: mov    rbp,rax
    0x2066f73: lea    rax,[rsp+0xf8]
    0x2066f7b: mov    QWORD PTR [rsp+0x60],rax
    0x2066f80: cmp    rbx,rbp
    0x2066f83: je     2066fa8
    0x2066f85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2066f90: mov    rdi,r14
    0x2066f93: mov    rsi,rbx
    0x2066f96: call   206aa90 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_16::operator()(GameCore::AI::DealItemEval const&) const>
    0x2066f9b: test   al,al
    0x2066f9d: jne    2066fa8
    0x2066f9f: add    rbx,0xc
    0x2066fa3: cmp    rbp,rbx
    0x2066fa6: jne    2066f90
    0x2066fa8: lea    rdi,[rsp+0xa0]
    0x2066fb0: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2066fb5: cmp    rbx,rax
    0x2066fb8: mov    ebp,r13d
    0x2066fbb: mov    rbx,QWORD PTR [rsp+0x10]
    0x2066fc0: je     20668b0
    0x2066fc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2066fd0: add    ebp,0x1
    0x2066fd3: mov    rdi,r12
    0x2066fd6: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2066fdb: cmp    ebp,eax
    0x2066fdd: jl     2066eb0
    0x2066fe3: lea    rdi,[rsp+0x58]
    0x2066fe8: lea    rsi,[rsp+0x48]
    0x2066fed: lea    rdx,[rsp+0x50]
    0x2066ff2: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2066ff7: lea    rdi,[rsp+0x58]
    0x2066ffc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2067001: mov    r14d,eax
    0x2067004: mov    rax,QWORD PTR [rsp+0x20]
    0x2067009: mov    rdi,QWORD PTR [rax+0xa0]
    0x2067010: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2067015: lea    rdi,[rsp+0x8]
    0x206701a: mov    rsi,rax
    0x206701d: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2067022: lea    rdi,[rsp+0x8]
    0x2067027: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206702c: mov    ebp,eax
    0x206702e: lea    rbx,[rsp+0x80]
    0x2067036: mov    rdi,rbx
    0x2067039: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x206703e: mov    r13,rax
    0x2067041: mov    rdi,rbx
    0x2067044: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2067049: mov    r12,rax
    0x206704c: lea    rdi,[rsp+0xe0]
    0x2067054: lea    rsi,[rsp+0x58]
    0x2067059: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206705e: sar    ebp,1
    0x2067060: cmp    ebp,0x65
    0x2067063: mov    edx,0x64
    0x2067068: cmovl  edx,ebp
    0x206706b: add    edx,r14d
    0x206706e: lea    rcx,[rsp+0xe0]
    0x2067076: mov    rdi,r13
    0x2067079: mov    rsi,r12
    0x206707c: call   2067b30 <GameCore::AI::DealItemEval* GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack<GameCore::AI::DealItemEval*, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_19, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_20>(GameCore::AI::DealItemEval*, GameCore::AI::DealItemEval*, unsigned int, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_19, GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const::$_20)>
    0x2067081: mov    rbx,rax
    0x2067084: lea    rdi,[rsp+0x80]
    0x206708c: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2067091: mov    rbp,rax
    0x2067094: cmp    rbp,rbx
    0x2067097: je     20670d0
    0x2067099: lea    r12,[rsp+0x130]
    0x20670a1: lea    r13,[rsp+0x38]
    0x20670a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20670b0: mov    esi,DWORD PTR [rbp+0x0]
    0x20670b3: mov    rdi,r12
    0x20670b6: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x20670bb: lea    rsi,[rbp+0x4]
    0x20670bf: mov    rdi,r13
    0x20670c2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20670c7: add    rbp,0xc
    0x20670cb: cmp    rbp,rbx
    0x20670ce: jne    20670b0
    0x20670d0: lea    rbp,[rsp+0x80]
    0x20670d8: mov    rdi,rbp
    0x20670db: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20670e0: mov    rdi,rbp
    0x20670e3: mov    rsi,rbx
    0x20670e6: mov    rdx,rax
    0x20670e9: call   1fa99f0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::DealItemEval*, GameCore::AI::DealItemEval*)@plt>
    0x20670ee: mov    r12d,DWORD PTR [rsp+0x54]
    0x20670f3: mov    ebx,DWORD PTR [rsp+0x18]
    0x20670f7: mov    r15d,DWORD PTR [rsp+0x7c]
    0x20670fc: mov    r13b,BYTE PTR [rsp+0x1d8]
    0x2067104: mov    ebp,DWORD PTR [rsp+0x1d0]
    0x206710b: lea    rdi,[rsp+0xd8]
    0x2067113: lea    rsi,[rsp+0x48]
    0x2067118: lea    rdx,[rsp+0x50]
    0x206711d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2067122: lea    rdi,[rsp+0x8]
    0x2067127: lea    rsi,[rsp+0xd8]
    0x206712f: lea    rdx,[rsp+0x38]
    0x2067134: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2067139: lea    rdi,[rsp+0x40]
    0x206713e: lea    rsi,[rsp+0x8]
    0x2067143: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2067148: lea    rdi,[rsp+0x58]
    0x206714d: xor    esi,esi
    0x206714f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2067154: lea    rdi,[rsp+0x8]
    0x2067159: lea    rsi,[rsp+0x58]
    0x206715e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2067163: cmp    r15d,ebp
    0x2067166: jne    20671a1
    0x2067168: test   al,al
    0x206716a: je     20671a1
    0x206716c: mov    ecx,0xc4facbf2
    0x2067171: mov    r8d,0xffffffff
    0x2067177: mov    rdi,QWORD PTR [rsp+0x30]
    0x206717c: mov    esi,ebx
    0x206717e: mov    edx,r15d
    0x2067181: call   1e98d40 <GameCore::Diplomacy::Deal::Instance::GetItemCount(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int) const@plt>
    0x2067186: test   eax,eax
    0x2067188: jne    20671e5
    0x206718a: mov    bpl,0x1
    0x206718d: lea    rdi,[rsp+0x40]
    0x2067192: movss  xmm0,DWORD PTR [rip+0xd9c742]        # 2e038dc <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x4c>
    0x206719a: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x206719f: jmp    2067200
    0x20671a1: lea    rdi,[rsp+0x58]
    0x20671a6: xor    esi,esi
    0x20671a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20671ad: lea    rdi,[rsp+0x8]
    0x20671b2: lea    rsi,[rsp+0x58]
    0x20671b7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20671bc: cmp    ebx,ebp
    0x20671be: jne    20671e9
    0x20671c0: test   al,al
    0x20671c2: je     20671e9
    0x20671c4: mov    ecx,0xc4facbf2
    0x20671c9: mov    r8d,0xffffffff
    0x20671cf: mov    rdi,QWORD PTR [rsp+0x30]
    0x20671d4: mov    esi,r15d
    0x20671d7: mov    edx,ebx
    0x20671d9: call   1e98d40 <GameCore::Diplomacy::Deal::Instance::GetItemCount(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int) const@plt>
    0x20671de: mov    bpl,0x1
    0x20671e1: test   eax,eax
    0x20671e3: je     20671ee
    0x20671e5: xor    ebp,ebp
    0x20671e7: jmp    2067200
    0x20671e9: mov    bpl,0x1
    0x20671ec: jmp    2067200
    0x20671ee: lea    rdi,[rsp+0x40]
    0x20671f3: movss  xmm0,DWORD PTR [rip+0xd95159]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20671fb: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2067200: test   r12b,r12b
    0x2067203: mov    BYTE PTR [rsp+0x1f],r13b
    0x2067208: je     2067233
    0x206720a: lea    rdi,[rsp+0x58]
    0x206720f: xor    esi,esi
    0x2067211: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2067216: mov    r14d,ebx
    0x2067219: lea    rdi,[rsp+0x8]
    0x206721e: lea    rsi,[rsp+0x58]
    0x2067223: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2067228: xor    al,0x1
    0x206722a: and    bpl,al
    0x206722d: mov    DWORD PTR [rsp+0x10],ebp
    0x2067231: jmp    206723a
    0x2067233: mov    DWORD PTR [rsp+0x10],ebp
    0x2067237: mov    r14d,ebx
    0x206723a: mov    rdi,QWORD PTR [rsp+0x30]
    0x206723f: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2067244: mov    rbp,rax
    0x2067247: mov    rdi,rbp
    0x206724a: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x206724f: mov    rbx,rax
    0x2067252: mov    rdi,rbp
    0x2067255: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x206725a: mov    r13,rax
    0x206725d: cmp    rbx,r13
    0x2067260: je     206729d
    0x2067262: xor    r12d,r12d
    0x2067265: xor    ebp,ebp
    0x2067267: mov    r15d,DWORD PTR [rsp+0x7c]
    0x206726c: nop    DWORD PTR [rax+0x0]
    0x2067270: mov    rdi,QWORD PTR [rbx]
    0x2067273: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2067278: cmp    eax,r15d
    0x206727b: sete   al
    0x206727e: or     r12b,al
    0x2067281: mov    rdi,QWORD PTR [rbx]
    0x2067284: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2067289: cmp    eax,r14d
    0x206728c: sete   al
    0x206728f: or     bpl,al
    0x2067292: add    rbx,0x8
    0x2067296: cmp    r13,rbx
    0x2067299: jne    2067270
    0x206729b: jmp    20672a2
    0x206729d: xor    ebp,ebp
    0x206729f: xor    r12d,r12d
    0x20672a2: lea    rdi,[rsp+0x80]
    0x20672aa: call   1f16100 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20672af: test   eax,eax
    0x20672b1: setne  al
    0x20672b4: or     al,r12b
    0x20672b7: movzx  ebx,al
    0x20672ba: lea    rdi,[rsp+0xa0]
    0x20672c2: call   1f16100 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20672c7: test   eax,eax
    0x20672c9: setne  al
    0x20672cc: or     al,bpl
    0x20672cf: movzx  ebp,al
    0x20672d2: cmp    DWORD PTR [rsp+0x1d0],0xffffffff
    0x20672da: mov    r15,QWORD PTR [rsp+0x30]
    0x20672df: mov    r12,QWORD PTR [rsp+0x20]
    0x20672e4: mov    r13d,r14d
    0x20672e7: jne    20673aa
    0x20672ed: cmp    BYTE PTR [rsp+0x1d8],0x0
    0x20672f5: jne    20673aa
    0x20672fb: lea    rdi,[rsp+0x58]
    0x2067300: xor    esi,esi
    0x2067302: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2067307: lea    rsi,[rsp+0x58]
    0x206730c: mov    rdi,QWORD PTR [rsp+0x150]
    0x2067314: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2067319: test   al,al
    0x206731b: je     20673aa
    0x2067321: lea    rdi,[rsp+0xa0]
    0x2067329: call   1f16100 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206732e: or     eax,ebp
    0x2067330: jne    2067362
    0x2067332: lea    rdi,[rsp+0xd0]
    0x206733a: lea    rsi,[rsp+0x48]
    0x206733f: lea    rdx,[rsp+0x38]
    0x2067344: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2067349: lea    rdi,[rsp+0xd0]
    0x2067351: mov    rsi,QWORD PTR [rsp+0xb8]
    0x2067359: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x206735e: test   al,al
    0x2067360: jne    20673a3
    0x2067362: lea    rdi,[rsp+0x80]
    0x206736a: call   1f16100 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206736f: or     eax,ebx
    0x2067371: jne    20673aa
    0x2067373: lea    rdi,[rsp+0xc8]
    0x206737b: lea    rsi,[rsp+0x48]
    0x2067380: lea    rdx,[rsp+0x50]
    0x2067385: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x206738a: lea    rdi,[rsp+0xc8]
    0x2067392: mov    rsi,QWORD PTR [rsp+0xb8]
    0x206739a: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x206739f: test   al,al
    0x20673a1: je     20673aa
    0x20673a3: xor    ebx,ebx
    0x20673a5: jmp    20675c7
    0x20673aa: mov    edx,DWORD PTR [rsp+0x1d0]
    0x20673b1: cmp    edx,0xffffffff
    0x20673b4: je     20673d1
    0x20673b6: mov    ecx,DWORD PTR [rsp+0x7c]
    0x20673ba: xor    ecx,edx
    0x20673bc: mov    eax,r13d
    0x20673bf: xor    eax,edx
    0x20673c1: or     eax,ebx
    0x20673c3: sete   al
    0x20673c6: or     ecx,ebp
    0x20673c8: sete   cl
    0x20673cb: or     cl,al
    0x20673cd: mov    BYTE PTR [rsp+0x1f],cl
    0x20673d1: cmp    BYTE PTR [rsp+0x10],0x0
    0x20673d6: je     2067428
    0x20673d8: mov    rdi,QWORD PTR [r12+0xa0]
    0x20673e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20673e5: mov    ebx,eax
    0x20673e7: lea    rdi,[rsp+0xc0]
    0x20673ef: lea    rsi,[rsp+0x40]
    0x20673f4: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x20673f9: movzx  eax,BYTE PTR [rsp+0x54]
    0x20673fe: movzx  ebp,BYTE PTR [rsp+0x1f]
    0x2067403: lea    rdi,[rsp+0x58]
    0x2067408: lea    r9,[rsp+0xc0]
    0x2067410: mov    rsi,r12
    0x2067413: mov    edx,ebx
    0x2067415: mov    ecx,r13d
    0x2067418: mov    r8,r15
    0x206741b: push   rax
    0x206741c: push   rbp
    0x206741d: call   1e26db0 <GameCore::AI::Diplomatic::GetGoldToBalance(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, bool, bool) const@plt>
    0x2067422: add    rsp,0x10
    0x2067426: jmp    2067432
    0x2067428: lea    rdi,[rsp+0x58]
    0x206742d: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2067432: lea    rbp,[rsp+0xa0]
    0x206743a: mov    rdi,rbp
    0x206743d: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2067442: mov    rbx,rax
    0x2067445: mov    rdi,rbp
    0x2067448: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x206744d: mov    rbp,rax
    0x2067450: cmp    rbx,rbp
    0x2067453: je     206747e
    0x2067455: lea    r14,[rsp+0xf8]
    0x206745d: nop    DWORD PTR [rax]
    0x2067460: mov    esi,DWORD PTR [rbx]
    0x2067462: mov    rdi,r14
    0x2067465: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x206746a: mov    rdi,r15
    0x206746d: mov    rsi,rax
    0x2067470: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2067475: add    rbx,0xc
    0x2067479: cmp    rbp,rbx
    0x206747c: jne    2067460
    0x206747e: lea    rbp,[rsp+0x80]
    0x2067486: mov    rdi,rbp
    0x2067489: call   1f3a920 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x206748e: mov    rbx,rax
    0x2067491: mov    rdi,rbp
    0x2067494: call   1f6bba0 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2067499: mov    rbp,rax
    0x206749c: cmp    rbx,rbp
    0x206749f: je     20674ce
    0x20674a1: lea    r14,[rsp+0x130]
    0x20674a9: nop    DWORD PTR [rax+0x0]
    0x20674b0: mov    esi,DWORD PTR [rbx]
    0x20674b2: mov    rdi,r14
    0x20674b5: call   1e679b0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int)@plt>
    0x20674ba: mov    rdi,r15
    0x20674bd: mov    rsi,rax
    0x20674c0: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x20674c5: add    rbx,0xc
    0x20674c9: cmp    rbp,rbx
    0x20674cc: jne    20674b0
    0x20674ce: mov    r14,QWORD PTR [rsp+0x20]
    0x20674d3: mov    rdi,QWORD PTR [r14+0xa0]
    0x20674da: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20674df: mov    ecx,0x5eb0df7
    0x20674e4: xor    r8d,r8d
    0x20674e7: mov    rdi,r15
    0x20674ea: mov    esi,eax
    0x20674ec: mov    edx,r13d
    0x20674ef: call   1f3ee10 <GameCore::Diplomacy::Deal::Instance::ClearItemsByType(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x20674f4: mov    rdi,QWORD PTR [r14+0xa0]
    0x20674fb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2067500: mov    ecx,0x5eb0df7
    0x2067505: xor    r8d,r8d
    0x2067508: mov    rdi,r15
    0x206750b: mov    esi,r13d
    0x206750e: mov    edx,eax
    0x2067510: call   1f3ee10 <GameCore::Diplomacy::Deal::Instance::ClearItemsByType(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x2067515: lea    rbp,[rsp+0x58]
    0x206751a: mov    rdi,rbp
    0x206751d: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2067522: mov    rbx,rax
    0x2067525: mov    rdi,rbp
    0x2067528: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x206752d: mov    rbp,rax
    0x2067530: cmp    rbx,rbp
    0x2067533: je     2067561
    0x2067535: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2067540: mov    rdi,QWORD PTR [rbx]
    0x2067543: mov    rax,QWORD PTR [rdi]
    0x2067546: call   QWORD PTR [rax+0x38]
    0x2067549: test   eax,eax
    0x206754b: je     2067558
    0x206754d: mov    rdi,r15
    0x2067550: mov    rsi,rbx
    0x2067553: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2067558: add    rbx,0x8
    0x206755c: cmp    rbp,rbx
    0x206755f: jne    2067540
    0x2067561: lea    rdi,[rsp+0x78]
    0x2067566: xor    ecx,ecx
    0x2067568: mov    rsi,r14
    0x206756b: mov    rdx,r15
    0x206756e: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x2067573: mov    bl,0x1
    0x2067575: cmp    BYTE PTR [rsp+0x54],0x0
    0x206757a: mov    rbp,QWORD PTR [rsp+0xb8]
    0x2067582: jne    20675bd
    0x2067584: lea    rdi,[rsp+0x78]
    0x2067589: mov    rsi,rbp
    0x206758c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2067591: test   al,al
    0x2067593: jne    20675bb
    0x2067595: lea    rdi,[rsp+0x98]
    0x206759d: mov    rsi,rbp
    0x20675a0: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x20675a5: lea    rdi,[rsp+0x78]
    0x20675aa: lea    rsi,[rsp+0x98]
    0x20675b2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20675b7: test   al,al
    0x20675b9: je     20675bd
    0x20675bb: xor    ebx,ebx
    0x20675bd: lea    rdi,[rsp+0x58]
    0x20675c2: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20675c7: lea    rdi,[rsp+0x80]
    0x20675cf: call   1f5b930 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20675d4: lea    rdi,[rsp+0xa0]
    0x20675dc: call   1f5b930 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20675e1: lea    rdi,[rsp+0xf8]
    0x20675e9: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20675ee: lea    rdi,[rsp+0x130]
    0x20675f6: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20675fb: mov    eax,ebx
    0x20675fd: add    rsp,0x198
    0x2067604: pop    rbx
    0x2067605: pop    r12
    0x2067607: pop    r13
    0x2067609: pop    r14
    0x206760b: pop    r15
    0x206760d: pop    rbp
    0x206760e: ret
    0x206760f: jmp    20677a2
    0x2067614: jmp    2067794
    0x2067619: jmp    2067794
    0x206761e: mov    rbx,rax
    0x2067621: jmp    20677bc
    0x2067626: jmp    20677a2
    0x206762b: jmp    2067794
    0x2067630: jmp    2067794
    0x2067635: jmp    2067794
    0x206763a: jmp    2067794
    0x206763f: jmp    2067794
    0x2067644: mov    rbx,rax
    0x2067647: jmp    20677bc
    0x206764c: jmp    2067794
    0x2067651: jmp    2067794
    0x2067656: jmp    2067794
    0x206765b: mov    rbx,rax
    0x206765e: jmp    20677bc
    0x2067663: jmp    206768a
    0x2067665: jmp    206768a
    0x2067667: jmp    20677a2
    0x206766c: jmp    2067794
    0x2067671: jmp    206768a
    0x2067673: jmp    206768a
    0x2067675: mov    rbx,rax
    0x2067678: jmp    20677d6
    0x206767d: jmp    2067794
    0x2067682: mov    rbx,rax
    0x2067685: jmp    20677bc
    0x206768a: mov    rbx,rax
    0x206768d: jmp    20677c9
    0x2067692: jmp    2067794
    0x2067697: jmp    2067794
    0x206769c: jmp    2067794
    0x20676a1: jmp    2067794
    0x20676a6: mov    rbx,rax
    0x20676a9: jmp    20677bc
    0x20676ae: jmp    2067794
    0x20676b3: jmp    2067794
    0x20676b8: mov    rbx,rax
    0x20676bb: jmp    20677bc
    0x20676c0: mov    rbx,rax
    0x20676c3: jmp    20677bc
    0x20676c8: mov    rbx,rax
    0x20676cb: jmp    20677bc
    0x20676d0: mov    rbx,rax
    0x20676d3: jmp    20677bc
    0x20676d8: jmp    2067794
    0x20676dd: jmp    2067794
    0x20676e2: mov    rbx,rax
    0x20676e5: jmp    20677bc
    0x20676ea: jmp    2067794
    0x20676ef: mov    rbx,rax
    0x20676f2: jmp    20677bc
    0x20676f7: jmp    2067794
    0x20676fc: jmp    2067794
    0x2067701: jmp    2067794
    0x2067706: mov    rbx,rax
    0x2067709: jmp    20677bc
    0x206770e: mov    rbx,rax
    0x2067711: jmp    20677bc
    0x2067716: mov    rbx,rax
    0x2067719: jmp    20677bc
    0x206771e: mov    rbx,rax
    0x2067721: jmp    20677bc
    0x2067726: mov    rbx,rax
    0x2067729: jmp    20677bc
    0x206772e: jmp    2067794
    0x2067730: mov    rbx,rax
    0x2067733: jmp    20677bc
    0x2067738: mov    rbx,rax
    0x206773b: jmp    20677bc
    0x206773d: jmp    2067794
    0x206773f: mov    rbx,rax
    0x2067742: jmp    20677bc
    0x2067744: mov    rbx,rax
    0x2067747: jmp    20677bc
    0x2067749: jmp    2067794
    0x206774b: mov    rbx,rax
    0x206774e: jmp    20677bc
    0x2067750: jmp    2067794
    0x2067752: jmp    2067794
    0x2067754: jmp    2067794
    0x2067756: jmp    2067794
    0x2067758: jmp    2067794
    0x206775a: jmp    2067794
    0x206775c: mov    rbx,rax
    0x206775f: jmp    20677bc
    0x2067761: jmp    2067794
    0x2067763: mov    rbx,rax
    0x2067766: jmp    20677bc
    0x2067768: mov    rbx,rax
    0x206776b: jmp    20677bc
    0x206776d: mov    rbx,rax
    0x2067770: jmp    20677bc
    0x2067772: jmp    2067794
    0x2067774: jmp    2067794
    0x2067776: jmp    2067794
    0x2067778: jmp    2067794
    0x206777a: mov    rbx,rax
    0x206777d: jmp    20677bc
    0x206777f: jmp    2067794
    0x2067781: jmp    2067794
    0x2067783: mov    rbx,rax
    0x2067786: jmp    20677bc
    0x2067788: jmp    2067794
    0x206778a: mov    rbx,rax
    0x206778d: jmp    20677bc
    0x206778f: mov    rbx,rax
    0x2067792: jmp    20677bc
    0x2067794: mov    rbx,rax
    0x2067797: jmp    20677af
    0x2067799: mov    rbx,rax
    0x206779c: jmp    20677bc
    0x206779e: jmp    20677a2
    0x20677a0: jmp    20677a2
    0x20677a2: mov    rbx,rax
    0x20677a5: lea    rdi,[rsp+0x58]
    0x20677aa: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20677af: lea    rdi,[rsp+0x80]
    0x20677b7: call   1f5b930 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20677bc: lea    rdi,[rsp+0xa0]
    0x20677c4: call   1f5b930 <Types::Vector<GameCore::AI::DealItemEval, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20677c9: lea    rdi,[rsp+0xf8]
    0x20677d1: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20677d6: lea    rdi,[rsp+0x130]
    0x20677de: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x20677e3: mov    rdi,rbx
    0x20677e6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2065eb0";
}
// XP2 pending 0x2067ec0
bool c6::city_transfer::Diplomacy::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    /* XP2 assembly
    0x2067ec0: push   rbp
    0x2067ec1: push   r15
    0x2067ec3: push   r14
    0x2067ec5: push   r13
    0x2067ec7: push   r12
    0x2067ec9: push   rbx
    0x2067eca: sub    rsp,0x28
    0x2067ece: mov    r13d,r9d
    0x2067ed1: mov    r12d,r8d
    0x2067ed4: mov    rbp,rcx
    0x2067ed7: mov    rbx,rdx
    0x2067eda: mov    r15,rsi
    0x2067edd: mov    r14,rdi
    0x2067ee0: lea    rdi,[rsp+0x10]
    0x2067ee5: call   1f1b230 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2067eea: lea    rdi,[rsp+0x8]
    0x2067eef: mov    rsi,rbx
    0x2067ef2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2067ef7: mov    rdi,rsp
    0x2067efa: mov    rsi,rbp
    0x2067efd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2067f02: movzx  eax,BYTE PTR [rsp+0x60]
    0x2067f07: movzx  r9d,r12b
    0x2067f0b: lea    rdx,[rsp+0x8]
    0x2067f10: lea    rcx,[rsp+0x10]
    0x2067f15: mov    r8,rsp
    0x2067f18: mov    rdi,r14
    0x2067f1b: mov    rsi,r15
    0x2067f1e: push   rax
    0x2067f1f: push   r13
    0x2067f21: call   1e06d70 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const@plt>
    0x2067f26: add    rsp,0x10
    0x2067f2a: mov    r15d,eax
    0x2067f2d: cmp    r13d,0xffffffff
    0x2067f31: sete   al
    0x2067f34: and    al,r15b
    0x2067f37: cmp    al,0x1
    0x2067f39: jne    2067f94
    0x2067f3b: lea    rdi,[rsp+0x10]
    0x2067f40: call   1e22710 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2067f45: test   eax,eax
    0x2067f47: je     2067f94
    0x2067f49: lea    rbp,[rsp+0x10]
    0x2067f4e: mov    rdi,rbp
    0x2067f51: call   1e90c40 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2067f56: mov    rbx,rax
    0x2067f59: mov    rdi,rbp
    0x2067f5c: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2067f61: mov    r12,rax
    0x2067f64: add    r14,0x60f8
    0x2067f6b: mov    rdi,r14
    0x2067f6e: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2067f73: mov    rbp,rax
    0x2067f76: cmp    rbx,r12
    0x2067f79: je     2067f94
    0x2067f7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2067f80: mov    rdi,rbp
    0x2067f83: mov    rsi,rbx
    0x2067f86: call   1f2d660 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TradeItem const&)@plt>
    0x2067f8b: add    rbx,0x14
    0x2067f8f: cmp    r12,rbx
    0x2067f92: jne    2067f80
    0x2067f94: lea    rdi,[rsp+0x10]
    0x2067f99: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2067f9e: mov    eax,r15d
    0x2067fa1: add    rsp,0x28
    0x2067fa5: pop    rbx
    0x2067fa6: pop    r12
    0x2067fa8: pop    r13
    0x2067faa: pop    r14
    0x2067fac: pop    r15
    0x2067fae: pop    rbp
    0x2067faf: ret
    0x2067fb0: jmp    2067fb2
    0x2067fb2: mov    rbx,rax
    0x2067fb5: lea    rdi,[rsp+0x10]
    0x2067fba: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2067fbf: mov    rdi,rbx
    0x2067fc2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2067ec0";
}
// XP2 pending 0x2067fd0
GameCore::Diplomacy::Deal::ProposalAction c6::city_transfer::Diplomacy::ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation) {
    /* XP2 assembly
    0x2067fd0: push   rbp
    0x2067fd1: push   r15
    0x2067fd3: push   r14
    0x2067fd5: push   r13
    0x2067fd7: push   r12
    0x2067fd9: push   rbx
    0x2067fda: sub    rsp,0x148
    0x2067fe1: mov    DWORD PTR [rsp+0x38],ecx
    0x2067fe5: mov    rbp,rdx
    0x2067fe8: mov    QWORD PTR [rsp+0x58],rsi
    0x2067fed: mov    rbx,rdi
    0x2067ff0: lea    rax,[rbx+0xa0]
    0x2067ff7: mov    QWORD PTR [rsp+0x28],rax
    0x2067ffc: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2068003: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2068008: mov    rdi,rbp
    0x206800b: mov    esi,eax
    0x206800d: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2068012: mov    r13d,eax
    0x2068015: mov    QWORD PTR [rsp+0x40],rbx
    0x206801a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2068021: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2068026: mov    DWORD PTR [rsp+0x1c],eax
    0x206802a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x206802f: mov    rdi,rax
    0x2068032: mov    esi,r13d
    0x2068035: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x206803a: mov    QWORD PTR [rsp+0x50],rax
    0x206803f: lea    rdi,[rsp+0x78]
    0x2068044: xor    esi,esi
    0x2068046: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206804b: mov    QWORD PTR [rsp+0x68],rbp
    0x2068050: mov    rdi,rbp
    0x2068053: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2068058: mov    rbp,rax
    0x206805b: mov    rdi,rbp
    0x206805e: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2068063: mov    rbx,rax
    0x2068066: mov    rdi,rbp
    0x2068069: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x206806e: mov    rbp,rax
    0x2068071: mov    r12d,0xffffffff
    0x2068077: cmp    rbx,rbp
    0x206807a: je     20680ac
    0x206807c: nop    DWORD PTR [rax+0x0]
    0x2068080: mov    rdi,QWORD PTR [rbx]
    0x2068083: test   rdi,rdi
    0x2068086: je     20680a3
    0x2068088: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x206808d: cmp    r12d,0xffffffff
    0x2068091: je     20680a0
    0x2068093: cmp    r12d,eax
    0x2068096: je     20680a3
    0x2068098: jmp    20680e0
    0x206809a: nop    WORD PTR [rax+rax*1+0x0]
    0x20680a0: mov    r12d,eax
    0x20680a3: add    rbx,0x8
    0x20680a7: cmp    rbp,rbx
    0x20680aa: jne    2068080
    0x20680ac: mov    rax,QWORD PTR [rsp+0x28]
    0x20680b1: mov    rdi,QWORD PTR [rax]
    0x20680b4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20680b9: cmp    r12d,eax
    0x20680bc: mov    r15d,DWORD PTR [rsp+0x1c]
    0x20680c1: mov    rbx,QWORD PTR [rsp+0x58]
    0x20680c6: jne    20680db
    0x20680c8: mov    rdi,QWORD PTR [rsp+0x68]
    0x20680cd: call   1fb9350 <GameCore::Diplomacy::Deal::Instance::IsDemand() const@plt>
    0x20680d2: mov    r14d,eax
    0x20680d5: xor    r14b,0x1
    0x20680d9: jmp    20680f3
    0x20680db: xor    r14d,r14d
    0x20680de: jmp    20680f3
    0x20680e0: mov    r14b,0x1
    0x20680e3: mov    r12d,0xffffffff
    0x20680e9: mov    r15d,DWORD PTR [rsp+0x1c]
    0x20680ee: mov    rbx,QWORD PTR [rsp+0x58]
    0x20680f3: lea    rdi,[rsp+0x20]
    0x20680f8: xor    esi,esi
    0x20680fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20680ff: lea    rdi,[rsp+0x80]
    0x2068107: xor    esi,esi
    0x2068109: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206810e: cmp    ebx,0x5
    0x2068111: jne    206824b
    0x2068117: lea    rdi,[rsp+0x120]
    0x206811f: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2068124: mov    rax,QWORD PTR [rsp+0x28]
    0x2068129: mov    rdi,QWORD PTR [rax]
    0x206812c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2068131: mov    rbx,rax
    0x2068134: mov    rdi,rbx
    0x2068137: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x206813c: mov    QWORD PTR [rsp+0x48],rax
    0x2068141: mov    rdi,rbx
    0x2068144: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2068149: mov    QWORD PTR [rsp+0x70],rax
    0x206814e: lea    rdi,[rsp+0x48]
    0x2068153: lea    rsi,[rsp+0x70]
    0x2068158: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x206815d: test   al,al
    0x206815f: mov    DWORD PTR [rsp+0x3c],r13d
    0x2068164: je     206829e
    0x206816a: lea    rbx,[rsp+0x48]
    0x206816f: lea    r13,[rsp+0x88]
    0x2068177: nop    WORD PTR [rax+rax*1+0x0]
    0x2068180: mov    rdi,rbx
    0x2068183: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2068188: mov    r15,rax
    0x206818b: mov    rdi,r15
    0x206818e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2068193: mov    rbp,rax
    0x2068196: mov    rdi,r13
    0x2068199: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x206819e: mov    rdi,rbp
    0x20681a1: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x20681a6: test   al,al
    0x20681a8: je     206821f
    0x20681aa: mov    rax,QWORD PTR [rsp+0x28]
    0x20681af: mov    rdi,QWORD PTR [rax]
    0x20681b2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20681b7: mov    rdi,rax
    0x20681ba: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20681bf: mov    rbp,rax
    0x20681c2: mov    rdi,r15
    0x20681c5: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20681ca: mov    DWORD PTR [rsp+0x8],0x0
    0x20681d2: mov    DWORD PTR [rsp],0x2
    0x20681d9: mov    ecx,0x5
    0x20681de: xor    r9d,r9d
    0x20681e1: mov    rdi,rbp
    0x20681e4: mov    esi,DWORD PTR [rsp+0x3c]
    0x20681e8: mov    rdx,rax
    0x20681eb: mov    r8,r13
    0x20681ee: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x20681f3: mov    r14d,eax
    0x20681f6: mov    rdi,r15
    0x20681f9: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20681fe: lea    rbp,[rsp+0x60]
    0x2068203: mov    rdi,rbp
    0x2068206: mov    rsi,rax
    0x2068209: call   1f1bca0 <GameCore::District::Instance::GetBaseDefenseStrength() const@plt>
    0x206820e: mov    rdi,rbp
    0x2068211: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2068216: cmp    r14d,eax
    0x2068219: jg     2068c32
    0x206821f: mov    rdi,r13
    0x2068222: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2068227: mov    rdi,rbx
    0x206822a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x206822f: mov    rdi,rbx
    0x2068232: lea    rsi,[rsp+0x70]
    0x2068237: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x206823c: test   al,al
    0x206823e: jne    2068180
    0x2068244: xor    ebp,ebp
    0x2068246: jmp    2068c42
    0x206824b: mov    ecx,0x8bbf84cc
    0x2068250: mov    r8d,0x209afa81
    0x2068256: mov    rbp,QWORD PTR [rsp+0x68]
    0x206825b: mov    rdi,rbp
    0x206825e: mov    esi,r15d
    0x2068261: mov    edx,r13d
    0x2068264: call   1efa090 <GameCore::Diplomacy::Deal::Instance::FindItemByType(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int) const@plt>
    0x2068269: mov    rbx,rax
    0x206826c: mov    rdi,rbp
    0x206826f: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2068274: test   rbx,rbx
    0x2068277: je     20687bd
    0x206827d: cmp    eax,r15d
    0x2068280: jne    20687fc
    0x2068286: mov    rcx,QWORD PTR [rsp+0x40]
    0x206828b: mov    rsi,QWORD PTR [rcx+0xa0]
    0x2068292: mov    rax,QWORD PTR [rip+0x1aa65b7]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2068299: jmp    20687d5
    0x206829e: xor    ebp,ebp
    0x20682a0: mov    rdi,QWORD PTR [rsp+0x50]
    0x20682a5: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20682aa: mov    esi,0xffffffff
    0x20682af: mov    edx,0x1
    0x20682b4: mov    rdi,rax
    0x20682b7: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x20682bc: mov    ebx,eax
    0x20682be: mov    rax,QWORD PTR [rsp+0x28]
    0x20682c3: mov    rdi,QWORD PTR [rax]
    0x20682c6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20682cb: mov    esi,0xffffffff
    0x20682d0: mov    edx,0x1
    0x20682d5: mov    rdi,rax
    0x20682d8: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x20682dd: mov    DWORD PTR [rsp+0x84],ebp
    0x20682e4: sub    ebx,eax
    0x20682e6: cmp    ebx,0x31
    0x20682e9: mov    esi,0x32
    0x20682ee: cmovg  esi,ebx
    0x20682f1: lea    rdi,[rsp+0x88]
    0x20682f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20682fe: mov    rax,QWORD PTR [rsp+0x28]
    0x2068303: mov    rdi,QWORD PTR [rax]
    0x2068306: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206830b: mov    edi,eax
    0x206830d: call   1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    0x2068312: mov    rbp,rax
    0x2068315: mov    rdi,rbp
    0x2068318: call   1e584a0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::begin() const@plt>
    0x206831d: mov    rbx,rax
    0x2068320: mov    rdi,rbp
    0x2068323: call   1e39ad0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::end() const@plt>
    0x2068328: mov    QWORD PTR [rsp+0x30],rax
    0x206832d: cmp    rbx,rax
    0x2068330: je     20685a4
    0x2068336: mov    rbp,QWORD PTR [rbx]
    0x2068339: mov    rax,QWORD PTR [rsp+0x28]
    0x206833e: mov    rdi,QWORD PTR [rax]
    0x2068341: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2068346: mov    rdi,rbp
    0x2068349: mov    esi,eax
    0x206834b: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2068350: cmp    eax,r13d
    0x2068353: jne    2068590
    0x2068359: mov    rdi,QWORD PTR [rbx]
    0x206835c: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2068361: mov    rbp,rax
    0x2068364: mov    rdi,rbp
    0x2068367: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x206836c: mov    r14,rax
    0x206836f: mov    rdi,rbp
    0x2068372: lea    rbp,[rsp+0x48]
    0x2068377: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x206837c: mov    r13,rax
    0x206837f: cmp    r14,r13
    0x2068382: je     2068590
    0x2068388: nop    DWORD PTR [rax+rax*1+0x0]
    0x2068390: mov    rdi,QWORD PTR [r14]
    0x2068393: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2068398: test   eax,eax
    0x206839a: je     2068460
    0x20683a0: mov    rdi,QWORD PTR [r14]
    0x20683a3: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x20683a8: cmp    eax,DWORD PTR [rsp+0x3c]
    0x20683ac: jne    2068576
    0x20683b2: mov    rdi,QWORD PTR [r14]
    0x20683b5: mov    rax,QWORD PTR [rdi]
    0x20683b8: call   QWORD PTR [rax+0x10]
    0x20683bb: cmp    eax,0xc03f9783
    0x20683c0: je     2068479
    0x20683c6: cmp    eax,0x5eb0df7
    0x20683cb: jne    2068554
    0x20683d1: mov    rdi,QWORD PTR [r14]
    0x20683d4: mov    rax,QWORD PTR [rdi]
    0x20683d7: call   QWORD PTR [rax+0x38]
    0x20683da: lea    rdi,[rsp+0x108]
    0x20683e2: mov    esi,eax
    0x20683e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20683e9: mov    rax,QWORD PTR [rip+0x1aa4610]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20683f0: mov    edx,DWORD PTR [rax]
    0x20683f2: mov    rax,QWORD PTR [rsp+0x28]
    0x20683f7: mov    rcx,QWORD PTR [rax]
    0x20683fa: lea    rdi,[rsp+0x110]
    0x2068402: lea    rsi,[rsp+0x108]
    0x206840a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x206840f: mov    rax,QWORD PTR [rsp+0x28]
    0x2068414: mov    rdi,QWORD PTR [rax]
    0x2068417: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x206841c: lea    rdi,[rsp+0x100]
    0x2068424: mov    rsi,rax
    0x2068427: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x206842c: mov    rdi,QWORD PTR [r14]
    0x206842f: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2068434: xor    ecx,ecx
    0x2068436: mov    rdi,rbp
    0x2068439: lea    rsi,[rsp+0x110]
    0x2068441: lea    rdx,[rsp+0x100]
    0x2068449: mov    r8d,eax
    0x206844c: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x2068451: jmp    2068566
    0x2068456: cs nop WORD PTR [rax+rax*1+0x0]
    0x2068460: lea    rdi,[rsp+0x88]
    0x2068468: mov    rsi,QWORD PTR [rip+0x1aa3f19]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x206846f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2068474: jmp    2068576
    0x2068479: mov    esi,0xa
    0x206847e: lea    rdi,[rsp+0x70]
    0x2068483: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2068488: mov    rdx,QWORD PTR [r14]
    0x206848b: xor    ecx,ecx
    0x206848d: lea    rbp,[rsp+0x60]
    0x2068492: mov    rdi,rbp
    0x2068495: mov    rsi,QWORD PTR [rsp+0x40]
    0x206849a: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x206849f: mov    r15d,r12d
    0x20684a2: lea    r12,[rsp+0x70]
    0x20684a7: mov    rdi,r12
    0x20684aa: mov    rsi,rbp
    0x20684ad: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20684b2: test   al,al
    0x20684b4: mov    rsi,r12
    0x20684b7: mov    r12d,r15d
    0x20684ba: cmovne rsi,rbp
    0x20684be: lea    rdi,[rsp+0x48]
    0x20684c3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20684c8: lea    rbp,[rsp+0x140]
    0x20684d0: mov    rdi,rbp
    0x20684d3: movss  xmm0,DWORD PTR [rip+0xd93e6d]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x20684db: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20684e0: mov    rax,QWORD PTR [rsp+0x28]
    0x20684e5: mov    rdi,QWORD PTR [rax]
    0x20684e8: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20684ed: lea    rdi,[rsp+0xf8]
    0x20684f5: mov    rsi,rax
    0x20684f8: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20684fd: mov    rdi,QWORD PTR [r14]
    0x2068500: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2068505: xor    ecx,ecx
    0x2068507: lea    rdi,[rsp+0x70]
    0x206850c: mov    rsi,rbp
    0x206850f: lea    rdx,[rsp+0xf8]
    0x2068517: mov    r8d,eax
    0x206851a: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x206851f: lea    rbp,[rsp+0x48]
    0x2068524: mov    rdi,rbp
    0x2068527: lea    r15,[rsp+0x70]
    0x206852c: mov    rsi,r15
    0x206852f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2068534: test   al,al
    0x2068536: je     2068566
    0x2068538: mov    rdi,r15
    0x206853b: mov    rsi,QWORD PTR [rip+0x1aa3e46]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2068542: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2068547: mov    rdi,rbp
    0x206854a: mov    rsi,r15
    0x206854d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2068552: jmp    2068566
    0x2068554: mov    rdx,QWORD PTR [r14]
    0x2068557: xor    ecx,ecx
    0x2068559: mov    rdi,rbp
    0x206855c: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068561: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2068566: lea    rdi,[rsp+0x88]
    0x206856e: mov    rsi,rbp
    0x2068571: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2068576: add    r14,0x8
    0x206857a: cmp    r13,r14
    0x206857d: jne    2068390
    0x2068583: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2068590: add    rbx,0x8
    0x2068594: cmp    rbx,QWORD PTR [rsp+0x30]
    0x2068599: mov    r13d,DWORD PTR [rsp+0x3c]
    0x206859e: jne    2068336
    0x20685a4: lea    rdi,[rsp+0x48]
    0x20685a9: xor    esi,esi
    0x20685ab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20685b0: mov    rdi,QWORD PTR [rsp+0x68]
    0x20685b5: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x20685ba: mov    rbp,rax
    0x20685bd: mov    rdi,rbp
    0x20685c0: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x20685c5: mov    rbx,rax
    0x20685c8: mov    rdi,rbp
    0x20685cb: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x20685d0: mov    r14,rax
    0x20685d3: xor    r15d,r15d
    0x20685d6: cmp    rbx,r14
    0x20685d9: je     2068752
    0x20685df: lea    rbp,[rsp+0x70]
    0x20685e4: mov    QWORD PTR [rsp+0x30],r14
    0x20685e9: nop    DWORD PTR [rax+0x0]
    0x20685f0: mov    rdi,QWORD PTR [rbx]
    0x20685f3: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x20685f8: test   eax,eax
    0x20685fa: je     2068710
    0x2068600: mov    rdi,QWORD PTR [rbx]
    0x2068603: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2068608: cmp    eax,r13d
    0x206860b: jne    2068745
    0x2068611: mov    rdi,QWORD PTR [rbx]
    0x2068614: mov    rax,QWORD PTR [rdi]
    0x2068617: call   QWORD PTR [rax+0x10]
    0x206861a: cmp    eax,0xc03f9783
    0x206861f: jne    2068726
    0x2068625: mov    esi,0xa
    0x206862a: lea    rdi,[rsp+0x60]
    0x206862f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2068634: mov    rdx,QWORD PTR [rbx]
    0x2068637: xor    ecx,ecx
    0x2068639: lea    rdi,[rsp+0xf0]
    0x2068641: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068646: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x206864b: mov    r13d,r15d
    0x206864e: lea    r15,[rsp+0xf0]
    0x2068656: lea    r14,[rsp+0x60]
    0x206865b: mov    rdi,r14
    0x206865e: mov    rsi,r15
    0x2068661: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2068666: test   al,al
    0x2068668: mov    rsi,r14
    0x206866b: mov    rax,r15
    0x206866e: mov    r15d,r13d
    0x2068671: mov    r14,QWORD PTR [rsp+0x30]
    0x2068676: mov    r13d,DWORD PTR [rsp+0x3c]
    0x206867b: cmovne rsi,rax
    0x206867f: mov    rdi,rbp
    0x2068682: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2068687: lea    rdi,[rsp+0xe8]
    0x206868f: movss  xmm0,DWORD PTR [rip+0xd93cb1]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2068697: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x206869c: mov    rax,QWORD PTR [rsp+0x28]
    0x20686a1: mov    rdi,QWORD PTR [rax]
    0x20686a4: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20686a9: lea    rdi,[rsp+0xe0]
    0x20686b1: mov    rsi,rax
    0x20686b4: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20686b9: mov    rdi,QWORD PTR [rbx]
    0x20686bc: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x20686c1: xor    ecx,ecx
    0x20686c3: lea    rdi,[rsp+0x60]
    0x20686c8: lea    rsi,[rsp+0xe8]
    0x20686d0: lea    rdx,[rsp+0xe0]
    0x20686d8: mov    r8d,eax
    0x20686db: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20686e0: mov    rdi,rbp
    0x20686e3: lea    rsi,[rsp+0x60]
    0x20686e8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20686ed: test   al,al
    0x20686ef: je     2068738
    0x20686f1: mov    rdi,rbp
    0x20686f4: mov    rsi,QWORD PTR [rip+0x1aa3c8d]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20686fb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2068700: mov    r15b,0x1
    0x2068703: jmp    2068738
    0x2068705: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2068710: lea    rdi,[rsp+0x48]
    0x2068715: mov    rsi,QWORD PTR [rip+0x1aa3c6c]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x206871c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2068721: mov    r15b,0x1
    0x2068724: jmp    2068745
    0x2068726: mov    rdx,QWORD PTR [rbx]
    0x2068729: xor    ecx,ecx
    0x206872b: mov    rdi,rbp
    0x206872e: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068733: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2068738: lea    rdi,[rsp+0x48]
    0x206873d: mov    rsi,rbp
    0x2068740: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2068745: add    rbx,0x8
    0x2068749: cmp    r14,rbx
    0x206874c: jne    20685f0
    0x2068752: cmp    BYTE PTR [rsp+0x84],0x0
    0x206875a: je     20687a2
    0x206875c: mov    eax,r15d
    0x206875f: and    al,0x1
    0x2068761: jne    20687a2
    0x2068763: lea    rdi,[rsp+0xd8]
    0x206876b: lea    rsi,[rsp+0x88]
    0x2068773: lea    rdx,[rsp+0x48]
    0x2068778: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x206877d: lea    rdi,[rsp+0x70]
    0x2068782: xor    esi,esi
    0x2068784: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2068789: lea    rdi,[rsp+0xd8]
    0x2068791: lea    rsi,[rsp+0x70]
    0x2068796: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x206879b: mov    dil,0x1
    0x206879e: test   al,al
    0x20687a0: jne    20687a7
    0x20687a2: mov    r15b,0x1
    0x20687a5: xor    edi,edi
    0x20687a7: mov    DWORD PTR [rsp+0x30],r15d
    0x20687ac: xor    esi,esi
    0x20687ae: xor    r13d,r13d
    0x20687b1: xor    ecx,ecx
    0x20687b3: mov    r15d,DWORD PTR [rsp+0x1c]
    0x20687b8: jmp    2068c8b
    0x20687bd: cmp    eax,r15d
    0x20687c0: jne    2068811
    0x20687c2: mov    rcx,QWORD PTR [rsp+0x40]
    0x20687c7: mov    rsi,QWORD PTR [rcx+0xa0]
    0x20687ce: mov    rax,QWORD PTR [rip+0x1aa117b]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x20687d5: mov    r8d,DWORD PTR [rax]
    0x20687d8: lea    rbx,[rsp+0x88]
    0x20687e0: mov    rdi,rbx
    0x20687e3: mov    rdx,QWORD PTR [rsp+0x50]
    0x20687e8: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20687ed: lea    rdi,[rsp+0x20]
    0x20687f2: mov    rsi,rbx
    0x20687f5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20687fa: jmp    2068849
    0x20687fc: mov    rcx,QWORD PTR [rsp+0x40]
    0x2068801: mov    rsi,QWORD PTR [rcx+0xa0]
    0x2068808: mov    rax,QWORD PTR [rip+0x1aa6041]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x206880f: jmp    2068824
    0x2068811: mov    rcx,QWORD PTR [rsp+0x40]
    0x2068816: mov    rsi,QWORD PTR [rcx+0xa0]
    0x206881d: mov    rax,QWORD PTR [rip+0x1aa112c]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2068824: mov    r8d,DWORD PTR [rax]
    0x2068827: lea    rbx,[rsp+0x88]
    0x206882f: mov    rdi,rbx
    0x2068832: mov    rdx,QWORD PTR [rsp+0x50]
    0x2068837: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x206883c: lea    rdi,[rsp+0x20]
    0x2068841: mov    rsi,rbx
    0x2068844: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2068849: lea    rdi,[rsp+0x80]
    0x2068851: lea    rsi,[rsp+0x20]
    0x2068856: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x206885b: mov    rbx,QWORD PTR [rsp+0x58]
    0x2068860: cmp    ebx,0x1
    0x2068863: jne    206887c
    0x2068865: xor    edx,edx
    0x2068867: mov    edi,r13d
    0x206886a: mov    esi,r15d
    0x206886d: call   1eeb680 <GameCore::Diplomacy::Deal::Manager::EnactWorkingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes, Data::TypedVariantMap*)@plt>
    0x2068872: mov    ebp,0x8
    0x2068877: jmp    20691fb
    0x206887c: mov    DWORD PTR [rsp+0x3c],r13d
    0x2068881: lea    rdi,[rsp+0x120]
    0x2068889: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x206888e: lea    eax,[rbx-0x2]
    0x2068891: cmp    eax,0xa
    0x2068894: ja     2068a55
    0x206889a: mov    sil,0x1
    0x206889d: xor    edi,edi
    0x206889f: lea    rcx,[rip+0xd9b04a]        # 2e038f0 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x60>
    0x20688a6: movsxd rax,DWORD PTR [rcx+rax*4]
    0x20688aa: add    rax,rcx
    0x20688ad: xor    r13d,r13d
    0x20688b0: mov    DWORD PTR [rsp+0x30],0x0
    0x20688b8: xor    ecx,ecx
    0x20688ba: jmp    rax
    0x20688bc: lea    rdi,[rsp+0x88]
    0x20688c4: lea    rcx,[rsp+0x120]
    0x20688cc: mov    rsi,QWORD PTR [rsp+0x40]
    0x20688d1: mov    rdx,QWORD PTR [rsp+0x68]
    0x20688d6: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x20688db: lea    rdi,[rsp+0x20]
    0x20688e0: lea    rsi,[rsp+0x88]
    0x20688e8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20688ed: lea    rdi,[rsp+0x48]
    0x20688f2: mov    esi,0x5
    0x20688f7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20688fc: lea    rdi,[rsp+0x88]
    0x2068904: lea    rsi,[rsp+0x78]
    0x2068909: lea    rdx,[rsp+0x48]
    0x206890e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2068913: lea    rdi,[rsp+0x20]
    0x2068918: lea    rsi,[rsp+0x88]
    0x2068920: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2068925: jmp    2068b53
    0x206892a: mov    DWORD PTR [rsp+0x30],r14d
    0x206892f: lea    rdi,[rsp+0x88]
    0x2068937: lea    rcx,[rsp+0x120]
    0x206893f: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068944: mov    rbx,QWORD PTR [rsp+0x68]
    0x2068949: mov    rdx,rbx
    0x206894c: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x2068951: lea    rdi,[rsp+0x20]
    0x2068956: lea    rsi,[rsp+0x88]
    0x206895e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2068963: mov    rdi,rbx
    0x2068966: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x206896b: mov    rbx,rax
    0x206896e: mov    rdi,rbx
    0x2068971: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2068976: mov    rbp,rax
    0x2068979: mov    rdi,rbx
    0x206897c: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2068981: mov    r14,rax
    0x2068984: cmp    rbp,r14
    0x2068987: je     20689e8
    0x2068989: nop    DWORD PTR [rax+0x0]
    0x2068990: mov    rdi,QWORD PTR [rbp+0x0]
    0x2068994: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2068999: mov    ebx,eax
    0x206899b: mov    rax,QWORD PTR [rsp+0x28]
    0x20689a0: mov    rdi,QWORD PTR [rax]
    0x20689a3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20689a8: cmp    ebx,eax
    0x20689aa: je     20689df
    0x20689ac: mov    rdi,QWORD PTR [rbp+0x0]
    0x20689b0: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20689b5: mov    r13d,eax
    0x20689b8: mov    rdi,QWORD PTR [rbp+0x0]
    0x20689bc: mov    rax,QWORD PTR [rdi]
    0x20689bf: call   QWORD PTR [rax+0x10]
    0x20689c2: mov    ebx,eax
    0x20689c4: mov    rdi,QWORD PTR [rbp+0x0]
    0x20689c8: mov    rax,QWORD PTR [rdi]
    0x20689cb: call   QWORD PTR [rax+0x18]
    0x20689ce: mov    rdi,QWORD PTR [rsp+0x40]
    0x20689d3: mov    esi,r13d
    0x20689d6: mov    edx,ebx
    0x20689d8: mov    ecx,eax
    0x20689da: call   1f130e0 <GameCore::AI::Diplomatic::ClearExcludedItem(GameCore::PlayerTypes, unsigned int, unsigned int)@plt>
    0x20689df: add    rbp,0x8
    0x20689e3: cmp    r14,rbp
    0x20689e6: jne    2068990
    0x20689e8: lea    rdi,[rsp+0x20]
    0x20689ed: lea    rsi,[rsp+0x78]
    0x20689f2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20689f7: test   al,al
    0x20689f9: mov    r15d,DWORD PTR [rsp+0x1c]
    0x20689fe: je     2068c79
    0x2068a04: lea    rdi,[rsp+0x48]
    0x2068a09: mov    esi,0x32
    0x2068a0e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2068a13: lea    rdi,[rsp+0x88]
    0x2068a1b: lea    rsi,[rsp+0x78]
    0x2068a20: lea    rdx,[rsp+0x48]
    0x2068a25: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2068a2a: lea    rdi,[rsp+0x20]
    0x2068a2f: lea    rsi,[rsp+0x88]
    0x2068a37: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2068a3c: test   al,al
    0x2068a3e: mov    eax,DWORD PTR [rsp+0x30]
    0x2068a42: je     206922a
    0x2068a48: mov    al,0x1
    0x2068a4a: mov    DWORD PTR [rsp+0x30],eax
    0x2068a4e: xor    edi,edi
    0x2068a50: jmp    2068b5d
    0x2068a55: xor    edi,edi
    0x2068a57: jmp    2068c7c
    0x2068a5c: lea    rdi,[rsp+0x88]
    0x2068a64: lea    rcx,[rsp+0x120]
    0x2068a6c: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068a71: mov    rbx,QWORD PTR [rsp+0x68]
    0x2068a76: mov    rdx,rbx
    0x2068a79: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x2068a7e: lea    rdi,[rsp+0x20]
    0x2068a83: lea    rsi,[rsp+0x88]
    0x2068a8b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2068a90: mov    rdi,rbx
    0x2068a93: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2068a98: mov    rbp,rax
    0x2068a9b: mov    rdi,rbp
    0x2068a9e: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2068aa3: mov    rbx,rax
    0x2068aa6: mov    rdi,rbp
    0x2068aa9: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2068aae: mov    rbp,rax
    0x2068ab1: mov    r12d,0xffffffff
    0x2068ab7: cmp    rbx,rbp
    0x2068aba: je     2068c65
    0x2068ac0: mov    rdi,QWORD PTR [rbx]
    0x2068ac3: mov    rax,QWORD PTR [rdi]
    0x2068ac6: call   QWORD PTR [rax+0x10]
    0x2068ac9: cmp    eax,0x5eb0df7
    0x2068ace: jne    206920f
    0x2068ad4: add    rbx,0x8
    0x2068ad8: mov    r13b,0x1
    0x2068adb: xor    edi,edi
    0x2068add: cmp    rbp,rbx
    0x2068ae0: jne    2068ac0
    0x2068ae2: jmp    2068c6a
    0x2068ae7: lea    rdi,[rsp+0x88]
    0x2068aef: lea    rcx,[rsp+0x120]
    0x2068af7: mov    rsi,QWORD PTR [rsp+0x40]
    0x2068afc: mov    rdx,QWORD PTR [rsp+0x68]
    0x2068b01: call   1e39740 <GameCore::AI::Diplomatic::EvaluateDeal(GameCore::Diplomacy::Deal::Instance const&, eastl::vector<int, eastl::allocator>*) const@plt>
    0x2068b06: lea    rdi,[rsp+0x20]
    0x2068b0b: lea    rsi,[rsp+0x88]
    0x2068b13: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2068b18: lea    rdi,[rsp+0x48]
    0x2068b1d: movss  xmm0,DWORD PTR [rip+0xd9382f]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2068b25: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2068b2a: lea    rdi,[rsp+0x88]
    0x2068b32: lea    rsi,[rsp+0x78]
    0x2068b37: lea    rdx,[rsp+0x48]
    0x2068b3c: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2068b41: lea    rdi,[rsp+0x20]
    0x2068b46: lea    rsi,[rsp+0x88]
    0x2068b4e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2068b53: mov    DWORD PTR [rsp+0x30],eax
    0x2068b57: mov    edi,eax
    0x2068b59: xor    dil,0x1
    0x2068b5d: xor    esi,esi
    0x2068b5f: xor    r13d,r13d
    0x2068b62: jmp    2068c89
    0x2068b67: mov    rdi,QWORD PTR [rsp+0x68]
    0x2068b6c: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2068b71: mov    rbp,rax
    0x2068b74: mov    rdi,rbp
    0x2068b77: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2068b7c: mov    rbx,rax
    0x2068b7f: mov    rdi,rbp
    0x2068b82: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2068b87: mov    r15,rax
    0x2068b8a: cmp    rbx,r15
    0x2068b8d: je     2068c4c
    0x2068b93: mov    rax,QWORD PTR [rsp+0x40]
    0x2068b98: lea    r13,[rax+0x6120]
    0x2068b9f: lea    r14,[rsp+0x88]
    0x2068ba7: nop    WORD PTR [rax+rax*1+0x0]
    0x2068bb0: mov    rdi,QWORD PTR [rbx]
    0x2068bb3: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2068bb8: mov    ebp,eax
    0x2068bba: mov    rax,QWORD PTR [rsp+0x28]
    0x2068bbf: mov    rdi,QWORD PTR [rax]
    0x2068bc2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2068bc7: cmp    ebp,eax
    0x2068bc9: je     2068c25
    0x2068bcb: mov    rdi,QWORD PTR [rbx]
    0x2068bce: mov    rax,QWORD PTR [rdi]
    0x2068bd1: call   QWORD PTR [rax+0xd8]
    0x2068bd7: test   al,al
    0x2068bd9: je     2068c25
    0x2068bdb: mov    rdi,r14
    0x2068bde: call   1fa3bf0 <GameCore::AI::TradeItem::TradeItem()@plt>
    0x2068be3: mov    rdi,QWORD PTR [rbx]
    0x2068be6: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2068beb: mov    DWORD PTR [rsp+0x8c],eax
    0x2068bf2: mov    rdi,QWORD PTR [rbx]
    0x2068bf5: mov    rax,QWORD PTR [rdi]
    0x2068bf8: call   QWORD PTR [rax+0x10]
    0x2068bfb: mov    DWORD PTR [rsp+0x90],eax
    0x2068c02: mov    rdi,QWORD PTR [rbx]
    0x2068c05: mov    rax,QWORD PTR [rdi]
    0x2068c08: call   QWORD PTR [rax+0x18]
    0x2068c0b: mov    DWORD PTR [rsp+0x94],eax
    0x2068c12: mov    rdi,r13
    0x2068c15: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2068c1a: mov    rdi,rax
    0x2068c1d: mov    rsi,r14
    0x2068c20: call   1f2d660 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TradeItem const&)@plt>
    0x2068c25: add    rbx,0x8
    0x2068c29: xor    edi,edi
    0x2068c2b: cmp    r15,rbx
    0x2068c2e: jne    2068bb0
    0x2068c30: jmp    2068c4e
    0x2068c32: lea    rdi,[rsp+0x88]
    0x2068c3a: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2068c3f: mov    bpl,0x1
    0x2068c42: mov    r13d,DWORD PTR [rsp+0x3c]
    0x2068c47: jmp    20682a0
    0x2068c4c: xor    edi,edi
    0x2068c4e: xor    r13d,r13d
    0x2068c51: mov    DWORD PTR [rsp+0x30],0x0
    0x2068c59: xor    ecx,ecx
    0x2068c5b: mov    r15d,DWORD PTR [rsp+0x1c]
    0x2068c60: mov    sil,0x1
    0x2068c63: jmp    2068c8b
    0x2068c65: mov    r13b,0x1
    0x2068c68: xor    edi,edi
    0x2068c6a: xor    esi,esi
    0x2068c6c: mov    DWORD PTR [rsp+0x30],0x0
    0x2068c74: jmp    20687b1
    0x2068c79: mov    dil,0x1
    0x2068c7c: xor    esi,esi
    0x2068c7e: xor    r13d,r13d
    0x2068c81: mov    DWORD PTR [rsp+0x30],0x0
    0x2068c89: xor    ecx,ecx
    0x2068c8b: mov    DWORD PTR [rsp+0x118],ecx
    0x2068c92: mov    DWORD PTR [rsp+0x84],edi
    0x2068c99: mov    DWORD PTR [rsp+0x11c],esi
    0x2068ca0: mov    rax,QWORD PTR [rsp+0x28]
    0x2068ca5: mov    rdi,QWORD PTR [rax]
    0x2068ca8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2068cad: mov    ebx,DWORD PTR [rsp+0x3c]
    0x2068cb1: mov    edi,eax
    0x2068cb3: mov    esi,ebx
    0x2068cb5: call   1e4f2e0 <GameCore::Diplomacy::Deal::Manager::CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2068cba: xor    edi,edi
    0x2068cbc: mov    esi,r15d
    0x2068cbf: mov    ebp,ebx
    0x2068cc1: mov    edx,ebx
    0x2068cc3: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2068cc8: mov    r14,rax
    0x2068ccb: test   r14,r14
    0x2068cce: je     2068d05
    0x2068cd0: mov    r15,QWORD PTR [rsp+0x68]
    0x2068cd5: mov    rdi,r15
    0x2068cd8: call   1fb9350 <GameCore::Diplomacy::Deal::Instance::IsDemand() const@plt>
    0x2068cdd: mov    ebx,r13d
    0x2068ce0: xor    bl,0x1
    0x2068ce3: and    al,bl
    0x2068ce5: movzx  esi,al
    0x2068ce8: mov    rdi,r14
    0x2068ceb: call   1e6ca60 <GameCore::Diplomacy::Deal::Instance::SetIsDemand(bool)@plt>
    0x2068cf0: mov    rdi,r15
    0x2068cf3: call   1fb96b8 <GameCore::Diplomacy::Deal::Instance::IsGift() const@plt>
    0x2068cf8: and    al,bl
    0x2068cfa: movzx  esi,al
    0x2068cfd: mov    rdi,r14
    0x2068d00: call   1e5f950 <GameCore::Diplomacy::Deal::Instance::SetIsGift(bool)@plt>
    0x2068d05: test   r13b,r13b
    0x2068d08: je     2068d57
    0x2068d0a: test   r14,r14
    0x2068d0d: mov    ebx,ebp
    0x2068d0f: je     2068e84
    0x2068d15: lea    rdi,[rsp+0x120]
    0x2068d1d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2068d22: test   eax,eax
    0x2068d24: je     2068f39
    0x2068d2a: lea    rsi,[rsp+0x120]
    0x2068d32: mov    rdi,r14
    0x2068d35: call   1e26d70 <GameCore::Diplomacy::Deal::Instance::SetUnacceptableItems(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2068d3a: mov    edi,0x2
    0x2068d3f: xor    r8d,r8d
    0x2068d42: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068d46: mov    edx,ebx
    0x2068d48: mov    rcx,QWORD PTR [rsp+0x58]
    0x2068d4d: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2068d52: jmp    2069181
    0x2068d57: test   BYTE PTR [rsp+0x30],0x1
    0x2068d5c: mov    r12d,ebp
    0x2068d5f: jne    2068dec
    0x2068d65: cmp    BYTE PTR [rsp+0x84],0x0
    0x2068d6d: mov    rax,QWORD PTR [rsp+0x58]
    0x2068d72: je     2068ecc
    0x2068d78: cmp    eax,0x7
    0x2068d7b: je     2068dc9
    0x2068d7d: cmp    BYTE PTR [rsp+0x38],0x0
    0x2068d82: jne    2068dc9
    0x2068d84: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2068d89: mov    rdi,rax
    0x2068d8c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2068d91: mov    rbx,rax
    0x2068d94: mov    rax,QWORD PTR [rsp+0x28]
    0x2068d99: mov    rbp,QWORD PTR [rax]
    0x2068d9c: xor    edi,edi
    0x2068d9e: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068da2: mov    edx,r12d
    0x2068da5: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2068daa: add    rbx,0x588
    0x2068db1: mov    ecx,0x1
    0x2068db6: mov    rdi,rbx
    0x2068db9: mov    rsi,rbp
    0x2068dbc: mov    rdx,QWORD PTR [rsp+0x50]
    0x2068dc1: mov    r8,rax
    0x2068dc4: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2068dc9: mov    ebp,0x1
    0x2068dce: mov    edi,0x1
    0x2068dd3: xor    r8d,r8d
    0x2068dd6: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068dda: mov    edx,r12d
    0x2068ddd: mov    rcx,QWORD PTR [rsp+0x58]
    0x2068de2: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2068de7: jmp    20691ee
    0x2068dec: test   r14,r14
    0x2068def: je     2068e01
    0x2068df1: lea    rsi,[rsp+0x120]
    0x2068df9: mov    rdi,r14
    0x2068dfc: call   1e26d70 <GameCore::Diplomacy::Deal::Instance::SetUnacceptableItems(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2068e01: mov    ebp,0x2
    0x2068e06: mov    edi,0x2
    0x2068e0b: xor    r8d,r8d
    0x2068e0e: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068e12: mov    edx,r12d
    0x2068e15: mov    rcx,QWORD PTR [rsp+0x58]
    0x2068e1a: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2068e1f: cmp    DWORD PTR [rsp+0x58],0x7
    0x2068e24: je     20691ee
    0x2068e2a: cmp    BYTE PTR [rsp+0x38],0x0
    0x2068e2f: jne    20691ee
    0x2068e35: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2068e3a: mov    rdi,rax
    0x2068e3d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2068e42: mov    rbx,rax
    0x2068e45: mov    rax,QWORD PTR [rsp+0x28]
    0x2068e4a: mov    r14,QWORD PTR [rax]
    0x2068e4d: xor    edi,edi
    0x2068e4f: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068e53: mov    edx,r12d
    0x2068e56: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2068e5b: add    rbx,0x588
    0x2068e62: mov    ebp,0x2
    0x2068e67: mov    ecx,0x2
    0x2068e6c: mov    rdi,rbx
    0x2068e6f: mov    rsi,r14
    0x2068e72: mov    rdx,QWORD PTR [rsp+0x50]
    0x2068e77: mov    r8,rax
    0x2068e7a: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2068e7f: jmp    20691ee
    0x2068e84: mov    ebp,0x8
    0x2068e89: cmp    BYTE PTR [rsp+0x38],0x0
    0x2068e8e: jne    20691ee
    0x2068e94: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2068e99: mov    rdi,rax
    0x2068e9c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2068ea1: lea    rdi,[rax+0x588]
    0x2068ea8: mov    rax,QWORD PTR [rsp+0x28]
    0x2068ead: mov    rsi,QWORD PTR [rax]
    0x2068eb0: mov    ebp,0x8
    0x2068eb5: mov    ecx,0x8
    0x2068eba: mov    rdx,QWORD PTR [rsp+0x50]
    0x2068ebf: mov    r8,r14
    0x2068ec2: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2068ec7: jmp    20691ee
    0x2068ecc: cmp    BYTE PTR [rsp+0x11c],0x0
    0x2068ed4: je     206901e
    0x2068eda: mov    ebp,0x8
    0x2068edf: cmp    BYTE PTR [rsp+0x38],0x0
    0x2068ee4: jne    20691ee
    0x2068eea: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2068eef: mov    rdi,rax
    0x2068ef2: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2068ef7: mov    rbx,rax
    0x2068efa: mov    rax,QWORD PTR [rsp+0x28]
    0x2068eff: mov    r14,QWORD PTR [rax]
    0x2068f02: xor    edi,edi
    0x2068f04: mov    esi,DWORD PTR [rsp+0x1c]
    0x2068f08: mov    edx,r12d
    0x2068f0b: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2068f10: add    rbx,0x588
    0x2068f17: mov    ebp,0x8
    0x2068f1c: mov    ecx,0x8
    0x2068f21: mov    rdi,rbx
    0x2068f24: mov    rsi,r14
    0x2068f27: mov    rdx,QWORD PTR [rsp+0x50]
    0x2068f2c: mov    r8,rax
    0x2068f2f: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2068f34: jmp    20691ee
    0x2068f39: lea    rdi,[rsp+0x88]
    0x2068f41: call   1e68ce0 <GameCore::Diplomacy::Deal::Instance::Instance()@plt>
    0x2068f46: lea    rdi,[rsp+0x88]
    0x2068f4e: mov    rsi,r14
    0x2068f51: call   1ead140 <GameCore::Diplomacy::Deal::Instance::operator=(GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2068f56: mov    ebp,DWORD PTR [rsp+0x1c]
    0x2068f5a: cmp    BYTE PTR [rsp+0x118],0x0
    0x2068f62: je     206909d
    0x2068f68: lea    rdi,[rsp+0xd0]
    0x2068f70: mov    esi,0x32
    0x2068f75: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2068f7a: lea    rdi,[rsp+0xc8]
    0x2068f82: lea    rsi,[rsp+0x80]
    0x2068f8a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2068f8f: mov    DWORD PTR [rsp],0x1
    0x2068f96: lea    rdx,[rsp+0xd0]
    0x2068f9e: lea    rcx,[rsp+0xc8]
    0x2068fa6: xor    r8d,r8d
    0x2068fa9: mov    rdi,QWORD PTR [rsp+0x40]
    0x2068fae: mov    rsi,r14
    0x2068fb1: mov    r9d,r12d
    0x2068fb4: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x2068fb9: test   al,al
    0x2068fbb: je     206908d
    0x2068fc1: mov    edi,0x3
    0x2068fc6: xor    r8d,r8d
    0x2068fc9: mov    esi,ebp
    0x2068fcb: mov    edx,ebx
    0x2068fcd: mov    rcx,QWORD PTR [rsp+0x58]
    0x2068fd2: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2068fd7: cmp    eax,0x1
    0x2068fda: je     206916f
    0x2068fe0: cmp    BYTE PTR [rsp+0x38],0x0
    0x2068fe5: jne    206916f
    0x2068feb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2068ff0: mov    rdi,rax
    0x2068ff3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2068ff8: lea    rdi,[rax+0x588]
    0x2068fff: mov    rax,QWORD PTR [rsp+0x28]
    0x2069004: mov    rsi,QWORD PTR [rax]
    0x2069007: mov    ecx,0x8
    0x206900c: mov    rdx,QWORD PTR [rsp+0x50]
    0x2069011: mov    r8,r14
    0x2069014: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2069019: jmp    20691dc
    0x206901e: cmp    BYTE PTR [rsp+0x38],0x0
    0x2069023: jne    206906a
    0x2069025: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206902a: mov    rdi,rax
    0x206902d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2069032: mov    rbx,rax
    0x2069035: mov    rax,QWORD PTR [rsp+0x28]
    0x206903a: mov    rbp,QWORD PTR [rax]
    0x206903d: xor    edi,edi
    0x206903f: mov    esi,DWORD PTR [rsp+0x1c]
    0x2069043: mov    edx,r12d
    0x2069046: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x206904b: add    rbx,0x588
    0x2069052: mov    ecx,0x1
    0x2069057: mov    rdi,rbx
    0x206905a: mov    rsi,rbp
    0x206905d: mov    rdx,QWORD PTR [rsp+0x50]
    0x2069062: mov    r8,rax
    0x2069065: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x206906a: mov    ebp,0x1
    0x206906f: mov    edi,0x1
    0x2069074: xor    r8d,r8d
    0x2069077: mov    esi,DWORD PTR [rsp+0x1c]
    0x206907b: mov    edx,r12d
    0x206907e: mov    rcx,QWORD PTR [rsp+0x58]
    0x2069083: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2069088: jmp    20691ee
    0x206908d: lea    rsi,[rsp+0x88]
    0x2069095: mov    rdi,r14
    0x2069098: call   1ead140 <GameCore::Diplomacy::Deal::Instance::operator=(GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x206909d: lea    rdi,[rsp+0xc0]
    0x20690a5: mov    esi,0x32
    0x20690aa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20690af: lea    rdi,[rsp+0xb8]
    0x20690b7: lea    rsi,[rsp+0x80]
    0x20690bf: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20690c4: mov    DWORD PTR [rsp],0x0
    0x20690cb: lea    rdx,[rsp+0xc0]
    0x20690d3: lea    rcx,[rsp+0xb8]
    0x20690db: xor    r8d,r8d
    0x20690de: mov    rdi,QWORD PTR [rsp+0x40]
    0x20690e3: mov    rsi,r14
    0x20690e6: mov    r9d,r12d
    0x20690e9: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x20690ee: test   al,al
    0x20690f0: je     2069147
    0x20690f2: mov    edi,0x3
    0x20690f7: xor    r8d,r8d
    0x20690fa: mov    esi,ebp
    0x20690fc: mov    edx,ebx
    0x20690fe: mov    rcx,QWORD PTR [rsp+0x58]
    0x2069103: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2069108: cmp    eax,0x1
    0x206910b: je     206916f
    0x206910d: cmp    BYTE PTR [rsp+0x38],0x0
    0x2069112: jne    206916f
    0x2069114: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2069119: mov    rdi,rax
    0x206911c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2069121: lea    rdi,[rax+0x588]
    0x2069128: mov    rax,QWORD PTR [rsp+0x28]
    0x206912d: mov    rsi,QWORD PTR [rax]
    0x2069130: mov    ecx,0x8
    0x2069135: mov    rdx,QWORD PTR [rsp+0x50]
    0x206913a: mov    r8,r14
    0x206913d: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2069142: jmp    20691dc
    0x2069147: lea    rsi,[rsp+0x88]
    0x206914f: mov    rdi,r14
    0x2069152: call   1ead140 <GameCore::Diplomacy::Deal::Instance::operator=(GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2069157: mov    edi,0xa
    0x206915c: xor    r8d,r8d
    0x206915f: mov    esi,ebp
    0x2069161: mov    edx,ebx
    0x2069163: mov    rcx,QWORD PTR [rsp+0x58]
    0x2069168: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x206916d: jmp    2069174
    0x206916f: cmp    eax,0x1
    0x2069172: jne    20691dc
    0x2069174: lea    rdi,[rsp+0x88]
    0x206917c: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2069181: lea    rdi,[rsp+0x88]
    0x2069189: xor    esi,esi
    0x206918b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2069190: lea    rdi,[rsp+0x20]
    0x2069195: lea    rsi,[rsp+0x88]
    0x206919d: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20691a2: movzx  ebp,al
    0x20691a5: or     ebp,0x2
    0x20691a8: cmp    BYTE PTR [rsp+0x38],0x0
    0x20691ad: jne    20691ee
    0x20691af: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20691b4: mov    rdi,rax
    0x20691b7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20691bc: lea    rdi,[rax+0x588]
    0x20691c3: mov    rax,QWORD PTR [rsp+0x28]
    0x20691c8: mov    rsi,QWORD PTR [rax]
    0x20691cb: mov    rdx,QWORD PTR [rsp+0x50]
    0x20691d0: mov    ecx,ebp
    0x20691d2: mov    r8,r14
    0x20691d5: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x20691da: jmp    20691ee
    0x20691dc: lea    rdi,[rsp+0x88]
    0x20691e4: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x20691e9: mov    ebp,0x8
    0x20691ee: lea    rdi,[rsp+0x120]
    0x20691f6: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x20691fb: mov    eax,ebp
    0x20691fd: add    rsp,0x148
    0x2069204: pop    rbx
    0x2069205: pop    r12
    0x2069207: pop    r13
    0x2069209: pop    r14
    0x206920b: pop    r15
    0x206920d: pop    rbp
    0x206920e: ret
    0x206920f: xor    edi,edi
    0x2069211: mov    r13b,0x1
    0x2069214: xor    esi,esi
    0x2069216: mov    DWORD PTR [rsp+0x30],0x0
    0x206921e: mov    cl,0x1
    0x2069220: mov    r15d,DWORD PTR [rsp+0x1c]
    0x2069225: jmp    2068c8b
    0x206922a: test   al,al
    0x206922c: setne  r13b
    0x2069230: xor    al,0x1
    0x2069232: xor    edi,edi
    0x2069234: xor    esi,esi
    0x2069236: mov    DWORD PTR [rsp+0x30],eax
    0x206923a: jmp    2068c89
    0x206923f: jmp    2069265
    0x2069241: jmp    2069265
    0x2069243: jmp    2069265
    0x2069245: jmp    20692ab
    0x2069247: jmp    20692ab
    0x2069249: jmp    20692ab
    0x206924b: jmp    20692ab
    0x206924d: jmp    20692ab
    0x206924f: jmp    20692ab
    0x2069251: jmp    20692ab
    0x2069253: jmp    20692ab
    0x2069255: jmp    20692ab
    0x2069257: jmp    20692ab
    0x2069259: jmp    20692ab
    0x206925b: jmp    20692ab
    0x206925d: jmp    20692ab
    0x206925f: jmp    20692ab
    0x2069261: jmp    20692ab
    0x2069263: jmp    20692ab
    0x2069265: mov    rbx,rax
    0x2069268: lea    rdi,[rsp+0x88]
    0x2069270: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2069275: jmp    20692c0
    0x2069277: jmp    20692ab
    0x2069279: jmp    20692ab
    0x206927b: jmp    20692ab
    0x206927d: jmp    20692ab
    0x206927f: jmp    20692ab
    0x2069281: jmp    20692ab
    0x2069283: jmp    20692ab
    0x2069285: jmp    20692ab
    0x2069287: jmp    20692ab
    0x2069289: jmp    20692ab
    0x206928b: jmp    20692ab
    0x206928d: jmp    20692ab
    0x206928f: jmp    20692ab
    0x2069291: jmp    20692ab
    0x2069293: jmp    20692ab
    0x2069295: jmp    20692ab
    0x2069297: jmp    20692ab
    0x2069299: jmp    20692ab
    0x206929b: jmp    20692ab
    0x206929d: jmp    20692ab
    0x206929f: jmp    20692ab
    0x20692a1: jmp    20692ab
    0x20692a3: jmp    20692ab
    0x20692a5: jmp    20692b0
    0x20692a7: jmp    20692ab
    0x20692a9: jmp    20692ab
    0x20692ab: mov    rbx,rax
    0x20692ae: jmp    20692c0
    0x20692b0: mov    rbx,rax
    0x20692b3: lea    rdi,[rsp+0x88]
    0x20692bb: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20692c0: lea    rdi,[rsp+0x120]
    0x20692c8: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x20692cd: mov    rdi,rbx
    0x20692d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2067fd0";
}
// XP2 pending 0x20692e0
GameCore::Diplomacy::Deal::ProposalAction c6::city_transfer::Diplomacy::ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer) {
    /* XP2 assembly
    0x20692e0: push   rbp
    0x20692e1: push   r15
    0x20692e3: push   r14
    0x20692e5: push   r13
    0x20692e7: push   r12
    0x20692e9: push   rbx
    0x20692ea: sub    rsp,0x28
    0x20692ee: mov    ebp,edx
    0x20692f0: mov    r13,rsi
    0x20692f3: mov    r12,rdi
    0x20692f6: mov    rdi,r13
    0x20692f9: call   1ec6170 <GameCore::Diplomacy::Action::Instance::GetType() const@plt>
    0x20692fe: mov    r14d,0x1
    0x2069304: mov    ebx,0xffffffff
    0x2069309: cmp    eax,0xe7bac8f0
    0x206930e: jg     206932e
    0x2069310: cmp    eax,0xb4f9542d
    0x2069315: je     2069380
    0x2069317: cmp    eax,0xc08d3473
    0x206931c: je     2069392
    0x206931e: cmp    eax,0xc0b4a8bf
    0x2069323: jne    206939b
    0x2069325: mov    rax,QWORD PTR [rip+0x1ab236c]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x206932c: jmp    2069399
    0x206932e: cmp    eax,0xe7bac8f1
    0x2069333: je     2069389
    0x2069335: cmp    eax,0xf46727f
    0x206933a: je     206963f
    0x2069340: cmp    eax,0x7a5c1020
    0x2069345: jne    206939b
    0x2069347: mov    rdi,r13
    0x206934a: call   1f3e520 <GameCore::Diplomacy::Action::Instance::GetSubType() const@plt>
    0x206934f: cmp    eax,0xef5ea8c0
    0x2069354: jle    20696ca
    0x206935a: cmp    eax,0xef5ea8c1
    0x206935f: je     206971b
    0x2069365: cmp    eax,0xfadf5055
    0x206936a: je     2069727
    0x2069370: cmp    eax,0x1347b09f
    0x2069375: jne    206939b
    0x2069377: mov    rax,QWORD PTR [rip+0x1a9cb6a]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x206937e: jmp    2069399
    0x2069380: mov    rax,QWORD PTR [rip+0x1ab3a09]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x2069387: jmp    2069399
    0x2069389: mov    rax,QWORD PTR [rip+0x1aa0868]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2069390: jmp    2069399
    0x2069392: mov    rax,QWORD PTR [rip+0x1aaa877]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2069399: mov    ebx,DWORD PTR [rax]
    0x206939b: mov    DWORD PTR [rsp+0x4],0x0
    0x20693a3: lea    r15,[r12+0xad0]
    0x20693ab: mov    rdi,r13
    0x20693ae: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x20693b3: mov    rdi,r15
    0x20693b6: mov    esi,eax
    0x20693b8: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x20693bd: mov    rdi,rax
    0x20693c0: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20693c5: test   al,al
    0x20693c7: je     2069516
    0x20693cd: cmp    ebx,0xffffffff
    0x20693d0: je     206962d
    0x20693d6: mov    DWORD PTR [rsp+0xc],ebp
    0x20693da: mov    DWORD PTR [rsp+0x8],r14d
    0x20693df: mov    QWORD PTR [rsp+0x10],r12
    0x20693e4: lea    rbp,[r12+0x2d38]
    0x20693ec: mov    rdi,r13
    0x20693ef: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x20693f4: mov    rdi,rbp
    0x20693f7: mov    esi,eax
    0x20693f9: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x20693fe: mov    rbp,rax
    0x2069401: mov    rdi,rbp
    0x2069404: call   1e7b620 <GameCore::AI::DiplomaticState::GetAllowedActions() const@plt>
    0x2069409: mov    r14,rax
    0x206940c: mov    rdi,r14
    0x206940f: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x2069414: mov    r12,rax
    0x2069417: mov    rdi,r14
    0x206941a: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x206941f: cmp    r12,rax
    0x2069422: je     206943f
    0x2069424: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2069430: cmp    DWORD PTR [r12],ebx
    0x2069434: je     206943f
    0x2069436: add    r12,0x4
    0x206943a: cmp    rax,r12
    0x206943d: jne    2069430
    0x206943f: mov    rdi,r14
    0x2069442: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x2069447: cmp    r12,rax
    0x206944a: mov    r12,QWORD PTR [rsp+0x10]
    0x206944f: jne    20694a7
    0x2069451: mov    rdi,rbp
    0x2069454: call   1f66d20 <GameCore::AI::DiplomaticState::GetResponseActions() const@plt>
    0x2069459: mov    r14,rax
    0x206945c: mov    rdi,r14
    0x206945f: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x2069464: mov    rbp,rax
    0x2069467: mov    rdi,r14
    0x206946a: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x206946f: cmp    rbp,rax
    0x2069472: je     206948e
    0x2069474: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2069480: cmp    DWORD PTR [rbp+0x0],ebx
    0x2069483: je     206948e
    0x2069485: add    rbp,0x4
    0x2069489: cmp    rax,rbp
    0x206948c: jne    2069480
    0x206948e: mov    rdi,r14
    0x2069491: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x2069496: cmp    rbp,rax
    0x2069499: setne  al
    0x206949c: mov    ecx,DWORD PTR [rsp+0x4]
    0x20694a0: or     cl,al
    0x20694a2: cmp    cl,0x1
    0x20694a5: jne    20694f4
    0x20694a7: mov    rdi,r13
    0x20694aa: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x20694af: mov    rdi,r15
    0x20694b2: mov    esi,eax
    0x20694b4: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x20694b9: lea    r14,[rsp+0x20]
    0x20694be: xor    ecx,ecx
    0x20694c0: xor    r8d,r8d
    0x20694c3: mov    r9d,0x1
    0x20694c9: mov    rdi,r14
    0x20694cc: mov    rsi,rax
    0x20694cf: mov    edx,ebx
    0x20694d1: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x20694d6: lea    rbp,[rsp+0x18]
    0x20694db: xor    esi,esi
    0x20694dd: mov    rdi,rbp
    0x20694e0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20694e5: mov    rdi,r14
    0x20694e8: mov    rsi,rbp
    0x20694eb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20694f0: test   al,al
    0x20694f2: je     20694fc
    0x20694f4: mov    DWORD PTR [rsp+0x8],0x2
    0x20694fc: xor    ecx,ecx
    0x20694fe: mov    rdi,r12
    0x2069501: mov    esi,DWORD PTR [rsp+0xc]
    0x2069505: mov    edx,ebx
    0x2069507: call   1ec1240 <GameCore::AI::Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, bool)@plt>
    0x206950c: mov    r14d,DWORD PTR [rsp+0x8]
    0x2069511: jmp    206962d
    0x2069516: lea    rdi,[r12+0xac0]
    0x206951e: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2069523: mov    rbx,rax
    0x2069526: mov    rdi,r13
    0x2069529: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x206952e: mov    rdi,rbx
    0x2069531: mov    esi,eax
    0x2069533: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2069538: mov    rbx,rax
    0x206953b: mov    rdi,QWORD PTR [r12+0xa0]
    0x2069543: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2069548: mov    ebp,eax
    0x206954a: mov    rdi,r13
    0x206954d: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x2069552: mov    rdi,rbx
    0x2069555: mov    esi,ebp
    0x2069557: mov    edx,eax
    0x2069559: call   1fb5a30 <GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x206955e: lea    rbp,[r12+0x2d38]
    0x2069566: mov    rdi,r13
    0x2069569: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x206956e: mov    rdi,rbp
    0x2069571: mov    esi,eax
    0x2069573: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2069578: mov    rdi,rax
    0x206957b: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x2069580: mov    r14d,0x2
    0x2069586: test   al,al
    0x2069588: jne    206962d
    0x206958e: lea    rbx,[r12+0x2d28]
    0x2069596: mov    rdi,r13
    0x2069599: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x206959e: mov    rdi,rbp
    0x20695a1: mov    esi,eax
    0x20695a3: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x20695a8: mov    rdi,rax
    0x20695ab: call   1f1e480 <GameCore::AI::DiplomaticState::GetStateIndex() const@plt>
    0x20695b0: cmp    eax,0xffffffff
    0x20695b3: jne    2069603
    0x20695b5: mov    rdi,rbx
    0x20695b8: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20695bd: mov    rbp,rax
    0x20695c0: mov    rdi,r13
    0x20695c3: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x20695c8: mov    rdi,rbp
    0x20695cb: mov    esi,eax
    0x20695cd: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20695d2: mov    r14,rax
    0x20695d5: mov    rdi,QWORD PTR [r12+0xa0]
    0x20695dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20695e2: mov    ebp,eax
    0x20695e4: mov    rdi,r13
    0x20695e7: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x20695ec: mov    ecx,0x1
    0x20695f1: mov    rdi,r14
    0x20695f4: mov    r14d,0x2
    0x20695fa: mov    esi,ebp
    0x20695fc: mov    edx,eax
    0x20695fe: call   1f265b0 <GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x2069603: mov    rdi,rbx
    0x2069606: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206960b: mov    rbx,rax
    0x206960e: mov    rdi,r13
    0x2069611: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x2069616: mov    rdi,rbx
    0x2069619: mov    esi,eax
    0x206961b: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2069620: mov    esi,0x1
    0x2069625: mov    rdi,rax
    0x2069628: call   1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    0x206962d: mov    eax,r14d
    0x2069630: add    rsp,0x28
    0x2069634: pop    rbx
    0x2069635: pop    r12
    0x2069637: pop    r13
    0x2069639: pop    r14
    0x206963b: pop    r15
    0x206963d: pop    rbp
    0x206963e: ret
    0x206963f: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2069644: mov    r15,rax
    0x2069647: mov    rdi,QWORD PTR [r12+0xa0]
    0x206964f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2069654: mov    rdi,r15
    0x2069657: mov    esi,eax
    0x2069659: mov    r15d,ebp
    0x206965c: mov    edx,ebp
    0x206965e: call   1ebe6c0 <GameCore::Game::DiplomaticRelations::GetAllianceType(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2069663: mov    ebp,eax
    0x2069665: cmp    ebp,0xffffffff
    0x2069668: je     20696e8
    0x206966a: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x206966f: mov    rdi,rax
    0x2069672: mov    esi,ebp
    0x2069674: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2069679: mov    rdi,rax
    0x206967c: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2069681: mov    r14,rax
    0x2069684: mov    rdi,r14
    0x2069687: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x206968c: mov    rbp,rax
    0x206968f: mov    rdi,r14
    0x2069692: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2069697: cmp    rbp,rax
    0x206969a: je     20696f8
    0x206969c: mov    cl,0x1
    0x206969e: mov    DWORD PTR [rsp+0x4],ecx
    0x20696a2: mov    r14d,0x1
    0x20696a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20696b0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20696b4: test   rdi,rdi
    0x20696b7: jne    206970c
    0x20696b9: add    rbp,0x8
    0x20696bd: cmp    rax,rbp
    0x20696c0: jne    20696b0
    0x20696c2: mov    ebp,r15d
    0x20696c5: jmp    20693a3
    0x20696ca: cmp    eax,0x9c55a0d8
    0x20696cf: je     2069733
    0x20696d1: cmp    eax,0xc298a89c
    0x20696d6: jne    206939b
    0x20696dc: mov    rax,QWORD PTR [rip+0x1aa30bd]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x20696e3: jmp    2069399
    0x20696e8: mov    DWORD PTR [rsp+0x4],0x0
    0x20696f0: mov    ebp,r15d
    0x20696f3: jmp    20693a3
    0x20696f8: mov    al,0x1
    0x20696fa: mov    DWORD PTR [rsp+0x4],eax
    0x20696fe: mov    r14d,0x1
    0x2069704: mov    ebp,r15d
    0x2069707: jmp    20693a3
    0x206970c: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2069711: mov    ebx,eax
    0x2069713: mov    ebp,r15d
    0x2069716: jmp    20693a3
    0x206971b: mov    rax,QWORD PTR [rip+0x1aa2a26]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x2069722: jmp    2069399
    0x2069727: mov    rax,QWORD PTR [rip+0x1aadd1a]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x206972e: jmp    2069399
    0x2069733: mov    r14d,0x2
    0x2069739: jmp    206939b
    */
    throw "TODO: reconstruct 0x20692e0";
}
// XP2 pending 0x2069740
void c6::city_transfer::Diplomacy::ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult) {
    /* XP2 assembly
    0x2069740: push   rbp
    0x2069741: push   r15
    0x2069743: push   r14
    0x2069745: push   r13
    0x2069747: push   r12
    0x2069749: push   rbx
    0x206974a: push   rax
    0x206974b: mov    r15d,ecx
    0x206974e: mov    r14d,edx
    0x2069751: mov    r12,rdi
    0x2069754: mov    rdi,rsi
    0x2069757: call   1ec6170 <GameCore::Diplomacy::Action::Instance::GetType() const@plt>
    0x206975c: mov    ebp,0xffffffff
    0x2069761: cmp    eax,0xc0b4a8be
    0x2069766: jg     206977f
    0x2069768: cmp    eax,0xb4f9542d
    0x206976d: je     2069796
    0x206976f: cmp    eax,0xc08d3473
    0x2069774: jne    20697a8
    0x2069776: mov    rax,QWORD PTR [rip+0x1aaa493]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x206977d: jmp    20697a6
    0x206977f: cmp    eax,0xc0b4a8bf
    0x2069784: je     206979f
    0x2069786: cmp    eax,0xe7bac8f1
    0x206978b: jne    20697a8
    0x206978d: mov    rax,QWORD PTR [rip+0x1aa0464]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2069794: jmp    20697a6
    0x2069796: mov    rax,QWORD PTR [rip+0x1ab35f3]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x206979d: jmp    20697a6
    0x206979f: mov    rax,QWORD PTR [rip+0x1ab1ef2]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20697a6: mov    ebp,DWORD PTR [rax]
    0x20697a8: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20697ad: mov    rdi,rax
    0x20697b0: mov    esi,ebp
    0x20697b2: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x20697b7: mov    rbx,rax
    0x20697ba: cmp    r15d,0x1
    0x20697be: jne    20697ca
    0x20697c0: cmp    ebp,0xffffffff
    0x20697c3: jne    206982f
    0x20697c5: jmp    2069853
    0x20697ca: test   rbx,rbx
    0x20697cd: je     2069812
    0x20697cf: mov    rdi,rbx
    0x20697d2: call   1ec3cb0 <GameCore::Definition::DiplomaticAction::GetCost() const@plt>
    0x20697d7: test   eax,eax
    0x20697d9: jle    2069812
    0x20697db: mov    rdi,QWORD PTR [r12+0xa0]
    0x20697e3: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x20697e8: mov    r13,rax
    0x20697eb: mov    rdi,rbx
    0x20697ee: call   1ec3cb0 <GameCore::Definition::DiplomaticAction::GetCost() const@plt>
    0x20697f3: neg    eax
    0x20697f5: mov    rbx,rsp
    0x20697f8: mov    rdi,rbx
    0x20697fb: mov    esi,eax
    0x20697fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2069802: mov    edx,0x2
    0x2069807: mov    rdi,r13
    0x206980a: mov    rsi,rbx
    0x206980d: call   1ec2450 <GameCore::AI::Economic::Spend(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE)@plt>
    0x2069812: cmp    r15d,0xc
    0x2069816: jne    20697c0
    0x2069818: cmp    ebp,0xffffffff
    0x206981b: je     20697c0
    0x206981d: mov    ecx,0x1
    0x2069822: mov    rdi,r12
    0x2069825: mov    esi,r14d
    0x2069828: mov    edx,ebp
    0x206982a: call   1ec1240 <GameCore::AI::Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, bool)@plt>
    0x206982f: add    r12,0xac0
    0x2069836: mov    rdi,r12
    0x2069839: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206983e: mov    rdi,rax
    0x2069841: mov    esi,r14d
    0x2069844: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2069849: mov    rdi,rax
    0x206984c: mov    esi,ebp
    0x206984e: call   1ea2380 <GameCore::AI::DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions)@plt>
    0x2069853: add    rsp,0x8
    0x2069857: pop    rbx
    0x2069858: pop    r12
    0x206985a: pop    r13
    0x206985c: pop    r14
    0x206985e: pop    r15
    0x2069860: pop    rbp
    0x2069861: ret
    */
    throw "TODO: reconstruct 0x2069740";
}
// XP2 pending 0x208ec30
const Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > & c6::city_transfer::Diplomacy::GetInfluenceModifiers() const {
    /* XP2 assembly
    0x208ec30: lea    rax,[rdi+0x61f0]
    0x208ec37: ret
    */
    throw "TODO: reconstruct 0x208ec30";
}
// XP2 pending 0x2063e00
GameCore::AI::DiplomaticActions c6::city_transfer::Diplomacy::GetBestAction(const Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const {
    /* XP2 assembly
    0x2063e00: push   rbp
    0x2063e01: push   r15
    0x2063e03: push   r14
    0x2063e05: push   r13
    0x2063e07: push   r12
    0x2063e09: push   rbx
    0x2063e0a: sub    rsp,0x18
    0x2063e0e: mov    r13,r9
    0x2063e11: mov    DWORD PTR [rsp],r8d
    0x2063e15: mov    DWORD PTR [rsp+0x4],ecx
    0x2063e19: mov    r15d,edx
    0x2063e1c: mov    r14,rsi
    0x2063e1f: mov    rbx,rdi
    0x2063e22: lea    rbp,[rsp+0x10]
    0x2063e27: xor    esi,esi
    0x2063e29: mov    rdi,rbp
    0x2063e2c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063e31: test   r13,r13
    0x2063e34: cmove  r13,rbp
    0x2063e38: mov    rsi,QWORD PTR [rip+0x1aa8549]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2063e3f: mov    rdi,r13
    0x2063e42: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2063e47: add    rbx,0xad0
    0x2063e4e: mov    rdi,rbx
    0x2063e51: mov    esi,r15d
    0x2063e54: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2063e59: mov    r12,rax
    0x2063e5c: mov    rdi,r12
    0x2063e5f: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2063e64: mov    r15d,0xffffffff
    0x2063e6a: test   al,al
    0x2063e6c: je     2063efb
    0x2063e72: mov    rdi,r14
    0x2063e75: call   1ede570 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2063e7a: mov    rbp,rax
    0x2063e7d: mov    rdi,r14
    0x2063e80: call   1fa3770 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063e85: mov    rbx,rax
    0x2063e88: cmp    rbp,rbx
    0x2063e8b: je     2063efb
    0x2063e8d: mov    r15d,0xffffffff
    0x2063e93: lea    r14,[rsp+0x8]
    0x2063e98: movzx  eax,BYTE PTR [rsp]
    0x2063e9c: mov    DWORD PTR [rsp],eax
    0x2063e9f: nop
    0x2063ea0: mov    edx,DWORD PTR [rbp+0x0]
    0x2063ea3: cmp    edx,0xffffffff
    0x2063ea6: je     2063ef2
    0x2063ea8: xor    ecx,ecx
    0x2063eaa: xor    r8d,r8d
    0x2063ead: xor    r9d,r9d
    0x2063eb0: mov    rdi,r14
    0x2063eb3: mov    rsi,r12
    0x2063eb6: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2063ebb: mov    rdi,r14
    0x2063ebe: mov    rsi,r13
    0x2063ec1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2063ec6: test   al,al
    0x2063ec8: je     2063ef2
    0x2063eca: cmp    BYTE PTR [rsp+0x4],0x0
    0x2063ecf: je     2063ee3
    0x2063ed1: mov    esi,DWORD PTR [rbp+0x0]
    0x2063ed4: mov    rdi,r12
    0x2063ed7: mov    edx,DWORD PTR [rsp]
    0x2063eda: call   1f30390 <GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions, bool) const@plt>
    0x2063edf: test   al,al
    0x2063ee1: je     2063ef2
    0x2063ee3: mov    rdi,r13
    0x2063ee6: mov    rsi,r14
    0x2063ee9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2063eee: mov    r15d,DWORD PTR [rbp+0x0]
    0x2063ef2: add    rbp,0x4
    0x2063ef6: cmp    rbx,rbp
    0x2063ef9: jne    2063ea0
    0x2063efb: mov    eax,r15d
    0x2063efe: add    rsp,0x18
    0x2063f02: pop    rbx
    0x2063f03: pop    r12
    0x2063f05: pop    r13
    0x2063f07: pop    r14
    0x2063f09: pop    r15
    0x2063f0b: pop    rbp
    0x2063f0c: ret
    */
    throw "TODO: reconstruct 0x2063e00";
}
// XP2 pending 0x2063f10
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int, eastl::allocator> * invalidDealItems) const {
    /* XP2 assembly
    0x2063f10: push   rbp
    0x2063f11: push   r15
    0x2063f13: push   r14
    0x2063f15: push   r13
    0x2063f17: push   r12
    0x2063f19: push   rbx
    0x2063f1a: sub    rsp,0x68
    0x2063f1e: mov    QWORD PTR [rsp+0x28],rcx
    0x2063f23: mov    r13,rdx
    0x2063f26: mov    rbx,rsi
    0x2063f29: mov    r14,rdi
    0x2063f2c: lea    rdi,[rsp+0x18]
    0x2063f31: xor    r12d,r12d
    0x2063f34: xor    esi,esi
    0x2063f36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063f3b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2063f40: mov    rbp,rax
    0x2063f43: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2063f4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063f4f: mov    rdi,r13
    0x2063f52: mov    esi,eax
    0x2063f54: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2063f59: mov    rdi,rbp
    0x2063f5c: mov    esi,eax
    0x2063f5e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2063f63: mov    rbp,rax
    0x2063f66: mov    QWORD PTR [rsp+0x20],rbx
    0x2063f6b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2063f72: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2063f77: mov    rbx,rax
    0x2063f7a: mov    rdi,rbp
    0x2063f7d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063f82: mov    rdi,rbx
    0x2063f85: mov    esi,eax
    0x2063f87: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2063f8c: test   al,al
    0x2063f8e: je     20640a5
    0x2063f94: mov    r15,QWORD PTR [rsp+0x20]
    0x2063f99: mov    rdi,QWORD PTR [r15+0xa0]
    0x2063fa0: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2063fa5: mov    rdi,rax
    0x2063fa8: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2063fad: mov    rbx,rax
    0x2063fb0: mov    rdi,rbp
    0x2063fb3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063fb8: mov    rdi,rbx
    0x2063fbb: mov    esi,eax
    0x2063fbd: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2063fc2: lea    rdi,[rsp+0x10]
    0x2063fc7: mov    rsi,rax
    0x2063fca: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x2063fcf: lea    rbx,[r15+0xad0]
    0x2063fd6: mov    rdi,rbp
    0x2063fd9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063fde: mov    rdi,rbx
    0x2063fe1: mov    esi,eax
    0x2063fe3: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2063fe8: mov    rbx,rax
    0x2063feb: mov    rdi,rbx
    0x2063fee: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2063ff3: test   al,al
    0x2063ff5: je     20640a2
    0x2063ffb: mov    rax,QWORD PTR [rip+0x1aaa84e]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2064002: mov    edx,DWORD PTR [rax]
    0x2064004: lea    rdi,[rsp+0x8]
    0x2064009: xor    ecx,ecx
    0x206400b: xor    r8d,r8d
    0x206400e: xor    r9d,r9d
    0x2064011: mov    rsi,rbx
    0x2064014: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2064019: lea    rbx,[rsp+0x60]
    0x206401e: xor    esi,esi
    0x2064020: mov    rdi,rbx
    0x2064023: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064028: lea    rdi,[rsp+0x10]
    0x206402d: mov    rsi,rbx
    0x2064030: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2064035: test   al,al
    0x2064037: je     20640a2
    0x2064039: lea    rbx,[rsp+0x58]
    0x206403e: xor    esi,esi
    0x2064040: mov    rdi,rbx
    0x2064043: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064048: lea    rdi,[rsp+0x8]
    0x206404d: mov    rsi,rbx
    0x2064050: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2064055: test   al,al
    0x2064057: je     20640a2
    0x2064059: lea    r15,[rsp+0x50]
    0x206405e: lea    rsi,[rsp+0x10]
    0x2064063: mov    rdi,r15
    0x2064066: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x206406b: lea    rbp,[rsp+0x40]
    0x2064070: mov    esi,0x2
    0x2064075: mov    rdi,rbp
    0x2064078: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206407d: lea    rbx,[rsp+0x48]
    0x2064082: lea    rsi,[rsp+0x8]
    0x2064087: mov    rdi,rbx
    0x206408a: mov    rdx,rbp
    0x206408d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2064092: mov    rdi,r15
    0x2064095: mov    rsi,rbx
    0x2064098: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x206409d: mov    r12d,eax
    0x20640a0: jmp    20640a5
    0x20640a2: xor    r12d,r12d
    0x20640a5: mov    rdi,r13
    0x20640a8: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x20640ad: mov    rbx,rax
    0x20640b0: mov    rdi,rbx
    0x20640b3: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x20640b8: mov    rbp,rax
    0x20640bb: mov    rdi,rbx
    0x20640be: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x20640c3: mov    r15,rax
    0x20640c6: cmp    rbp,r15
    0x20640c9: mov    QWORD PTR [rsp+0x30],r14
    0x20640ce: je     206416b
    0x20640d4: mov    QWORD PTR [rsp+0x38],r13
    0x20640d9: xor    r14d,r14d
    0x20640dc: movzx  ebx,r12b
    0x20640e0: lea    r12,[rsp+0x10]
    0x20640e5: lea    r13,[rsp+0x18]
    0x20640ea: nop    WORD PTR [rax+rax*1+0x0]
    0x20640f0: mov    rdx,QWORD PTR [rbp+0x0]
    0x20640f4: test   rdx,rdx
    0x20640f7: je     2064160
    0x20640f9: mov    rdi,r12
    0x20640fc: mov    rsi,QWORD PTR [rsp+0x20]
    0x2064101: mov    ecx,ebx
    0x2064103: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2064108: mov    rdi,r13
    0x206410b: mov    rsi,r12
    0x206410e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2064113: cmp    QWORD PTR [rsp+0x28],0x0
    0x2064119: je     2064160
    0x206411b: mov    rdi,r12
    0x206411e: mov    rsi,QWORD PTR [rip+0x1aa8263]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2064125: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x206412a: test   al,al
    0x206412c: je     2064160
    0x206412e: mov    rdi,QWORD PTR [rsp+0x38]
    0x2064133: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2064138: mov    rdi,rax
    0x206413b: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2064140: mov    rcx,rbp
    0x2064143: sub    rcx,rax
    0x2064146: shr    rcx,0x3
    0x206414a: mov    DWORD PTR [rsp+0x8],ecx
    0x206414e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2064153: lea    rsi,[rsp+0x8]
    0x2064158: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x206415d: mov    r14b,0x1
    0x2064160: add    rbp,0x8
    0x2064164: cmp    r15,rbp
    0x2064167: jne    20640f0
    0x2064169: jmp    206416e
    0x206416b: xor    r14d,r14d
    0x206416e: test   r14b,0x1
    0x2064172: lea    rsi,[rsp+0x18]
    0x2064177: je     2064180
    0x2064179: mov    rsi,QWORD PTR [rip+0x1aa8208]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2064180: mov    rbx,QWORD PTR [rsp+0x30]
    0x2064185: mov    rdi,rbx
    0x2064188: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206418d: mov    rax,rbx
    0x2064190: add    rsp,0x68
    0x2064194: pop    rbx
    0x2064195: pop    r12
    0x2064197: pop    r13
    0x2064199: pop    r14
    0x206419b: pop    r15
    0x206419d: pop    rbp
    0x206419e: ret
    */
    throw "TODO: reconstruct 0x2063f10";
}
// XP2 pending 0x20641a0
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const {
    /* XP2 assembly
    0x20641a0: push   rbp
    0x20641a1: push   r15
    0x20641a3: push   r14
    0x20641a5: push   rbx
    0x20641a6: sub    rsp,0x28
    0x20641aa: mov    ebp,ecx
    0x20641ac: mov    rbx,rdx
    0x20641af: mov    r15,rsi
    0x20641b2: mov    r14,rdi
    0x20641b5: mov    rax,QWORD PTR [rbx]
    0x20641b8: mov    rdi,rbx
    0x20641bb: call   QWORD PTR [rax+0x58]
    0x20641be: mov    rdi,rax
    0x20641c1: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x20641c6: mov    DWORD PTR [rsp+0xc],eax
    0x20641ca: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x20641d2: mov    rax,QWORD PTR [rbx]
    0x20641d5: mov    rdi,rbx
    0x20641d8: call   QWORD PTR [rax+0x108]
    0x20641de: mov    rcx,QWORD PTR [rax]
    0x20641e1: mov    esi,0xc9f3bfe3
    0x20641e6: mov    rdi,rax
    0x20641e9: call   QWORD PTR [rcx+0x68]
    0x20641ec: test   rax,rax
    0x20641ef: je     2064205
    0x20641f1: mov    rdi,rax
    0x20641f4: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x20641f9: mov    rdi,rax
    0x20641fc: call   1ef1020 <Data::ArrayVariant::operator unsigned int() const@plt>
    0x2064201: mov    DWORD PTR [rsp+0x8],eax
    0x2064205: movzx  r9d,bpl
    0x2064209: lea    rcx,[rsp+0xc]
    0x206420e: lea    r8,[rsp+0x8]
    0x2064213: mov    rdi,r14
    0x2064216: mov    rsi,r15
    0x2064219: mov    rdx,rbx
    0x206421c: call   1e7b530 <GameCore::AI::Diplomatic::EvaluateDealItemConst(GameCore::Diplomacy::Deal::Item::Instance const&, int&, unsigned int&, bool) const@plt>
    0x2064221: mov    rax,QWORD PTR [rbx]
    0x2064224: mov    rdi,rbx
    0x2064227: call   QWORD PTR [rax+0x10]
    0x206422a: cmp    eax,0x8bbf84cc
    0x206422f: jne    2064283
    0x2064231: mov    rax,QWORD PTR [rbx]
    0x2064234: mov    rbp,QWORD PTR [rax+0x60]
    0x2064238: mov    esi,DWORD PTR [rsp+0xc]
    0x206423c: lea    r15,[rsp+0x10]
    0x2064241: mov    rdi,r15
    0x2064244: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2064249: mov    rdi,rbx
    0x206424c: mov    rsi,r15
    0x206424f: call   rbp
    0x2064251: lea    rdi,[rsp+0x10]
    0x2064256: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x206425b: cmp    DWORD PTR [rsp+0x8],0xffffffff
    0x2064260: je     2064283
    0x2064262: mov    rax,QWORD PTR [rbx]
    0x2064265: mov    rdi,rbx
    0x2064268: call   QWORD PTR [rax+0x108]
    0x206426e: mov    rcx,QWORD PTR [rax]
    0x2064271: mov    edx,DWORD PTR [rsp+0x8]
    0x2064275: mov    esi,0xc9f3bfe3
    0x206427a: mov    rdi,rax
    0x206427d: call   QWORD PTR [rcx+0x98]
    0x2064283: mov    rax,r14
    0x2064286: add    rsp,0x28
    0x206428a: pop    rbx
    0x206428b: pop    r14
    0x206428d: pop    r15
    0x206428f: pop    rbp
    0x2064290: ret
    0x2064291: mov    rbx,rax
    0x2064294: lea    rdi,[rsp+0x10]
    0x2064299: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x206429e: mov    rdi,rbx
    0x20642a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20641a0";
}
// XP2 pending 0x20642b0
GameCore::FixedPoint c6::city_transfer::Diplomacy::EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, uint & dealSecondParam, bool isEmergency) const {
    /* XP2 assembly
    0x20642b0: push   rbp
    0x20642b1: push   r15
    0x20642b3: push   r14
    0x20642b5: push   r13
    0x20642b7: push   r12
    0x20642b9: push   rbx
    0x20642ba: sub    rsp,0xf8
    0x20642c1: mov    DWORD PTR [rsp+0x2c],r9d
    0x20642c6: mov    r13,r8
    0x20642c9: mov    r14,rcx
    0x20642cc: mov    r15,rdx
    0x20642cf: mov    rbp,rsi
    0x20642d2: mov    r12,rdi
    0x20642d5: xor    esi,esi
    0x20642d7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20642dc: lea    rax,[rbp+0xa0]
    0x20642e3: mov    QWORD PTR [rsp+0x20],rax
    0x20642e8: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20642ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20642f4: mov    ebx,eax
    0x20642f6: mov    rdi,r15
    0x20642f9: mov    esi,ebx
    0x20642fb: call   1f4aad0 <GameCore::Diplomacy::Deal::Item::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2064300: lea    rdi,[rsp+0x48]
    0x2064305: mov    rsi,rbp
    0x2064308: mov    DWORD PTR [rsp+0x28],eax
    0x206430c: mov    edx,eax
    0x206430e: call   1ef8e60 <GameCore::AI::Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes) const@plt>
    0x2064313: mov    rdi,QWORD PTR [rbp+0xa0]
    0x206431a: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x206431f: lea    rdi,[rsp+0x40]
    0x2064324: mov    rsi,rax
    0x2064327: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x206432c: mov    rax,QWORD PTR [r15]
    0x206432f: mov    rdi,r15
    0x2064332: call   QWORD PTR [rax+0x10]
    0x2064335: cmp    eax,0xc03f9782
    0x206433a: mov    QWORD PTR [rsp+0x18],r12
    0x206433f: jle    2064386
    0x2064341: cmp    eax,0x5eb0df6
    0x2064346: jg     2064485
    0x206434c: cmp    eax,0xc03f9783
    0x2064351: je     2064505
    0x2064357: cmp    eax,0xd384eeb7
    0x206435c: mov    r12,QWORD PTR [rsp+0x20]
    0x2064361: jne    2064f10
    0x2064367: mov    rax,QWORD PTR [r15]
    0x206436a: mov    rdi,r15
    0x206436d: call   QWORD PTR [rax+0x18]
    0x2064370: mov    rdi,r15
    0x2064373: cmp    eax,0x1
    0x2064376: jne    20647af
    0x206437c: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2064381: jmp    20647b4
    0x2064386: cmp    eax,0x89431d84
    0x206438b: je     2064579
    0x2064391: cmp    eax,0x8bbf84cc
    0x2064396: je     206466f
    0x206439c: cmp    eax,0x9cadb110
    0x20643a1: mov    r14,QWORD PTR [rsp+0x20]
    0x20643a6: jne    2064f10
    0x20643ac: mov    rdi,r15
    0x20643af: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20643b4: cmp    eax,ebx
    0x20643b6: jne    2064a09
    0x20643bc: mov    rdi,QWORD PTR [r14]
    0x20643bf: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x20643c4: mov    rbx,rax
    0x20643c7: mov    rdi,r15
    0x20643ca: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x20643cf: mov    ebp,eax
    0x20643d1: mov    rax,QWORD PTR [r15]
    0x20643d4: mov    rdi,r15
    0x20643d7: call   QWORD PTR [rax+0x58]
    0x20643da: mov    rdi,rax
    0x20643dd: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x20643e2: mov    rdi,rbx
    0x20643e5: mov    esi,ebp
    0x20643e7: mov    edx,eax
    0x20643e9: call   1e0aef0 <GameCore::Player::Espionage::GetCapturedSpy(GameCore::PlayerTypes, int) const@plt>
    0x20643ee: mov    rbx,rax
    0x20643f1: test   rbx,rbx
    0x20643f4: je     2064f10
    0x20643fa: lea    rbp,[rsp+0xe0]
    0x2064402: mov    esi,0x1
    0x2064407: mov    rdi,rbp
    0x206440a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206440f: mov    rax,QWORD PTR [rip+0x1aa7702]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x2064416: mov    edx,DWORD PTR [rax]
    0x2064418: mov    rcx,QWORD PTR [r14]
    0x206441b: lea    r14,[rsp+0xd8]
    0x2064423: mov    r8d,0xffffffff
    0x2064429: mov    rdi,r14
    0x206442c: mov    rsi,rbp
    0x206442f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2064434: lea    r15,[rsp+0x10]
    0x2064439: movss  xmm0,DWORD PTR [rip+0xd9f48f]        # 2e038d0 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x40>
    0x2064441: mov    rdi,r15
    0x2064444: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2064449: lea    r12,[rsp+0x8]
    0x206444e: mov    rdi,r12
    0x2064451: mov    rsi,r14
    0x2064454: mov    rdx,r15
    0x2064457: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x206445c: mov    rbp,QWORD PTR [rsp+0x18]
    0x2064461: mov    rdi,rbp
    0x2064464: mov    rsi,r12
    0x2064467: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x206446c: imul   esi,DWORD PTR [rbx+0xc],0x64
    0x2064470: lea    rbx,[rsp+0x8]
    0x2064475: mov    rdi,rbx
    0x2064478: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206447d: mov    rdi,rbp
    0x2064480: jmp    2064df7
    0x2064485: cmp    eax,0x5eb0df7
    0x206448a: je     206473d
    0x2064490: cmp    eax,0x7b595c2d
    0x2064495: mov    r12,QWORD PTR [rsp+0x20]
    0x206449a: jne    2064f10
    0x20644a0: mov    rax,QWORD PTR [r15]
    0x20644a3: mov    rdi,r15
    0x20644a6: call   QWORD PTR [rax+0x58]
    0x20644a9: mov    rdi,rax
    0x20644ac: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x20644b1: mov    r14d,eax
    0x20644b4: cmp    r14d,0xffffffff
    0x20644b8: je     2064f10
    0x20644be: mov    rdi,QWORD PTR [r12]
    0x20644c2: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x20644c7: mov    r12,rax
    0x20644ca: mov    rdi,r15
    0x20644cd: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20644d2: cmp    eax,ebx
    0x20644d4: jne    2064d4b
    0x20644da: mov    rdi,rbp
    0x20644dd: mov    esi,DWORD PTR [rsp+0x28]
    0x20644e1: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x20644e6: test   al,al
    0x20644e8: je     2064f27
    0x20644ee: cmp    BYTE PTR [rsp+0x2c],0x0
    0x20644f3: jne    2064f27
    0x20644f9: mov    rsi,QWORD PTR [rip+0x1aa7e88]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2064500: jmp    2064f06
    0x2064505: mov    rax,QWORD PTR [r15]
    0x2064508: mov    rdi,r15
    0x206450b: call   QWORD PTR [rax+0x58]
    0x206450e: mov    rdi,rax
    0x2064511: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2064516: mov    ebp,eax
    0x2064518: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x206451d: mov    rdi,rax
    0x2064520: call   1e1a400 <GameCore::Congress::Manager::GetTurnsUntilNextNormalSession() const@plt>
    0x2064525: mov    r14d,eax
    0x2064528: mov    r13,QWORD PTR [rsp+0x20]
    0x206452d: mov    rdi,QWORD PTR [r13+0x0]
    0x2064531: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2064536: mov    rdi,rax
    0x2064539: mov    esi,ebp
    0x206453b: call   1f90680 <GameCore::Player::Resources::IsBannedResource(GameCore::ResourceTypes) const@plt>
    0x2064540: test   eax,eax
    0x2064542: cmove  r14d,eax
    0x2064546: mov    rdi,r15
    0x2064549: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x206454e: mov    rdi,r15
    0x2064551: cmp    eax,ebx
    0x2064553: jne    2064aec
    0x2064559: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x206455e: test   eax,eax
    0x2064560: mov    DWORD PTR [rsp+0x28],ebp
    0x2064564: lea    rdi,[rsp+0x30]
    0x2064569: je     2064e04
    0x206456f: mov    esi,0x19
    0x2064574: jmp    2064e09
    0x2064579: mov    rdi,r15
    0x206457c: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2064581: cmp    eax,ebx
    0x2064583: jne    2064bba
    0x2064589: mov    rax,QWORD PTR [r15]
    0x206458c: mov    rdi,r15
    0x206458f: call   QWORD PTR [rax+0x38]
    0x2064592: mov    ebx,eax
    0x2064594: mov    rdi,rbp
    0x2064597: call   1e49830 <GameCore::AI::Diplomatic::GetFavorTradedThisTurn() const@plt>
    0x206459c: add    eax,ebx
    0x206459e: cmp    eax,0x14
    0x20645a1: jg     20647a0
    0x20645a7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20645ac: mov    rdi,rax
    0x20645af: mov    esi,DWORD PTR [rsp+0x28]
    0x20645b3: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20645b8: mov    rdi,rax
    0x20645bb: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20645c0: mov    rdi,rax
    0x20645c3: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x20645c8: lea    rbx,[rsp+0x8]
    0x20645cd: mov    rdi,rbx
    0x20645d0: mov    rsi,rax
    0x20645d3: call   1e59960 <TrackedValue::Value() const@plt>
    0x20645d8: mov    rdi,rbx
    0x20645db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20645e0: mov    ebx,eax
    0x20645e2: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20645e7: mov    rdi,rax
    0x20645ea: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x20645ef: mov    ecx,eax
    0x20645f1: shr    ecx,0x1f
    0x20645f4: add    ecx,eax
    0x20645f6: sar    ecx,1
    0x20645f8: cmp    ebx,ecx
    0x20645fa: jg     20647a0
    0x2064600: mov    rax,QWORD PTR [r15]
    0x2064603: mov    rdi,r15
    0x2064606: call   QWORD PTR [rax+0x38]
    0x2064609: lea    rbx,[rsp+0xb0]
    0x2064611: mov    rdi,rbx
    0x2064614: mov    esi,eax
    0x2064616: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206461b: mov    rax,QWORD PTR [rip+0x1aaeb0e]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x2064622: mov    edx,DWORD PTR [rax]
    0x2064624: mov    rax,QWORD PTR [rsp+0x20]
    0x2064629: mov    rcx,QWORD PTR [rax]
    0x206462c: lea    r14,[rsp+0xa8]
    0x2064634: mov    r8d,0xffffffff
    0x206463a: mov    rdi,r14
    0x206463d: mov    rsi,rbx
    0x2064640: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2064645: lea    rbx,[rsp+0x10]
    0x206464a: mov    esi,0xa
    0x206464f: mov    rdi,rbx
    0x2064652: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064657: lea    rbp,[rsp+0x8]
    0x206465c: mov    rdi,rbp
    0x206465f: mov    rsi,r14
    0x2064662: mov    rdx,rbx
    0x2064665: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x206466a: jmp    2064d43
    0x206466f: mov    rax,QWORD PTR [r15]
    0x2064672: mov    rdi,r15
    0x2064675: call   QWORD PTR [rax+0x18]
    0x2064678: mov    edi,eax
    0x206467a: call   1ec0d60 <GameCore::AI::Diplomatic::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes)@plt>
    0x206467f: mov    r12d,eax
    0x2064682: cmp    r12d,0xffffffff
    0x2064686: je     2064f10
    0x206468c: mov    rax,QWORD PTR [rip+0x1abd82d]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2064693: cmp    r12d,DWORD PTR [rax]
    0x2064696: jne    20646e6
    0x2064698: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x206469d: mov    esi,DWORD PTR [r14]
    0x20646a0: mov    rdi,rax
    0x20646a3: call   1edb520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::Find(unsigned int) const@plt>
    0x20646a8: test   rax,rax
    0x20646ab: je     20646e6
    0x20646ad: mov    QWORD PTR [rsp+0x20],rax
    0x20646b2: mov    rdi,rax
    0x20646b5: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x20646ba: mov    rdi,rax
    0x20646bd: call   1ecc110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x20646c2: cmp    eax,0x1
    0x20646c5: jne    20646e6
    0x20646c7: mov    rdi,QWORD PTR [rsp+0x20]
    0x20646cc: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x20646d1: xor    esi,esi
    0x20646d3: mov    rdi,rax
    0x20646d6: call   1e0fc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x20646db: mov    rdi,rax
    0x20646de: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x20646e3: mov    r12d,eax
    0x20646e6: mov    rdi,r15
    0x20646e9: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20646ee: add    rbp,0xad0
    0x20646f5: mov    rdi,r15
    0x20646f8: cmp    eax,ebx
    0x20646fa: jne    2064d6d
    0x2064700: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2064705: mov    rdi,rbp
    0x2064708: mov    esi,eax
    0x206470a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x206470f: lea    rbp,[rsp+0x8]
    0x2064714: xor    r9d,r9d
    0x2064717: mov    rdi,rbp
    0x206471a: mov    rsi,rax
    0x206471d: mov    edx,r12d
    0x2064720: mov    rcx,r14
    0x2064723: mov    r8,r13
    0x2064726: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x206472b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064730: mov    rsi,rbp
    0x2064733: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2064738: jmp    2064da8
    0x206473d: mov    rdi,r15
    0x2064740: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2064745: cmp    eax,ebx
    0x2064747: jne    2064c26
    0x206474d: cmp    BYTE PTR [rsp+0x2c],0x0
    0x2064752: jne    2064ccf
    0x2064758: mov    rdi,r15
    0x206475b: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064760: test   eax,eax
    0x2064762: jle    2064ccf
    0x2064768: mov    rax,QWORD PTR [r15]
    0x206476b: mov    rdi,r15
    0x206476e: call   QWORD PTR [rax+0x38]
    0x2064771: mov    ebx,eax
    0x2064773: mov    rax,QWORD PTR [rsp+0x20]
    0x2064778: mov    rdi,QWORD PTR [rax]
    0x206477b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2064780: lea    rbp,[rsp+0x8]
    0x2064785: mov    rdi,rbp
    0x2064788: mov    rsi,rax
    0x206478b: call   1e0e300 <GameCore::Player::Treasury::GetLastIncomeExcludingTrade() const@plt>
    0x2064790: mov    rdi,rbp
    0x2064793: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2064798: cmp    ebx,eax
    0x206479a: jle    2064ccf
    0x20647a0: mov    rsi,QWORD PTR [rip+0x1aa7be1]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20647a7: mov    rdi,r12
    0x20647aa: jmp    2064f0b
    0x20647af: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20647b4: mov    r14d,eax
    0x20647b7: mov    rdi,QWORD PTR [r12]
    0x20647bb: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20647c0: mov    rdi,rax
    0x20647c3: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20647c8: mov    r13,rax
    0x20647cb: mov    rax,QWORD PTR [r15]
    0x20647ce: mov    rdi,r15
    0x20647d1: call   QWORD PTR [rax+0x58]
    0x20647d4: mov    rdi,rax
    0x20647d7: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x20647dc: lea    rbp,[rsp+0xf0]
    0x20647e4: mov    rdi,rbp
    0x20647e7: mov    esi,r14d
    0x20647ea: mov    edx,eax
    0x20647ec: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x20647f1: mov    rdi,r13
    0x20647f4: mov    rsi,rbp
    0x20647f7: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20647fc: mov    rbp,rax
    0x20647ff: test   rbp,rbp
    0x2064802: jne    2064903
    0x2064808: mov    DWORD PTR [rsp+0x5c],ebx
    0x206480c: mov    rax,QWORD PTR [r15]
    0x206480f: mov    rdi,r15
    0x2064812: call   QWORD PTR [rax+0x58]
    0x2064815: mov    rdi,rax
    0x2064818: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x206481d: lea    rbx,[rsp+0x8]
    0x2064822: mov    rdi,rbx
    0x2064825: mov    esi,r14d
    0x2064828: mov    edx,eax
    0x206482a: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x206482f: mov    rdi,rbx
    0x2064832: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2064837: test   rax,rax
    0x206483a: mov    r13d,r14d
    0x206483d: je     20648ab
    0x206483f: mov    rdi,rax
    0x2064842: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2064847: mov    rbx,rax
    0x206484a: mov    rdi,rbx
    0x206484d: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x2064852: mov    rbp,rax
    0x2064855: mov    rdi,rbx
    0x2064858: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x206485d: mov    rbx,rax
    0x2064860: cmp    rbp,rbx
    0x2064863: je     20648ab
    0x2064865: lea    r14,[rsp+0x8]
    0x206486a: nop    WORD PTR [rax+rax*1+0x0]
    0x2064870: mov    rdi,QWORD PTR [r12]
    0x2064874: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x2064879: mov    rdi,rax
    0x206487c: call   1e5b400 <GameCore::AI::Targets::EditKnowledgeBase()@plt>
    0x2064881: mov    r12,rax
    0x2064884: mov    edx,DWORD PTR [rbp+0x0]
    0x2064887: mov    rdi,r14
    0x206488a: mov    esi,r13d
    0x206488d: call   1fb84a0 <GameCore::Player::DistrictID::DistrictID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2064892: mov    rdi,r12
    0x2064895: mov    r12,QWORD PTR [rsp+0x20]
    0x206489a: mov    rsi,r14
    0x206489d: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x20648a2: add    rbp,0x4
    0x20648a6: cmp    rbx,rbp
    0x20648a9: jne    2064870
    0x20648ab: mov    rdi,QWORD PTR [r12]
    0x20648af: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20648b4: mov    rdi,rax
    0x20648b7: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20648bc: mov    rbx,rax
    0x20648bf: mov    rax,QWORD PTR [r15]
    0x20648c2: mov    rdi,r15
    0x20648c5: call   QWORD PTR [rax+0x58]
    0x20648c8: mov    rdi,rax
    0x20648cb: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x20648d0: lea    rbp,[rsp+0xe8]
    0x20648d8: mov    rdi,rbp
    0x20648db: mov    esi,r13d
    0x20648de: mov    edx,eax
    0x20648e0: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x20648e5: mov    rdi,rbx
    0x20648e8: mov    rsi,rbp
    0x20648eb: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20648f0: mov    rbp,rax
    0x20648f3: test   rbp,rbp
    0x20648f6: mov    r14d,r13d
    0x20648f9: mov    ebx,DWORD PTR [rsp+0x5c]
    0x20648fd: je     2064f10
    0x2064903: mov    rdi,r15
    0x2064906: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x206490b: cmp    eax,ebx
    0x206490d: jne    2064c9c
    0x2064913: cmp    r14d,ebx
    0x2064916: jne    2064de3
    0x206491c: mov    rdi,rbp
    0x206491f: call   1e8dd80 <GameCore::AI::CityKnowledge::IsOccupied() const@plt>
    0x2064924: test   al,al
    0x2064926: je     2064f46
    0x206492c: mov    rdx,QWORD PTR [r12]
    0x2064930: lea    rbx,[rsp+0x10]
    0x2064935: mov    rdi,rbx
    0x2064938: mov    rsi,rbp
    0x206493b: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x2064940: lea    rbp,[rsp+0x38]
    0x2064945: xor    esi,esi
    0x2064947: mov    rdi,rbp
    0x206494a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206494f: mov    rdi,rbx
    0x2064952: mov    rsi,rbp
    0x2064955: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206495a: test   al,al
    0x206495c: cmovne rbx,rbp
    0x2064960: lea    r14,[rsp+0x8]
    0x2064965: mov    rdi,r14
    0x2064968: mov    rsi,rbx
    0x206496b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064970: lea    rbp,[rsp+0x38]
    0x2064975: mov    esi,0x2
    0x206497a: mov    rdi,rbp
    0x206497d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064982: lea    rbx,[rsp+0x10]
    0x2064987: mov    rdi,rbx
    0x206498a: mov    rsi,r14
    0x206498d: mov    rdx,rbp
    0x2064990: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2064995: mov    r14,QWORD PTR [rsp+0x18]
    0x206499a: mov    rdi,r14
    0x206499d: mov    rsi,rbx
    0x20649a0: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20649a5: mov    rdi,QWORD PTR [r12]
    0x20649a9: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20649ae: mov    rdi,rax
    0x20649b1: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20649b6: mov    rdi,rax
    0x20649b9: mov    esi,DWORD PTR [rsp+0x28]
    0x20649bd: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x20649c2: lea    rbx,[rsp+0xb8]
    0x20649ca: mov    rdi,rbx
    0x20649cd: mov    rsi,rax
    0x20649d0: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x20649d5: lea    rbp,[rsp+0x10]
    0x20649da: xor    esi,esi
    0x20649dc: mov    rdi,rbp
    0x20649df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20649e4: mov    rdi,rbx
    0x20649e7: mov    rsi,rbp
    0x20649ea: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20649ef: test   al,al
    0x20649f1: je     2064f10
    0x20649f7: lea    rsi,[rsp+0x8]
    0x20649fc: mov    rdi,r14
    0x20649ff: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2064a04: jmp    2064f10
    0x2064a09: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2064a0e: mov    rbx,rax
    0x2064a11: mov    rdi,r15
    0x2064a14: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2064a19: mov    rdi,rbx
    0x2064a1c: mov    esi,eax
    0x2064a1e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2064a23: mov    rdi,rax
    0x2064a26: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2064a2b: mov    rbx,rax
    0x2064a2e: mov    rdi,r15
    0x2064a31: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2064a36: mov    ebp,eax
    0x2064a38: mov    rax,QWORD PTR [r15]
    0x2064a3b: mov    rdi,r15
    0x2064a3e: call   QWORD PTR [rax+0x58]
    0x2064a41: mov    rdi,rax
    0x2064a44: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2064a49: mov    rdi,rbx
    0x2064a4c: mov    esi,ebp
    0x2064a4e: mov    edx,eax
    0x2064a50: call   1e0aef0 <GameCore::Player::Espionage::GetCapturedSpy(GameCore::PlayerTypes, int) const@plt>
    0x2064a55: mov    rbx,rax
    0x2064a58: test   rbx,rbx
    0x2064a5b: je     2064f10
    0x2064a61: lea    rbp,[rsp+0xd0]
    0x2064a69: mov    esi,0x1
    0x2064a6e: mov    rdi,rbp
    0x2064a71: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064a76: mov    rax,QWORD PTR [rip+0x1aa709b]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x2064a7d: mov    edx,DWORD PTR [rax]
    0x2064a7f: mov    rcx,QWORD PTR [r14]
    0x2064a82: lea    r14,[rsp+0xc8]
    0x2064a8a: mov    r8d,0xffffffff
    0x2064a90: mov    rdi,r14
    0x2064a93: mov    rsi,rbp
    0x2064a96: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2064a9b: lea    r15,[rsp+0x10]
    0x2064aa0: movss  xmm0,DWORD PTR [rip+0xd9ee28]        # 2e038d0 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x40>
    0x2064aa8: mov    rdi,r15
    0x2064aab: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2064ab0: lea    r12,[rsp+0x8]
    0x2064ab5: mov    rdi,r12
    0x2064ab8: mov    rsi,r14
    0x2064abb: mov    rdx,r15
    0x2064abe: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2064ac3: mov    rbp,QWORD PTR [rsp+0x18]
    0x2064ac8: mov    rdi,rbp
    0x2064acb: mov    rsi,r12
    0x2064ace: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2064ad3: imul   esi,DWORD PTR [rbx+0xc],0x64
    0x2064ad7: lea    rbx,[rsp+0x8]
    0x2064adc: mov    rdi,rbx
    0x2064adf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064ae4: mov    rdi,rbp
    0x2064ae7: jmp    2064cc7
    0x2064aec: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064af1: test   eax,eax
    0x2064af3: je     2064b6c
    0x2064af5: mov    rdi,QWORD PTR [r13+0x0]
    0x2064af9: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2064afe: mov    edx,0x1
    0x2064b03: mov    rdi,rax
    0x2064b06: mov    esi,ebp
    0x2064b08: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x2064b0d: test   eax,eax
    0x2064b0f: je     2064b6c
    0x2064b11: mov    rdi,QWORD PTR [r13+0x0]
    0x2064b15: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2064b1a: mov    rdi,rax
    0x2064b1d: mov    esi,ebp
    0x2064b1f: call   1ed51f0 <GameCore::Player::Resources::IsNoCapResource(GameCore::ResourceTypes) const@plt>
    0x2064b24: test   eax,eax
    0x2064b26: jne    2064b6c
    0x2064b28: mov    rdi,QWORD PTR [r13+0x0]
    0x2064b2c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2064b31: mov    rcx,QWORD PTR [rip+0x1ab3870]        # 3b183a8 <GameCore::PSEUDOYIELD_RESOURCE_LUXURY-0xe83b8>
    0x2064b38: mov    edx,DWORD PTR [rcx]
    0x2064b3a: lea    r12,[rsp+0x60]
    0x2064b3f: mov    rdi,r12
    0x2064b42: mov    rsi,rax
    0x2064b45: call   1fb48d0 <GameCore::AI::GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x2064b4a: lea    rbx,[rsp+0x8]
    0x2064b4f: xor    esi,esi
    0x2064b51: mov    rdi,rbx
    0x2064b54: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064b59: mov    rdi,r12
    0x2064b5c: mov    rsi,rbx
    0x2064b5f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2064b64: test   al,al
    0x2064b66: je     2064f10
    0x2064b6c: mov    r13,QWORD PTR [r13+0x0]
    0x2064b70: mov    rax,QWORD PTR [r15]
    0x2064b73: mov    rdi,r15
    0x2064b76: call   QWORD PTR [rax+0x38]
    0x2064b79: mov    r12d,ebp
    0x2064b7c: mov    ebp,eax
    0x2064b7e: lea    rdi,[rsp+0x50]
    0x2064b83: lea    rsi,[rsp+0x48]
    0x2064b88: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064b8d: mov    rdi,r15
    0x2064b90: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064b95: mov    DWORD PTR [rsp],eax
    0x2064b98: lea    rbx,[rsp+0x8]
    0x2064b9d: mov    rdi,rbx
    0x2064ba0: mov    rsi,r13
    0x2064ba3: mov    edx,r12d
    0x2064ba6: mov    ecx,ebp
    0x2064ba8: lea    r8,[rsp+0x50]
    0x2064bad: mov    r9d,r14d
    0x2064bb0: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x2064bb5: jmp    2064cc2
    0x2064bba: mov    rax,QWORD PTR [r15]
    0x2064bbd: mov    rdi,r15
    0x2064bc0: call   QWORD PTR [rax+0x38]
    0x2064bc3: lea    rbx,[rsp+0xa0]
    0x2064bcb: mov    rdi,rbx
    0x2064bce: mov    esi,eax
    0x2064bd0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064bd5: mov    rax,QWORD PTR [rip+0x1aae554]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x2064bdc: mov    edx,DWORD PTR [rax]
    0x2064bde: mov    rax,QWORD PTR [rsp+0x20]
    0x2064be3: mov    rcx,QWORD PTR [rax]
    0x2064be6: lea    r14,[rsp+0x98]
    0x2064bee: mov    r8d,0xffffffff
    0x2064bf4: mov    rdi,r14
    0x2064bf7: mov    rsi,rbx
    0x2064bfa: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2064bff: lea    rbx,[rsp+0x10]
    0x2064c04: mov    esi,0x5
    0x2064c09: mov    rdi,rbx
    0x2064c0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064c11: lea    rbp,[rsp+0x8]
    0x2064c16: mov    rdi,rbp
    0x2064c19: mov    rsi,r14
    0x2064c1c: mov    rdx,rbx
    0x2064c1f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2064c24: jmp    2064c91
    0x2064c26: mov    rax,QWORD PTR [r15]
    0x2064c29: mov    rdi,r15
    0x2064c2c: call   QWORD PTR [rax+0x38]
    0x2064c2f: lea    rbx,[rsp+0x70]
    0x2064c34: mov    rdi,rbx
    0x2064c37: mov    esi,eax
    0x2064c39: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064c3e: mov    rax,QWORD PTR [rip+0x1aa7dbb]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2064c45: mov    edx,DWORD PTR [rax]
    0x2064c47: mov    rax,QWORD PTR [rsp+0x20]
    0x2064c4c: mov    rcx,QWORD PTR [rax]
    0x2064c4f: lea    r14,[rsp+0x78]
    0x2064c54: mov    rdi,r14
    0x2064c57: mov    rsi,rbx
    0x2064c5a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2064c5f: lea    rbx,[rsp+0x68]
    0x2064c64: lea    rsi,[rsp+0x48]
    0x2064c69: mov    rdi,rbx
    0x2064c6c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064c71: mov    rdi,r15
    0x2064c74: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064c79: lea    rbp,[rsp+0x8]
    0x2064c7e: xor    ecx,ecx
    0x2064c80: mov    rdi,rbp
    0x2064c83: mov    rsi,r14
    0x2064c86: mov    rdx,rbx
    0x2064c89: mov    r8d,eax
    0x2064c8c: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x2064c91: mov    rdi,r12
    0x2064c94: mov    rsi,rbp
    0x2064c97: jmp    2064f0b
    0x2064c9c: mov    rax,QWORD PTR [r15]
    0x2064c9f: mov    rdi,r15
    0x2064ca2: call   QWORD PTR [rax+0x18]
    0x2064ca5: cmp    eax,0x1
    0x2064ca8: je     2064f10
    0x2064cae: mov    rdx,QWORD PTR [r12]
    0x2064cb2: lea    rbx,[rsp+0x8]
    0x2064cb7: mov    rdi,rbx
    0x2064cba: mov    rsi,rbp
    0x2064cbd: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x2064cc2: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064cc7: mov    rsi,rbx
    0x2064cca: jmp    2064f0b
    0x2064ccf: mov    rax,QWORD PTR [r15]
    0x2064cd2: mov    rdi,r15
    0x2064cd5: call   QWORD PTR [rax+0x38]
    0x2064cd8: lea    rbx,[rsp+0x88]
    0x2064ce0: mov    rdi,rbx
    0x2064ce3: mov    esi,eax
    0x2064ce5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064cea: mov    rax,QWORD PTR [rip+0x1aa7d0f]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2064cf1: mov    edx,DWORD PTR [rax]
    0x2064cf3: mov    rax,QWORD PTR [rsp+0x20]
    0x2064cf8: mov    rcx,QWORD PTR [rax]
    0x2064cfb: lea    r14,[rsp+0x90]
    0x2064d03: mov    rdi,r14
    0x2064d06: mov    rsi,rbx
    0x2064d09: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2064d0e: lea    rbx,[rsp+0x80]
    0x2064d16: lea    rsi,[rsp+0x40]
    0x2064d1b: mov    rdi,rbx
    0x2064d1e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064d23: mov    rdi,r15
    0x2064d26: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064d2b: lea    rbp,[rsp+0x8]
    0x2064d30: xor    ecx,ecx
    0x2064d32: mov    rdi,rbp
    0x2064d35: mov    rsi,r14
    0x2064d38: mov    rdx,rbx
    0x2064d3b: mov    r8d,eax
    0x2064d3e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x2064d43: mov    rdi,r12
    0x2064d46: jmp    2064f91
    0x2064d4b: lea    rbp,[rsp+0x8]
    0x2064d50: xor    ecx,ecx
    0x2064d52: mov    rdi,rbp
    0x2064d55: mov    rsi,r12
    0x2064d58: mov    edx,r14d
    0x2064d5b: call   1e153e0 <GameCore::AI::CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex, bool) const@plt>
    0x2064d60: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064d65: mov    rsi,rbp
    0x2064d68: jmp    2064f0b
    0x2064d6d: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2064d72: mov    rdi,rbp
    0x2064d75: mov    esi,eax
    0x2064d77: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2064d7c: lea    rbp,[rsp+0x8]
    0x2064d81: mov    r9d,0x1
    0x2064d87: mov    rdi,rbp
    0x2064d8a: mov    rsi,rax
    0x2064d8d: mov    edx,r12d
    0x2064d90: mov    rcx,r14
    0x2064d93: mov    r8,r13
    0x2064d96: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2064d9b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064da0: mov    rsi,rbp
    0x2064da3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2064da8: mov    rax,QWORD PTR [r15]
    0x2064dab: mov    rdi,r15
    0x2064dae: call   QWORD PTR [rax+0x80]
    0x2064db4: test   al,al
    0x2064db6: je     2064f10
    0x2064dbc: lea    rbx,[rsp+0x8]
    0x2064dc1: movss  xmm0,DWORD PTR [rip+0xd9758b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2064dc9: mov    rdi,rbx
    0x2064dcc: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2064dd1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064dd6: mov    rsi,rbx
    0x2064dd9: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2064dde: jmp    2064f10
    0x2064de3: lea    rbx,[rsp+0x8]
    0x2064de8: xor    esi,esi
    0x2064dea: mov    rdi,rbx
    0x2064ded: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064df2: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064df7: mov    rsi,rbx
    0x2064dfa: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2064dff: jmp    2064f10
    0x2064e04: mov    esi,0x5
    0x2064e09: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064e0e: lea    r12,[rsp+0x10]
    0x2064e13: mov    esi,0xffffffff
    0x2064e18: mov    rdi,r12
    0x2064e1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064e20: lea    rbp,[rsp+0x8]
    0x2064e25: lea    rsi,[rsp+0x30]
    0x2064e2a: mov    rdi,rbp
    0x2064e2d: mov    rdx,r12
    0x2064e30: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2064e35: mov    r13,QWORD PTR [r13+0x0]
    0x2064e39: mov    rax,QWORD PTR [r15]
    0x2064e3c: mov    rdi,r15
    0x2064e3f: call   QWORD PTR [rax+0x38]
    0x2064e42: mov    ebx,eax
    0x2064e44: neg    ebx
    0x2064e46: lea    rdi,[rsp+0x58]
    0x2064e4b: lea    rsi,[rsp+0x40]
    0x2064e50: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064e55: mov    rdi,r15
    0x2064e58: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064e5d: mov    DWORD PTR [rsp],eax
    0x2064e60: lea    r12,[rsp+0x38]
    0x2064e65: mov    rdi,r12
    0x2064e68: mov    rsi,r13
    0x2064e6b: mov    edx,DWORD PTR [rsp+0x28]
    0x2064e6f: mov    ecx,ebx
    0x2064e71: lea    r8,[rsp+0x58]
    0x2064e76: mov    r9d,r14d
    0x2064e79: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x2064e7e: mov    rdi,r12
    0x2064e81: mov    rsi,rbp
    0x2064e84: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2064e89: test   al,al
    0x2064e8b: cmovne rbp,r12
    0x2064e8f: lea    rdi,[rsp+0x10]
    0x2064e94: mov    rsi,rbp
    0x2064e97: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2064e9c: mov    rdi,r15
    0x2064e9f: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2064ea4: test   eax,eax
    0x2064ea6: jle    2064f01
    0x2064ea8: cmp    BYTE PTR [rsp+0x2c],0x0
    0x2064ead: jne    2064f01
    0x2064eaf: mov    rax,QWORD PTR [rsp+0x20]
    0x2064eb4: mov    rdi,QWORD PTR [rax]
    0x2064eb7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2064ebc: mov    rbx,rax
    0x2064ebf: mov    rax,QWORD PTR [r15]
    0x2064ec2: mov    rdi,r15
    0x2064ec5: call   QWORD PTR [rax+0x58]
    0x2064ec8: mov    rdi,rax
    0x2064ecb: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2064ed0: xor    edx,edx
    0x2064ed2: mov    ecx,0x1
    0x2064ed7: mov    rdi,rbx
    0x2064eda: mov    esi,eax
    0x2064edc: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2064ee1: mov    ebx,eax
    0x2064ee3: mov    rax,QWORD PTR [r15]
    0x2064ee6: mov    rdi,r15
    0x2064ee9: call   QWORD PTR [rax+0x38]
    0x2064eec: cmp    ebx,eax
    0x2064eee: jne    2064f01
    0x2064ef0: mov    rsi,QWORD PTR [rip+0x1aa7491]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2064ef7: lea    rdi,[rsp+0x10]
    0x2064efc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2064f01: lea    rsi,[rsp+0x10]
    0x2064f06: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064f0b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2064f10: mov    rax,QWORD PTR [rsp+0x18]
    0x2064f15: add    rsp,0xf8
    0x2064f1c: pop    rbx
    0x2064f1d: pop    r12
    0x2064f1f: pop    r13
    0x2064f21: pop    r14
    0x2064f23: pop    r15
    0x2064f25: pop    rbp
    0x2064f26: ret
    0x2064f27: lea    rbp,[rsp+0x8]
    0x2064f2c: mov    ecx,0x1
    0x2064f31: mov    rdi,rbp
    0x2064f34: mov    rsi,r12
    0x2064f37: mov    edx,r14d
    0x2064f3a: call   1e153e0 <GameCore::AI::CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex, bool) const@plt>
    0x2064f3f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2064f44: jmp    2064f91
    0x2064f46: cmp    BYTE PTR [rsp+0x2c],0x0
    0x2064f4b: mov    rbx,QWORD PTR [rsp+0x18]
    0x2064f50: je     2064f9e
    0x2064f52: mov    rdx,QWORD PTR [r12]
    0x2064f56: lea    r14,[rsp+0xc0]
    0x2064f5e: mov    rdi,r14
    0x2064f61: mov    rsi,rbp
    0x2064f64: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x2064f69: lea    r15,[rsp+0x10]
    0x2064f6e: mov    esi,0xa
    0x2064f73: mov    rdi,r15
    0x2064f76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064f7b: lea    rbp,[rsp+0x8]
    0x2064f80: mov    rdi,rbp
    0x2064f83: mov    rsi,r14
    0x2064f86: mov    rdx,r15
    0x2064f89: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2064f8e: mov    rdi,rbx
    0x2064f91: mov    rsi,rbp
    0x2064f94: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2064f99: jmp    2064f10
    0x2064f9e: mov    rsi,QWORD PTR [rip+0x1aa73e3]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2064fa5: mov    rdi,rbx
    0x2064fa8: jmp    2064f0b
    */
    throw "TODO: reconstruct 0x20642b0";
}
// XP2 pending 0x2064fb0
GameCore::AI::TradeItemDesirability c6::city_transfer::Diplomacy::EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const {
    /* XP2 assembly
    0x2064fb0: push   rbp
    0x2064fb1: push   r15
    0x2064fb3: push   r14
    0x2064fb5: push   r13
    0x2064fb7: push   r12
    0x2064fb9: push   rbx
    0x2064fba: sub    rsp,0x88
    0x2064fc1: mov    r12,rsi
    0x2064fc4: mov    r15,rdi
    0x2064fc7: mov    rdi,rsp
    0x2064fca: mov    esi,0x1
    0x2064fcf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2064fd4: mov    rdi,QWORD PTR [r15+0xa0]
    0x2064fdb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2064fe0: mov    rdi,r12
    0x2064fe3: mov    esi,eax
    0x2064fe5: call   1f4aad0 <GameCore::Diplomacy::Deal::Item::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2064fea: lea    rdi,[rsp+0x80]
    0x2064ff2: mov    rsi,r15
    0x2064ff5: mov    edx,eax
    0x2064ff7: call   1ef8e60 <GameCore::AI::Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes) const@plt>
    0x2064ffc: mov    rdi,QWORD PTR [r15+0xa0]
    0x2065003: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2065008: lea    rdi,[rsp+0x28]
    0x206500d: mov    rsi,rax
    0x2065010: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2065015: mov    rax,QWORD PTR [r12]
    0x2065019: mov    rdi,r12
    0x206501c: call   QWORD PTR [rax+0x10]
    0x206501f: cmp    eax,0xc03f9782
    0x2065024: jle    2065054
    0x2065026: cmp    eax,0x5eb0df6
    0x206502b: jg     20650d2
    0x2065031: cmp    eax,0xc03f9783
    0x2065036: je     20652a5
    0x206503c: cmp    eax,0xd384eeb7
    0x2065041: jne    20653c2
    0x2065047: mov    rdi,rsp
    0x206504a: mov    esi,0x3e8
    0x206504f: jmp    20653bd
    0x2065054: cmp    eax,0x89431d84
    0x2065059: je     20652f4
    0x206505f: cmp    eax,0x8bbf84cc
    0x2065064: je     20653b5
    0x206506a: cmp    eax,0x9cadb110
    0x206506f: jne    20653c2
    0x2065075: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x206507a: mov    rcx,QWORD PTR [rip+0x1aa6a97]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x2065081: mov    esi,DWORD PTR [rcx]
    0x2065083: mov    rdi,rax
    0x2065086: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x206508b: mov    rdi,rax
    0x206508e: call   1e366c0 <GameCore::Definition::PseudoYield::GetDefaultValue() const@plt>
    0x2065093: mulss  xmm0,DWORD PTR [rip+0xd9e835]        # 2e038d0 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x40>
    0x206509b: lea    r14,[rsp+0x10]
    0x20650a0: mov    rdi,r14
    0x20650a3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20650a8: lea    rbp,[rsp+0x8]
    0x20650ad: mov    esi,0x64
    0x20650b2: mov    rdi,rbp
    0x20650b5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20650ba: lea    rbx,[rsp+0x20]
    0x20650bf: mov    rdi,rbx
    0x20650c2: mov    rsi,r14
    0x20650c5: mov    rdx,rbp
    0x20650c8: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20650cd: jmp    20652e9
    0x20650d2: cmp    eax,0x5eb0df7
    0x20650d7: je     206531f
    0x20650dd: cmp    eax,0x7b595c2d
    0x20650e2: jne    20653c2
    0x20650e8: mov    QWORD PTR [rsp+0x38],r15
    0x20650ed: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20650f2: mov    rcx,QWORD PTR [rip+0x1ab7df7]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x20650f9: mov    esi,DWORD PTR [rcx]
    0x20650fb: mov    rdi,rax
    0x20650fe: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2065103: mov    rdi,rax
    0x2065106: call   1f20910 <GameCore::Definition::Yield::GetDefaultValue() const@plt>
    0x206510b: lea    rdi,[rsp+0x10]
    0x2065110: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2065115: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x206511a: mov    rcx,QWORD PTR [rip+0x1ab8647]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x2065121: mov    esi,DWORD PTR [rcx]
    0x2065123: mov    rdi,rax
    0x2065126: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x206512b: mov    rdi,rax
    0x206512e: call   1e366c0 <GameCore::Definition::PseudoYield::GetDefaultValue() const@plt>
    0x2065133: lea    r15,[rsp+0x20]
    0x2065138: mov    rdi,r15
    0x206513b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2065140: mov    rax,QWORD PTR [r12]
    0x2065144: mov    QWORD PTR [rsp+0x40],r12
    0x2065149: mov    rdi,r12
    0x206514c: call   QWORD PTR [rax+0x58]
    0x206514f: mov    rdi,rax
    0x2065152: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2065157: mov    ebx,eax
    0x2065159: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x206515e: mov    rbp,rax
    0x2065161: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2065166: mov    rdi,rax
    0x2065169: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x206516e: mov    rdi,rax
    0x2065171: mov    esi,ebx
    0x2065173: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2065178: mov    esi,DWORD PTR [rax]
    0x206517a: mov    rdi,rbp
    0x206517d: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2065182: mov    rbx,rax
    0x2065185: mov    rdi,rbx
    0x2065188: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x206518d: lea    rbp,[rsp+0x18]
    0x2065192: mov    rdi,rbp
    0x2065195: mov    esi,eax
    0x2065197: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206519c: lea    r14,[rsp+0x8]
    0x20651a1: mov    rdi,r14
    0x20651a4: mov    rsi,r15
    0x20651a7: mov    rdx,rbp
    0x20651aa: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20651af: mov    rdi,rsp
    0x20651b2: mov    rsi,r14
    0x20651b5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20651ba: mov    rdi,rbx
    0x20651bd: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x20651c2: mov    rbp,rax
    0x20651c5: mov    rdi,rbp
    0x20651c8: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x20651cd: mov    rbx,rax
    0x20651d0: mov    rdi,rbp
    0x20651d3: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x20651d8: mov    r15,rax
    0x20651db: cmp    rbx,r15
    0x20651de: je     2065234
    0x20651e0: lea    r13,[rsp+0x18]
    0x20651e5: lea    rbp,[rsp+0x8]
    0x20651ea: lea    r14,[rsp+0x10]
    0x20651ef: mov    r12,rsp
    0x20651f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2065200: mov    rdi,QWORD PTR [rbx]
    0x2065203: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x2065208: mov    rdi,r13
    0x206520b: mov    esi,eax
    0x206520d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065212: mov    rdi,rbp
    0x2065215: mov    rsi,r14
    0x2065218: mov    rdx,r13
    0x206521b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2065220: mov    rdi,r12
    0x2065223: mov    rsi,rbp
    0x2065226: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x206522b: add    rbx,0x8
    0x206522f: cmp    r15,rbx
    0x2065232: jne    2065200
    0x2065234: lea    r14,[rsp+0x68]
    0x2065239: mov    r15,rsp
    0x206523c: mov    rdi,r14
    0x206523f: mov    rsi,r15
    0x2065242: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2065247: lea    rbp,[rsp+0x60]
    0x206524c: lea    rsi,[rsp+0x28]
    0x2065251: mov    rdi,rbp
    0x2065254: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2065259: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206525e: mov    rdi,rax
    0x2065261: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2065266: mov    esi,0x1
    0x206526b: mov    rdi,rax
    0x206526e: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x2065273: lea    rbx,[rsp+0x8]
    0x2065278: xor    ecx,ecx
    0x206527a: mov    rdi,rbx
    0x206527d: mov    rsi,r14
    0x2065280: mov    rdx,rbp
    0x2065283: mov    r8d,eax
    0x2065286: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x206528b: mov    rdi,r15
    0x206528e: mov    rsi,rbx
    0x2065291: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2065296: mov    r12,QWORD PTR [rsp+0x40]
    0x206529b: mov    r15,QWORD PTR [rsp+0x38]
    0x20652a0: jmp    20653c2
    0x20652a5: lea    r14,[rsp+0x58]
    0x20652aa: mov    esi,0x5
    0x20652af: mov    rdi,r14
    0x20652b2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20652b7: lea    rbp,[rsp+0x50]
    0x20652bc: lea    rsi,[rsp+0x28]
    0x20652c1: mov    rdi,rbp
    0x20652c4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20652c9: mov    rdi,r12
    0x20652cc: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x20652d1: lea    rbx,[rsp+0x10]
    0x20652d6: xor    ecx,ecx
    0x20652d8: mov    rdi,rbx
    0x20652db: mov    rsi,r14
    0x20652de: mov    rdx,rbp
    0x20652e1: mov    r8d,eax
    0x20652e4: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20652e9: mov    rdi,rsp
    0x20652ec: mov    rsi,rbx
    0x20652ef: jmp    20653ae
    0x20652f4: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x20652f9: mov    rcx,QWORD PTR [rip+0x1aade30]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x2065300: mov    esi,DWORD PTR [rcx]
    0x2065302: mov    rdi,rax
    0x2065305: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x206530a: mov    rdi,rax
    0x206530d: call   1e366c0 <GameCore::Definition::PseudoYield::GetDefaultValue() const@plt>
    0x2065312: mov    rdi,rsp
    0x2065315: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x206531a: jmp    20653c2
    0x206531f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2065324: mov    rcx,QWORD PTR [rip+0x1aa76d5]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x206532b: mov    esi,DWORD PTR [rcx]
    0x206532d: mov    rdi,rax
    0x2065330: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2065335: mov    rdi,rax
    0x2065338: call   1f20910 <GameCore::Definition::Yield::GetDefaultValue() const@plt>
    0x206533d: lea    rbx,[rsp+0x10]
    0x2065342: mov    rdi,rbx
    0x2065345: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x206534a: mov    rax,QWORD PTR [r12]
    0x206534e: mov    rdi,r12
    0x2065351: call   QWORD PTR [rax+0x38]
    0x2065354: lea    rbp,[rsp+0x8]
    0x2065359: mov    rdi,rbp
    0x206535c: mov    esi,eax
    0x206535e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065363: lea    r14,[rsp+0x78]
    0x2065368: mov    rdi,r14
    0x206536b: mov    rsi,rbx
    0x206536e: mov    rdx,rbp
    0x2065371: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2065376: lea    rbx,[rsp+0x70]
    0x206537b: lea    rsi,[rsp+0x28]
    0x2065380: mov    rdi,rbx
    0x2065383: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2065388: mov    rdi,r12
    0x206538b: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065390: lea    rbp,[rsp+0x20]
    0x2065395: xor    ecx,ecx
    0x2065397: mov    rdi,rbp
    0x206539a: mov    rsi,r14
    0x206539d: mov    rdx,rbx
    0x20653a0: mov    r8d,eax
    0x20653a3: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20653a8: mov    rdi,rsp
    0x20653ab: mov    rsi,rbp
    0x20653ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20653b3: jmp    20653c2
    0x20653b5: mov    rdi,rsp
    0x20653b8: mov    esi,0x64
    0x20653bd: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20653c2: mov    rdi,r12
    0x20653c5: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x20653ca: mov    ebx,eax
    0x20653cc: mov    rdi,QWORD PTR [r15+0xa0]
    0x20653d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20653d8: cmp    ebx,eax
    0x20653da: jne    20653f9
    0x20653dc: lea    rbx,[rsp+0x10]
    0x20653e1: mov    esi,0xffffffff
    0x20653e6: mov    rdi,rbx
    0x20653e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20653ee: mov    rdi,rsp
    0x20653f1: mov    rsi,rbx
    0x20653f4: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20653f9: lea    rbx,[rsp+0x48]
    0x20653fe: mov    rsi,rsp
    0x2065401: mov    rdi,rbx
    0x2065404: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2065409: lea    rbp,[rsp+0x10]
    0x206540e: mov    esi,0x1
    0x2065413: mov    rdi,rbp
    0x2065416: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206541b: mov    rdi,rbx
    0x206541e: mov    rsi,rbp
    0x2065421: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2065426: test   al,al
    0x2065428: je     2065437
    0x206542a: mov    rdi,rsp
    0x206542d: mov    esi,0x1
    0x2065432: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2065437: lea    rbx,[rsp+0x8]
    0x206543c: lea    rcx,[rsp+0x10]
    0x2065441: lea    r8,[rsp+0x20]
    0x2065446: xor    r9d,r9d
    0x2065449: mov    rsi,r15
    0x206544c: mov    rdi,rbx
    0x206544f: mov    rdx,r12
    0x2065452: call   1e7b530 <GameCore::AI::Diplomatic::EvaluateDealItemConst(GameCore::Diplomacy::Deal::Item::Instance const&, int&, unsigned int&, bool) const@plt>
    0x2065457: mov    rsi,QWORD PTR [rip+0x1aa6f2a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x206545e: mov    rdi,rbx
    0x2065461: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2065466: mov    ebx,0x4
    0x206546b: test   al,al
    0x206546d: jne    2065526
    0x2065473: mov    rsi,QWORD PTR [rip+0x1aa6f0e]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x206547a: lea    rbp,[rsp+0x18]
    0x206547f: mov    rdi,rbp
    0x2065482: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2065487: lea    rdi,[rsp+0x8]
    0x206548c: mov    rsi,rbp
    0x206548f: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2065494: test   al,al
    0x2065496: jne    2065526
    0x206549c: lea    rbx,[rsp+0x18]
    0x20654a1: xor    ebp,ebp
    0x20654a3: xor    esi,esi
    0x20654a5: mov    rdi,rbx
    0x20654a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20654ad: lea    rdi,[rsp+0x8]
    0x20654b2: mov    rsi,rbx
    0x20654b5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20654ba: mov    ebx,0x3
    0x20654bf: test   al,al
    0x20654c1: jne    2065526
    0x20654c3: lea    r14,[rsp+0x18]
    0x20654c8: lea    rsi,[rsp+0x8]
    0x20654cd: mov    rdx,rsp
    0x20654d0: mov    rdi,r14
    0x20654d3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20654d8: lea    rbx,[rsp+0x30]
    0x20654dd: movss  xmm0,DWORD PTR [rip+0xd9e3ef]        # 2e038d4 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x44>
    0x20654e5: mov    rdi,rbx
    0x20654e8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20654ed: mov    rdi,r14
    0x20654f0: mov    rsi,rbx
    0x20654f3: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20654f8: test   al,al
    0x20654fa: jne    2065524
    0x20654fc: lea    rbx,[rsp+0x30]
    0x2065501: movss  xmm0,DWORD PTR [rip+0xd9e3cf]        # 2e038d8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x48>
    0x2065509: mov    rdi,rbx
    0x206550c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2065511: lea    rdi,[rsp+0x18]
    0x2065516: mov    rsi,rbx
    0x2065519: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206551e: movzx  ebp,al
    0x2065521: add    ebp,0x1
    0x2065524: mov    ebx,ebp
    0x2065526: mov    eax,ebx
    0x2065528: add    rsp,0x88
    0x206552f: pop    rbx
    0x2065530: pop    r12
    0x2065532: pop    r13
    0x2065534: pop    r14
    0x2065536: pop    r15
    0x2065538: pop    rbp
    0x2065539: ret
    */
    throw "TODO: reconstruct 0x2064fb0";
}
// XP2 pending 0x205ef60
void c6::city_transfer::Diplomacy::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x205ef60: push   rbp
    0x205ef61: push   r15
    0x205ef63: push   r14
    0x205ef65: push   r13
    0x205ef67: push   r12
    0x205ef69: push   rbx
    0x205ef6a: sub    rsp,0xb8
    0x205ef71: mov    ebx,edx
    0x205ef73: mov    r12,rdi
    0x205ef76: mov    DWORD PTR [rsp+0x6c],esi
    0x205ef7a: lea    rdi,[r12+0xa8]
    0x205ef82: lea    rsi,[rsp+0x6c]
    0x205ef87: call   1e15aa0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>::operator!=(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x205ef8c: test   al,al
    0x205ef8e: jne    205f41a
    0x205ef94: test   bl,bl
    0x205ef96: je     205f41a
    0x205ef9c: lea    rdi,[r12+0xac0]
    0x205efa4: mov    QWORD PTR [rsp+0x78],rdi
    0x205efa9: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205efae: mov    rcx,QWORD PTR [rax]
    0x205efb1: xor    esi,esi
    0x205efb3: mov    rdi,rax
    0x205efb6: call   QWORD PTR [rcx+0x10]
    0x205efb9: lea    rdi,[r12+0x2d28]
    0x205efc1: mov    QWORD PTR [rsp+0x18],rdi
    0x205efc6: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205efcb: mov    rcx,QWORD PTR [rax]
    0x205efce: xor    esi,esi
    0x205efd0: mov    rdi,rax
    0x205efd3: call   QWORD PTR [rcx+0x10]
    0x205efd6: lea    r14,[r12+0x6160]
    0x205efde: mov    rdi,r14
    0x205efe1: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205efe6: mov    rbp,rax
    0x205efe9: mov    rdi,rbp
    0x205efec: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205eff1: mov    rbx,rax
    0x205eff4: mov    rdi,rbp
    0x205eff7: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205effc: mov    rbp,rax
    0x205efff: cmp    rbx,rbp
    0x205f002: je     205f0a5
    0x205f008: nop    DWORD PTR [rax+rax*1+0x0]
    0x205f010: mov    rdi,rbx
    0x205f013: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x205f018: test   rax,rax
    0x205f01b: je     205f090
    0x205f01d: mov    rdi,rbx
    0x205f020: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f025: mov    rcx,QWORD PTR [rax]
    0x205f028: mov    rdi,rax
    0x205f02b: mov    rsi,r12
    0x205f02e: call   QWORD PTR [rcx+0x88]
    0x205f034: test   al,al
    0x205f036: je     205f090
    0x205f038: mov    rdi,rbx
    0x205f03b: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f040: mov    rdi,rax
    0x205f043: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x205f048: cmp    eax,0x5
    0x205f04b: je     205f062
    0x205f04d: mov    rdi,rbx
    0x205f050: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f055: mov    rdi,rax
    0x205f058: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x205f05d: cmp    eax,0x3
    0x205f060: jne    205f090
    0x205f062: mov    rdi,rbx
    0x205f065: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f06a: mov    rcx,QWORD PTR [rax]
    0x205f06d: mov    rdi,rax
    0x205f070: mov    rsi,r12
    0x205f073: call   QWORD PTR [rcx+0x58]
    0x205f076: test   al,al
    0x205f078: je     205f098
    0x205f07a: mov    rdi,rbx
    0x205f07d: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f082: mov    rcx,QWORD PTR [rax]
    0x205f085: mov    rdi,rax
    0x205f088: mov    rsi,r12
    0x205f08b: call   QWORD PTR [rcx+0x28]
    0x205f08e: jmp    205f098
    0x205f090: mov    rdi,rbx
    0x205f093: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x205f098: add    rbx,0x10
    0x205f09c: cmp    rbp,rbx
    0x205f09f: jne    205f010
    0x205f0a5: mov    rdi,r14
    0x205f0a8: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0ad: mov    rbx,rax
    0x205f0b0: mov    rdi,r14
    0x205f0b3: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0b8: mov    rdi,rax
    0x205f0bb: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f0c0: mov    rbp,rax
    0x205f0c3: mov    rdi,r14
    0x205f0c6: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0cb: mov    rdi,rax
    0x205f0ce: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f0d3: mov    QWORD PTR [rsp+0x40],0x0
    0x205f0dc: lea    rdx,[rsp+0x40]
    0x205f0e1: mov    rdi,rbp
    0x205f0e4: mov    rsi,rax
    0x205f0e7: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x205f0ec: mov    rbp,rax
    0x205f0ef: mov    QWORD PTR [rsp+0x80],r14
    0x205f0f7: mov    rdi,r14
    0x205f0fa: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0ff: mov    rdi,rax
    0x205f102: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f107: mov    rdi,rbx
    0x205f10a: mov    rsi,rbp
    0x205f10d: mov    rdx,rax
    0x205f110: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x205f115: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205f11a: mov    rdi,rax
    0x205f11d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x205f122: lea    r15d,[rax-0x32]
    0x205f126: lea    rbx,[r12+0x60f8]
    0x205f12e: mov    rdi,rbx
    0x205f131: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f136: mov    r14,rax
    0x205f139: mov    rdi,rbx
    0x205f13c: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f141: mov    rdi,rax
    0x205f144: call   1e90c40 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f149: mov    rbp,rax
    0x205f14c: mov    rdi,rbx
    0x205f14f: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f154: mov    rdi,rax
    0x205f157: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f15c: mov    rdi,rbp
    0x205f15f: mov    rsi,rax
    0x205f162: mov    edx,r15d
    0x205f165: call   205fcd0 <GameCore::AI::TradeItem* std::__1::remove_if<GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0>(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0)>
    0x205f16a: mov    rbp,rax
    0x205f16d: mov    rdi,rbx
    0x205f170: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f175: mov    rdi,rax
    0x205f178: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f17d: mov    rdi,r14
    0x205f180: mov    rsi,rbp
    0x205f183: mov    rdx,rax
    0x205f186: call   1f3dca0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*)@plt>
    0x205f18b: mov    DWORD PTR [rsp+0x40],0x0
    0x205f193: lea    rdi,[r12+0x6148]
    0x205f19b: lea    rsi,[rsp+0x40]
    0x205f1a0: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x205f1a5: mov    rdi,r12
    0x205f1a8: call   1f649c0 <GameCore::AI::Diplomatic::AdjustAllianceCosts()@plt>
    0x205f1ad: lea    rbx,[rsp+0x40]
    0x205f1b2: xor    esi,esi
    0x205f1b4: mov    rdi,rbx
    0x205f1b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f1bc: lea    r13,[r12+0x61b8]
    0x205f1c4: mov    rdi,r13
    0x205f1c7: mov    rsi,rbx
    0x205f1ca: call   1f96930 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::operator=(FixedPointT<8u>&&)@plt>
    0x205f1cf: lea    rdi,[r12+0x61d0]
    0x205f1d7: lea    rsi,[rax+0x10]
    0x205f1db: mov    QWORD PTR [rsp+0x60],rdi
    0x205f1e0: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f1e5: mov    QWORD PTR [rsp+0x28],r12
    0x205f1ea: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f1f2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x205f1f7: mov    rbx,rax
    0x205f1fa: mov    rdi,rbx
    0x205f1fd: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x205f202: mov    QWORD PTR [rsp+0x40],rax
    0x205f207: mov    rdi,rbx
    0x205f20a: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x205f20f: mov    QWORD PTR [rsp],rax
    0x205f213: lea    rdi,[rsp+0x40]
    0x205f218: mov    rsi,rsp
    0x205f21b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x205f220: test   al,al
    0x205f222: je     205f2d7
    0x205f228: mov    rax,QWORD PTR [rsp+0x28]
    0x205f22d: lea    rbx,[rax+0x61c8]
    0x205f234: lea    rbp,[rax+0x61e0]
    0x205f23b: lea    r14,[rsp+0x40]
    0x205f240: lea    r12,[rsp+0x10]
    0x205f245: lea    r15,[rsp+0x8]
    0x205f24a: nop    WORD PTR [rax+rax*1+0x0]
    0x205f250: mov    rdi,r14
    0x205f253: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x205f258: mov    rdi,rax
    0x205f25b: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x205f260: xor    edx,edx
    0x205f262: mov    rdi,r12
    0x205f265: mov    rsi,rax
    0x205f268: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x205f26d: xor    esi,esi
    0x205f26f: mov    rdi,r15
    0x205f272: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f277: mov    rdi,rbx
    0x205f27a: mov    rsi,r15
    0x205f27d: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x205f282: test   al,al
    0x205f284: jne    205f295
    0x205f286: mov    rdi,r12
    0x205f289: mov    rsi,rbx
    0x205f28c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x205f291: test   al,al
    0x205f293: je     205f2a0
    0x205f295: mov    rdi,r13
    0x205f298: mov    rsi,r12
    0x205f29b: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f2a0: mov    rdi,r12
    0x205f2a3: mov    rsi,rbp
    0x205f2a6: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f2ab: test   al,al
    0x205f2ad: je     205f2bc
    0x205f2af: mov    rdi,QWORD PTR [rsp+0x60]
    0x205f2b4: mov    rsi,r12
    0x205f2b7: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f2bc: mov    rdi,r14
    0x205f2bf: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x205f2c4: mov    rdi,r14
    0x205f2c7: mov    rsi,rsp
    0x205f2ca: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x205f2cf: test   al,al
    0x205f2d1: jne    205f250
    0x205f2d7: mov    rdi,QWORD PTR [rsp+0x18]
    0x205f2dc: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f2e1: mov    rbp,rax
    0x205f2e4: mov    rdi,rbp
    0x205f2e7: call   1e6fc70 <GameCore::AI::StateVector::begin()@plt>
    0x205f2ec: mov    rbx,rax
    0x205f2ef: mov    rdi,rbp
    0x205f2f2: call   1f78290 <GameCore::AI::StateVector::end()@plt>
    0x205f2f7: mov    r14,rax
    0x205f2fa: cmp    rbx,r14
    0x205f2fd: mov    r12,QWORD PTR [rsp+0x28]
    0x205f302: mov    r15,QWORD PTR [rsp+0x80]
    0x205f30a: je     205f37c
    0x205f30c: nop    DWORD PTR [rax+0x0]
    0x205f310: mov    rdi,rbx
    0x205f313: mov    rsi,r12
    0x205f316: call   1f55c30 <GameCore::AI::DiplomaticState::UpdateState(GameCore::AI::Diplomatic*)@plt>
    0x205f31b: mov    rdi,rbx
    0x205f31e: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x205f323: test   al,al
    0x205f325: jne    205f370
    0x205f327: mov    rdi,rbx
    0x205f32a: call   1ed0fa0 <GameCore::AI::DiplomaticState::GetOpponent() const@plt>
    0x205f32f: cmp    eax,0xffffffff
    0x205f332: je     205f370
    0x205f334: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f33c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x205f341: mov    rbp,rax
    0x205f344: mov    rdi,rbx
    0x205f347: call   1ed0fa0 <GameCore::AI::DiplomaticState::GetOpponent() const@plt>
    0x205f34c: mov    rdi,rbp
    0x205f34f: mov    esi,eax
    0x205f351: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x205f356: test   al,al
    0x205f358: je     205f370
    0x205f35a: mov    esi,0x1
    0x205f35f: mov    rdi,rbx
    0x205f362: call   1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    0x205f367: nop    WORD PTR [rax+rax*1+0x0]
    0x205f370: add    rbx,0xc8
    0x205f377: cmp    r14,rbx
    0x205f37a: jne    205f310
    0x205f37c: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f384: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x205f389: test   al,al
    0x205f38b: je     205f42c
    0x205f391: mov    rdi,r12
    0x205f394: call   1f3ff00 <GameCore::AI::Diplomatic::LogDiplomaticScores()@plt>
    0x205f399: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205f39e: mov    rcx,QWORD PTR [rax]
    0x205f3a1: mov    esi,0xddb0b817
    0x205f3a6: mov    rdi,rax
    0x205f3a9: call   QWORD PTR [rcx+0x38]
    0x205f3ac: test   eax,eax
    0x205f3ae: je     205f3b8
    0x205f3b0: mov    rdi,r12
    0x205f3b3: call   1e52260 <GameCore::AI::Diplomatic::LogActionScores()@plt>
    0x205f3b8: mov    rdi,r12
    0x205f3bb: call   1e39390 <GameCore::AI::Diplomatic::AnalyzeDiplomaticPartners()@plt>
    0x205f3c0: mov    rdi,r15
    0x205f3c3: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f3c8: mov    rbp,rax
    0x205f3cb: mov    rdi,rbp
    0x205f3ce: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f3d3: mov    rbx,rax
    0x205f3d6: mov    rdi,rbp
    0x205f3d9: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f3de: mov    rbp,rax
    0x205f3e1: cmp    rbx,rbp
    0x205f3e4: je     205f41a
    0x205f3e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x205f3f0: mov    rdi,rbx
    0x205f3f3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x205f3f8: test   rax,rax
    0x205f3fb: je     205f411
    0x205f3fd: mov    rdi,rbx
    0x205f400: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f405: mov    rcx,QWORD PTR [rax]
    0x205f408: mov    rdi,rax
    0x205f40b: mov    rsi,r12
    0x205f40e: call   QWORD PTR [rcx+0x58]
    0x205f411: add    rbx,0x10
    0x205f415: cmp    rbp,rbx
    0x205f418: jne    205f3f0
    0x205f41a: add    rsp,0xb8
    0x205f421: pop    rbx
    0x205f422: pop    r12
    0x205f424: pop    r13
    0x205f426: pop    r14
    0x205f428: pop    r15
    0x205f42a: pop    rbp
    0x205f42b: ret
    0x205f42c: lea    rdi,[rsp+0x10]
    0x205f431: xor    esi,esi
    0x205f433: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f438: lea    rbx,[rsp+0x40]
    0x205f43d: mov    rdi,rbx
    0x205f440: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205f445: mov    BYTE PTR [rsp],0x0
    0x205f449: mov    rdx,rsp
    0x205f44c: mov    esi,0x40
    0x205f451: mov    rdi,rbx
    0x205f454: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x205f459: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205f45e: mov    rcx,QWORD PTR [rax]
    0x205f461: mov    esi,0x63048aa5
    0x205f466: mov    rdi,rax
    0x205f469: call   QWORD PTR [rcx+0x48]
    0x205f46c: mov    rbx,rax
    0x205f46f: test   rbx,rbx
    0x205f472: je     205f4ad
    0x205f474: mov    rax,QWORD PTR [rbx]
    0x205f477: mov    rdi,rbx
    0x205f47a: call   QWORD PTR [rax+0x38]
    0x205f47d: test   al,al
    0x205f47f: je     205f4ad
    0x205f481: mov    rax,QWORD PTR [rbx]
    0x205f484: mov    rdi,rbx
    0x205f487: call   QWORD PTR [rax+0x48]
    0x205f48a: mov    ebp,eax
    0x205f48c: mov    rax,QWORD PTR [rbx]
    0x205f48f: mov    rdi,rbx
    0x205f492: call   QWORD PTR [rax+0x48]
    0x205f495: xor    r13d,r13d
    0x205f498: cmp    ebp,0x1
    0x205f49b: mov    ebp,0x0
    0x205f4a0: cmova  rbp,rbx
    0x205f4a4: cmp    eax,0x2
    0x205f4a7: cmova  r13,rbx
    0x205f4ab: jmp    205f4b2
    0x205f4ad: xor    ebp,ebp
    0x205f4af: xor    r13d,r13d
    0x205f4b2: mov    rdi,rsp
    0x205f4b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x205f4ba: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f4c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f4c7: mov    DWORD PTR [rsp+0x18],eax
    0x205f4cb: lea    rax,[r12+0x2d38]
    0x205f4d3: mov    QWORD PTR [rsp+0xa8],rax
    0x205f4db: lea    rax,[r12+0xad0]
    0x205f4e3: mov    QWORD PTR [rsp+0xa0],rax
    0x205f4eb: lea    rax,[r12+0x5fb8]
    0x205f4f3: mov    QWORD PTR [rsp+0x70],rax
    0x205f4f8: mov    QWORD PTR [rsp+0x90],rbp
    0x205f500: jmp    205f520
    0x205f502: movsxd rsi,r14d
    0x205f505: lea    rdi,[rsp+0x40]
    0x205f50a: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205f50f: mov    BYTE PTR [rax],0x1
    0x205f512: xor    esi,esi
    0x205f514: lea    rdi,[rsp+0x10]
    0x205f519: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x205f51e: xchg   ax,ax
    0x205f520: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x205f525: mov    rdi,rax
    0x205f528: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x205f52d: mov    rbx,rax
    0x205f530: mov    rdi,rbx
    0x205f533: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x205f538: mov    r15,rax
    0x205f53b: mov    rdi,rbx
    0x205f53e: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x205f543: mov    QWORD PTR [rsp+0x60],rax
    0x205f548: cmp    r15,rax
    0x205f54b: je     205fc60
    0x205f551: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x205f559: mov    DWORD PTR [rsp+0x20],0x0
    0x205f561: mov    eax,0xffffffff
    0x205f566: mov    QWORD PTR [rsp+0x38],rax
    0x205f56b: nop    DWORD PTR [rax+rax*1+0x0]
    0x205f570: mov    rdi,QWORD PTR [r15]
    0x205f573: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f578: mov    ebp,eax
    0x205f57a: movsxd rsi,ebp
    0x205f57d: lea    rdi,[rsp+0x40]
    0x205f582: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205f587: cmp    BYTE PTR [rax],0x0
    0x205f58a: je     205f5d0
    0x205f58c: test   r13,r13
    0x205f58f: je     205f660
    0x205f595: xor    eax,eax
    0x205f597: mov    rdi,rsp
    0x205f59a: lea    rsi,[rip+0xda4810]        # 2e03db1 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x211>
    0x205f5a1: mov    edx,ebp
    0x205f5a3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f5a8: mov    rdi,rsp
    0x205f5ab: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f5b0: mov    rdi,r13
    0x205f5b3: mov    esi,DWORD PTR [rsp+0x18]
    0x205f5b7: mov    rdx,rax
    0x205f5ba: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f5bf: jmp    205f660
    0x205f5c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205f5d0: mov    rdi,QWORD PTR [rsp+0xa8]
    0x205f5d8: mov    esi,ebp
    0x205f5da: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x205f5df: mov    rbx,rax
    0x205f5e2: mov    rdi,rbx
    0x205f5e5: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x205f5ea: test   al,al
    0x205f5ec: je     205f62b
    0x205f5ee: mov    rdi,rbx
    0x205f5f1: call   1e93700 <GameCore::AI::DiplomaticState::HasChangedState() const@plt>
    0x205f5f6: test   al,al
    0x205f5f8: je     205f674
    0x205f5fa: test   r13,r13
    0x205f5fd: je     205f660
    0x205f5ff: xor    eax,eax
    0x205f601: mov    rdi,rsp
    0x205f604: lea    rsi,[rip+0xda47dc]        # 2e03de7 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x247>
    0x205f60b: mov    edx,ebp
    0x205f60d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f612: mov    rdi,rsp
    0x205f615: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f61a: mov    rdi,r13
    0x205f61d: mov    esi,DWORD PTR [rsp+0x18]
    0x205f621: mov    rdx,rax
    0x205f624: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f629: jmp    205f660
    0x205f62b: test   r13,r13
    0x205f62e: je     205f660
    0x205f630: xor    eax,eax
    0x205f632: mov    rdi,rsp
    0x205f635: lea    rsi,[rip+0xda478c]        # 2e03dc8 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x228>
    0x205f63c: mov    edx,ebp
    0x205f63e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f643: mov    rdi,rsp
    0x205f646: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f64b: mov    rdi,r13
    0x205f64e: mov    esi,DWORD PTR [rsp+0x18]
    0x205f652: mov    rdx,rax
    0x205f655: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f65a: nop    WORD PTR [rax+rax*1+0x0]
    0x205f660: add    r15,0x8
    0x205f664: cmp    r15,QWORD PTR [rsp+0x60]
    0x205f669: jne    205f570
    0x205f66f: jmp    205fbe6
    0x205f674: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f67c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f681: mov    edx,0x2
    0x205f686: mov    edi,eax
    0x205f688: mov    esi,ebp
    0x205f68a: call   1e05e40 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    0x205f68f: test   al,al
    0x205f691: je     205f6c4
    0x205f693: test   r13,r13
    0x205f696: je     205f660
    0x205f698: xor    eax,eax
    0x205f69a: mov    rdi,rsp
    0x205f69d: lea    rsi,[rip+0xda4762]        # 2e03e06 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x266>
    0x205f6a4: mov    edx,ebp
    0x205f6a6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f6ab: mov    rdi,rsp
    0x205f6ae: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f6b3: mov    rdi,r13
    0x205f6b6: mov    esi,DWORD PTR [rsp+0x18]
    0x205f6ba: mov    rdx,rax
    0x205f6bd: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f6c2: jmp    205f660
    0x205f6c4: mov    rdi,rbx
    0x205f6c7: call   1e7b620 <GameCore::AI::DiplomaticState::GetAllowedActions() const@plt>
    0x205f6cc: mov    rbx,rax
    0x205f6cf: mov    rdi,rbx
    0x205f6d2: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x205f6d7: mov    r14,rax
    0x205f6da: mov    rdi,rbx
    0x205f6dd: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x205f6e2: mov    QWORD PTR [rsp+0x98],rax
    0x205f6ea: cmp    r14,rax
    0x205f6ed: je     205f660
    0x205f6f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205f700: mov    rdi,QWORD PTR [rsp+0xa0]
    0x205f708: mov    esi,ebp
    0x205f70a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x205f70f: mov    rbx,rax
    0x205f712: mov    rdi,rbx
    0x205f715: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x205f71a: test   al,al
    0x205f71c: je     205fb50
    0x205f722: mov    edx,DWORD PTR [r14]
    0x205f725: xor    ecx,ecx
    0x205f727: xor    r8d,r8d
    0x205f72a: xor    r9d,r9d
    0x205f72d: lea    rdi,[rsp+0x8]
    0x205f732: mov    rsi,rbx
    0x205f735: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x205f73a: mov    rdi,QWORD PTR [rsp+0x70]
    0x205f73f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205f744: mov    r12d,DWORD PTR [r14]
    0x205f747: cmp    eax,r12d
    0x205f74a: jbe    205f94c
    0x205f750: mov    rdi,QWORD PTR [rsp+0x28]
    0x205f755: mov    esi,r12d
    0x205f758: mov    r12,rdi
    0x205f75b: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x205f760: cmp    eax,0xffffffff
    0x205f763: je     205f9b9
    0x205f769: mov    edx,DWORD PTR [r14]
    0x205f76c: mov    rdi,r12
    0x205f76f: mov    esi,ebp
    0x205f771: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x205f776: cmp    eax,0xffffffff
    0x205f779: je     205fa04
    0x205f77f: mov    QWORD PTR [rsp+0x30],r13
    0x205f784: xor    esi,esi
    0x205f786: lea    r13,[rsp+0xb0]
    0x205f78e: mov    rdi,r13
    0x205f791: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f796: lea    rdi,[rsp+0x8]
    0x205f79b: mov    rsi,r13
    0x205f79e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f7a3: test   al,al
    0x205f7a5: je     205fa4f
    0x205f7ab: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f7b3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x205f7b8: mov    esi,DWORD PTR [r14]
    0x205f7bb: mov    ecx,0x0
    0x205f7c0: mov    r8d,0x0
    0x205f7c6: mov    r9d,0x0
    0x205f7cc: mov    rdi,rax
    0x205f7cf: mov    edx,ebp
    0x205f7d1: push   0x1
    0x205f7d3: push   0x0
    0x205f7d5: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x205f7da: add    rsp,0x10
    0x205f7de: mov    r13,QWORD PTR [rsp+0x30]
    0x205f7e3: test   al,al
    0x205f7e5: je     205fa9f
    0x205f7eb: mov    esi,DWORD PTR [r14]
    0x205f7ee: mov    edx,0x1
    0x205f7f3: mov    rdi,rbx
    0x205f7f6: call   1f30390 <GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions, bool) const@plt>
    0x205f7fb: test   al,al
    0x205f7fd: je     205fae7
    0x205f803: mov    esi,DWORD PTR [r14]
    0x205f806: mov    rdi,r12
    0x205f809: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x205f80e: mov    bl,0x1
    0x205f810: cmp    eax,0x1
    0x205f813: je     205f828
    0x205f815: mov    edx,DWORD PTR [r14]
    0x205f818: mov    rdi,r12
    0x205f81b: mov    esi,ebp
    0x205f81d: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x205f822: cmp    eax,0x1
    0x205f825: sete   bl
    0x205f828: cmp    DWORD PTR [rsp+0x24],0xffffffff
    0x205f82d: je     205f86f
    0x205f82f: test   bl,bl
    0x205f831: je     205f84d
    0x205f833: test   BYTE PTR [rsp+0x20],0x1
    0x205f838: je     205f86f
    0x205f83a: lea    rdi,[rsp+0x8]
    0x205f83f: lea    rsi,[rsp+0x10]
    0x205f844: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f849: test   al,al
    0x205f84b: jne    205f86f
    0x205f84d: test   BYTE PTR [rsp+0x20],0x1
    0x205f852: jne    205fb67
    0x205f858: lea    rdi,[rsp+0x8]
    0x205f85d: lea    rsi,[rsp+0x10]
    0x205f862: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f867: test   al,al
    0x205f869: je     205fb67
    0x205f86f: test   r13,r13
    0x205f872: je     205f924
    0x205f878: mov    eax,DWORD PTR [r14]
    0x205f87b: mov    DWORD PTR [rsp+0x68],eax
    0x205f87f: lea    rdi,[rsp+0x8]
    0x205f884: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f889: cvtss2sd xmm0,xmm0
    0x205f88d: movsd  QWORD PTR [rsp+0x88],xmm0
    0x205f896: test   bl,bl
    0x205f898: lea    rax,[rip+0xda45ea]        # 2e03e89 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e9>
    0x205f89f: mov    BYTE PTR [rsp+0x58],bl
    0x205f8a3: mov    rbx,rax
    0x205f8a6: mov    r12,rbx
    0x205f8a9: lea    rax,[rip+0xda45d4]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205f8b0: cmovne r12,rax
    0x205f8b4: lea    rdi,[rsp+0x10]
    0x205f8b9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f8be: cvtss2sd xmm1,xmm0
    0x205f8c2: test   BYTE PTR [rsp+0x20],0x1
    0x205f8c7: lea    rax,[rip+0xda45b6]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205f8ce: cmovne rbx,rax
    0x205f8d2: mov    al,0x2
    0x205f8d4: mov    rdi,rsp
    0x205f8d7: lea    rsi,[rip+0xda453d]        # 2e03e1b <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x27b>
    0x205f8de: mov    edx,DWORD PTR [rsp+0x68]
    0x205f8e2: movsd  xmm0,QWORD PTR [rsp+0x88]
    0x205f8eb: mov    r8,r12
    0x205f8ee: mov    r12,QWORD PTR [rsp+0x28]
    0x205f8f3: mov    ecx,ebp
    0x205f8f5: mov    r9d,DWORD PTR [rsp+0x24]
    0x205f8fa: push   rbx
    0x205f8fb: movzx  ebx,BYTE PTR [rsp+0x60]
    0x205f900: push   QWORD PTR [rsp+0x40]
    0x205f904: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f909: add    rsp,0x10
    0x205f90d: mov    rdi,rsp
    0x205f910: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f915: mov    rdi,r13
    0x205f918: mov    esi,DWORD PTR [rsp+0x18]
    0x205f91c: mov    rdx,rax
    0x205f91f: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f924: lea    rdi,[rsp+0x10]
    0x205f929: lea    rsi,[rsp+0x8]
    0x205f92e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205f933: mov    eax,DWORD PTR [r14]
    0x205f936: mov    DWORD PTR [rsp+0x24],eax
    0x205f93a: mov    eax,ebx
    0x205f93c: mov    DWORD PTR [rsp+0x20],eax
    0x205f940: mov    eax,ebp
    0x205f942: mov    QWORD PTR [rsp+0x38],rax
    0x205f947: jmp    205fb50
    0x205f94c: test   r13,r13
    0x205f94f: je     205f9af
    0x205f951: lea    rdi,[rsp+0x8]
    0x205f956: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f95b: cvtss2sd xmm0,xmm0
    0x205f95f: movsd  QWORD PTR [rsp+0x30],xmm0
    0x205f965: mov    rdi,QWORD PTR [rsp+0x70]
    0x205f96a: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205f96f: mov    ecx,eax
    0x205f971: mov    al,0x1
    0x205f973: mov    rdi,rsp
    0x205f976: lea    rsi,[rip+0xda4669]        # 2e03fe6 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x446>
    0x205f97d: mov    edx,r12d
    0x205f980: movsd  xmm0,QWORD PTR [rsp+0x30]
    0x205f986: mov    r8d,ebp
    0x205f989: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f98e: mov    r12,QWORD PTR [rsp+0x28]
    0x205f993: mov    rdi,rsp
    0x205f996: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f99b: mov    rdi,r13
    0x205f99e: mov    esi,DWORD PTR [rsp+0x18]
    0x205f9a2: mov    rdx,rax
    0x205f9a5: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f9aa: jmp    205fb50
    0x205f9af: mov    r12,QWORD PTR [rsp+0x28]
    0x205f9b4: jmp    205fb50
    0x205f9b9: test   r13,r13
    0x205f9bc: je     205fb50
    0x205f9c2: mov    ebx,DWORD PTR [r14]
    0x205f9c5: lea    rdi,[rsp+0x8]
    0x205f9ca: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f9cf: cvtss2sd xmm0,xmm0
    0x205f9d3: mov    al,0x1
    0x205f9d5: mov    rdi,rsp
    0x205f9d8: lea    rsi,[rip+0xda45cc]        # 2e03fab <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x40b>
    0x205f9df: mov    edx,ebx
    0x205f9e1: mov    ecx,ebp
    0x205f9e3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f9e8: mov    rdi,rsp
    0x205f9eb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f9f0: mov    rdi,r13
    0x205f9f3: mov    esi,DWORD PTR [rsp+0x18]
    0x205f9f7: mov    rdx,rax
    0x205f9fa: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f9ff: jmp    205fb50
    0x205fa04: test   r13,r13
    0x205fa07: je     205fb50
    0x205fa0d: mov    ebx,DWORD PTR [r14]
    0x205fa10: lea    rdi,[rsp+0x8]
    0x205fa15: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fa1a: cvtss2sd xmm0,xmm0
    0x205fa1e: mov    al,0x1
    0x205fa20: mov    rdi,rsp
    0x205fa23: lea    rsi,[rip+0xda4544]        # 2e03f6e <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x3ce>
    0x205fa2a: mov    edx,ebx
    0x205fa2c: mov    ecx,ebp
    0x205fa2e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fa33: mov    rdi,rsp
    0x205fa36: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fa3b: mov    rdi,r13
    0x205fa3e: mov    esi,DWORD PTR [rsp+0x18]
    0x205fa42: mov    rdx,rax
    0x205fa45: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fa4a: jmp    205fb50
    0x205fa4f: mov    r13,QWORD PTR [rsp+0x30]
    0x205fa54: test   r13,r13
    0x205fa57: je     205fb50
    0x205fa5d: mov    ebx,DWORD PTR [r14]
    0x205fa60: lea    rdi,[rsp+0x8]
    0x205fa65: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fa6a: cvtss2sd xmm0,xmm0
    0x205fa6e: mov    al,0x1
    0x205fa70: mov    rdi,rsp
    0x205fa73: lea    rsi,[rip+0xda44c9]        # 2e03f43 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x3a3>
    0x205fa7a: mov    edx,ebx
    0x205fa7c: mov    ecx,ebp
    0x205fa7e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fa83: mov    rdi,rsp
    0x205fa86: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fa8b: mov    rdi,r13
    0x205fa8e: mov    esi,DWORD PTR [rsp+0x18]
    0x205fa92: mov    rdx,rax
    0x205fa95: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fa9a: jmp    205fb50
    0x205fa9f: test   r13,r13
    0x205faa2: je     205fb50
    0x205faa8: mov    ebx,DWORD PTR [r14]
    0x205faab: lea    rdi,[rsp+0x8]
    0x205fab0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fab5: cvtss2sd xmm0,xmm0
    0x205fab9: mov    al,0x1
    0x205fabb: mov    rdi,rsp
    0x205fabe: lea    rsi,[rip+0xda444c]        # 2e03f11 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x371>
    0x205fac5: mov    edx,ebx
    0x205fac7: mov    ecx,ebp
    0x205fac9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205face: mov    rdi,rsp
    0x205fad1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fad6: mov    rdi,r13
    0x205fad9: mov    esi,DWORD PTR [rsp+0x18]
    0x205fadd: mov    rdx,rax
    0x205fae0: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fae5: jmp    205fb50
    0x205fae7: test   r13,r13
    0x205faea: je     205fb29
    0x205faec: mov    ebx,DWORD PTR [r14]
    0x205faef: lea    rdi,[rsp+0x8]
    0x205faf4: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205faf9: cvtss2sd xmm0,xmm0
    0x205fafd: mov    al,0x1
    0x205faff: mov    rdi,rsp
    0x205fb02: lea    rsi,[rip+0xda43db]        # 2e03ee4 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x344>
    0x205fb09: mov    edx,ebx
    0x205fb0b: mov    ecx,ebp
    0x205fb0d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fb12: mov    rdi,rsp
    0x205fb15: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fb1a: mov    rdi,r13
    0x205fb1d: mov    esi,DWORD PTR [rsp+0x18]
    0x205fb21: mov    rdx,rax
    0x205fb24: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fb29: mov    rdi,QWORD PTR [rsp+0x78]
    0x205fb2e: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205fb33: mov    rdi,rax
    0x205fb36: mov    esi,ebp
    0x205fb38: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x205fb3d: mov    esi,DWORD PTR [r14]
    0x205fb40: mov    rdi,rax
    0x205fb43: call   1f4d180 <GameCore::AI::DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions)@plt>
    0x205fb48: nop    DWORD PTR [rax+rax*1+0x0]
    0x205fb50: add    r14,0x4
    0x205fb54: cmp    QWORD PTR [rsp+0x98],r14
    0x205fb5c: jne    205f700
    0x205fb62: jmp    205f660
    0x205fb67: test   r13,r13
    0x205fb6a: je     205fb50
    0x205fb6c: mov    ebx,DWORD PTR [r14]
    0x205fb6f: lea    rdi,[rsp+0x8]
    0x205fb74: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fb79: cvtss2sd xmm0,xmm0
    0x205fb7d: movsd  QWORD PTR [rsp+0x58],xmm0
    0x205fb83: lea    rdi,[rsp+0x10]
    0x205fb88: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fb8d: cvtss2sd xmm1,xmm0
    0x205fb91: test   BYTE PTR [rsp+0x20],0x1
    0x205fb96: lea    r9,[rip+0xda42ec]        # 2e03e89 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e9>
    0x205fb9d: lea    rax,[rip+0xda42e0]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205fba4: cmovne r9,rax
    0x205fba8: mov    al,0x2
    0x205fbaa: mov    rdi,rsp
    0x205fbad: lea    rsi,[rip+0xda42db]        # 2e03e8f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2ef>
    0x205fbb4: mov    edx,ebx
    0x205fbb6: movsd  xmm0,QWORD PTR [rsp+0x58]
    0x205fbbc: mov    ecx,DWORD PTR [rsp+0x24]
    0x205fbc0: mov    r8,QWORD PTR [rsp+0x38]
    0x205fbc5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fbca: mov    rdi,rsp
    0x205fbcd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fbd2: mov    rdi,r13
    0x205fbd5: mov    esi,DWORD PTR [rsp+0x18]
    0x205fbd9: mov    rdx,rax
    0x205fbdc: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fbe1: jmp    205fb50
    0x205fbe6: mov    ebx,DWORD PTR [rsp+0x24]
    0x205fbea: cmp    ebx,0xffffffff
    0x205fbed: mov    rbp,QWORD PTR [rsp+0x90]
    0x205fbf5: je     205fc60
    0x205fbf7: test   rbp,rbp
    0x205fbfa: mov    r14,QWORD PTR [rsp+0x38]
    0x205fbff: je     205fc3c
    0x205fc01: lea    rdi,[rsp+0x10]
    0x205fc06: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fc0b: cvtss2sd xmm0,xmm0
    0x205fc0f: mov    al,0x1
    0x205fc11: mov    rdi,rsp
    0x205fc14: lea    rsi,[rip+0xda4405]        # 2e04020 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x480>
    0x205fc1b: mov    edx,ebx
    0x205fc1d: mov    ecx,r14d
    0x205fc20: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fc25: mov    rdi,rsp
    0x205fc28: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fc2d: mov    rdi,rbp
    0x205fc30: mov    esi,DWORD PTR [rsp+0x18]
    0x205fc34: mov    rdx,rax
    0x205fc37: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fc3c: mov    rdi,QWORD PTR [rsp+0x78]
    0x205fc41: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205fc46: mov    rdi,rax
    0x205fc49: mov    esi,r14d
    0x205fc4c: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x205fc51: mov    rdi,rax
    0x205fc54: mov    esi,ebx
    0x205fc56: call   1e30870 <GameCore::AI::DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions)@plt>
    0x205fc5b: jmp    205f502
    0x205fc60: mov    rdi,rsp
    0x205fc63: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205fc68: lea    rdi,[rsp+0x40]
    0x205fc6d: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205fc72: mov    r15,QWORD PTR [rsp+0x80]
    0x205fc7a: jmp    205f391
    0x205fc7f: mov    rbx,rax
    0x205fc82: jmp    205fcb3
    0x205fc84: mov    rbx,rax
    0x205fc87: jmp    205fcb3
    0x205fc89: jmp    205fca8
    0x205fc8b: mov    rbx,rax
    0x205fc8e: jmp    205fcb3
    0x205fc90: mov    rbx,rax
    0x205fc93: jmp    205fcb3
    0x205fc95: mov    rbx,rax
    0x205fc98: jmp    205fcb3
    0x205fc9a: jmp    205fca8
    0x205fc9c: jmp    205fca8
    0x205fc9e: jmp    205fca8
    0x205fca0: jmp    205fca8
    0x205fca2: jmp    205fca8
    0x205fca4: jmp    205fca8
    0x205fca6: jmp    205fca8
    0x205fca8: mov    rbx,rax
    0x205fcab: mov    rdi,rsp
    0x205fcae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205fcb3: lea    rdi,[rsp+0x40]
    0x205fcb8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205fcbd: mov    rdi,rbx
    0x205fcc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x205ef60";
}
// XP2 pending 0x2063bc0
void c6::city_transfer::Diplomacy::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    /* XP2 assembly
    0x2063bc0: push   r14
    0x2063bc2: push   rbx
    0x2063bc3: push   rax
    0x2063bc4: mov    r14,rsi
    0x2063bc7: mov    rbx,rdi
    0x2063bca: call   1f9e170 <GameCore::AI::Diplomatic::InitArchive()@plt>
    0x2063bcf: mov    QWORD PTR [rbx+0xa0],r14
    0x2063bd6: add    rsp,0x8
    0x2063bda: pop    rbx
    0x2063bdb: pop    r14
    0x2063bdd: ret
    */
    throw "TODO: reconstruct 0x2063bc0";
}
// XP2 pending 0x20617f0
std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > c6::city_transfer::Diplomacy::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x20617f0: push   rbp
    0x20617f1: push   r15
    0x20617f3: push   r14
    0x20617f5: push   r13
    0x20617f7: push   r12
    0x20617f9: push   rbx
    0x20617fa: sub    rsp,0x158
    0x2061801: mov    r14d,edx
    0x2061804: mov    rbp,rsi
    0x2061807: mov    r15,rdi
    0x206180a: xorps  xmm0,xmm0
    0x206180d: movups XMMWORD PTR [r15],xmm0
    0x2061811: mov    QWORD PTR [r15+0x10],0x0
    0x2061819: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2061820: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2061825: test   al,al
    0x2061827: jne    2061bd2
    0x206182d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2061832: mov    rdi,rax
    0x2061835: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x206183a: mov    rdi,rax
    0x206183d: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2061842: mov    rbx,rax
    0x2061845: mov    rsi,QWORD PTR [rbp+0xa0]
    0x206184c: lea    rdi,[rsp+0xc0]
    0x2061854: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x2061859: lea    rdi,[rsp+0x10]
    0x206185e: lea    rdx,[rsp+0xc0]
    0x2061866: mov    rsi,rbx
    0x2061869: call   1e0d070 <GameEffects::ModifierSystem::GetModifiersOwnedBy(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x206186e: lea    rdi,[rsp+0xc0]
    0x2061876: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x206187b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2061880: mov    rsi,QWORD PTR [rsp+0x18]
    0x2061885: mov    rdx,rbp
    0x2061888: call   2061ce0 <std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, GameCore::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const::$_1>(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, GameCore::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const::$_1)>
    0x206188d: mov    rdx,QWORD PTR [rsp+0x18]
    0x2061892: lea    rdi,[rsp+0x10]
    0x2061897: mov    rsi,rax
    0x206189a: call   1f24ed0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::erase(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier> const*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier> const*>)@plt>
    0x206189f: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x20618a4: mov    rdi,rax
    0x20618a7: mov    esi,r14d
    0x20618aa: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x20618af: lea    rdi,[rsp+0x30]
    0x20618b4: mov    rsi,rax
    0x20618b7: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x20618bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20618c1: mov    rdi,rax
    0x20618c4: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20618c9: mov    rdi,rax
    0x20618cc: call   1f17950 <GameEffects::Instance::GetMetaDataProvider()@plt>
    0x20618d1: mov    r12,rax
    0x20618d4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20618d9: mov    rdi,rax
    0x20618dc: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20618e1: mov    rdi,rax
    0x20618e4: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x20618e9: mov    QWORD PTR [rsp+0x28],rax
    0x20618ee: mov    rsi,QWORD PTR [rsp+0x18]
    0x20618f3: sub    rsi,QWORD PTR [rsp+0x10]
    0x20618f8: sar    rsi,0x4
    0x20618fc: mov    rdi,r15
    0x20618ff: call   1ec5230 <std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::reserve(unsigned long)@plt>
    0x2061904: mov    QWORD PTR [rsp],r15
    0x2061908: mov    rbx,QWORD PTR [rsp+0x10]
    0x206190d: mov    rbp,QWORD PTR [rsp+0x18]
    0x2061912: cmp    rbx,rbp
    0x2061915: je     2061bba
    0x206191b: lea    r13,[rsp+0x98]
    0x2061923: lea    r15,[rsp+0xa0]
    0x206192b: mov    QWORD PTR [rsp+0x8],rbp
    0x2061930: xor    esi,esi
    0x2061932: mov    rdi,r13
    0x2061935: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206193a: xorps  xmm0,xmm0
    0x206193d: movaps XMMWORD PTR [rsp+0xa0],xmm0
    0x2061945: mov    QWORD PTR [rsp+0xb0],0x0
    0x2061951: lea    r14,[rip+0xda26e8]        # 2e04040 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4a0>
    0x2061958: mov    rdi,r14
    0x206195b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2061960: mov    rdi,r15
    0x2061963: mov    rsi,r14
    0x2061966: mov    rdx,rax
    0x2061969: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x206196e: mov    rdi,r12
    0x2061971: mov    rsi,rbx
    0x2061974: mov    rdx,r15
    0x2061977: lea    rcx,[rsp+0x30]
    0x206197c: mov    r8,r13
    0x206197f: call   1f1f070 <GameEffects::MetaDataProvider::GetValue(std::__1::shared_ptr<GameEffects::IModifier>&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&, FixedPointT<8u>&)@plt>
    0x2061984: test   al,al
    0x2061986: je     2061ba5
    0x206198c: mov    rdi,r13
    0x206198f: call   1f62260 <FixedPointT<8u>::IsZero() const@plt>
    0x2061994: test   al,al
    0x2061996: jne    2061ba5
    0x206199c: xorps  xmm0,xmm0
    0x206199f: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x20619a4: mov    QWORD PTR [rsp+0x70],0x0
    0x20619ad: lea    rbp,[rip+0xda269c]        # 2e04050 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b0>
    0x20619b4: mov    rdi,rbp
    0x20619b7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20619bc: lea    rdi,[rsp+0x60]
    0x20619c1: mov    rsi,rbp
    0x20619c4: mov    rdx,rax
    0x20619c7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20619cc: mov    rdi,QWORD PTR [rbx]
    0x20619cf: mov    rax,QWORD PTR [rdi]
    0x20619d2: call   QWORD PTR [rax+0x20]
    0x20619d5: lea    rbp,[rsp+0x140]
    0x20619dd: mov    rdi,QWORD PTR [rax]
    0x20619e0: mov    rax,QWORD PTR [rdi]
    0x20619e3: call   QWORD PTR [rax+0x10]
    0x20619e6: mov    rdi,rbp
    0x20619e9: mov    rsi,rax
    0x20619ec: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x20619f1: lea    rdi,[rsp+0x80]
    0x20619f9: mov    rsi,QWORD PTR [rsp+0x28]
    0x20619fe: mov    rdx,rbp
    0x2061a01: lea    rcx,[rsp+0x60]
    0x2061a06: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2061a0b: mov    rdi,rbp
    0x2061a0e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061a13: movzx  eax,BYTE PTR [rsp+0x80]
    0x2061a1b: test   al,0x1
    0x2061a1d: je     2061a29
    0x2061a1f: mov    rax,QWORD PTR [rsp+0x88]
    0x2061a27: jmp    2061a2e
    0x2061a29: shr    al,1
    0x2061a2b: movzx  eax,al
    0x2061a2e: lea    rcx,[rsp+0x50]
    0x2061a33: lea    rbp,[rsp+0x40]
    0x2061a38: test   rax,rax
    0x2061a3b: je     2061af9
    0x2061a41: mov    rax,QWORD PTR [rbx]
    0x2061a44: mov    QWORD PTR [rsp+0x50],rax
    0x2061a49: mov    rax,QWORD PTR [rbx+0x8]
    0x2061a4d: mov    QWORD PTR [rsp+0x58],rax
    0x2061a52: test   rax,rax
    0x2061a55: je     2061a60
    0x2061a57: lock add QWORD PTR [rax+0x8],0x1
    0x2061a60: mov    rax,QWORD PTR [rsp+0x30]
    0x2061a65: mov    QWORD PTR [rsp+0x40],rax
    0x2061a6a: mov    rax,QWORD PTR [rsp+0x38]
    0x2061a6f: mov    QWORD PTR [rsp+0x48],rax
    0x2061a74: test   rax,rax
    0x2061a77: je     2061a82
    0x2061a79: lock add QWORD PTR [rax+0x8],0x1
    0x2061a82: lea    rdi,[rsp+0xc0]
    0x2061a8a: mov    rsi,QWORD PTR [rsp+0x28]
    0x2061a8f: mov    r14,rcx
    0x2061a92: mov    rdx,r14
    0x2061a95: lea    rcx,[rsp+0x80]
    0x2061a9d: mov    r8,rbp
    0x2061aa0: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2061aa5: mov    rdi,rbp
    0x2061aa8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061aad: mov    rdi,r14
    0x2061ab0: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2061ab5: mov    rdi,QWORD PTR [rsp]
    0x2061ab9: mov    r14,QWORD PTR [rdi+0x8]
    0x2061abd: cmp    r14,QWORD PTR [rdi+0x10]
    0x2061ac1: jae    2061b48
    0x2061ac7: mov    rdi,r14
    0x2061aca: mov    rsi,r13
    0x2061acd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2061ad2: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061ad7: add    r14,0x8
    0x2061adb: mov    rdi,r14
    0x2061ade: lea    rsi,[rsp+0xc0]
    0x2061ae6: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2061aeb: mov    rax,QWORD PTR [rsp]
    0x2061aef: add    QWORD PTR [rax+0x8],0x88
    0x2061af7: jmp    2061b5d
    0x2061af9: lea    rdi,[rsp+0xc0]
    0x2061b01: lea    rsi,[rip+0xda254f]        # 2e04057 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b7>
    0x2061b08: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2061b0d: mov    rdi,QWORD PTR [rsp]
    0x2061b11: mov    rbp,QWORD PTR [rdi+0x8]
    0x2061b15: cmp    rbp,QWORD PTR [rdi+0x10]
    0x2061b19: jae    2061b6c
    0x2061b1b: mov    rdi,rbp
    0x2061b1e: mov    rsi,r13
    0x2061b21: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2061b26: add    rbp,0x8
    0x2061b2a: mov    rdi,rbp
    0x2061b2d: lea    rsi,[rsp+0xc0]
    0x2061b35: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2061b3a: mov    rax,QWORD PTR [rsp]
    0x2061b3e: add    QWORD PTR [rax+0x8],0x88
    0x2061b46: jmp    2061b7c
    0x2061b48: mov    rsi,r13
    0x2061b4b: lea    rdx,[rsp+0xc0]
    0x2061b53: call   1e560b0 <void std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::__emplace_back_slow_path<FixedPointT<8u>&, Localization::String&>(FixedPointT<8u>&, Localization::String&)@plt>
    0x2061b58: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061b5d: lea    rdi,[rsp+0xc0]
    0x2061b65: call   1e2f960 <Localization::String::~String()@plt>
    0x2061b6a: jmp    2061b8e
    0x2061b6c: mov    rsi,r13
    0x2061b6f: lea    rdx,[rsp+0xc0]
    0x2061b77: call   1e560b0 <void std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::__emplace_back_slow_path<FixedPointT<8u>&, Localization::String&>(FixedPointT<8u>&, Localization::String&)@plt>
    0x2061b7c: lea    rdi,[rsp+0xc0]
    0x2061b84: call   1e2f960 <Localization::String::~String()@plt>
    0x2061b89: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061b8e: lea    rdi,[rsp+0x80]
    0x2061b96: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061b9b: lea    rdi,[rsp+0x60]
    0x2061ba0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061ba5: mov    rdi,r15
    0x2061ba8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061bad: add    rbx,0x10
    0x2061bb1: cmp    rbp,rbx
    0x2061bb4: jne    2061930
    0x2061bba: lea    rdi,[rsp+0x30]
    0x2061bbf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061bc4: lea    rdi,[rsp+0x10]
    0x2061bc9: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x2061bce: mov    r15,QWORD PTR [rsp]
    0x2061bd2: mov    rax,r15
    0x2061bd5: add    rsp,0x158
    0x2061bdc: pop    rbx
    0x2061bdd: pop    r12
    0x2061bdf: pop    r13
    0x2061be1: pop    r14
    0x2061be3: pop    r15
    0x2061be5: pop    rbp
    0x2061be6: ret
    0x2061be7: mov    rbx,rax
    0x2061bea: jmp    2061cc2
    0x2061bef: mov    rbx,rax
    0x2061bf2: jmp    2061cc2
    0x2061bf7: mov    rbx,rax
    0x2061bfa: jmp    2061cc2
    0x2061bff: mov    rbx,rax
    0x2061c02: lea    rdi,[rsp+0xc0]
    0x2061c0a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061c0f: jmp    2061ccc
    0x2061c14: jmp    2061c28
    0x2061c16: mov    rbx,rax
    0x2061c19: jmp    2061cb8
    0x2061c1e: mov    rbx,rax
    0x2061c21: jmp    2061cc2
    0x2061c26: jmp    2061c28
    0x2061c28: mov    rbx,rax
    0x2061c2b: jmp    2061ccc
    0x2061c30: mov    rbx,rax
    0x2061c33: jmp    2061cb8
    0x2061c38: mov    rbx,rax
    0x2061c3b: jmp    2061c68
    0x2061c3d: jmp    2061c58
    0x2061c3f: mov    rbx,rax
    0x2061c42: lea    rdi,[rsp+0x40]
    0x2061c47: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061c4c: lea    rdi,[rsp+0x50]
    0x2061c51: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2061c56: jmp    2061c68
    0x2061c58: mov    rbx,rax
    0x2061c5b: lea    rdi,[rsp+0xc0]
    0x2061c63: call   1e2f960 <Localization::String::~String()@plt>
    0x2061c68: lea    rdi,[rsp+0x80]
    0x2061c70: jmp    2061c7d
    0x2061c72: mov    rbx,rax
    0x2061c75: lea    rdi,[rsp+0x140]
    0x2061c7d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061c82: jmp    2061c89
    0x2061c84: jmp    2061c99
    0x2061c86: mov    rbx,rax
    0x2061c89: mov    r15,QWORD PTR [rsp]
    0x2061c8d: lea    rdi,[rsp+0x60]
    0x2061c92: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061c97: jmp    2061ca0
    0x2061c99: mov    rbx,rax
    0x2061c9c: mov    r15,QWORD PTR [rsp]
    0x2061ca0: lea    rdi,[rsp+0xa0]
    0x2061ca8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061cad: jmp    2061cb8
    0x2061caf: jmp    2061cb1
    0x2061cb1: mov    rbx,rax
    0x2061cb4: mov    r15,QWORD PTR [rsp]
    0x2061cb8: lea    rdi,[rsp+0x30]
    0x2061cbd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061cc2: lea    rdi,[rsp+0x10]
    0x2061cc7: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x2061ccc: mov    rdi,r15
    0x2061ccf: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2061cd4: mov    rdi,rbx
    0x2061cd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20617f0";
}
// XP2 pending 0x205d390
void c6::city_transfer::Diplomacy::InitArchive() {
    /* XP2 assembly
    0x205d390: push   rbp
    0x205d391: push   r15
    0x205d393: push   r14
    0x205d395: push   rbx
    0x205d396: sub    rsp,0x18
    0x205d39a: mov    rbp,rdi
    0x205d39d: lea    rbx,[rbp+0x8]
    0x205d3a1: mov    rdi,QWORD PTR [rbp+0xa0]
    0x205d3a8: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x205d3ad: test   al,al
    0x205d3af: je     205d3e3
    0x205d3b1: mov    rdi,QWORD PTR [rbp+0xa0]
    0x205d3b8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205d3bd: lea    rbp,[rsp+0x8]
    0x205d3c2: xor    edx,edx
    0x205d3c4: mov    ecx,0x30
    0x205d3c9: mov    rdi,rbp
    0x205d3cc: mov    esi,eax
    0x205d3ce: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x205d3d3: mov    rdi,rbp
    0x205d3d6: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x205d3db: mov    rdi,rbx
    0x205d3de: mov    rsi,rax
    0x205d3e1: jmp    205d3eb
    0x205d3e3: mov    esi,0xffffffff
    0x205d3e8: mov    rdi,rbx
    0x205d3eb: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x205d3f0: lea    rsi,[rip+0xda699e]        # 2e03d95 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x1f5>
    0x205d3f7: lea    rdi,[rsp+0x8]
    0x205d3fc: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x205d401: lea    rdi,[rsp+0x10]
    0x205d406: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x205d40b: lea    r14,[rip+0xed7188]        # 2f3459a <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2da>
    0x205d412: lea    rbx,[rsp+0x10]
    0x205d417: lea    r15,[rsp+0x8]
    0x205d41c: xor    ebp,ebp
    0x205d41e: xchg   ax,ax
    0x205d420: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x205d425: mov    rdi,rax
    0x205d428: mov    esi,ebp
    0x205d42a: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x205d42f: mov    rdi,rax
    0x205d432: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x205d437: test   al,al
    0x205d439: je     205d455
    0x205d43b: xor    eax,eax
    0x205d43d: mov    rdi,rbx
    0x205d440: mov    rsi,r14
    0x205d443: mov    edx,ebp
    0x205d445: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205d44a: mov    rdi,r15
    0x205d44d: mov    rsi,rbx
    0x205d450: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x205d455: add    ebp,0x1
    0x205d458: cmp    ebp,0x40
    0x205d45b: jb     205d420
    0x205d45d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205d462: mov    rbx,rax
    0x205d465: mov    rax,QWORD PTR [rbx]
    0x205d468: mov    rbp,QWORD PTR [rax+0x40]
    0x205d46c: lea    rdi,[rsp+0x8]
    0x205d471: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205d476: lea    rdx,[rip+0xda6d6f]        # 2e041ec <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x64c>
    0x205d47d: mov    esi,0x63048aa5
    0x205d482: xor    ecx,ecx
    0x205d484: mov    rdi,rbx
    0x205d487: mov    r8,rax
    0x205d48a: call   rbp
    0x205d48c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205d491: mov    rbx,rax
    0x205d494: mov    rax,QWORD PTR [rbx]
    0x205d497: mov    rbp,QWORD PTR [rax+0x28]
    0x205d49b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205d4a0: mov    rcx,QWORD PTR [rax]
    0x205d4a3: mov    esi,0x10b39140
    0x205d4a8: mov    rdi,rax
    0x205d4ab: call   QWORD PTR [rcx+0x20]
    0x205d4ae: movzx  edx,al
    0x205d4b1: mov    esi,0x63048aa5
    0x205d4b6: mov    rdi,rbx
    0x205d4b9: call   rbp
    0x205d4bb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205d4c0: mov    rbx,rax
    0x205d4c3: mov    rax,QWORD PTR [rbx]
    0x205d4c6: mov    rbp,QWORD PTR [rax+0x30]
    0x205d4ca: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205d4cf: mov    rcx,QWORD PTR [rax]
    0x205d4d2: mov    esi,0xddb0b817
    0x205d4d7: mov    rdi,rax
    0x205d4da: call   QWORD PTR [rcx+0x38]
    0x205d4dd: mov    esi,0x63048aa5
    0x205d4e2: mov    rdi,rbx
    0x205d4e5: mov    edx,eax
    0x205d4e7: call   rbp
    0x205d4e9: lea    rdi,[rsp+0x10]
    0x205d4ee: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205d4f3: lea    rdi,[rsp+0x8]
    0x205d4f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205d4fd: add    rsp,0x18
    0x205d501: pop    rbx
    0x205d502: pop    r14
    0x205d504: pop    r15
    0x205d506: pop    rbp
    0x205d507: ret
    0x205d508: mov    rbx,rax
    0x205d50b: jmp    205d51c
    0x205d50d: jmp    205d50f
    0x205d50f: mov    rbx,rax
    0x205d512: lea    rdi,[rsp+0x10]
    0x205d517: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205d51c: lea    rdi,[rsp+0x8]
    0x205d521: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205d526: mov    rdi,rbx
    0x205d529: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x205d390";
}
// XP2 pending 0x205c360
void c6::city_transfer::Diplomacy::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x205c360: push   rbp
    0x205c361: push   r15
    0x205c363: push   r14
    0x205c365: push   r13
    0x205c367: push   r12
    0x205c369: push   rbx
    0x205c36a: sub    rsp,0x548
    0x205c371: mov    rbx,rsi
    0x205c374: mov    r14,rdi
    0x205c377: mov    BYTE PTR [rsp],0x0
    0x205c37b: lea    rdi,[r14+0x230]
    0x205c382: mov    rsi,rsp
    0x205c385: call   1f124e0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::operator=(bool&&)@plt>
    0x205c38a: mov    rdi,rbx
    0x205c38d: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x205c392: test   al,al
    0x205c394: je     205cf75
    0x205c39a: mov    rdi,rbx
    0x205c39d: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x205c3a2: test   al,al
    0x205c3a4: jne    205cf75
    0x205c3aa: mov    rdi,rbx
    0x205c3ad: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x205c3b2: mov    ebp,eax
    0x205c3b4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3b9: mov    rdi,rax
    0x205c3bc: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3c1: mov    rdi,rax
    0x205c3c4: call   1f46b90 <GameCore::AI::GlobalAi::GetAllianceHandler()@plt>
    0x205c3c9: mov    r12,rax
    0x205c3cc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3d1: mov    rdi,rax
    0x205c3d4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3d9: mov    rdi,rax
    0x205c3dc: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x205c3e1: mov    r15,rax
    0x205c3e4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3e9: mov    rdi,rax
    0x205c3ec: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3f1: mov    rdi,rax
    0x205c3f4: call   1e82b50 <GameCore::AI::GlobalAi::GetPoliciesHandler()@plt>
    0x205c3f9: cmp    ebp,0xffffffff
    0x205c3fc: je     205c616
    0x205c402: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x205c407: mov    rdi,rax
    0x205c40a: mov    esi,ebp
    0x205c40c: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x205c411: mov    rdi,rax
    0x205c414: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x205c419: mov    r13,rax
    0x205c41c: lea    rdi,[r14+0x6048]
    0x205c423: call   1ec5e40 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::edit()@plt>
    0x205c428: mov    rbp,rax
    0x205c42b: mov    rdi,rbx
    0x205c42e: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x205c433: mov    QWORD PTR [rsp+0x18],r15
    0x205c438: mov    r15d,eax
    0x205c43b: mov    rdi,rbx
    0x205c43e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x205c443: mov    rdi,r12
    0x205c446: mov    rsi,rbp
    0x205c449: mov    rdx,r13
    0x205c44c: mov    ecx,r15d
    0x205c44f: mov    r8d,eax
    0x205c452: call   1f2e280 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x205c457: mov    QWORD PTR [rsp+0x20],r14
    0x205c45c: lea    rdi,[r14+0x5fa8]
    0x205c463: call   1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205c468: mov    r15,rax
    0x205c46b: mov    rdi,rbx
    0x205c46e: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x205c473: mov    ebp,eax
    0x205c475: mov    rdi,rbx
    0x205c478: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x205c47d: mov    rdi,QWORD PTR [rsp+0x18]
    0x205c482: mov    rsi,r15
    0x205c485: mov    rdx,r13
    0x205c488: mov    ecx,ebp
    0x205c48a: mov    r8d,eax
    0x205c48d: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x205c492: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c497: mov    rdi,rax
    0x205c49a: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x205c49f: mov    rdi,rax
    0x205c4a2: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x205c4a7: mov    rbx,rax
    0x205c4aa: call   1f6f7f0 <GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql()@plt>
    0x205c4af: mov    rdi,rsp
    0x205c4b2: mov    rsi,rbx
    0x205c4b5: mov    rdx,rax
    0x205c4b8: mov    rcx,r13
    0x205c4bb: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x205c4c0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c4c5: mov    rdi,rax
    0x205c4c8: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x205c4cd: mov    rdi,rax
    0x205c4d0: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x205c4d5: mov    r14,rax
    0x205c4d8: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x205c4dd: mov    QWORD PTR [rsp+0x18],rax
    0x205c4e2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c4e7: mov    rdi,rax
    0x205c4ea: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c4ef: mov    rdi,rax
    0x205c4f2: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x205c4f7: mov    QWORD PTR [rsp+0x28],rax
    0x205c4fc: mov    rax,QWORD PTR [rsp+0x20]
    0x205c501: lea    rdi,[rax+0x61f0]
    0x205c508: mov    rax,QWORD PTR [rsp+0x8]
    0x205c50d: sub    rax,QWORD PTR [rsp]
    0x205c511: shr    rax,0x4
    0x205c515: mov    esi,eax
    0x205c517: mov    QWORD PTR [rsp+0x30],rdi
    0x205c51c: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x205c521: mov    rbp,QWORD PTR [rsp]
    0x205c525: mov    rax,QWORD PTR [rsp+0x8]
    0x205c52a: mov    QWORD PTR [rsp+0x38],rax
    0x205c52f: cmp    rbp,rax
    0x205c532: je     205c607
    0x205c538: lea    rbx,[rsp+0x50]
    0x205c53d: lea    r13,[rsp+0x40]
    0x205c542: mov    rdi,QWORD PTR [rbp+0x0]
    0x205c546: mov    rax,QWORD PTR [rdi]
    0x205c549: call   QWORD PTR [rax+0x68]
    0x205c54c: mov    rdi,rbx
    0x205c54f: mov    rsi,r14
    0x205c552: mov    rdx,rax
    0x205c555: call   1e02fd0 <GameEffects::RequirementSystem::GetRequirementSetDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x205c55a: mov    rdi,QWORD PTR [rsp+0x50]
    0x205c55f: test   rdi,rdi
    0x205c562: je     205c5f0
    0x205c568: mov    rax,QWORD PTR [rdi]
    0x205c56b: call   QWORD PTR [rax+0x20]
    0x205c56e: mov    r12,QWORD PTR [rax]
    0x205c571: mov    r15,QWORD PTR [rax+0x8]
    0x205c575: cmp    r12,r15
    0x205c578: je     205c5f0
    0x205c57a: nop    WORD PTR [rax+rax*1+0x0]
    0x205c580: mov    rdi,r13
    0x205c583: mov    rsi,r14
    0x205c586: mov    rdx,r12
    0x205c589: call   1eaaf80 <GameEffects::RequirementSystem::GetRequirementDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x205c58e: mov    rdi,QWORD PTR [rsp+0x40]
    0x205c593: test   rdi,rdi
    0x205c596: je     205c5b5
    0x205c598: mov    rax,QWORD PTR [rdi]
    0x205c59b: call   QWORD PTR [rax+0x18]
    0x205c59e: mov    rdi,QWORD PTR [rsp+0x18]
    0x205c5a3: mov    esi,eax
    0x205c5a5: lea    rdx,[rip+0xda7add]        # 2e04089 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4e9>
    0x205c5ac: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x205c5b1: test   al,al
    0x205c5b3: jne    205c5c8
    0x205c5b5: mov    rdi,r13
    0x205c5b8: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205c5bd: add    r12,0x18
    0x205c5c1: cmp    r15,r12
    0x205c5c4: jne    205c580
    0x205c5c6: jmp    205c5f0
    0x205c5c8: mov    rdi,QWORD PTR [rsp+0x30]
    0x205c5cd: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x205c5d2: mov    rdi,QWORD PTR [rsp+0x28]
    0x205c5d7: mov    rsi,rbp
    0x205c5da: mov    rdx,rax
    0x205c5dd: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x205c5e2: mov    rdi,r13
    0x205c5e5: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205c5ea: nop    WORD PTR [rax+rax*1+0x0]
    0x205c5f0: mov    rdi,rbx
    0x205c5f3: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x205c5f8: add    rbp,0x10
    0x205c5fc: cmp    rbp,QWORD PTR [rsp+0x38]
    0x205c601: jne    205c542
    0x205c607: mov    rdi,rsp
    0x205c60a: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x205c60f: mov    r14,QWORD PTR [rsp+0x20]
    0x205c614: jmp    205c646
    0x205c616: lea    rdi,[r14+0x5fa8]
    0x205c61d: call   1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205c622: mov    rbx,rax
    0x205c625: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x205c62a: mov    rdi,rax
    0x205c62d: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x205c632: mov    DWORD PTR [rsp],0x0
    0x205c639: mov    rdx,rsp
    0x205c63c: mov    rdi,rbx
    0x205c63f: mov    esi,eax
    0x205c641: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x205c646: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x205c64b: mov    rdi,rax
    0x205c64e: call   1f7a5c0 <GameCore::Context::Instance::GetWorldBuilder()@plt>
    0x205c653: mov    rdi,rax
    0x205c656: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x205c65b: test   al,al
    0x205c65d: jne    205cf75
    0x205c663: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c668: mov    rdi,rax
    0x205c66b: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c670: lea    rbx,[rax+0xc78]
    0x205c677: mov    rdx,QWORD PTR [rip+0x1ab5b9a]        # 3b12218 <GameCore::AI::Diplomatic::OnHasMet(GameCore::Player::Instance*, GameCore::Player::Instance*)+0x1ab0ee8>
    0x205c67e: lea    rbp,[rsp+0x510]
    0x205c686: xor    ecx,ecx
    0x205c688: mov    rdi,rbp
    0x205c68b: mov    rsi,r14
    0x205c68e: call   1e0bdb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))@plt>
    0x205c693: mov    rdi,rsp
    0x205c696: mov    rsi,rbx
    0x205c699: mov    rdx,rbp
    0x205c69c: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c6a1: lea    rdi,[r14+0xc0]
    0x205c6a8: mov    rsi,rsp
    0x205c6ab: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c6b0: mov    rdi,rsp
    0x205c6b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c6b8: lea    rdi,[rsp+0x510]
    0x205c6c0: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c6c5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c6ca: mov    rdi,rax
    0x205c6cd: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c6d2: lea    rbx,[rax+0xcc0]
    0x205c6d9: mov    rdx,QWORD PTR [rip+0x1ab4760]        # 3b10e40 <GameCore::AI::Diplomatic::GoToWarWith(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)+0x1aaf010>
    0x205c6e0: lea    rbp,[rsp+0x4e0]
    0x205c6e8: xor    ecx,ecx
    0x205c6ea: mov    rdi,rbp
    0x205c6ed: mov    rsi,r14
    0x205c6f0: call   1f6ad50 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))@plt>
    0x205c6f5: mov    rdi,rsp
    0x205c6f8: mov    rsi,rbx
    0x205c6fb: mov    rdx,rbp
    0x205c6fe: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x205c703: lea    rdi,[r14+0x120]
    0x205c70a: mov    rsi,rsp
    0x205c70d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c712: mov    rdi,rsp
    0x205c715: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c71a: lea    rdi,[rsp+0x4e0]
    0x205c722: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x205c727: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c72c: mov    rdi,rax
    0x205c72f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c734: lea    rbx,[rax+0xcd8]
    0x205c73b: mov    rdx,QWORD PTR [rip+0x1ab53ee]        # 3b11b30 <GameCore::AI::Diplomatic::MakePeaceWith(GameCore::Player::Instance*, GameCore::Player::Instance*)+0x1aafc40>
    0x205c742: lea    rbp,[rsp+0x4b0]
    0x205c74a: xor    ecx,ecx
    0x205c74c: mov    rdi,rbp
    0x205c74f: mov    rsi,r14
    0x205c752: call   1e0bdb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))@plt>
    0x205c757: mov    rdi,rsp
    0x205c75a: mov    rsi,rbx
    0x205c75d: mov    rdx,rbp
    0x205c760: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c765: lea    rdi,[r14+0x130]
    0x205c76c: mov    rsi,rsp
    0x205c76f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c774: mov    rdi,rsp
    0x205c777: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c77c: lea    rdi,[rsp+0x4b0]
    0x205c784: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c789: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c78e: mov    rdi,rax
    0x205c791: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c796: lea    rbx,[rax+0x5a0]
    0x205c79d: mov    rdx,QWORD PTR [rip+0x1abd40c]        # 3b19bb0 <GameCore::AI::Diplomatic::OnDealEnacted(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)+0x1ab7c00>
    0x205c7a4: lea    rbp,[rsp+0x480]
    0x205c7ac: xor    ecx,ecx
    0x205c7ae: mov    rdi,rbp
    0x205c7b1: mov    rsi,r14
    0x205c7b4: call   1ee8c00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&))@plt>
    0x205c7b9: mov    rdi,rsp
    0x205c7bc: mov    rsi,rbx
    0x205c7bf: mov    rdx,rbp
    0x205c7c2: call   1f41680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>)@plt>
    0x205c7c7: lea    rdi,[r14+0x140]
    0x205c7ce: mov    rsi,rsp
    0x205c7d1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c7d6: mov    rdi,rsp
    0x205c7d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c7de: lea    rdi,[rsp+0x480]
    0x205c7e6: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x205c7eb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c7f0: mov    rdi,rax
    0x205c7f3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c7f8: lea    rbx,[rax+0x5d0]
    0x205c7ff: mov    rdx,QWORD PTR [rip+0x1ab3d42]        # 3b10548 <GameCore::AI::Diplomatic::OnDealReneged(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)+0x1aae528>
    0x205c806: lea    rbp,[rsp+0x450]
    0x205c80e: xor    ecx,ecx
    0x205c810: mov    rdi,rbp
    0x205c813: mov    rsi,r14
    0x205c816: call   1e17050 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&))@plt>
    0x205c81b: mov    rdi,rsp
    0x205c81e: mov    rsi,rbx
    0x205c821: mov    rdx,rbp
    0x205c824: call   1edad10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>)@plt>
    0x205c829: lea    rdi,[r14+0x150]
    0x205c830: mov    rsi,rsp
    0x205c833: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c838: mov    rdi,rsp
    0x205c83b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c840: lea    rdi,[rsp+0x450]
    0x205c848: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x205c84d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c852: mov    rdi,rax
    0x205c855: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c85a: lea    rbx,[rax+0xcf0]
    0x205c861: mov    rdx,QWORD PTR [rip+0x1abc860]        # 3b190c8 <GameCore::AI::Diplomatic::OnDenounce(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1ab7058>
    0x205c868: lea    rbp,[rsp+0x420]
    0x205c870: xor    ecx,ecx
    0x205c872: mov    rdi,rbp
    0x205c875: mov    rsi,r14
    0x205c878: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c87d: mov    rdi,rsp
    0x205c880: mov    rsi,rbx
    0x205c883: mov    rdx,rbp
    0x205c886: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c88b: lea    rdi,[r14+0x160]
    0x205c892: mov    rsi,rsp
    0x205c895: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c89a: mov    rdi,rsp
    0x205c89d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c8a2: lea    rdi,[rsp+0x420]
    0x205c8aa: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c8af: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c8b4: mov    rdi,rax
    0x205c8b7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c8bc: lea    rbx,[rax+0xd08]
    0x205c8c3: mov    rdx,QWORD PTR [rip+0x1aaf49e]        # 3b0bd68 <GameCore::AI::Diplomatic::OnDenounceEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa9c78>
    0x205c8ca: lea    rbp,[rsp+0x3f0]
    0x205c8d2: xor    ecx,ecx
    0x205c8d4: mov    rdi,rbp
    0x205c8d7: mov    rsi,r14
    0x205c8da: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c8df: mov    rdi,rsp
    0x205c8e2: mov    rsi,rbx
    0x205c8e5: mov    rdx,rbp
    0x205c8e8: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c8ed: lea    rdi,[r14+0x170]
    0x205c8f4: mov    rsi,rsp
    0x205c8f7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c8fc: mov    rdi,rsp
    0x205c8ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c904: lea    rdi,[rsp+0x3f0]
    0x205c90c: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c911: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c916: mov    rdi,rax
    0x205c919: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c91e: mov    rbx,rax
    0x205c921: mov    rdx,QWORD PTR [rip+0x1aa9b00]        # 3b06428 <GameCore::AI::Diplomatic::OnDeclaredFriend(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa42b8>
    0x205c928: lea    rbp,[rsp+0x3c0]
    0x205c930: xor    ecx,ecx
    0x205c932: mov    rdi,rbp
    0x205c935: mov    rsi,r14
    0x205c938: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c93d: lea    rdi,[rsp+0xc0]
    0x205c945: mov    rsi,rbp
    0x205c948: call   1e62c00 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c94d: add    rbx,0xd20
    0x205c954: mov    rdi,rsp
    0x205c957: lea    rdx,[rsp+0xc0]
    0x205c95f: mov    rsi,rbx
    0x205c962: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c967: lea    rdi,[r14+0x180]
    0x205c96e: mov    rsi,rsp
    0x205c971: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c976: mov    rdi,rsp
    0x205c979: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c97e: lea    rdi,[rsp+0xc0]
    0x205c986: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c98b: lea    rdi,[rsp+0x3c0]
    0x205c993: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c998: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c99d: mov    rdi,rax
    0x205c9a0: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c9a5: lea    rbx,[rax+0xd38]
    0x205c9ac: mov    rdx,QWORD PTR [rip+0x1aaf835]        # 3b0c1e8 <GameCore::AI::Diplomatic::OnDeclaredFriendEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa9fb8>
    0x205c9b3: lea    rbp,[rsp+0x390]
    0x205c9bb: xor    ecx,ecx
    0x205c9bd: mov    rdi,rbp
    0x205c9c0: mov    rsi,r14
    0x205c9c3: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c9c8: mov    rdi,rsp
    0x205c9cb: mov    rsi,rbx
    0x205c9ce: mov    rdx,rbp
    0x205c9d1: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c9d6: lea    rdi,[r14+0x190]
    0x205c9dd: mov    rsi,rsp
    0x205c9e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c9e5: mov    rdi,rsp
    0x205c9e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c9ed: lea    rdi,[rsp+0x390]
    0x205c9f5: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c9fa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c9ff: mov    rdi,rax
    0x205ca02: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ca07: mov    rbx,rax
    0x205ca0a: mov    rdx,QWORD PTR [rip+0x1ac4d17]        # 3b21728 <GameCore::AI::Diplomatic::OnAlliance(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)+0x1abf478>
    0x205ca11: lea    rbp,[rsp+0x360]
    0x205ca19: xor    ecx,ecx
    0x205ca1b: mov    rdi,rbp
    0x205ca1e: mov    rsi,r14
    0x205ca21: call   1f00e60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))@plt>
    0x205ca26: lea    rdi,[rsp+0x90]
    0x205ca2e: mov    rsi,rbp
    0x205ca31: call   1efc3e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>)@plt>
    0x205ca36: add    rbx,0xd50
    0x205ca3d: mov    rdi,rsp
    0x205ca40: lea    rdx,[rsp+0x90]
    0x205ca48: mov    rsi,rbx
    0x205ca4b: call   1e97c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>)@plt>
    0x205ca50: lea    rdi,[r14+0x1a0]
    0x205ca57: mov    rsi,rsp
    0x205ca5a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ca5f: mov    rdi,rsp
    0x205ca62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ca67: lea    rdi,[rsp+0x90]
    0x205ca6f: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205ca74: lea    rdi,[rsp+0x360]
    0x205ca7c: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205ca81: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ca86: mov    rdi,rax
    0x205ca89: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ca8e: mov    rbx,rax
    0x205ca91: mov    rdx,QWORD PTR [rip+0x1ab0920]        # 3b0d3b8 <GameCore::AI::Diplomatic::OnAllianceEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)+0x1aab088>
    0x205ca98: lea    rbp,[rsp+0x330]
    0x205caa0: xor    ecx,ecx
    0x205caa2: mov    rdi,rbp
    0x205caa5: mov    rsi,r14
    0x205caa8: call   1f00e60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))@plt>
    0x205caad: lea    rdi,[rsp+0x60]
    0x205cab2: mov    rsi,rbp
    0x205cab5: call   1efc3e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>)@plt>
    0x205caba: add    rbx,0xd68
    0x205cac1: mov    rdi,rsp
    0x205cac4: lea    rdx,[rsp+0x60]
    0x205cac9: mov    rsi,rbx
    0x205cacc: call   1e97c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>)@plt>
    0x205cad1: lea    rdi,[r14+0x1b0]
    0x205cad8: mov    rsi,rsp
    0x205cadb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cae0: mov    rdi,rsp
    0x205cae3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cae8: lea    rdi,[rsp+0x60]
    0x205caed: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205caf2: lea    rdi,[rsp+0x330]
    0x205cafa: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205caff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cb04: mov    rdi,rax
    0x205cb07: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cb0c: lea    rbx,[rax+0x918]
    0x205cb13: mov    rdx,QWORD PTR [rip+0x1ab670e]        # 3b13228 <GameCore::AI::Diplomatic::ReinitializeStates(GameCore::Player::Instance const*)+0x1ab1d18>
    0x205cb1a: lea    rbp,[rsp+0x300]
    0x205cb22: xor    ecx,ecx
    0x205cb24: mov    rdi,rbp
    0x205cb27: mov    rsi,r14
    0x205cb2a: call   1f80a50 <std::__1::function<void (GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*))@plt>
    0x205cb2f: mov    rdi,rsp
    0x205cb32: mov    rsi,rbx
    0x205cb35: mov    rdx,rbp
    0x205cb38: call   1f20f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*)>)@plt>
    0x205cb3d: lea    rdi,[r14+0x1d0]
    0x205cb44: mov    rsi,rsp
    0x205cb47: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cb4c: mov    rdi,rsp
    0x205cb4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cb54: lea    rdi,[rsp+0x300]
    0x205cb5c: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x205cb61: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cb66: mov    rdi,rax
    0x205cb69: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cb6e: lea    rbx,[rax+0x930]
    0x205cb75: mov    rdx,QWORD PTR [rip+0x1ab8b54]        # 3b156d0 <GameCore::AI::Diplomatic::OnPlayerIntroduced(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)+0x1ab31d0>
    0x205cb7c: lea    rbp,[rsp+0x2d0]
    0x205cb84: xor    ecx,ecx
    0x205cb86: mov    rdi,rbp
    0x205cb89: mov    rsi,r14
    0x205cb8c: call   1f7e760 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))@plt>
    0x205cb91: mov    rdi,rsp
    0x205cb94: mov    rsi,rbx
    0x205cb97: mov    rdx,rbp
    0x205cb9a: call   1e6d960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x205cb9f: lea    rdi,[r14+0x1e0]
    0x205cba6: mov    rsi,rsp
    0x205cba9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cbae: mov    rdi,rsp
    0x205cbb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cbb6: lea    rdi,[rsp+0x2d0]
    0x205cbbe: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x205cbc3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cbc8: mov    rdi,rax
    0x205cbcb: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cbd0: lea    rbx,[rax+0xa98]
    0x205cbd7: mov    rdx,QWORD PTR [rip+0x1ab9292]        # 3b15e70 <GameCore::AI::Diplomatic::OnEmergencyAllianceOffered(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1ab3960>
    0x205cbde: lea    rbp,[rsp+0x2a0]
    0x205cbe6: xor    ecx,ecx
    0x205cbe8: mov    rdi,rbp
    0x205cbeb: mov    rsi,r14
    0x205cbee: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205cbf3: mov    rdi,rsp
    0x205cbf6: mov    rsi,rbx
    0x205cbf9: mov    rdx,rbp
    0x205cbfc: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205cc01: lea    rdi,[r14+0x200]
    0x205cc08: mov    rsi,rsp
    0x205cc0b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cc10: mov    rdi,rsp
    0x205cc13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cc18: lea    rdi,[rsp+0x2a0]
    0x205cc20: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cc25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cc2a: mov    rdi,rax
    0x205cc2d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cc32: lea    rbx,[rax+0xab0]
    0x205cc39: mov    rdx,QWORD PTR [rip+0x1ab9d50]        # 3b16990 <GameCore::AI::Diplomatic::OnEmergencyAllianceStarted(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1ab4320>
    0x205cc40: lea    rbp,[rsp+0x270]
    0x205cc48: xor    ecx,ecx
    0x205cc4a: mov    rdi,rbp
    0x205cc4d: mov    rsi,r14
    0x205cc50: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205cc55: mov    rdi,rsp
    0x205cc58: mov    rsi,rbx
    0x205cc5b: mov    rdx,rbp
    0x205cc5e: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205cc63: lea    rdi,[r14+0x210]
    0x205cc6a: mov    rsi,rsp
    0x205cc6d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cc72: mov    rdi,rsp
    0x205cc75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cc7a: lea    rdi,[rsp+0x270]
    0x205cc82: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cc87: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cc8c: mov    rdi,rax
    0x205cc8f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cc94: lea    rbx,[rax+0xac8]
    0x205cc9b: mov    rdx,QWORD PTR [rip+0x1ac3316]        # 3b1ffb8 <GameCore::AI::Diplomatic::OnEmergencyAllianceEnded(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1abd588>
    0x205cca2: lea    rbp,[rsp+0x240]
    0x205ccaa: xor    ecx,ecx
    0x205ccac: mov    rdi,rbp
    0x205ccaf: mov    rsi,r14
    0x205ccb2: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205ccb7: mov    rdi,rsp
    0x205ccba: mov    rsi,rbx
    0x205ccbd: mov    rdx,rbp
    0x205ccc0: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205ccc5: lea    rdi,[r14+0x220]
    0x205cccc: mov    rsi,rsp
    0x205cccf: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ccd4: mov    rdi,rsp
    0x205ccd7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ccdc: lea    rdi,[rsp+0x240]
    0x205cce4: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cce9: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ccf0: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ccf5: lea    rbx,[rax+0x1f8]
    0x205ccfc: mov    rdx,QWORD PTR [rip+0x1ac3ba5]        # 3b208a8 <GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ac1948>
    0x205cd03: lea    rbp,[rsp+0x210]
    0x205cd0b: xor    ecx,ecx
    0x205cd0d: mov    rdi,rbp
    0x205cd10: mov    rsi,r14
    0x205cd13: call   1efe3d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x205cd18: mov    rdi,rsp
    0x205cd1b: mov    rsi,rbx
    0x205cd1e: mov    rdx,rbp
    0x205cd21: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x205cd26: lea    rdi,[r14+0xd0]
    0x205cd2d: mov    rsi,rsp
    0x205cd30: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cd35: mov    rdi,rsp
    0x205cd38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cd3d: lea    rdi,[rsp+0x210]
    0x205cd45: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x205cd4a: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cd51: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cd56: lea    rbx,[rax+0x1e0]
    0x205cd5d: lea    rbp,[rsp+0x1e0]
    0x205cd65: mov    rdi,rbp
    0x205cd68: mov    rsi,r14
    0x205cd6b: call   2063be0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_5, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_5)>
    0x205cd70: mov    rdi,rsp
    0x205cd73: mov    rsi,rbx
    0x205cd76: mov    rdx,rbp
    0x205cd79: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x205cd7e: lea    rdi,[r14+0xe0]
    0x205cd85: mov    rsi,rsp
    0x205cd88: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cd8d: mov    rdi,rsp
    0x205cd90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cd95: lea    rdi,[rsp+0x1e0]
    0x205cd9d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x205cda2: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cda9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cdae: lea    rbx,[rax+0x258]
    0x205cdb5: mov    rdx,QWORD PTR [rip+0x1ab1d7c]        # 3b0eb38 <GameCore::AI::Diplomatic::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1aadfc8>
    0x205cdbc: lea    rbp,[rsp+0x1b0]
    0x205cdc4: xor    ecx,ecx
    0x205cdc6: mov    rdi,rbp
    0x205cdc9: mov    rsi,r14
    0x205cdcc: call   1ed1f20 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Diplomatic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Diplomatic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x205cdd1: mov    rdi,rsp
    0x205cdd4: mov    rsi,rbx
    0x205cdd7: mov    rdx,rbp
    0x205cdda: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x205cddf: lea    rdi,[r14+0xf0]
    0x205cde6: mov    rsi,rsp
    0x205cde9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cdee: mov    rdi,rsp
    0x205cdf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cdf6: lea    rdi,[rsp+0x1b0]
    0x205cdfe: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x205ce03: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ce0a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ce0f: lea    rbx,[rax+0x120]
    0x205ce16: lea    rbp,[rsp+0x180]
    0x205ce1e: mov    rdi,rbp
    0x205ce21: mov    rsi,r14
    0x205ce24: call   2063c00 <std::__1::function<void (GameCore::PlayerTypes, int)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_6, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_6)>
    0x205ce29: mov    rdi,rsp
    0x205ce2c: mov    rsi,rbx
    0x205ce2f: mov    rdx,rbp
    0x205ce32: call   1e96a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int)>)@plt>
    0x205ce37: lea    rdi,[r14+0x100]
    0x205ce3e: mov    rsi,rsp
    0x205ce41: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ce46: mov    rdi,rsp
    0x205ce49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ce4e: lea    rdi,[rsp+0x180]
    0x205ce56: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205ce5b: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ce62: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ce67: lea    rbx,[rax+0x138]
    0x205ce6e: lea    rbp,[rsp+0x150]
    0x205ce76: mov    rdi,rbp
    0x205ce79: mov    rsi,r14
    0x205ce7c: call   2063c20 <std::__1::function<void (GameCore::PlayerTypes, int)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7)>
    0x205ce81: mov    rdi,rsp
    0x205ce84: mov    rsi,rbx
    0x205ce87: mov    rdx,rbp
    0x205ce8a: call   1e96a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int)>)@plt>
    0x205ce8f: lea    rdi,[r14+0x110]
    0x205ce96: mov    rsi,rsp
    0x205ce99: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ce9e: mov    rdi,rsp
    0x205cea1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cea6: lea    rdi,[rsp+0x150]
    0x205ceae: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205ceb3: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ceba: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cebf: lea    rbx,[rax+0x270]
    0x205cec6: mov    rdx,QWORD PTR [rip+0x1aa9f5b]        # 3b06e28 <GameCore::AI::Diplomatic::ReceiveContract(GameCore::AI::Control::Handle&)+0x1aa5b58>
    0x205cecd: lea    rbp,[rsp+0x120]
    0x205ced5: xor    ecx,ecx
    0x205ced7: mov    rdi,rbp
    0x205ceda: mov    rsi,r14
    0x205cedd: call   1e5e2d0 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Diplomatic*, bool (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::Handle&))@plt>
    0x205cee2: mov    rdi,rsp
    0x205cee5: mov    rsi,rbx
    0x205cee8: mov    rdx,rbp
    0x205ceeb: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x205cef0: lea    rdi,[r14+0x1c0]
    0x205cef7: mov    rsi,rsp
    0x205cefa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ceff: mov    rdi,rsp
    0x205cf02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cf07: lea    rdi,[rsp+0x120]
    0x205cf0f: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x205cf14: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cf1b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cf20: lea    rbx,[rax+0x2a0]
    0x205cf27: mov    rdx,QWORD PTR [rip+0x1aaca2a]        # 3b09958 <GameCore::AI::Diplomatic::OnChangedDiplomaticState(GameCore::PlayerTypes, int, int)+0x1aa7568>
    0x205cf2e: lea    rbp,[rsp+0xf0]
    0x205cf36: xor    ecx,ecx
    0x205cf38: mov    rdi,rbp
    0x205cf3b: mov    rsi,r14
    0x205cf3e: call   1f0d040 <std::__1::function<void (GameCore::PlayerTypes, int, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))@plt>
    0x205cf43: mov    rdi,rsp
    0x205cf46: mov    rsi,rbx
    0x205cf49: mov    rdx,rbp
    0x205cf4c: call   1f2a3e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int, int)>)@plt>
    0x205cf51: lea    rdi,[r14+0x1f0]
    0x205cf58: mov    rsi,rsp
    0x205cf5b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cf60: mov    rdi,rsp
    0x205cf63: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cf68: lea    rdi,[rsp+0xf0]
    0x205cf70: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x205cf75: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x205cf7a: mov    rdi,rax
    0x205cf7d: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x205cf82: mov    rcx,QWORD PTR [rax]
    0x205cf85: lea    rsi,[rip+0xda7113]        # 2e0409f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4ff>
    0x205cf8c: mov    edx,0xffffffff
    0x205cf91: mov    rdi,rax
    0x205cf94: call   QWORD PTR [rcx+0x18]
    0x205cf97: mov    rdi,QWORD PTR [r14+0xab8]
    0x205cf9e: mov    QWORD PTR [r14+0xab8],rax
    0x205cfa5: test   rdi,rdi
    0x205cfa8: je     205cfaf
    0x205cfaa: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x205cfaf: add    rsp,0x548
    0x205cfb6: pop    rbx
    0x205cfb7: pop    r12
    0x205cfb9: pop    r13
    0x205cfbb: pop    r14
    0x205cfbd: pop    r15
    0x205cfbf: pop    rbp
    0x205cfc0: ret
    0x205cfc1: mov    rbx,rax
    0x205cfc4: mov    rdi,rsp
    0x205cfc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cfcc: jmp    205cfd1
    0x205cfce: mov    rbx,rax
    0x205cfd1: lea    rdi,[rsp+0xf0]
    0x205cfd9: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x205cfde: mov    rdi,rbx
    0x205cfe1: call   1f76d40 <_Unwind_Resume@plt>
    0x205cfe6: mov    rbx,rax
    0x205cfe9: mov    rdi,rsp
    0x205cfec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cff1: jmp    205cff6
    0x205cff3: mov    rbx,rax
    0x205cff6: lea    rdi,[rsp+0x120]
    0x205cffe: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x205d003: mov    rdi,rbx
    0x205d006: call   1f76d40 <_Unwind_Resume@plt>
    0x205d00b: mov    rbx,rax
    0x205d00e: mov    rdi,rsp
    0x205d011: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d016: jmp    205d01b
    0x205d018: mov    rbx,rax
    0x205d01b: lea    rdi,[rsp+0x150]
    0x205d023: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205d028: mov    rdi,rbx
    0x205d02b: call   1f76d40 <_Unwind_Resume@plt>
    0x205d030: mov    rbx,rax
    0x205d033: mov    rdi,rsp
    0x205d036: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d03b: jmp    205d040
    0x205d03d: mov    rbx,rax
    0x205d040: lea    rdi,[rsp+0x180]
    0x205d048: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205d04d: mov    rdi,rbx
    0x205d050: call   1f76d40 <_Unwind_Resume@plt>
    0x205d055: mov    rbx,rax
    0x205d058: mov    rdi,rsp
    0x205d05b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d060: jmp    205d065
    0x205d062: mov    rbx,rax
    0x205d065: lea    rdi,[rsp+0x1b0]
    0x205d06d: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x205d072: mov    rdi,rbx
    0x205d075: call   1f76d40 <_Unwind_Resume@plt>
    0x205d07a: mov    rbx,rax
    0x205d07d: mov    rdi,rsp
    0x205d080: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d085: jmp    205d08a
    0x205d087: mov    rbx,rax
    0x205d08a: lea    rdi,[rsp+0x1e0]
    0x205d092: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x205d097: mov    rdi,rbx
    0x205d09a: call   1f76d40 <_Unwind_Resume@plt>
    0x205d09f: mov    rbx,rax
    0x205d0a2: mov    rdi,rsp
    0x205d0a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0aa: jmp    205d0af
    0x205d0ac: mov    rbx,rax
    0x205d0af: lea    rdi,[rsp+0x210]
    0x205d0b7: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x205d0bc: mov    rdi,rbx
    0x205d0bf: call   1f76d40 <_Unwind_Resume@plt>
    0x205d0c4: mov    rbx,rax
    0x205d0c7: mov    rdi,rsp
    0x205d0ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0cf: jmp    205d0d4
    0x205d0d1: mov    rbx,rax
    0x205d0d4: lea    rdi,[rsp+0x240]
    0x205d0dc: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d0e1: mov    rdi,rbx
    0x205d0e4: call   1f76d40 <_Unwind_Resume@plt>
    0x205d0e9: mov    rbx,rax
    0x205d0ec: mov    rdi,rsp
    0x205d0ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0f4: jmp    205d0f9
    0x205d0f6: mov    rbx,rax
    0x205d0f9: lea    rdi,[rsp+0x270]
    0x205d101: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d106: mov    rdi,rbx
    0x205d109: call   1f76d40 <_Unwind_Resume@plt>
    0x205d10e: mov    rbx,rax
    0x205d111: mov    rdi,rsp
    0x205d114: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d119: jmp    205d11e
    0x205d11b: mov    rbx,rax
    0x205d11e: lea    rdi,[rsp+0x2a0]
    0x205d126: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d12b: mov    rdi,rbx
    0x205d12e: call   1f76d40 <_Unwind_Resume@plt>
    0x205d133: mov    rbx,rax
    0x205d136: mov    rdi,rsp
    0x205d139: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d13e: jmp    205d143
    0x205d140: mov    rbx,rax
    0x205d143: lea    rdi,[rsp+0x2d0]
    0x205d14b: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x205d150: mov    rdi,rbx
    0x205d153: call   1f76d40 <_Unwind_Resume@plt>
    0x205d158: mov    rbx,rax
    0x205d15b: mov    rdi,rsp
    0x205d15e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d163: jmp    205d168
    0x205d165: mov    rbx,rax
    0x205d168: lea    rdi,[rsp+0x300]
    0x205d170: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x205d175: mov    rdi,rbx
    0x205d178: call   1f76d40 <_Unwind_Resume@plt>
    0x205d17d: mov    rbx,rax
    0x205d180: mov    rdi,rsp
    0x205d183: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d188: jmp    205d18d
    0x205d18a: mov    rbx,rax
    0x205d18d: lea    rdi,[rsp+0x60]
    0x205d192: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205d197: jmp    205d19c
    0x205d199: mov    rbx,rax
    0x205d19c: lea    rdi,[rsp+0x330]
    0x205d1a4: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205d1a9: mov    rdi,rbx
    0x205d1ac: call   1f76d40 <_Unwind_Resume@plt>
    0x205d1b1: mov    rbx,rax
    0x205d1b4: mov    rdi,rsp
    0x205d1b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d1bc: jmp    205d1c1
    0x205d1be: mov    rbx,rax
    0x205d1c1: lea    rdi,[rsp+0x90]
    0x205d1c9: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205d1ce: jmp    205d1d3
    0x205d1d0: mov    rbx,rax
    0x205d1d3: lea    rdi,[rsp+0x360]
    0x205d1db: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205d1e0: mov    rdi,rbx
    0x205d1e3: call   1f76d40 <_Unwind_Resume@plt>
    0x205d1e8: mov    rbx,rax
    0x205d1eb: mov    rdi,rsp
    0x205d1ee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d1f3: jmp    205d1f8
    0x205d1f5: mov    rbx,rax
    0x205d1f8: lea    rdi,[rsp+0x390]
    0x205d200: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d205: mov    rdi,rbx
    0x205d208: call   1f76d40 <_Unwind_Resume@plt>
    0x205d20d: mov    rbx,rax
    0x205d210: mov    rdi,rsp
    0x205d213: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d218: jmp    205d21d
    0x205d21a: mov    rbx,rax
    0x205d21d: lea    rdi,[rsp+0xc0]
    0x205d225: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d22a: jmp    205d22f
    0x205d22c: mov    rbx,rax
    0x205d22f: lea    rdi,[rsp+0x3c0]
    0x205d237: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d23c: mov    rdi,rbx
    0x205d23f: call   1f76d40 <_Unwind_Resume@plt>
    0x205d244: mov    rbx,rax
    0x205d247: mov    rdi,rsp
    0x205d24a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d24f: jmp    205d254
    0x205d251: mov    rbx,rax
    0x205d254: lea    rdi,[rsp+0x3f0]
    0x205d25c: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d261: mov    rdi,rbx
    0x205d264: call   1f76d40 <_Unwind_Resume@plt>
    0x205d269: mov    rbx,rax
    0x205d26c: mov    rdi,rsp
    0x205d26f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d274: jmp    205d279
    0x205d276: mov    rbx,rax
    0x205d279: lea    rdi,[rsp+0x420]
    0x205d281: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d286: mov    rdi,rbx
    0x205d289: call   1f76d40 <_Unwind_Resume@plt>
    0x205d28e: mov    rbx,rax
    0x205d291: mov    rdi,rsp
    0x205d294: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d299: jmp    205d29e
    0x205d29b: mov    rbx,rax
    0x205d29e: lea    rdi,[rsp+0x450]
    0x205d2a6: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x205d2ab: mov    rdi,rbx
    0x205d2ae: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2b3: mov    rbx,rax
    0x205d2b6: mov    rdi,rsp
    0x205d2b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d2be: jmp    205d2c3
    0x205d2c0: mov    rbx,rax
    0x205d2c3: lea    rdi,[rsp+0x480]
    0x205d2cb: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x205d2d0: mov    rdi,rbx
    0x205d2d3: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2d8: mov    rbx,rax
    0x205d2db: mov    rdi,rsp
    0x205d2de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d2e3: jmp    205d2e8
    0x205d2e5: mov    rbx,rax
    0x205d2e8: lea    rdi,[rsp+0x4b0]
    0x205d2f0: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d2f5: mov    rdi,rbx
    0x205d2f8: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2fd: mov    rbx,rax
    0x205d300: mov    rdi,rsp
    0x205d303: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d308: jmp    205d30d
    0x205d30a: mov    rbx,rax
    0x205d30d: lea    rdi,[rsp+0x4e0]
    0x205d315: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x205d31a: mov    rdi,rbx
    0x205d31d: call   1f76d40 <_Unwind_Resume@plt>
    0x205d322: mov    rbx,rax
    0x205d325: mov    rdi,rsp
    0x205d328: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d32d: jmp    205d332
    0x205d32f: mov    rbx,rax
    0x205d332: lea    rdi,[rsp+0x510]
    0x205d33a: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d33f: mov    rdi,rbx
    0x205d342: call   1f76d40 <_Unwind_Resume@plt>
    0x205d347: jmp    205d354
    0x205d349: jmp    205d354
    0x205d34b: jmp    205d354
    0x205d34d: jmp    205d35e
    0x205d34f: mov    rbx,rax
    0x205d352: jmp    205d36b
    0x205d354: mov    rbx,rax
    0x205d357: jmp    205d375
    0x205d359: mov    rbx,rax
    0x205d35c: jmp    205d36b
    0x205d35e: mov    rbx,rax
    0x205d361: lea    rdi,[rsp+0x40]
    0x205d366: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205d36b: lea    rdi,[rsp+0x50]
    0x205d370: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x205d375: mov    rdi,rsp
    0x205d378: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x205d37d: mov    rdi,rbx
    0x205d380: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x205c360";
}
// XP2 pending 0x2060b70
GameCore::AI::OffTurnProcessingStatus c6::city_transfer::Diplomacy::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2060b70: push   rbp
    0x2060b71: push   r15
    0x2060b73: push   r14
    0x2060b75: push   r13
    0x2060b77: push   r12
    0x2060b79: push   rbx
    0x2060b7a: sub    rsp,0x38
    0x2060b7e: mov    r15,rsi
    0x2060b81: mov    rbx,rdi
    0x2060b84: xor    ebp,ebp
    0x2060b86: cmp    BYTE PTR [rbx+0x240],0x0
    0x2060b8d: jne    2060df3
    0x2060b93: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2060b9a: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2060b9f: mov    rdi,rax
    0x2060ba2: call   1e069d0 <GameCore::AI::Military::HasAnalyzedForces() const@plt>
    0x2060ba7: mov    ebp,0x1
    0x2060bac: test   al,al
    0x2060bae: je     2060df3
    0x2060bb4: lea    r12,[rbx+0x230]
    0x2060bbb: lea    rdi,[rbx+0xad0]
    0x2060bc2: call   1ecb590 <GameCore::AI::ActionEvalVector::IsReady() const@plt>
    0x2060bc7: test   al,al
    0x2060bc9: jne    2060dd7
    0x2060bcf: mov    QWORD PTR [rsp+0x10],r12
    0x2060bd4: mov    QWORD PTR [rsp+0x18],r15
    0x2060bd9: lea    rbp,[rbx+0x380]
    0x2060be0: mov    rdi,rbp
    0x2060be3: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060be8: mov    rdi,rax
    0x2060beb: call   1f6ed10 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::begin()@plt>
    0x2060bf0: mov    r15,rax
    0x2060bf3: mov    rdi,rbp
    0x2060bf6: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060bfb: mov    rdi,rax
    0x2060bfe: call   1e2ee90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::end()@plt>
    0x2060c03: mov    r14,rax
    0x2060c06: lea    rdi,[rbx+0x248]
    0x2060c0d: mov    QWORD PTR [rsp+0x28],rdi
    0x2060c12: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060c17: mov    rdi,rax
    0x2060c1a: call   1f6ed10 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::begin()@plt>
    0x2060c1f: mov    rbp,rax
    0x2060c22: cmp    r15,r14
    0x2060c25: je     2060c48
    0x2060c27: nop    WORD PTR [rax+rax*1+0x0]
    0x2060c30: mov    rdi,rbp
    0x2060c33: mov    rsi,r15
    0x2060c36: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2060c3b: add    r15,0x4
    0x2060c3f: add    rbp,0x4
    0x2060c43: cmp    r14,r15
    0x2060c46: jne    2060c30
    0x2060c48: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2060c4d: mov    rdi,rax
    0x2060c50: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2060c55: mov    rbp,rax
    0x2060c58: mov    rdi,rbp
    0x2060c5b: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2060c60: mov    r13,rax
    0x2060c63: mov    rdi,rbp
    0x2060c66: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2060c6b: mov    QWORD PTR [rsp+0x20],rax
    0x2060c70: cmp    r13,rax
    0x2060c73: je     2060d76
    0x2060c79: lea    r15,[rbx+0x4b8]
    0x2060c80: lea    r12,[rsp+0x30]
    0x2060c85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2060c90: mov    ebp,DWORD PTR [r13+0x0]
    0x2060c94: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2060c9b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2060ca0: mov    rdi,rax
    0x2060ca3: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x2060ca8: mov    ecx,0xffffffff
    0x2060cad: lea    rdx,[rsp+0x8]
    0x2060cb2: mov    rdi,rdx
    0x2060cb5: mov    rsi,rax
    0x2060cb8: mov    edx,ebp
    0x2060cba: call   1ea9430 <GameCore::Player::DiplomacyBlackboard::GetDiplomaticModifier(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const@plt>
    0x2060cbf: mov    rdi,QWORD PTR [rsp+0x28]
    0x2060cc4: call   1fb5270 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060cc9: movsxd r14,ebp
    0x2060ccc: mov    rdi,rax
    0x2060ccf: mov    rsi,r14
    0x2060cd2: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2060cd7: mov    rdi,rax
    0x2060cda: lea    rsi,[rsp+0x8]
    0x2060cdf: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2060ce4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2060ce9: mov    rdi,rax
    0x2060cec: mov    esi,r14d
    0x2060cef: call   1e5dcd0 <GameCore::Player::Manager::IsMinor(GameCore::PlayerTypes) const@plt>
    0x2060cf4: test   al,al
    0x2060cf6: je     2060d04
    0x2060cf8: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2060cff: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2060d04: xor    ebp,ebp
    0x2060d06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2060d10: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2060d17: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2060d1c: mov    rdi,rax
    0x2060d1f: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x2060d24: mov    rdi,r12
    0x2060d27: mov    rsi,rax
    0x2060d2a: mov    edx,r14d
    0x2060d2d: mov    ecx,ebp
    0x2060d2f: call   1ea9430 <GameCore::Player::DiplomacyBlackboard::GetDiplomaticModifier(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const@plt>
    0x2060d34: mov    rdi,r15
    0x2060d37: call   1f0cb40 <FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060d3c: mov    rdi,rax
    0x2060d3f: mov    rsi,rbp
    0x2060d42: call   1f4c930 <Types::Vector<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >, 5u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2060d47: mov    rdi,rax
    0x2060d4a: mov    rsi,r14
    0x2060d4d: call   1ef32e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x2060d52: mov    rdi,rax
    0x2060d55: mov    rsi,r12
    0x2060d58: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2060d5d: add    rbp,0x1
    0x2060d61: cmp    rbp,0x5
    0x2060d65: jne    2060d10
    0x2060d67: add    r13,0x4
    0x2060d6b: cmp    r13,QWORD PTR [rsp+0x20]
    0x2060d70: jne    2060c90
    0x2060d76: mov    rdi,rbx
    0x2060d79: call   1fa0f40 <GameCore::AI::Diplomatic::CalculateThreatAndTrust()@plt>
    0x2060d7e: lea    rdi,[rbx+0x2d28]
    0x2060d85: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060d8a: mov    r14,rax
    0x2060d8d: mov    rdi,r14
    0x2060d90: call   1e6fc70 <GameCore::AI::StateVector::begin()@plt>
    0x2060d95: mov    rbp,rax
    0x2060d98: mov    rdi,r14
    0x2060d9b: call   1f78290 <GameCore::AI::StateVector::end()@plt>
    0x2060da0: mov    r14,rax
    0x2060da3: cmp    rbp,r14
    0x2060da6: mov    r15,QWORD PTR [rsp+0x18]
    0x2060dab: mov    r12,QWORD PTR [rsp+0x10]
    0x2060db0: je     2060dd7
    0x2060db2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2060dc0: mov    rdi,rbp
    0x2060dc3: mov    rsi,rbx
    0x2060dc6: call   1e8cd20 <GameCore::AI::DiplomaticState::UpdateScore(GameCore::AI::Diplomatic const*)@plt>
    0x2060dcb: add    rbp,0xc8
    0x2060dd2: cmp    r14,rbp
    0x2060dd5: jne    2060dc0
    0x2060dd7: mov    rdi,r15
    0x2060dda: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x2060ddf: mov    ebp,eax
    0x2060de1: mov    BYTE PTR [rsp+0x7],0x1
    0x2060de6: lea    rsi,[rsp+0x7]
    0x2060deb: mov    rdi,r12
    0x2060dee: call   1f124e0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::operator=(bool&&)@plt>
    0x2060df3: mov    eax,ebp
    0x2060df5: add    rsp,0x38
    0x2060df9: pop    rbx
    0x2060dfa: pop    r12
    0x2060dfc: pop    r13
    0x2060dfe: pop    r14
    0x2060e00: pop    r15
    0x2060e02: pop    rbp
    0x2060e03: ret
    */
    throw "TODO: reconstruct 0x2060b70";
}
// XP2 pending 0x20612d0
bool c6::city_transfer::Diplomacy::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x20612d0: push   r15
    0x20612d2: push   r14
    0x20612d4: push   rbx
    0x20612d5: mov    r15,rsi
    0x20612d8: mov    r14,rdi
    0x20612db: xor    ebx,ebx
    0x20612dd: xor    esi,esi
    0x20612df: mov    rdi,r15
    0x20612e2: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x20612e7: test   al,al
    0x20612e9: je     2061326
    0x20612eb: mov    rdi,r15
    0x20612ee: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20612f3: mov    rcx,QWORD PTR [rax]
    0x20612f6: mov    rdi,rax
    0x20612f9: mov    rsi,r14
    0x20612fc: call   QWORD PTR [rcx+0x88]
    0x2061302: test   al,al
    0x2061304: je     2061324
    0x2061306: add    r14,0x6160
    0x206130d: mov    rdi,r14
    0x2061310: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2061315: mov    rdi,rax
    0x2061318: mov    rsi,r15
    0x206131b: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x2061320: mov    bl,0x1
    0x2061322: jmp    2061326
    0x2061324: xor    ebx,ebx
    0x2061326: mov    eax,ebx
    0x2061328: pop    rbx
    0x2061329: pop    r14
    0x206132b: pop    r15
    0x206132d: ret
    */
    throw "TODO: reconstruct 0x20612d0";
}
// XP2 pending 0x2060870
void c6::city_transfer::Diplomacy::AnalyzeDiplomaticPartners() {
    /* XP2 assembly
    0x2060870: push   rbp
    0x2060871: push   r15
    0x2060873: push   r14
    0x2060875: push   r13
    0x2060877: push   r12
    0x2060879: push   rbx
    0x206087a: sub    rsp,0x58
    0x206087e: mov    r14,rdi
    0x2060881: mov    rdi,QWORD PTR [r14+0xa0]
    0x2060888: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206088d: mov    QWORD PTR [rsp+0x28],rax
    0x2060892: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2060897: mov    QWORD PTR [rsp+0x38],rax
    0x206089c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20608a1: mov    rdi,rax
    0x20608a4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20608a9: mov    r15d,eax
    0x20608ac: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20608b1: mov    rbx,rax
    0x20608b4: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20608b9: mov    rdi,rax
    0x20608bc: call   1ebc300 <GameCore::Game::GlobalParameters::DIPLOMACY_ALLIANCE_TIME_LIMIT() const@plt>
    0x20608c1: mov    edx,0xafc894aa
    0x20608c6: mov    rdi,rbx
    0x20608c9: mov    esi,eax
    0x20608cb: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x20608d0: mov    r12d,eax
    0x20608d3: lea    rbx,[rsp+0x40]
    0x20608d8: mov    rdi,rbx
    0x20608db: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20608e0: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x20608e8: lea    rdx,[rsp+0xc]
    0x20608ed: mov    esi,0x40
    0x20608f2: mov    rdi,rbx
    0x20608f5: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x20608fa: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2060902: lea    rdi,[r14+0x6188]
    0x2060909: lea    rsi,[rsp+0xc]
    0x206090e: mov    QWORD PTR [rsp+0x20],rdi
    0x2060913: call   1fa40a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::operator=(GameCore::PlayerTypes&&)@plt>
    0x2060918: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x206091d: mov    rdi,rax
    0x2060920: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2060925: mov    rbx,rax
    0x2060928: mov    rdi,rbx
    0x206092b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2060930: mov    rbp,rax
    0x2060933: mov    rdi,rbx
    0x2060936: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x206093b: mov    rbx,rax
    0x206093e: cmp    rbp,rbx
    0x2060941: je     2060b2e
    0x2060947: add    r15d,0x1
    0x206094b: sub    r15d,r12d
    0x206094e: mov    DWORD PTR [rsp+0x34],r15d
    0x2060953: mov    DWORD PTR [rsp+0x14],0x0
    0x206095b: mov    r15d,0x1
    0x2060961: mov    QWORD PTR [rsp+0x18],rbx
    0x2060966: jmp    2060980
    0x2060968: mov    rbx,QWORD PTR [rsp+0x18]
    0x206096d: mov    r15d,DWORD PTR [rsp+0x10]
    0x2060972: jmp    2060b05
    0x2060977: nop    WORD PTR [rax+rax*1+0x0]
    0x2060980: mov    r12,QWORD PTR [rbp+0x0]
    0x2060984: cmp    r12,QWORD PTR [r14+0xa0]
    0x206098b: je     2060b05
    0x2060991: mov    rdi,r12
    0x2060994: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060999: mov    rdi,QWORD PTR [rsp+0x28]
    0x206099e: mov    esi,eax
    0x20609a0: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x20609a5: test   al,al
    0x20609a7: je     2060b05
    0x20609ad: mov    rdi,QWORD PTR [r14+0xa0]
    0x20609b4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20609b9: mov    rbx,rax
    0x20609bc: mov    rdi,r12
    0x20609bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20609c4: mov    rdi,rbx
    0x20609c7: mov    esi,eax
    0x20609c9: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20609ce: mov    r13d,eax
    0x20609d1: mov    DWORD PTR [rsp+0x10],r15d
    0x20609d6: mov    rdi,r12
    0x20609d9: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x20609de: mov    rbx,rax
    0x20609e1: mov    rax,QWORD PTR [rbx]
    0x20609e4: mov    r15,QWORD PTR [rax+0x20]
    0x20609e8: mov    rdi,QWORD PTR [r14+0xa0]
    0x20609ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20609f4: mov    rdi,rbx
    0x20609f7: mov    esi,eax
    0x20609f9: mov    edx,r13d
    0x20609fc: call   r15
    0x20609ff: mov    r13d,eax
    0x2060a02: mov    rdi,r12
    0x2060a05: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060a0a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2060a0f: mov    esi,eax
    0x2060a11: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x2060a16: test   al,al
    0x2060a18: je     2060a59
    0x2060a1a: cmp    r13d,DWORD PTR [rsp+0x14]
    0x2060a1f: jle    2060a4b
    0x2060a21: mov    rdi,QWORD PTR [r14+0xa0]
    0x2060a28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060a2d: mov    ebx,eax
    0x2060a2f: mov    rdi,r12
    0x2060a32: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060a37: mov    rdi,QWORD PTR [rsp+0x38]
    0x2060a3c: mov    esi,ebx
    0x2060a3e: mov    edx,eax
    0x2060a40: call   1f4bf40 <GameCore::Game::DiplomaticRelations::GetDeclaredFriendshipTurn(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2060a45: cmp    eax,DWORD PTR [rsp+0x34]
    0x2060a49: jle    2060aa1
    0x2060a4b: mov    r15d,DWORD PTR [rsp+0x10]
    0x2060a50: add    r15d,0xfffffffe
    0x2060a54: jmp    2060b00
    0x2060a59: mov    rdi,r12
    0x2060a5c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060a61: mov    rdi,QWORD PTR [rsp+0x28]
    0x2060a66: mov    esi,eax
    0x2060a68: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2060a6d: test   al,al
    0x2060a6f: jne    2060a96
    0x2060a71: mov    rdi,r12
    0x2060a74: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2060a79: mov    rbx,rax
    0x2060a7c: mov    rdi,QWORD PTR [r14+0xa0]
    0x2060a83: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060a88: mov    rdi,rbx
    0x2060a8b: mov    esi,eax
    0x2060a8d: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2060a92: test   al,al
    0x2060a94: je     2060ac7
    0x2060a96: mov    r15d,DWORD PTR [rsp+0x10]
    0x2060a9b: add    r15d,0x1
    0x2060a9f: jmp    2060b00
    0x2060aa1: mov    rdi,r12
    0x2060aa4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060aa9: mov    DWORD PTR [rsp+0xc],eax
    0x2060aad: mov    rdi,QWORD PTR [rsp+0x20]
    0x2060ab2: lea    rsi,[rsp+0xc]
    0x2060ab7: call   1fa40a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::operator=(GameCore::PlayerTypes&&)@plt>
    0x2060abc: mov    r15d,DWORD PTR [rsp+0x10]
    0x2060ac1: add    r15d,0xffffffff
    0x2060ac5: jmp    2060af2
    0x2060ac7: cmp    r13d,DWORD PTR [rsp+0x14]
    0x2060acc: jle    2060968
    0x2060ad2: mov    rdi,r12
    0x2060ad5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060ada: mov    r15d,DWORD PTR [rsp+0x10]
    0x2060adf: mov    DWORD PTR [rsp+0xc],eax
    0x2060ae3: mov    rdi,QWORD PTR [rsp+0x20]
    0x2060ae8: lea    rsi,[rsp+0xc]
    0x2060aed: call   1fa40a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::operator=(GameCore::PlayerTypes&&)@plt>
    0x2060af2: mov    DWORD PTR [rsp+0x14],r13d
    0x2060af7: nop    WORD PTR [rax+rax*1+0x0]
    0x2060b00: mov    rbx,QWORD PTR [rsp+0x18]
    0x2060b05: add    rbp,0x8
    0x2060b09: cmp    rbx,rbp
    0x2060b0c: jne    2060980
    0x2060b12: test   r15d,r15d
    0x2060b15: jg     2060b2e
    0x2060b17: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2060b1f: lea    rsi,[rsp+0xc]
    0x2060b24: mov    rdi,QWORD PTR [rsp+0x20]
    0x2060b29: call   1fa40a0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>::operator=(GameCore::PlayerTypes&&)@plt>
    0x2060b2e: lea    rdi,[rsp+0x40]
    0x2060b33: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2060b38: add    rsp,0x58
    0x2060b3c: pop    rbx
    0x2060b3d: pop    r12
    0x2060b3f: pop    r13
    0x2060b41: pop    r14
    0x2060b43: pop    r15
    0x2060b45: pop    rbp
    0x2060b46: ret
    0x2060b47: jmp    2060b57
    0x2060b49: jmp    2060b57
    0x2060b4b: jmp    2060b57
    0x2060b4d: jmp    2060b57
    0x2060b4f: jmp    2060b57
    0x2060b51: jmp    2060b57
    0x2060b53: jmp    2060b57
    0x2060b55: jmp    2060b57
    0x2060b57: mov    rbx,rax
    0x2060b5a: lea    rdi,[rsp+0x40]
    0x2060b5f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2060b64: mov    rdi,rbx
    0x2060b67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2060870";
}
// XP2 pending 0x2060e10
void c6::city_transfer::Diplomacy::CalculateThreatAndTrust() {
    /* XP2 assembly
    0x2060e10: push   rbp
    0x2060e11: push   r15
    0x2060e13: push   r14
    0x2060e15: push   r13
    0x2060e17: push   r12
    0x2060e19: push   rbx
    0x2060e1a: sub    rsp,0x88
    0x2060e21: mov    r15,rdi
    0x2060e24: mov    rdi,QWORD PTR [r15+0xa0]
    0x2060e2b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2060e30: mov    r12,rax
    0x2060e33: mov    rdi,QWORD PTR [r15+0xa0]
    0x2060e3a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2060e3f: mov    rdi,rax
    0x2060e42: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2060e47: mov    QWORD PTR [rsp+0x60],rax
    0x2060e4c: mov    rdi,QWORD PTR [r15+0xa0]
    0x2060e53: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2060e58: mov    QWORD PTR [rsp+0x58],rax
    0x2060e5d: mov    rdi,QWORD PTR [r15+0xa0]
    0x2060e64: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2060e69: mov    esi,0xffffffff
    0x2060e6e: mov    edx,0x1
    0x2060e73: mov    rdi,rax
    0x2060e76: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2060e7b: mov    DWORD PTR [rsp+0x34],eax
    0x2060e7f: mov    DWORD PTR [rsp+0x10],0x0
    0x2060e87: lea    rdi,[r15+0x6068]
    0x2060e8e: lea    rsi,[rsp+0x10]
    0x2060e93: mov    QWORD PTR [rsp+0x38],rdi
    0x2060e98: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x2060e9d: lea    rbp,[r15+0x6080]
    0x2060ea4: mov    rdi,rbp
    0x2060ea7: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060eac: mov    rdi,rax
    0x2060eaf: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2060eb4: mov    rbx,rax
    0x2060eb7: mov    QWORD PTR [rsp+0x50],rbp
    0x2060ebc: mov    rdi,rbp
    0x2060ebf: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060ec4: mov    rdi,rax
    0x2060ec7: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2060ecc: mov    rbp,rax
    0x2060ecf: lea    rdi,[rsp+0x10]
    0x2060ed4: xor    esi,esi
    0x2060ed6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2060edb: sub    rbp,rbx
    0x2060ede: test   rbp,rbp
    0x2060ee1: jle    2060f09
    0x2060ee3: shr    rbp,0x2
    0x2060ee7: add    rbp,0x1
    0x2060eeb: lea    r14,[rsp+0x10]
    0x2060ef0: mov    rdi,rbx
    0x2060ef3: mov    rsi,r14
    0x2060ef6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2060efb: add    rbx,0x4
    0x2060eff: add    rbp,0xffffffffffffffff
    0x2060f03: cmp    rbp,0x1
    0x2060f07: jg     2060ef0
    0x2060f09: lea    rbp,[r15+0x60a8]
    0x2060f10: mov    rdi,rbp
    0x2060f13: call   1f9f460 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060f18: mov    rdi,rax
    0x2060f1b: call   1ea1790 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2060f20: mov    rbx,rax
    0x2060f23: mov    QWORD PTR [rsp+0x70],rbp
    0x2060f28: mov    rdi,rbp
    0x2060f2b: call   1f9f460 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x2060f30: mov    rdi,rax
    0x2060f33: call   1f56fb0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2060f38: mov    rcx,rax
    0x2060f3b: sub    rcx,rbx
    0x2060f3e: test   rcx,rcx
    0x2060f41: jle    2060f6d
    0x2060f43: lea    rcx,[rbx-0x1]
    0x2060f47: sub    rcx,rax
    0x2060f4a: cmp    rcx,0xfffffffffffffffd
    0x2060f4e: mov    rdx,0xfffffffffffffffe
    0x2060f55: cmovg  rdx,rcx
    0x2060f59: add    rdx,rax
    0x2060f5c: add    rdx,0x2
    0x2060f60: sub    rdx,rbx
    0x2060f63: xor    esi,esi
    0x2060f65: mov    rdi,rbx
    0x2060f68: call   1f59c70 <memset@plt>
    0x2060f6d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2060f72: mov    rdi,rax
    0x2060f75: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2060f7a: mov    QWORD PTR [rsp+0x28],rax
    0x2060f7f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2060f84: mov    rdi,rax
    0x2060f87: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2060f8c: mov    rbx,rax
    0x2060f8f: mov    rdi,rbx
    0x2060f92: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2060f97: mov    r13,rax
    0x2060f9a: mov    rdi,rbx
    0x2060f9d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2060fa2: mov    QWORD PTR [rsp+0x68],rax
    0x2060fa7: cmp    r13,rax
    0x2060faa: je     20612b2
    0x2060fb0: lea    rbp,[rsp+0x10]
    0x2060fb5: mov    QWORD PTR [rsp+0x48],r15
    0x2060fba: mov    QWORD PTR [rsp+0x40],r12
    0x2060fbf: nop
    0x2060fc0: mov    rdi,QWORD PTR [r13+0x0]
    0x2060fc4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060fc9: mov    rdi,r12
    0x2060fcc: mov    esi,eax
    0x2060fce: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2060fd3: test   al,al
    0x2060fd5: jne    2060ff6
    0x2060fd7: mov    rdi,QWORD PTR [r13+0x0]
    0x2060fdb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060fe0: mov    ebx,eax
    0x2060fe2: mov    rdi,QWORD PTR [r15+0xa0]
    0x2060fe9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060fee: cmp    ebx,eax
    0x2060ff0: jne    20612a3
    0x2060ff6: mov    rdi,QWORD PTR [r15+0x6070]
    0x2060ffd: test   rdi,rdi
    0x2061000: je     206101b
    0x2061002: mov    rax,QWORD PTR [rsp+0x38]
    0x2061007: mov    QWORD PTR [rsp+0x10],rax
    0x206100c: add    rdi,0x38
    0x2061010: mov    rsi,rbp
    0x2061013: mov    rdx,rbp
    0x2061016: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x206101b: add    DWORD PTR [r15+0x6078],0x1
    0x2061023: mov    rdi,QWORD PTR [rsp+0x50]
    0x2061028: call   1f70090 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x206102d: mov    rbx,rax
    0x2061030: mov    rdi,QWORD PTR [r13+0x0]
    0x2061034: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061039: movsxd rsi,eax
    0x206103c: mov    rdi,rbx
    0x206103f: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2061044: mov    QWORD PTR [rsp+0x20],rax
    0x2061049: mov    rdi,QWORD PTR [r13+0x0]
    0x206104d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061052: mov    rdi,QWORD PTR [rsp+0x60]
    0x2061057: mov    esi,eax
    0x2061059: call   1f03da0 <GameCore::AI::CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes) const@plt>
    0x206105e: mov    rdi,rbp
    0x2061061: mov    rsi,rax
    0x2061064: call   1e3fbc0 <GameCore::AI::PlayerKnowledge::VictoryProgress() const@plt>
    0x2061069: lea    rbx,[rsp+0x8]
    0x206106e: mov    rdi,rbx
    0x2061071: movss  xmm0,DWORD PTR [rip+0xda284b]        # 2e038c4 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x34>
    0x2061079: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x206107e: mov    rdi,rbp
    0x2061081: mov    rsi,rbx
    0x2061084: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2061089: test   al,al
    0x206108b: je     20610ea
    0x206108d: lea    rbx,[rsp+0x18]
    0x2061092: mov    rdi,rbx
    0x2061095: movss  xmm0,DWORD PTR [rip+0xda2827]        # 2e038c4 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x34>
    0x206109d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20610a2: lea    r14,[rsp+0x80]
    0x20610aa: mov    rdi,r14
    0x20610ad: mov    rsi,rbp
    0x20610b0: mov    rdx,rbx
    0x20610b3: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20610b8: mov    esi,0x64
    0x20610bd: lea    rbp,[rsp+0x78]
    0x20610c2: mov    rdi,rbp
    0x20610c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20610ca: lea    rbx,[rsp+0x8]
    0x20610cf: mov    rdi,rbx
    0x20610d2: mov    rsi,r14
    0x20610d5: mov    rdx,rbp
    0x20610d8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20610dd: mov    rdi,QWORD PTR [rsp+0x20]
    0x20610e2: mov    rsi,rbx
    0x20610e5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20610ea: mov    rdi,QWORD PTR [r13+0x0]
    0x20610ee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20610f3: mov    rdi,r12
    0x20610f6: mov    esi,eax
    0x20610f8: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x20610fd: cmp    eax,0x2
    0x2061100: mov    rdi,QWORD PTR [rsp+0x28]
    0x2061105: jg     2061200
    0x206110b: call   1f06c10 <GameCore::Game::VictoryManager::GetWinningTeam() const@plt>
    0x2061110: cmp    eax,0xffffffff
    0x2061113: jne    2061200
    0x2061119: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x206111e: mov    rbx,rax
    0x2061121: mov    rdi,rbx
    0x2061124: call   1f2adf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() const@plt>
    0x2061129: mov    rbp,rax
    0x206112c: mov    rdi,rbx
    0x206112f: mov    rbx,QWORD PTR [rsp+0x28]
    0x2061134: call   1f7dca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() const@plt>
    0x2061139: mov    r12,rax
    0x206113c: cmp    rbp,r12
    0x206113f: je     2061200
    0x2061145: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2061150: mov    rdi,QWORD PTR [rbp+0x0]
    0x2061154: call   1f5cc60 <GameCore::Definition::Victory::GetCollectionIndex() const@plt>
    0x2061159: mov    r15d,eax
    0x206115c: mov    rdi,rbx
    0x206115f: mov    esi,r15d
    0x2061162: call   1ef1710 <GameCore::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes) const@plt>
    0x2061167: test   al,al
    0x2061169: je     20611ec
    0x206116f: mov    rdi,QWORD PTR [rbp+0x0]
    0x2061173: call   1f1ce80 <GameCore::Definition::Victory::GetCriticalPercentage() const@plt>
    0x2061178: mov    r14d,eax
    0x206117b: mov    rdi,QWORD PTR [r13+0x0]
    0x206117f: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2061184: mov    rdi,rbx
    0x2061187: mov    esi,eax
    0x2061189: mov    edx,r15d
    0x206118c: lea    rcx,[rsp+0x8]
    0x2061191: lea    r8,[rsp+0x18]
    0x2061196: call   1f96f60 <GameCore::Game::VictoryManager::GetVictoryProgress(GameCore::TeamTypes, GameCore::VictoryTypes, int&, int&) const@plt>
    0x206119b: cmp    r14d,0x63
    0x206119f: jg     20611c0
    0x20611a1: imul   r14d,DWORD PTR [rsp+0x18]
    0x20611a7: imul   eax,DWORD PTR [rsp+0x8],0x64
    0x20611ac: cmp    r14d,eax
    0x20611af: setle  r14b
    0x20611b3: jmp    20611c3
    0x20611b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20611c0: xor    r14d,r14d
    0x20611c3: mov    rdi,QWORD PTR [rsp+0x70]
    0x20611c8: call   1f9f460 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x20611cd: mov    rbx,rax
    0x20611d0: mov    rdi,QWORD PTR [r13+0x0]
    0x20611d4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20611d9: movsxd rsi,eax
    0x20611dc: mov    rdi,rbx
    0x20611df: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20611e4: or     BYTE PTR [rax],r14b
    0x20611e7: mov    rbx,QWORD PTR [rsp+0x28]
    0x20611ec: add    rbp,0x8
    0x20611f0: cmp    r12,rbp
    0x20611f3: jne    2061150
    0x20611f9: nop    DWORD PTR [rax+0x0]
    0x2061200: mov    rdi,QWORD PTR [r13+0x0]
    0x2061204: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2061209: mov    esi,0xffffffff
    0x206120e: mov    edx,0x1
    0x2061213: mov    rdi,rax
    0x2061216: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x206121b: mov    ebx,DWORD PTR [rsp+0x34]
    0x206121f: sub    eax,ebx
    0x2061221: cmp    eax,0x65
    0x2061224: jl     206124f
    0x2061226: xorps  xmm0,xmm0
    0x2061229: cvtsi2ss xmm0,eax
    0x206122d: mulss  xmm0,DWORD PTR [rip+0xda2693]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x2061235: lea    rbp,[rsp+0x8]
    0x206123a: mov    rdi,rbp
    0x206123d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2061242: mov    rdi,QWORD PTR [rsp+0x20]
    0x2061247: mov    rsi,rbp
    0x206124a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x206124f: mov    rdi,QWORD PTR [r13+0x0]
    0x2061253: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061258: mov    rdi,QWORD PTR [rsp+0x58]
    0x206125d: mov    esi,eax
    0x206125f: call   1ea71a0 <GameCore::AI::Military::GetRegionalStrengthOf(GameCore::PlayerTypes) const@plt>
    0x2061264: sub    eax,ebx
    0x2061266: cmp    eax,0x65
    0x2061269: mov    r15,QWORD PTR [rsp+0x48]
    0x206126e: jl     2061299
    0x2061270: xorps  xmm0,xmm0
    0x2061273: cvtsi2ss xmm0,eax
    0x2061277: mulss  xmm0,DWORD PTR [rip+0xd9b0dd]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x206127f: lea    rbx,[rsp+0x8]
    0x2061284: mov    rdi,rbx
    0x2061287: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x206128c: mov    rdi,QWORD PTR [rsp+0x20]
    0x2061291: mov    rsi,rbx
    0x2061294: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2061299: mov    r12,QWORD PTR [rsp+0x40]
    0x206129e: lea    rbp,[rsp+0x10]
    0x20612a3: add    r13,0x8
    0x20612a7: cmp    r13,QWORD PTR [rsp+0x68]
    0x20612ac: jne    2060fc0
    0x20612b2: add    rsp,0x88
    0x20612b9: pop    rbx
    0x20612ba: pop    r12
    0x20612bc: pop    r13
    0x20612be: pop    r14
    0x20612c0: pop    r15
    0x20612c2: pop    rbp
    0x20612c3: ret
    */
    throw "TODO: reconstruct 0x2060e10";
}
// XP2 pending 0x2061e30
void c6::city_transfer::Diplomacy::GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar) {
    /* XP2 assembly
    0x2061e30: push   rbp
    0x2061e31: push   r15
    0x2061e33: push   r14
    0x2061e35: push   rbx
    0x2061e36: push   rax
    0x2061e37: mov    rbx,rdx
    0x2061e3a: mov    rbp,rsi
    0x2061e3d: mov    r15,rdi
    0x2061e40: mov    rax,QWORD PTR [r15+0xa0]
    0x2061e47: cmp    rax,rbp
    0x2061e4a: je     2061e5c
    0x2061e4c: cmp    rax,rbx
    0x2061e4f: je     2061e83
    0x2061e51: add    rsp,0x8
    0x2061e55: pop    rbx
    0x2061e56: pop    r14
    0x2061e58: pop    r15
    0x2061e5a: pop    rbp
    0x2061e5b: ret
    0x2061e5c: mov    rdi,rbx
    0x2061e5f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061e64: mov    r14d,eax
    0x2061e67: lea    rdi,[r15+0x2d28]
    0x2061e6e: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061e73: mov    rbp,rax
    0x2061e76: mov    rdi,rbx
    0x2061e79: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061e7e: mov    rdi,rbp
    0x2061e81: jmp    2061ea8
    0x2061e83: mov    rdi,rbp
    0x2061e86: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061e8b: mov    r14d,eax
    0x2061e8e: lea    rdi,[r15+0x2d28]
    0x2061e95: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061e9a: mov    rbx,rax
    0x2061e9d: mov    rdi,rbp
    0x2061ea0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061ea5: mov    rdi,rbx
    0x2061ea8: mov    esi,eax
    0x2061eaa: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2061eaf: xor    esi,esi
    0x2061eb1: mov    rdi,rax
    0x2061eb4: call   1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    0x2061eb9: mov    rdi,QWORD PTR [r15+0xa0]
    0x2061ec0: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2061ec5: mov    rdi,rax
    0x2061ec8: call   1e94cb0 <GameCore::AI::Military::EndNonwarOperations()@plt>
    0x2061ecd: mov    rdi,QWORD PTR [r15+0xa0]
    0x2061ed4: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2061ed9: xor    edx,edx
    0x2061edb: mov    rdi,rax
    0x2061ede: mov    esi,r14d
    0x2061ee1: add    rsp,0x8
    0x2061ee5: pop    rbx
    0x2061ee6: pop    r14
    0x2061ee8: pop    r15
    0x2061eea: pop    rbp
    0x2061eeb: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x2061e30";
}
// XP2 pending 0x2061ef0
void c6::city_transfer::Diplomacy::MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second) {
    /* XP2 assembly
    0x2061ef0: push   r15
    0x2061ef2: push   r14
    0x2061ef4: push   rbx
    0x2061ef5: mov    r15,rdx
    0x2061ef8: mov    r14,rsi
    0x2061efb: mov    rbx,rdi
    0x2061efe: mov    rax,QWORD PTR [rbx+0xa0]
    0x2061f05: cmp    rax,r14
    0x2061f08: je     2061f15
    0x2061f0a: cmp    rax,r15
    0x2061f0d: je     2061f57
    0x2061f0f: pop    rbx
    0x2061f10: pop    r14
    0x2061f12: pop    r15
    0x2061f14: ret
    0x2061f15: lea    rdi,[rbx+0x2d28]
    0x2061f1c: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061f21: mov    r14,rax
    0x2061f24: mov    rdi,r15
    0x2061f27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061f2c: mov    rdi,r14
    0x2061f2f: mov    esi,eax
    0x2061f31: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2061f36: mov    esi,0x1
    0x2061f3b: mov    rdi,rax
    0x2061f3e: call   1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    0x2061f43: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2061f4a: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2061f4f: mov    rbx,rax
    0x2061f52: mov    rdi,r15
    0x2061f55: jmp    2061f97
    0x2061f57: lea    rdi,[rbx+0x2d28]
    0x2061f5e: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x2061f63: mov    r15,rax
    0x2061f66: mov    rdi,r14
    0x2061f69: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061f6e: mov    rdi,r15
    0x2061f71: mov    esi,eax
    0x2061f73: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2061f78: mov    esi,0x1
    0x2061f7d: mov    rdi,rax
    0x2061f80: call   1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    0x2061f85: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2061f8c: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2061f91: mov    rbx,rax
    0x2061f94: mov    rdi,r14
    0x2061f97: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061f9c: mov    rdi,rbx
    0x2061f9f: mov    esi,eax
    0x2061fa1: pop    rbx
    0x2061fa2: pop    r14
    0x2061fa4: pop    r15
    0x2061fa6: jmp    1e67c40 <GameCore::AI::Military::EndOperationsAgainst(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2061ef0";
}
// XP2 pending 0x2061fb0
void c6::city_transfer::Diplomacy::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    /* XP2 assembly
    0x2061fb0: push   rbp
    0x2061fb1: push   r14
    0x2061fb3: push   rbx
    0x2061fb4: sub    rsp,0x10
    0x2061fb8: mov    r14d,edx
    0x2061fbb: mov    ebp,esi
    0x2061fbd: mov    rbx,rdi
    0x2061fc0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2061fc7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061fcc: cmp    eax,ebp
    0x2061fce: je     2061fe1
    0x2061fd0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2061fd7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061fdc: cmp    eax,r14d
    0x2061fdf: jne    2062013
    0x2061fe1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2061fe8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2061fed: cmp    eax,ebp
    0x2061fef: cmovne r14d,ebp
    0x2061ff3: lea    rbp,[rsp+0x8]
    0x2061ff8: mov    esi,0x2
    0x2061ffd: mov    rdi,rbp
    0x2062000: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062005: mov    rdi,rbx
    0x2062008: mov    esi,r14d
    0x206200b: mov    rdx,rbp
    0x206200e: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2062013: add    rsp,0x10
    0x2062017: pop    rbx
    0x2062018: pop    r14
    0x206201a: pop    rbp
    0x206201b: ret
    */
    throw "TODO: reconstruct 0x2061fb0";
}
// XP2 pending 0x2062020
void c6::city_transfer::Diplomacy::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    /* XP2 assembly
    0x2062020: push   rbp
    0x2062021: push   r14
    0x2062023: push   rbx
    0x2062024: sub    rsp,0x10
    0x2062028: mov    ebp,edx
    0x206202a: mov    r14d,esi
    0x206202d: mov    rbx,rdi
    0x2062030: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062037: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206203c: cmp    eax,ebp
    0x206203e: jne    2062060
    0x2062040: lea    rbp,[rsp+0x8]
    0x2062045: mov    esi,0xfffffff6
    0x206204a: mov    rdi,rbp
    0x206204d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062052: mov    rdi,rbx
    0x2062055: mov    esi,r14d
    0x2062058: mov    rdx,rbp
    0x206205b: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2062060: add    rsp,0x10
    0x2062064: pop    rbx
    0x2062065: pop    r14
    0x2062067: pop    rbp
    0x2062068: ret
    */
    throw "TODO: reconstruct 0x2062020";
}
// XP2 pending 0x2062070
void c6::city_transfer::Diplomacy::OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    /* XP2 assembly
    0x2062070: push   r14
    0x2062072: push   rbx
    0x2062073: push   rax
    0x2062074: mov    r14,rdx
    0x2062077: mov    rbx,rsi
    0x206207a: mov    rax,QWORD PTR [rdi+0xa0]
    0x2062081: cmp    rax,rbx
    0x2062084: je     2062093
    0x2062086: cmp    rax,r14
    0x2062089: je     20620af
    0x206208b: add    rsp,0x8
    0x206208f: pop    rbx
    0x2062090: pop    r14
    0x2062092: ret
    0x2062093: add    rdi,0x2d28
    0x206209a: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206209f: mov    rbx,rax
    0x20620a2: mov    rdi,r14
    0x20620a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20620aa: mov    rdi,rbx
    0x20620ad: jmp    20620c9
    0x20620af: add    rdi,0x2d28
    0x20620b6: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20620bb: mov    r14,rax
    0x20620be: mov    rdi,rbx
    0x20620c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20620c6: mov    rdi,r14
    0x20620c9: mov    esi,eax
    0x20620cb: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20620d0: mov    esi,0x2
    0x20620d5: mov    rdi,rax
    0x20620d8: add    rsp,0x8
    0x20620dc: pop    rbx
    0x20620dd: pop    r14
    0x20620df: jmp    1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    */
    throw "TODO: reconstruct 0x2062070";
}
// XP2 pending 0x20620f0
void c6::city_transfer::Diplomacy::OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    /* XP2 assembly
    0x20620f0: push   r14
    0x20620f2: push   rbx
    0x20620f3: push   rax
    0x20620f4: mov    r14,rdx
    0x20620f7: mov    rbx,rsi
    0x20620fa: mov    rax,QWORD PTR [rdi+0xa0]
    0x2062101: cmp    rax,rbx
    0x2062104: je     2062113
    0x2062106: cmp    rax,r14
    0x2062109: je     206212f
    0x206210b: add    rsp,0x8
    0x206210f: pop    rbx
    0x2062110: pop    r14
    0x2062112: ret
    0x2062113: add    rdi,0x2d28
    0x206211a: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206211f: mov    rbx,rax
    0x2062122: mov    rdi,r14
    0x2062125: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206212a: mov    rdi,rbx
    0x206212d: jmp    2062149
    0x206212f: add    rdi,0x2d28
    0x2062136: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206213b: mov    r14,rax
    0x206213e: mov    rdi,rbx
    0x2062141: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062146: mov    rdi,r14
    0x2062149: mov    esi,eax
    0x206214b: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2062150: mov    esi,0x3
    0x2062155: mov    rdi,rax
    0x2062158: add    rsp,0x8
    0x206215c: pop    rbx
    0x206215d: pop    r14
    0x206215f: jmp    1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    */
    throw "TODO: reconstruct 0x20620f0";
}
// XP2 pending 0x2062170
void c6::city_transfer::Diplomacy::OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    /* XP2 assembly
    0x2062170: push   r15
    0x2062172: push   r14
    0x2062174: push   rbx
    0x2062175: mov    r15,rdx
    0x2062178: mov    r14,rsi
    0x206217b: mov    rbx,rdi
    0x206217e: mov    rax,QWORD PTR [rbx+0xa0]
    0x2062185: cmp    rax,r14
    0x2062188: je     2062195
    0x206218a: cmp    rax,r15
    0x206218d: je     20621d7
    0x206218f: pop    rbx
    0x2062190: pop    r14
    0x2062192: pop    r15
    0x2062194: ret
    0x2062195: lea    rdi,[rbx+0x2d28]
    0x206219c: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20621a1: mov    r14,rax
    0x20621a4: mov    rdi,r15
    0x20621a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20621ac: mov    rdi,r14
    0x20621af: mov    esi,eax
    0x20621b1: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20621b6: mov    esi,0x4
    0x20621bb: mov    rdi,rax
    0x20621be: call   1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    0x20621c3: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20621ca: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x20621cf: mov    rbx,rax
    0x20621d2: mov    rdi,r15
    0x20621d5: jmp    2062217
    0x20621d7: lea    rdi,[rbx+0x2d28]
    0x20621de: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20621e3: mov    r15,rax
    0x20621e6: mov    rdi,r14
    0x20621e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20621ee: mov    rdi,r15
    0x20621f1: mov    esi,eax
    0x20621f3: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20621f8: mov    esi,0x4
    0x20621fd: mov    rdi,rax
    0x2062200: call   1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    0x2062205: mov    rdi,QWORD PTR [rbx+0xa0]
    0x206220c: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2062211: mov    rbx,rax
    0x2062214: mov    rdi,r14
    0x2062217: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206221c: mov    rdi,rbx
    0x206221f: mov    esi,eax
    0x2062221: pop    rbx
    0x2062222: pop    r14
    0x2062224: pop    r15
    0x2062226: jmp    1e67c40 <GameCore::AI::Military::EndOperationsAgainst(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2062170";
}
// XP2 pending 0x2062230
void c6::city_transfer::Diplomacy::OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    /* XP2 assembly
    0x2062230: push   r14
    0x2062232: push   rbx
    0x2062233: push   rax
    0x2062234: mov    r14,rdx
    0x2062237: mov    rbx,rsi
    0x206223a: mov    rax,QWORD PTR [rdi+0xa0]
    0x2062241: cmp    rax,rbx
    0x2062244: je     2062253
    0x2062246: cmp    rax,r14
    0x2062249: je     206226f
    0x206224b: add    rsp,0x8
    0x206224f: pop    rbx
    0x2062250: pop    r14
    0x2062252: ret
    0x2062253: add    rdi,0x2d28
    0x206225a: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206225f: mov    rbx,rax
    0x2062262: mov    rdi,r14
    0x2062265: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206226a: mov    rdi,rbx
    0x206226d: jmp    2062289
    0x206226f: add    rdi,0x2d28
    0x2062276: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206227b: mov    r14,rax
    0x206227e: mov    rdi,rbx
    0x2062281: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062286: mov    rdi,r14
    0x2062289: mov    esi,eax
    0x206228b: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2062290: mov    esi,0x5
    0x2062295: mov    rdi,rax
    0x2062298: add    rsp,0x8
    0x206229c: pop    rbx
    0x206229d: pop    r14
    0x206229f: jmp    1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    */
    throw "TODO: reconstruct 0x2062230";
}
// XP2 pending 0x20622b0
void c6::city_transfer::Diplomacy::OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c) {
    /* XP2 assembly
    0x20622b0: push   r14
    0x20622b2: push   rbx
    0x20622b3: push   rax
    0x20622b4: mov    r14,rdx
    0x20622b7: mov    rbx,rsi
    0x20622ba: mov    rax,QWORD PTR [rdi+0xa0]
    0x20622c1: cmp    rax,rbx
    0x20622c4: je     20622d3
    0x20622c6: cmp    rax,r14
    0x20622c9: je     20622ef
    0x20622cb: add    rsp,0x8
    0x20622cf: pop    rbx
    0x20622d0: pop    r14
    0x20622d2: ret
    0x20622d3: add    rdi,0x2d28
    0x20622da: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20622df: mov    rbx,rax
    0x20622e2: mov    rdi,r14
    0x20622e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20622ea: mov    rdi,rbx
    0x20622ed: jmp    2062309
    0x20622ef: add    rdi,0x2d28
    0x20622f6: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20622fb: mov    r14,rax
    0x20622fe: mov    rdi,rbx
    0x2062301: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062306: mov    rdi,r14
    0x2062309: mov    esi,eax
    0x206230b: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x2062310: mov    esi,0x6
    0x2062315: mov    rdi,rax
    0x2062318: add    rsp,0x8
    0x206231c: pop    rbx
    0x206231d: pop    r14
    0x206231f: jmp    1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    */
    throw "TODO: reconstruct 0x20622b0";
}
// XP2 pending 0x2062330
void c6::city_transfer::Diplomacy::OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c) {
    /* XP2 assembly
    0x2062330: push   r15
    0x2062332: push   r14
    0x2062334: push   r12
    0x2062336: push   rbx
    0x2062337: push   rax
    0x2062338: mov    r14,rdx
    0x206233b: mov    rbx,rsi
    0x206233e: mov    r15,rdi
    0x2062341: test   rbx,rbx
    0x2062344: je     206236c
    0x2062346: test   r14,r14
    0x2062349: je     206236c
    0x206234b: mov    rdi,rbx
    0x206234e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2062353: mov    r12,rax
    0x2062356: mov    rdi,r14
    0x2062359: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206235e: mov    rdi,r12
    0x2062361: mov    esi,eax
    0x2062363: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x2062368: test   al,al
    0x206236a: jne    2062388
    0x206236c: test   r14,r14
    0x206236f: je     206237a
    0x2062371: cmp    QWORD PTR [r15+0xa0],rbx
    0x2062378: je     2062394
    0x206237a: test   rbx,rbx
    0x206237d: je     2062388
    0x206237f: cmp    QWORD PTR [r15+0xa0],r14
    0x2062386: je     20623b3
    0x2062388: add    rsp,0x8
    0x206238c: pop    rbx
    0x206238d: pop    r12
    0x206238f: pop    r14
    0x2062391: pop    r15
    0x2062393: ret
    0x2062394: add    r15,0x2d28
    0x206239b: mov    rdi,r15
    0x206239e: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20623a3: mov    rbx,rax
    0x20623a6: mov    rdi,r14
    0x20623a9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20623ae: mov    rdi,rbx
    0x20623b1: jmp    20623d0
    0x20623b3: add    r15,0x2d28
    0x20623ba: mov    rdi,r15
    0x20623bd: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x20623c2: mov    r14,rax
    0x20623c5: mov    rdi,rbx
    0x20623c8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20623cd: mov    rdi,r14
    0x20623d0: mov    esi,eax
    0x20623d2: call   1ecd4e0 <GameCore::AI::StateVector::operator[](int)@plt>
    0x20623d7: mov    esi,0x7
    0x20623dc: mov    rdi,rax
    0x20623df: add    rsp,0x8
    0x20623e3: pop    rbx
    0x20623e4: pop    r12
    0x20623e6: pop    r14
    0x20623e8: pop    r15
    0x20623ea: jmp    1f09df0 <GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers)@plt>
    */
    throw "TODO: reconstruct 0x2062330";
}
// XP2 pending 0x20623f0
void c6::city_transfer::Diplomacy::OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState) {
    /* XP2 assembly
    0x20623f0: push   rbp
    0x20623f1: push   r15
    0x20623f3: push   r14
    0x20623f5: push   rbx
    0x20623f6: sub    rsp,0x68
    0x20623fa: mov    r15d,ecx
    0x20623fd: mov    r14d,edx
    0x2062400: mov    ebp,esi
    0x2062402: mov    rbx,rdi
    0x2062405: cmp    ebp,0xffffffff
    0x2062408: je     206242f
    0x206240a: test   r15d,r15d
    0x206240d: js     206242f
    0x206240f: lea    rdi,[rbx+0xac0]
    0x2062416: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x206241b: mov    rdi,rax
    0x206241e: mov    esi,ebp
    0x2062420: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x2062425: xor    esi,esi
    0x2062427: mov    rdi,rax
    0x206242a: call   1f71ff0 <GameCore::AI::DiplomaticActionHandler::Execute(unsigned int)@plt>
    0x206242f: mov    rdi,rsp
    0x2062432: mov    esi,0xeaa9d373
    0x2062437: mov    edx,0x8654469f
    0x206243c: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2062441: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062448: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206244d: lea    rdi,[rsp+0x48]
    0x2062452: mov    esi,0xd6fcf3e4
    0x2062457: mov    edx,eax
    0x2062459: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x206245e: lea    rdi,[rsp+0x28]
    0x2062463: mov    esi,0xa1fbc372
    0x2062468: mov    edx,ebp
    0x206246a: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x206246f: xor    edx,edx
    0x2062471: cmp    r14d,r15d
    0x2062474: setne  dl
    0x2062477: lea    rdi,[rsp+0x8]
    0x206247c: mov    esi,0x15808e44
    0x2062481: call   1e9f570 <GameCore::Reporting::Value::Value(unsigned int, bool)@plt>
    0x2062486: mov    rdi,QWORD PTR [rsp]
    0x206248a: lea    rsi,[rsp+0x48]
    0x206248f: lea    rdx,[rsp+0x28]
    0x2062494: lea    rcx,[rsp+0x8]
    0x2062499: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x206249e: lea    rdi,[rsp+0x8]
    0x20624a3: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624a8: lea    rdi,[rsp+0x28]
    0x20624ad: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624b2: lea    rdi,[rsp+0x48]
    0x20624b7: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624bc: add    rsp,0x68
    0x20624c0: pop    rbx
    0x20624c1: pop    r14
    0x20624c3: pop    r15
    0x20624c5: pop    rbp
    0x20624c6: ret
    0x20624c7: mov    rbx,rax
    0x20624ca: lea    rdi,[rsp+0x8]
    0x20624cf: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624d4: jmp    20624d9
    0x20624d6: mov    rbx,rax
    0x20624d9: lea    rdi,[rsp+0x28]
    0x20624de: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624e3: jmp    20624e8
    0x20624e5: mov    rbx,rax
    0x20624e8: lea    rdi,[rsp+0x48]
    0x20624ed: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x20624f2: mov    rdi,rbx
    0x20624f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20623f0";
}
// XP2 pending 0x2062500
void c6::city_transfer::Diplomacy::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason) {
    /* XP2 assembly
    0x2062500: ret
    */
    throw "TODO: reconstruct 0x2062500";
}
// XP2 pending 0x2062510
void c6::city_transfer::Diplomacy::OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062510: push   rbp
    0x2062511: push   r15
    0x2062513: push   r14
    0x2062515: push   r13
    0x2062517: push   r12
    0x2062519: push   rbx
    0x206251a: sub    rsp,0x28
    0x206251e: mov    ebx,ecx
    0x2062520: mov    r14d,edx
    0x2062523: mov    r12d,esi
    0x2062526: mov    rbp,rdi
    0x2062529: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206252e: mov    rdi,rax
    0x2062531: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2062536: cmp    eax,ebx
    0x2062538: jne    206265b
    0x206253e: call   1e68cd0 <GameCore::Emergency::Manager::Edit()@plt>
    0x2062543: mov    rbx,rax
    0x2062546: mov    rdi,QWORD PTR [rbp+0xa0]
    0x206254d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2062552: test   al,al
    0x2062554: jne    206265b
    0x206255a: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062561: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062566: cmp    eax,r12d
    0x2062569: je     206265b
    0x206256f: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062576: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x206257b: lea    rdi,[rsp+0x10]
    0x2062580: mov    rsi,rax
    0x2062583: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2062588: mov    rdi,rbx
    0x206258b: mov    esi,r12d
    0x206258e: mov    edx,r14d
    0x2062591: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2062596: mov    r15,rax
    0x2062599: test   r15,r15
    0x206259c: je     206265b
    0x20625a2: xor    esi,esi
    0x20625a4: mov    rdi,r15
    0x20625a7: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x20625ac: mov    rbx,rax
    0x20625af: mov    rdi,r15
    0x20625b2: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x20625b7: cmp    rbx,rax
    0x20625ba: je     2062605
    0x20625bc: mov    edi,DWORD PTR [rbx]
    0x20625be: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x20625c3: mov    rbx,rax
    0x20625c6: test   rbx,rbx
    0x20625c9: je     2062605
    0x20625cb: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20625d2: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x20625d7: mov    rdi,rax
    0x20625da: call   1e5b400 <GameCore::AI::Targets::EditKnowledgeBase()@plt>
    0x20625df: mov    r13,rax
    0x20625e2: mov    rdi,rbx
    0x20625e5: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20625ea: lea    rbx,[rsp+0x20]
    0x20625ef: mov    rdi,rbx
    0x20625f2: mov    rsi,rax
    0x20625f5: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x20625fa: mov    rdi,r13
    0x20625fd: mov    rsi,rbx
    0x2062600: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x2062605: mov    BYTE PTR [rsp+0xf],0x0
    0x206260a: lea    rbx,[rsp+0x18]
    0x206260f: lea    rsi,[rsp+0x10]
    0x2062614: mov    rdi,rbx
    0x2062617: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206261c: mov    rdi,r15
    0x206261f: call   1f4fda0 <GameCore::Emergency::Instance::GetTurnsRemaining() const@plt>
    0x2062624: mov    r9,QWORD PTR [rbp+0xa0]
    0x206262b: lea    r10,[rsp+0xf]
    0x2062630: lea    rbp,[rsp+0x20]
    0x2062635: mov    ecx,0x0
    0x206263a: mov    esi,r14d
    0x206263d: mov    rdi,rbp
    0x2062640: mov    rdx,rbx
    0x2062643: mov    r8d,eax
    0x2062646: push   r10
    0x2062648: push   r12
    0x206264a: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x206264f: add    rsp,0x10
    0x2062653: mov    rdi,rbp
    0x2062656: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206265b: add    rsp,0x28
    0x206265f: pop    rbx
    0x2062660: pop    r12
    0x2062662: pop    r13
    0x2062664: pop    r14
    0x2062666: pop    r15
    0x2062668: pop    rbp
    0x2062669: ret
    */
    throw "TODO: reconstruct 0x2062510";
}
// XP2 pending 0x2062670
void c6::city_transfer::Diplomacy::OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062670: push   rbp
    0x2062671: push   r15
    0x2062673: push   r14
    0x2062675: push   r13
    0x2062677: push   r12
    0x2062679: push   rbx
    0x206267a: sub    rsp,0x28
    0x206267e: mov    ebx,edx
    0x2062680: mov    DWORD PTR [rsp+0xc],esi
    0x2062684: mov    QWORD PTR [rsp+0x10],rdi
    0x2062689: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x206268e: mov    rdi,rax
    0x2062691: mov    esi,ebx
    0x2062693: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2062698: mov    r15,rax
    0x206269b: test   r15,r15
    0x206269e: je     206289c
    0x20626a4: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x20626a9: mov    rdi,rax
    0x20626ac: mov    esi,DWORD PTR [rsp+0xc]
    0x20626b0: mov    edx,ebx
    0x20626b2: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x20626b7: mov    rbx,rax
    0x20626ba: test   rbx,rbx
    0x20626bd: je     206289c
    0x20626c3: mov    rax,QWORD PTR [rsp+0x10]
    0x20626c8: mov    rdi,QWORD PTR [rax+0xa0]
    0x20626cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20626d4: mov    rdi,rbx
    0x20626d7: mov    esi,eax
    0x20626d9: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x20626de: test   al,al
    0x20626e0: je     206289c
    0x20626e6: mov    rdi,r15
    0x20626e9: call   1f95a50 <GameCore::Definition::EmergencyAlliance::IsWarOnTarget() const@plt>
    0x20626ee: test   al,al
    0x20626f0: je     20627dc
    0x20626f6: mov    rdi,rbx
    0x20626f9: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x20626fe: mov    ebp,eax
    0x2062700: mov    rax,QWORD PTR [rsp+0x10]
    0x2062705: mov    rdi,QWORD PTR [rax+0xa0]
    0x206270c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062711: cmp    ebp,eax
    0x2062713: je     20627dc
    0x2062719: xor    esi,esi
    0x206271b: mov    rdi,rbx
    0x206271e: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x2062723: test   rax,rax
    0x2062726: je     20627dc
    0x206272c: mov    edi,DWORD PTR [rax]
    0x206272e: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x2062733: mov    r12,rax
    0x2062736: test   r12,r12
    0x2062739: je     20627dc
    0x206273f: mov    rdi,r12
    0x2062742: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2062747: cmp    eax,DWORD PTR [rsp+0xc]
    0x206274b: jne    20627dc
    0x2062751: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2062756: mov    rbx,rax
    0x2062759: lea    rdi,[rip+0xda191c]        # 2e0407c <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4dc>
    0x2062760: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2062765: mov    rdi,rbx
    0x2062768: mov    esi,eax
    0x206276a: call   1e1dd60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::Find(unsigned int) const@plt>
    0x206276f: mov    rbx,rax
    0x2062772: test   rbx,rbx
    0x2062775: je     20627dc
    0x2062777: mov    rax,QWORD PTR [rsp+0x10]
    0x206277c: mov    rdi,QWORD PTR [rax+0xa0]
    0x2062783: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2062788: mov    r14,rax
    0x206278b: mov    rdi,rbx
    0x206278e: call   1f05b50 <GameCore::Definition::AiOperationType::GetValue() const@plt>
    0x2062793: mov    ebp,eax
    0x2062795: lea    rsi,[rip+0xf199e5]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x206279c: lea    rdi,[rsp+0x18]
    0x20627a1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20627a6: mov    rdi,r12
    0x20627a9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627ae: mov    rbx,rax
    0x20627b1: mov    rdi,r12
    0x20627b4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627b9: lea    rdx,[rsp+0x18]
    0x20627be: mov    rdi,r14
    0x20627c1: mov    esi,ebp
    0x20627c3: mov    ecx,DWORD PTR [rsp+0xc]
    0x20627c7: mov    r8,rbx
    0x20627ca: mov    r9,rax
    0x20627cd: call   1ec1480 <GameCore::AI::Military::StartEmergencyOperation(unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x20627d2: lea    rdi,[rsp+0x18]
    0x20627d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20627dc: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x20627e1: mov    rbx,rax
    0x20627e4: mov    rdi,r15
    0x20627e7: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x20627ec: mov    rdi,rbx
    0x20627ef: mov    esi,eax
    0x20627f1: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x20627f6: test   rax,rax
    0x20627f9: je     206289c
    0x20627ff: mov    rdi,rax
    0x2062802: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x2062807: mov    rbp,rax
    0x206280a: mov    rdi,rbp
    0x206280d: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x2062812: mov    rbx,rax
    0x2062815: mov    rdi,rbp
    0x2062818: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x206281d: mov    r12,rax
    0x2062820: cmp    rbx,r12
    0x2062823: je     206289c
    0x2062825: lea    r15,[rsp+0x20]
    0x206282a: mov    r13,QWORD PTR [rsp+0x10]
    0x206282f: mov    r14d,DWORD PTR [rsp+0xc]
    0x2062834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2062840: mov    rdi,QWORD PTR [rbx]
    0x2062843: call   1f67e20 <GameCore::Definition::EmergencyScoreSource::IsFromGold() const@plt>
    0x2062848: test   al,al
    0x206284a: je     2062893
    0x206284c: mov    rax,QWORD PTR [rip+0x1aa70fd]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2062853: mov    rbp,rax
    0x2062856: mov    edx,DWORD PTR [rbp+0x0]
    0x2062859: mov    ecx,0x1
    0x206285e: mov    rdi,r13
    0x2062861: mov    esi,r14d
    0x2062864: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x2062869: mov    ebp,DWORD PTR [rbp+0x0]
    0x206286c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062871: mov    rdi,rax
    0x2062874: call   1f2ba40 <GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const@plt>
    0x2062879: mov    rdi,r15
    0x206287c: mov    esi,eax
    0x206287e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062883: mov    rdi,r13
    0x2062886: mov    esi,r14d
    0x2062889: mov    edx,ebp
    0x206288b: mov    rcx,r15
    0x206288e: call   1eb2330 <GameCore::AI::Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2062893: add    rbx,0x8
    0x2062897: cmp    r12,rbx
    0x206289a: jne    2062840
    0x206289c: add    rsp,0x28
    0x20628a0: pop    rbx
    0x20628a1: pop    r12
    0x20628a3: pop    r13
    0x20628a5: pop    r14
    0x20628a7: pop    r15
    0x20628a9: pop    rbp
    0x20628aa: ret
    0x20628ab: mov    rbx,rax
    0x20628ae: lea    rdi,[rsp+0x18]
    0x20628b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20628b8: mov    rdi,rbx
    0x20628bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2062670";
}
// XP2 pending 0x2062a30
void c6::city_transfer::Diplomacy::OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062a30: push   rbp
    0x2062a31: push   r15
    0x2062a33: push   r14
    0x2062a35: push   r13
    0x2062a37: push   r12
    0x2062a39: push   rbx
    0x2062a3a: push   rax
    0x2062a3b: mov    ebp,edx
    0x2062a3d: mov    r15d,esi
    0x2062a40: mov    r14,rdi
    0x2062a43: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2062a48: mov    rdi,rax
    0x2062a4b: mov    esi,ebp
    0x2062a4d: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2062a52: mov    rbx,rax
    0x2062a55: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2062a5a: mov    rdi,rax
    0x2062a5d: mov    esi,r15d
    0x2062a60: mov    edx,ebp
    0x2062a62: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2062a67: mov    rbp,rax
    0x2062a6a: test   rbp,rbp
    0x2062a6d: je     2062b3b
    0x2062a73: mov    rdi,QWORD PTR [r14+0xa0]
    0x2062a7a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062a7f: mov    rdi,rbp
    0x2062a82: mov    esi,eax
    0x2062a84: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x2062a89: test   al,al
    0x2062a8b: je     2062b3b
    0x2062a91: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x2062a96: mov    rbp,rax
    0x2062a99: mov    rdi,rbx
    0x2062a9c: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x2062aa1: mov    rdi,rbp
    0x2062aa4: mov    esi,eax
    0x2062aa6: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x2062aab: test   rax,rax
    0x2062aae: je     2062b3b
    0x2062ab4: mov    rdi,rax
    0x2062ab7: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x2062abc: mov    rbp,rax
    0x2062abf: mov    rdi,rbp
    0x2062ac2: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x2062ac7: mov    rbx,rax
    0x2062aca: mov    rdi,rbp
    0x2062acd: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x2062ad2: mov    r13,rax
    0x2062ad5: cmp    rbx,r13
    0x2062ad8: je     2062b3b
    0x2062ada: mov    r12,rsp
    0x2062add: nop    DWORD PTR [rax]
    0x2062ae0: mov    rdi,QWORD PTR [rbx]
    0x2062ae3: call   1f67e20 <GameCore::Definition::EmergencyScoreSource::IsFromGold() const@plt>
    0x2062ae8: test   al,al
    0x2062aea: je     2062b32
    0x2062aec: mov    rax,QWORD PTR [rip+0x1aa6e5d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2062af3: mov    rbp,rax
    0x2062af6: mov    edx,DWORD PTR [rbp+0x0]
    0x2062af9: xor    ecx,ecx
    0x2062afb: mov    rdi,r14
    0x2062afe: mov    esi,r15d
    0x2062b01: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x2062b06: mov    ebp,DWORD PTR [rbp+0x0]
    0x2062b09: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062b0e: mov    rdi,rax
    0x2062b11: call   1f2ba40 <GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const@plt>
    0x2062b16: neg    eax
    0x2062b18: mov    rdi,r12
    0x2062b1b: mov    esi,eax
    0x2062b1d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062b22: mov    rdi,r14
    0x2062b25: mov    esi,r15d
    0x2062b28: mov    edx,ebp
    0x2062b2a: mov    rcx,r12
    0x2062b2d: call   1eb2330 <GameCore::AI::Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2062b32: add    rbx,0x8
    0x2062b36: cmp    r13,rbx
    0x2062b39: jne    2062ae0
    0x2062b3b: add    rsp,0x8
    0x2062b3f: pop    rbx
    0x2062b40: pop    r12
    0x2062b42: pop    r13
    0x2062b44: pop    r14
    0x2062b46: pop    r15
    0x2062b48: pop    rbp
    0x2062b49: ret
    */
    throw "TODO: reconstruct 0x2062a30";
}
// XP2 pending 0x205fd60
void c6::city_transfer::Diplomacy::AdjustAllianceCosts() {
    /* XP2 assembly
    0x205fd60: push   rbp
    0x205fd61: push   r15
    0x205fd63: push   r14
    0x205fd65: push   r13
    0x205fd67: push   r12
    0x205fd69: push   rbx
    0x205fd6a: sub    rsp,0xb8
    0x205fd71: mov    rbx,rdi
    0x205fd74: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x205fd79: mov    QWORD PTR [rsp+0x38],rax
    0x205fd7e: mov    QWORD PTR [rsp+0x58],rbx
    0x205fd83: lea    rdi,[rbx+0xac0]
    0x205fd8a: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205fd8f: mov    rbx,rax
    0x205fd92: mov    rdi,rbx
    0x205fd95: call   1fa9b50 <GameCore::AI::ActionEvalVector::begin()@plt>
    0x205fd9a: mov    r14,rax
    0x205fd9d: mov    rdi,rbx
    0x205fda0: call   1f10dd0 <GameCore::AI::ActionEvalVector::end()@plt>
    0x205fda5: mov    rbx,rax
    0x205fda8: cmp    r14,rbx
    0x205fdab: je     20601b8
    0x205fdb1: mov    QWORD PTR [rsp+0x40],rbx
    0x205fdb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x205fdc0: mov    rdi,r14
    0x205fdc3: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x205fdc8: test   al,al
    0x205fdca: je     20601a8
    0x205fdd0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x205fdd5: mov    rbx,rax
    0x205fdd8: mov    rdi,r14
    0x205fddb: call   1f943f0 <GameCore::AI::DiplomaticActionHandler::GetOpponent() const@plt>
    0x205fde0: mov    rdi,rbx
    0x205fde3: mov    esi,eax
    0x205fde5: call   1f5cf20 <GameCore::Player::Manager::IsAI(GameCore::PlayerTypes) const@plt>
    0x205fdea: mov    BYTE PTR [rsp+0xf],al
    0x205fdee: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x205fdf3: mov    rbx,rax
    0x205fdf6: mov    rdi,r14
    0x205fdf9: call   1f943f0 <GameCore::AI::DiplomaticActionHandler::GetOpponent() const@plt>
    0x205fdfe: mov    rdi,rbx
    0x205fe01: mov    esi,eax
    0x205fe03: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x205fe08: mov    QWORD PTR [rsp+0x60],rax
    0x205fe0d: xor    esi,esi
    0x205fe0f: lea    rdi,[rsp+0x18]
    0x205fe14: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205fe19: mov    rbx,QWORD PTR [rsp+0x38]
    0x205fe1e: mov    rdi,rbx
    0x205fe21: call   1ed6ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const@plt>
    0x205fe26: mov    r12,rax
    0x205fe29: mov    rdi,rbx
    0x205fe2c: call   1f681e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const@plt>
    0x205fe31: mov    QWORD PTR [rsp+0x20],rax
    0x205fe36: cmp    r12,rax
    0x205fe39: je     20601a3
    0x205fe3f: mov    DWORD PTR [rsp+0x1c],0xffffffff
    0x205fe47: nop    WORD PTR [rax+rax*1+0x0]
    0x205fe50: mov    rdi,QWORD PTR [r12]
    0x205fe54: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x205fe59: mov    rbx,rax
    0x205fe5c: mov    rdi,rbx
    0x205fe5f: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x205fe64: mov    rbp,rax
    0x205fe67: mov    rdi,rbx
    0x205fe6a: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x205fe6f: mov    r13,rax
    0x205fe72: cmp    rbp,r13
    0x205fe75: je     205fed7
    0x205fe77: nop    WORD PTR [rax+rax*1+0x0]
    0x205fe80: mov    rdi,QWORD PTR [rbp+0x0]
    0x205fe84: test   rdi,rdi
    0x205fe87: je     205fece
    0x205fe89: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x205fe8e: mov    ebx,eax
    0x205fe90: xor    ecx,ecx
    0x205fe92: xor    r8d,r8d
    0x205fe95: xor    r9d,r9d
    0x205fe98: lea    r15,[rsp+0x10]
    0x205fe9d: mov    rdi,r15
    0x205fea0: mov    rsi,r14
    0x205fea3: mov    edx,ebx
    0x205fea5: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x205feaa: mov    rdi,r15
    0x205fead: lea    rsi,[rsp+0x18]
    0x205feb2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205feb7: test   al,al
    0x205feb9: je     205fece
    0x205febb: lea    rdi,[rsp+0x18]
    0x205fec0: lea    rsi,[rsp+0x10]
    0x205fec5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205feca: mov    DWORD PTR [rsp+0x1c],ebx
    0x205fece: add    rbp,0x8
    0x205fed2: cmp    r13,rbp
    0x205fed5: jne    205fe80
    0x205fed7: add    r12,0x8
    0x205fedb: cmp    r12,QWORD PTR [rsp+0x20]
    0x205fee0: jne    205fe50
    0x205fee6: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x205feeb: je     20601a3
    0x205fef1: mov    rbx,QWORD PTR [rsp+0x38]
    0x205fef6: mov    rdi,rbx
    0x205fef9: call   1ed6ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const@plt>
    0x205fefe: mov    rbp,rax
    0x205ff01: mov    rdi,rbx
    0x205ff04: call   1f681e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const@plt>
    0x205ff09: mov    QWORD PTR [rsp+0x48],rax
    0x205ff0e: cmp    rbp,rax
    0x205ff11: je     20601a3
    0x205ff17: nop    WORD PTR [rax+rax*1+0x0]
    0x205ff20: mov    QWORD PTR [rsp+0x50],rbp
    0x205ff25: mov    rdi,QWORD PTR [rbp+0x0]
    0x205ff29: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x205ff2e: mov    rbx,rax
    0x205ff31: mov    rdi,rbx
    0x205ff34: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x205ff39: mov    r15,rax
    0x205ff3c: mov    rdi,rbx
    0x205ff3f: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x205ff44: mov    QWORD PTR [rsp+0x20],rax
    0x205ff49: cmp    r15,rax
    0x205ff4c: je     206018f
    0x205ff52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205ff60: mov    rdi,QWORD PTR [r15]
    0x205ff63: test   rdi,rdi
    0x205ff66: je     2060180
    0x205ff6c: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x205ff71: mov    r13d,eax
    0x205ff74: xor    ecx,ecx
    0x205ff76: xor    r8d,r8d
    0x205ff79: xor    r9d,r9d
    0x205ff7c: lea    rbx,[rsp+0x10]
    0x205ff81: mov    rdi,rbx
    0x205ff84: mov    rsi,r14
    0x205ff87: mov    edx,r13d
    0x205ff8a: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x205ff8f: lea    rbp,[rsp+0x30]
    0x205ff94: mov    rdi,rbp
    0x205ff97: lea    rsi,[rsp+0x18]
    0x205ff9c: mov    rdx,rbx
    0x205ff9f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x205ffa4: mov    esi,0xffffffff
    0x205ffa9: lea    rbx,[rsp+0x28]
    0x205ffae: mov    rdi,rbx
    0x205ffb1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205ffb6: lea    r12,[rsp+0xb0]
    0x205ffbe: mov    rdi,r12
    0x205ffc1: mov    rsi,rbp
    0x205ffc4: mov    rdx,rbx
    0x205ffc7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x205ffcc: mov    rdi,r14
    0x205ffcf: mov    esi,r13d
    0x205ffd2: mov    rdx,r12
    0x205ffd5: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x205ffda: cmp    BYTE PTR [rsp+0xf],0x0
    0x205ffdf: je     206009b
    0x205ffe5: mov    rdi,QWORD PTR [rsp+0x60]
    0x205ffea: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x205ffef: mov    rdi,rax
    0x205fff2: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x205fff7: mov    rbx,rax
    0x205fffa: mov    rax,QWORD PTR [rsp+0x58]
    0x205ffff: mov    rdi,QWORD PTR [rax+0xa0]
    0x2060006: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206000b: mov    rdi,rbx
    0x206000e: lea    rbx,[rsp+0x28]
    0x2060013: mov    esi,eax
    0x2060015: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x206001a: xor    ecx,ecx
    0x206001c: xor    r8d,r8d
    0x206001f: mov    r9d,0x1
    0x2060025: lea    rbp,[rsp+0xa8]
    0x206002d: mov    rdi,rbp
    0x2060030: mov    rsi,rax
    0x2060033: mov    edx,r13d
    0x2060036: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x206003b: mov    rdi,rbp
    0x206003e: lea    rsi,[rsp+0x10]
    0x2060043: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2060048: test   al,al
    0x206004a: je     206009b
    0x206004c: xor    ecx,ecx
    0x206004e: xor    r8d,r8d
    0x2060051: xor    r9d,r9d
    0x2060054: lea    r12,[rsp+0x98]
    0x206005c: mov    rdi,r12
    0x206005f: mov    rsi,r14
    0x2060062: mov    edx,r13d
    0x2060065: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x206006a: mov    esi,0xffffffff
    0x206006f: mov    rdi,rbx
    0x2060072: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2060077: lea    rbp,[rsp+0xa0]
    0x206007f: mov    rdi,rbp
    0x2060082: mov    rsi,r12
    0x2060085: mov    rdx,rbx
    0x2060088: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x206008d: mov    rdi,r14
    0x2060090: mov    esi,r13d
    0x2060093: mov    rdx,rbp
    0x2060096: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x206009b: lea    rbp,[rsp+0x90]
    0x20600a3: mov    rdi,rbp
    0x20600a6: lea    rsi,[rsp+0x30]
    0x20600ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20600b0: mov    rdi,r14
    0x20600b3: mov    esi,r13d
    0x20600b6: mov    rdx,rbp
    0x20600b9: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x20600be: xor    ecx,ecx
    0x20600c0: xor    r8d,r8d
    0x20600c3: mov    r9d,0x1
    0x20600c9: lea    rbp,[rsp+0x88]
    0x20600d1: mov    rdi,rbp
    0x20600d4: mov    rsi,r14
    0x20600d7: mov    edx,r13d
    0x20600da: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x20600df: xor    esi,esi
    0x20600e1: mov    rdi,rbx
    0x20600e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20600e9: mov    rdi,rbp
    0x20600ec: mov    rsi,rbx
    0x20600ef: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20600f4: test   al,al
    0x20600f6: je     2060180
    0x20600fc: cmp    r13d,DWORD PTR [rsp+0x1c]
    0x2060101: je     2060180
    0x2060103: xor    ecx,ecx
    0x2060105: xor    r8d,r8d
    0x2060108: mov    r9d,0x1
    0x206010e: lea    rbp,[rsp+0x78]
    0x2060113: mov    rdi,rbp
    0x2060116: mov    rsi,r14
    0x2060119: mov    edx,r13d
    0x206011c: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2060121: mov    esi,0xffffffff
    0x2060126: mov    rdi,rbx
    0x2060129: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206012e: lea    r12,[rsp+0x70]
    0x2060133: mov    rdi,r12
    0x2060136: mov    rsi,rbp
    0x2060139: mov    rdx,rbx
    0x206013c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2060141: mov    esi,0x32
    0x2060146: lea    rbx,[rsp+0x68]
    0x206014b: mov    rdi,rbx
    0x206014e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2060153: lea    rbp,[rsp+0x80]
    0x206015b: mov    rdi,rbp
    0x206015e: mov    rsi,r12
    0x2060161: mov    rdx,rbx
    0x2060164: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2060169: mov    rdi,r14
    0x206016c: mov    esi,r13d
    0x206016f: mov    rdx,rbp
    0x2060172: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2060177: nop    WORD PTR [rax+rax*1+0x0]
    0x2060180: add    r15,0x8
    0x2060184: cmp    QWORD PTR [rsp+0x20],r15
    0x2060189: jne    205ff60
    0x206018f: mov    rbp,QWORD PTR [rsp+0x50]
    0x2060194: add    rbp,0x8
    0x2060198: cmp    rbp,QWORD PTR [rsp+0x48]
    0x206019d: jne    205ff20
    0x20601a3: mov    rbx,QWORD PTR [rsp+0x40]
    0x20601a8: add    r14,0x88
    0x20601af: cmp    r14,rbx
    0x20601b2: jne    205fdc0
    0x20601b8: add    rsp,0xb8
    0x20601bf: pop    rbx
    0x20601c0: pop    r12
    0x20601c2: pop    r13
    0x20601c4: pop    r14
    0x20601c6: pop    r15
    0x20601c8: pop    rbp
    0x20601c9: ret
    */
    throw "TODO: reconstruct 0x205fd60";
}
// XP2 pending 0x2065630
GameCore::Diplomacy::Deal::ItemArray c6::city_transfer::Diplomacy::GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const {
    /* XP2 assembly
    0x2065630: push   rbp
    0x2065631: push   r15
    0x2065633: push   r14
    0x2065635: push   r13
    0x2065637: push   r12
    0x2065639: push   rbx
    0x206563a: sub    rsp,0xa8
    0x2065641: mov    r15,r9
    0x2065644: mov    rbp,r8
    0x2065647: mov    DWORD PTR [rsp+0x1c],ecx
    0x206564b: mov    DWORD PTR [rsp+0x18],edx
    0x206564f: mov    rbx,rsi
    0x2065652: mov    QWORD PTR [rsp+0x58],rdi
    0x2065657: lea    rdi,[rsp+0x80]
    0x206565f: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2065664: mov    QWORD PTR [rsp+0x38],rbx
    0x2065669: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2065670: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2065675: lea    rdi,[rsp+0x40]
    0x206567a: mov    rsi,rax
    0x206567d: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2065682: mov    r12b,BYTE PTR [rsp+0xe8]
    0x206568a: mov    QWORD PTR [rsp+0x48],rbp
    0x206568f: mov    rdi,rbp
    0x2065692: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2065697: mov    rbx,rax
    0x206569a: mov    rdi,rbx
    0x206569d: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x20656a2: mov    rbp,rax
    0x20656a5: mov    rdi,rbx
    0x20656a8: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x20656ad: mov    r14,rax
    0x20656b0: cmp    rbp,r14
    0x20656b3: mov    QWORD PTR [rsp+0x20],r15
    0x20656b8: je     2065802
    0x20656be: mov    DWORD PTR [rsp+0x50],0x0
    0x20656c6: movzx  r15d,r12b
    0x20656ca: mov    r12,rsp
    0x20656cd: mov    DWORD PTR [rsp+0x14],0x0
    0x20656d5: xor    r13d,r13d
    0x20656d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20656e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20656e4: mov    rax,QWORD PTR [rdi]
    0x20656e7: call   QWORD PTR [rax+0x10]
    0x20656ea: cmp    eax,0x5eb0df7
    0x20656ef: jne    2065720
    0x20656f1: mov    rdx,QWORD PTR [rbp+0x0]
    0x20656f5: mov    rdi,r12
    0x20656f8: mov    rsi,QWORD PTR [rsp+0x38]
    0x20656fd: mov    ecx,r15d
    0x2065700: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2065705: mov    rdi,QWORD PTR [rsp+0x20]
    0x206570a: mov    rsi,r12
    0x206570d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2065712: jmp    2065770
    0x2065714: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2065720: mov    rdi,QWORD PTR [rbp+0x0]
    0x2065724: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2065729: mov    bl,0x1
    0x206572b: cmp    eax,DWORD PTR [rsp+0x18]
    0x206572f: jne    2065740
    0x2065731: mov    al,0x1
    0x2065733: mov    DWORD PTR [rsp+0x50],eax
    0x2065737: jmp    206575d
    0x2065739: nop    DWORD PTR [rax+0x0]
    0x2065740: mov    rdi,QWORD PTR [rbp+0x0]
    0x2065744: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2065749: mov    cl,0x1
    0x206574b: cmp    eax,DWORD PTR [rsp+0x1c]
    0x206574f: je     2065757
    0x2065751: mov    eax,DWORD PTR [rsp+0x14]
    0x2065755: mov    ecx,eax
    0x2065757: mov    eax,ecx
    0x2065759: mov    DWORD PTR [rsp+0x14],eax
    0x206575d: mov    rdi,QWORD PTR [rbp+0x0]
    0x2065761: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065766: test   eax,eax
    0x2065768: jg     206576d
    0x206576a: mov    ebx,r13d
    0x206576d: mov    r13d,ebx
    0x2065770: add    rbp,0x8
    0x2065774: cmp    r14,rbp
    0x2065777: jne    20656e0
    0x206577d: mov    ecx,DWORD PTR [rsp+0x50]
    0x2065781: and    cl,0x1
    0x2065784: mov    eax,DWORD PTR [rsp+0x14]
    0x2065788: test   al,0x1
    0x206578a: je     20658b4
    0x2065790: test   cl,cl
    0x2065792: jne    20658b4
    0x2065798: lea    r8,[rsp+0x80]
    0x20657a0: mov    ecx,0x5eb0df7
    0x20657a5: mov    rdi,QWORD PTR [rsp+0x48]
    0x20657aa: mov    esi,DWORD PTR [rsp+0x18]
    0x20657ae: mov    edx,DWORD PTR [rsp+0x1c]
    0x20657b2: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x20657b7: mov    r15,QWORD PTR [rsp+0x20]
    0x20657bc: mov    r12b,BYTE PTR [rsp+0xe8]
    0x20657c4: mov    DWORD PTR [rsp+0x14],r13d
    0x20657c9: lea    rbx,[rsp+0x8]
    0x20657ce: mov    esi,0x1
    0x20657d3: mov    rdi,rbx
    0x20657d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20657db: mov    rdi,rbx
    0x20657de: mov    rsi,r15
    0x20657e1: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20657e6: test   al,al
    0x20657e8: cmove  rbx,r15
    0x20657ec: mov    rdi,rsp
    0x20657ef: mov    rsi,rbx
    0x20657f2: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x20657f7: mov    rsi,rsp
    0x20657fa: mov    rdi,r15
    0x20657fd: jmp    206591e
    0x2065802: xor    r13d,r13d
    0x2065805: mov    ebp,DWORD PTR [rsp+0x1c]
    0x2065809: mov    rdi,rsp
    0x206580c: xor    esi,esi
    0x206580e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065813: mov    rsi,rsp
    0x2065816: mov    rdi,r15
    0x2065819: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206581e: test   al,al
    0x2065820: mov    DWORD PTR [rsp+0x14],r13d
    0x2065825: je     2065861
    0x2065827: lea    r8,[rsp+0x80]
    0x206582f: mov    ecx,0x5eb0df7
    0x2065834: mov    rdi,QWORD PTR [rsp+0x48]
    0x2065839: mov    esi,DWORD PTR [rsp+0x18]
    0x206583d: mov    edx,ebp
    0x206583f: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2065844: mov    rdi,rsp
    0x2065847: mov    esi,0xffffffff
    0x206584c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065851: mov    rsi,rsp
    0x2065854: mov    rdi,r15
    0x2065857: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x206585c: jmp    2065923
    0x2065861: mov    rdi,rsp
    0x2065864: xor    esi,esi
    0x2065866: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206586b: mov    rsi,rsp
    0x206586e: mov    rdi,r15
    0x2065871: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2065876: test   al,al
    0x2065878: je     2065923
    0x206587e: lea    r8,[rsp+0x80]
    0x2065886: mov    ecx,0x5eb0df7
    0x206588b: mov    rdi,QWORD PTR [rsp+0x48]
    0x2065890: mov    esi,ebp
    0x2065892: mov    edx,DWORD PTR [rsp+0x18]
    0x2065896: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x206589b: mov    rdi,rsp
    0x206589e: mov    rsi,QWORD PTR [rsp+0x38]
    0x20658a3: mov    edx,ebp
    0x20658a5: call   1ef8e60 <GameCore::AI::Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes) const@plt>
    0x20658aa: lea    rdi,[rsp+0x40]
    0x20658af: mov    rsi,rsp
    0x20658b2: jmp    206591e
    0x20658b4: test   al,0x1
    0x20658b6: mov    r15,QWORD PTR [rsp+0x20]
    0x20658bb: mov    r12b,BYTE PTR [rsp+0xe8]
    0x20658c3: mov    ebp,DWORD PTR [rsp+0x1c]
    0x20658c7: jne    2065809
    0x20658cd: test   cl,cl
    0x20658cf: je     2065809
    0x20658d5: lea    r8,[rsp+0x80]
    0x20658dd: mov    ecx,0x5eb0df7
    0x20658e2: mov    rdi,QWORD PTR [rsp+0x48]
    0x20658e7: mov    esi,ebp
    0x20658e9: mov    edx,DWORD PTR [rsp+0x18]
    0x20658ed: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x20658f2: mov    DWORD PTR [rsp+0x14],r13d
    0x20658f7: mov    rbx,rsp
    0x20658fa: mov    esi,0x1
    0x20658ff: mov    rdi,rbx
    0x2065902: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065907: mov    rdi,r15
    0x206590a: mov    rsi,rbx
    0x206590d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2065912: test   al,al
    0x2065914: cmove  rbx,r15
    0x2065918: mov    rdi,r15
    0x206591b: mov    rsi,rbx
    0x206591e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2065923: mov    rbx,rsp
    0x2065926: mov    esi,0x1
    0x206592b: mov    rdi,rbx
    0x206592e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065933: mov    rdi,r15
    0x2065936: mov    rsi,rbx
    0x2065939: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206593e: test   al,al
    0x2065940: cmove  rbx,r15
    0x2065944: mov    rdi,r15
    0x2065947: mov    rsi,rbx
    0x206594a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x206594f: mov    rax,QWORD PTR [rsp+0x38]
    0x2065954: mov    rdi,QWORD PTR [rax+0xa0]
    0x206595b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2065960: lea    rbx,[rsp+0x8]
    0x2065965: mov    rdi,rbx
    0x2065968: mov    rsi,rax
    0x206596b: call   1e0e300 <GameCore::Player::Treasury::GetLastIncomeExcludingTrade() const@plt>
    0x2065970: lea    rbp,[rsp+0x10]
    0x2065975: xor    esi,esi
    0x2065977: mov    rdi,rbp
    0x206597a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206597f: mov    rdi,rbx
    0x2065982: mov    rsi,rbp
    0x2065985: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206598a: test   al,al
    0x206598c: cmovne rbx,rbp
    0x2065990: mov    rdi,rsp
    0x2065993: mov    rsi,rbx
    0x2065996: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206599b: lea    rdi,[rsp+0x8]
    0x20659a0: xor    esi,esi
    0x20659a2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20659a7: lea    rbp,[rsp+0x80]
    0x20659af: mov    rdi,rbp
    0x20659b2: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x20659b7: mov    rbx,rax
    0x20659ba: mov    rdi,rbp
    0x20659bd: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x20659c2: mov    r13,rax
    0x20659c5: cmp    rbx,r13
    0x20659c8: je     2065a56
    0x20659ce: lea    r14,[rsp+0x10]
    0x20659d3: lea    r15,[rsp+0x8]
    0x20659d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20659e0: test   r12b,r12b
    0x20659e3: jne    2065a30
    0x20659e5: mov    rdi,QWORD PTR [rbx]
    0x20659e8: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x20659ed: cmp    eax,0x2
    0x20659f0: jl     2065a30
    0x20659f2: mov    rdi,QWORD PTR [rbx]
    0x20659f5: mov    rax,QWORD PTR [rdi]
    0x20659f8: call   QWORD PTR [rax+0x38]
    0x20659fb: mov    ebp,eax
    0x20659fd: mov    rdi,rsp
    0x2065a00: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2065a05: cmp    ebp,eax
    0x2065a07: jle    2065a30
    0x2065a09: mov    rbp,QWORD PTR [rbx]
    0x2065a0c: mov    rax,QWORD PTR [rbp+0x0]
    0x2065a10: mov    r15d,r12d
    0x2065a13: mov    r12,QWORD PTR [rax+0x40]
    0x2065a17: mov    rdi,rsp
    0x2065a1a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2065a1f: mov    rdi,rbp
    0x2065a22: mov    esi,eax
    0x2065a24: call   r12
    0x2065a27: mov    r12d,r15d
    0x2065a2a: lea    r15,[rsp+0x8]
    0x2065a2f: nop
    0x2065a30: mov    rdx,QWORD PTR [rbx]
    0x2065a33: xor    ecx,ecx
    0x2065a35: mov    rdi,r14
    0x2065a38: mov    rsi,QWORD PTR [rsp+0x38]
    0x2065a3d: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2065a42: mov    rdi,r15
    0x2065a45: mov    rsi,r14
    0x2065a48: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2065a4d: add    rbx,0x8
    0x2065a51: cmp    r13,rbx
    0x2065a54: jne    20659e0
    0x2065a56: lea    rdi,[rsp+0x8]
    0x2065a5b: call   1e1f440 <FixedPointT<8u>::IsPositive() const@plt>
    0x2065a60: test   al,al
    0x2065a62: mov    rbx,QWORD PTR [rsp+0x20]
    0x2065a67: jne    2065a87
    0x2065a69: lea    rdi,[rsp+0x10]
    0x2065a6e: mov    esi,0xffffffff
    0x2065a73: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065a78: lea    rdi,[rsp+0x8]
    0x2065a7d: lea    rsi,[rsp+0x10]
    0x2065a82: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2065a87: lea    rdi,[rsp+0x8]
    0x2065a8c: mov    rsi,rbx
    0x2065a8f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2065a94: test   al,al
    0x2065a96: je     2065acb
    0x2065a98: test   r12b,r12b
    0x2065a9b: jne    2065acb
    0x2065a9d: mov    rdi,QWORD PTR [rsp+0x58]
    0x2065aa2: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2065aa7: lea    rdi,[rsp+0x80]
    0x2065aaf: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2065ab4: mov    rax,QWORD PTR [rsp+0x58]
    0x2065ab9: add    rsp,0xa8
    0x2065ac0: pop    rbx
    0x2065ac1: pop    r12
    0x2065ac3: pop    r13
    0x2065ac5: pop    r14
    0x2065ac7: pop    r15
    0x2065ac9: pop    rbp
    0x2065aca: ret
    0x2065acb: mov    al,BYTE PTR [rsp+0xe0]
    0x2065ad2: xor    al,0x1
    0x2065ad4: mov    BYTE PTR [rsp+0x1c],al
    0x2065ad8: xor    ebx,ebx
    0x2065ada: lea    rdi,[rsp+0x10]
    0x2065adf: lea    r13,[rsp+0xa0]
    0x2065ae7: mov    r15d,0x1
    0x2065aed: xor    r12d,r12d
    0x2065af0: xor    esi,esi
    0x2065af2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065af7: mov    DWORD PTR [rsp+0x18],ebx
    0x2065afb: lea    rbx,[rsp+0x80]
    0x2065b03: mov    rdi,rbx
    0x2065b06: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2065b0b: mov    r14,rax
    0x2065b0e: mov    rdi,rbx
    0x2065b11: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2065b16: mov    rbx,rax
    0x2065b19: cmp    r14,rbx
    0x2065b1c: je     2065e2d
    0x2065b22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2065b30: mov    rdi,QWORD PTR [r14]
    0x2065b33: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065b38: xor    ecx,ecx
    0x2065b3a: test   eax,eax
    0x2065b3c: sete   cl
    0x2065b3f: cmp    r15d,ecx
    0x2065b42: jne    2065b80
    0x2065b44: mov    rdx,QWORD PTR [r14]
    0x2065b47: xor    ecx,ecx
    0x2065b49: lea    rbp,[rsp+0x30]
    0x2065b4e: mov    rdi,rbp
    0x2065b51: mov    rsi,QWORD PTR [rsp+0x38]
    0x2065b56: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2065b5b: mov    rdi,r13
    0x2065b5e: mov    rsi,rbp
    0x2065b61: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2065b66: lea    rdi,[rsp+0x10]
    0x2065b6b: mov    rsi,r13
    0x2065b6e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2065b73: jmp    2065e20
    0x2065b78: nop    DWORD PTR [rax+rax*1+0x0]
    0x2065b80: mov    esi,0x5
    0x2065b85: mov    rdi,r13
    0x2065b88: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065b8d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2065b92: mov    rsi,r13
    0x2065b95: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2065b9a: test   al,al
    0x2065b9c: je     2065bc0
    0x2065b9e: mov    rdi,QWORD PTR [r14]
    0x2065ba1: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065ba6: test   eax,eax
    0x2065ba8: jle    2065bc0
    0x2065baa: mov    rdi,QWORD PTR [r14]
    0x2065bad: mov    rax,QWORD PTR [rdi]
    0x2065bb0: xor    esi,esi
    0x2065bb2: call   QWORD PTR [rax+0x40]
    0x2065bb5: jmp    2065e20
    0x2065bba: nop    WORD PTR [rax+rax*1+0x0]
    0x2065bc0: xor    esi,esi
    0x2065bc2: mov    rdi,r13
    0x2065bc5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065bca: mov    rdi,QWORD PTR [rsp+0x20]
    0x2065bcf: mov    rsi,r13
    0x2065bd2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2065bd7: test   al,al
    0x2065bd9: jne    2065bf5
    0x2065bdb: cmp    BYTE PTR [rsp+0xe0],0x0
    0x2065be3: jne    2065bf5
    0x2065be5: mov    rdi,QWORD PTR [r14]
    0x2065be8: mov    rax,QWORD PTR [rdi]
    0x2065beb: xor    esi,esi
    0x2065bed: call   QWORD PTR [rax+0x40]
    0x2065bf0: jmp    2065e20
    0x2065bf5: mov    rdx,QWORD PTR [r14]
    0x2065bf8: xor    ecx,ecx
    0x2065bfa: lea    rbp,[rsp+0x30]
    0x2065bff: mov    rdi,rbp
    0x2065c02: mov    rsi,QWORD PTR [rsp+0x38]
    0x2065c07: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2065c0c: mov    rdi,r13
    0x2065c0f: mov    rsi,rbp
    0x2065c12: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2065c17: lea    rbp,[rsp+0x8]
    0x2065c1c: mov    rdi,rbp
    0x2065c1f: mov    rsi,r13
    0x2065c22: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2065c27: mov    rdi,rbp
    0x2065c2a: mov    rsi,QWORD PTR [rsp+0x20]
    0x2065c2f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2065c34: test   al,al
    0x2065c36: je     2065e0c
    0x2065c3c: mov    esi,0x1
    0x2065c41: lea    rdi,[rsp+0x70]
    0x2065c46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065c4b: mov    rax,QWORD PTR [rip+0x1aa6dae]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2065c52: mov    edx,DWORD PTR [rax]
    0x2065c54: mov    rax,QWORD PTR [rsp+0x38]
    0x2065c59: mov    rcx,QWORD PTR [rax+0xa0]
    0x2065c60: lea    rdi,[rsp+0x78]
    0x2065c65: lea    rsi,[rsp+0x70]
    0x2065c6a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2065c6f: lea    rdi,[rsp+0x68]
    0x2065c74: lea    rsi,[rsp+0x40]
    0x2065c79: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2065c7e: mov    rdi,QWORD PTR [r14]
    0x2065c81: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065c86: xor    ecx,ecx
    0x2065c88: mov    rdi,r13
    0x2065c8b: lea    rsi,[rsp+0x78]
    0x2065c90: lea    rdx,[rsp+0x68]
    0x2065c95: mov    r8d,eax
    0x2065c98: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x2065c9d: xor    esi,esi
    0x2065c9f: lea    rdi,[rsp+0x60]
    0x2065ca4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065ca9: mov    rdi,r13
    0x2065cac: lea    rsi,[rsp+0x60]
    0x2065cb1: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2065cb6: test   al,al
    0x2065cb8: je     2065ccb
    0x2065cba: mov    esi,0x1
    0x2065cbf: lea    rdi,[rsp+0x28]
    0x2065cc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065cc9: jmp    2065cd8
    0x2065ccb: lea    rdi,[rsp+0x28]
    0x2065cd0: mov    rsi,r13
    0x2065cd3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2065cd8: lea    rdi,[rsp+0x30]
    0x2065cdd: mov    rsi,QWORD PTR [rsp+0x20]
    0x2065ce2: lea    rdx,[rsp+0x28]
    0x2065ce7: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2065cec: mov    rdi,r13
    0x2065cef: mov    rsi,QWORD PTR [rsp+0x20]
    0x2065cf4: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2065cf9: test   al,al
    0x2065cfb: je     2065d30
    0x2065cfd: test   BYTE PTR [rsp+0x14],0x1
    0x2065d02: je     2065d17
    0x2065d04: lea    rdi,[rsp+0x10]
    0x2065d09: mov    rsi,QWORD PTR [rsp+0x20]
    0x2065d0e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2065d13: test   al,al
    0x2065d15: je     2065d30
    0x2065d17: mov    rdi,QWORD PTR [r14]
    0x2065d1a: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2065d1f: test   eax,eax
    0x2065d21: jle    2065d30
    0x2065d23: mov    rdi,QWORD PTR [r14]
    0x2065d26: mov    rax,QWORD PTR [rdi]
    0x2065d29: xor    esi,esi
    0x2065d2b: call   QWORD PTR [rax+0x40]
    0x2065d2e: jmp    2065d54
    0x2065d30: lea    rdi,[rsp+0x30]
    0x2065d35: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x2065d3a: test   eax,eax
    0x2065d3c: jg     2065d65
    0x2065d3e: mov    eax,r12d
    0x2065d41: and    al,0x1
    0x2065d43: or     al,BYTE PTR [rsp+0x1c]
    0x2065d47: je     2065d65
    0x2065d49: mov    rdi,QWORD PTR [r14]
    0x2065d4c: mov    rax,QWORD PTR [rdi]
    0x2065d4f: xor    esi,esi
    0x2065d51: call   QWORD PTR [rax+0x40]
    0x2065d54: xor    esi,esi
    0x2065d56: lea    rdi,[rsp+0x8]
    0x2065d5b: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2065d60: jmp    2065e0c
    0x2065d65: mov    rdi,QWORD PTR [r14]
    0x2065d68: mov    rax,QWORD PTR [rdi]
    0x2065d6b: call   QWORD PTR [rax+0x38]
    0x2065d6e: lea    rbp,[rsp+0x28]
    0x2065d73: mov    rdi,rbp
    0x2065d76: mov    esi,eax
    0x2065d78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065d7d: lea    r12,[rsp+0x30]
    0x2065d82: mov    rdi,r12
    0x2065d85: mov    rsi,rbp
    0x2065d88: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2065d8d: test   al,al
    0x2065d8f: je     2065dbc
    0x2065d91: mov    rbp,QWORD PTR [r14]
    0x2065d94: mov    rax,QWORD PTR [rbp+0x0]
    0x2065d98: mov    rax,QWORD PTR [rax+0x40]
    0x2065d9c: mov    QWORD PTR [rsp+0x50],rax
    0x2065da1: mov    rdi,r12
    0x2065da4: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x2065da9: test   eax,eax
    0x2065dab: mov    ecx,0x1
    0x2065db0: cmovle eax,ecx
    0x2065db3: mov    rdi,rbp
    0x2065db6: mov    esi,eax
    0x2065db8: call   QWORD PTR [rsp+0x50]
    0x2065dbc: mov    rdx,QWORD PTR [r14]
    0x2065dbf: xor    ecx,ecx
    0x2065dc1: lea    r12,[rsp+0x28]
    0x2065dc6: mov    rdi,r12
    0x2065dc9: mov    rsi,QWORD PTR [rsp+0x38]
    0x2065dce: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x2065dd3: lea    rbp,[rsp+0x8]
    0x2065dd8: mov    rdi,rbp
    0x2065ddb: mov    rsi,r12
    0x2065dde: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2065de3: mov    rdi,rbp
    0x2065de6: call   1e1f440 <FixedPointT<8u>::IsPositive() const@plt>
    0x2065deb: test   al,al
    0x2065ded: jne    2065e09
    0x2065def: mov    esi,0xffffffff
    0x2065df4: mov    rdi,r12
    0x2065df7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065dfc: lea    rdi,[rsp+0x8]
    0x2065e01: mov    rsi,r12
    0x2065e04: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2065e09: mov    r12b,0x1
    0x2065e0c: mov    rdi,QWORD PTR [rsp+0x20]
    0x2065e11: lea    rsi,[rsp+0x8]
    0x2065e16: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2065e1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2065e20: add    r14,0x8
    0x2065e24: cmp    rbx,r14
    0x2065e27: jne    2065b30
    0x2065e2d: mov    ebx,DWORD PTR [rsp+0x18]
    0x2065e31: add    ebx,0x1
    0x2065e34: xor    r15d,r15d
    0x2065e37: cmp    ebx,0x2
    0x2065e3a: lea    rdi,[rsp+0x10]
    0x2065e3f: jb     2065af0
    0x2065e45: lea    rsi,[rsp+0x80]
    0x2065e4d: mov    rdi,QWORD PTR [rsp+0x58]
    0x2065e52: call   1f0f0c0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector(eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&&)@plt>
    0x2065e57: jmp    2065aa7
    0x2065e5c: jmp    2065e98
    0x2065e5e: jmp    2065e98
    0x2065e60: jmp    2065e98
    0x2065e62: jmp    2065e98
    0x2065e64: jmp    2065e98
    0x2065e66: jmp    2065e98
    0x2065e68: jmp    2065e98
    0x2065e6a: jmp    2065e98
    0x2065e6c: jmp    2065e98
    0x2065e6e: jmp    2065e98
    0x2065e70: jmp    2065e98
    0x2065e72: jmp    2065e98
    0x2065e74: jmp    2065e98
    0x2065e76: jmp    2065e98
    0x2065e78: jmp    2065e98
    0x2065e7a: jmp    2065e98
    0x2065e7c: jmp    2065e98
    0x2065e7e: jmp    2065e98
    0x2065e80: jmp    2065e98
    0x2065e82: jmp    2065e98
    0x2065e84: jmp    2065e98
    0x2065e86: jmp    2065e98
    0x2065e88: jmp    2065e98
    0x2065e8a: jmp    2065e98
    0x2065e8c: jmp    2065e98
    0x2065e8e: jmp    2065e98
    0x2065e90: jmp    2065e98
    0x2065e92: jmp    2065e98
    0x2065e94: jmp    2065e98
    0x2065e96: jmp    2065e98
    0x2065e98: mov    rbx,rax
    0x2065e9b: lea    rdi,[rsp+0x80]
    0x2065ea3: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2065ea8: mov    rdi,rbx
    0x2065eab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2065630";
}
// XP2 pending 0x20602e0
void c6::city_transfer::Diplomacy::LogDiplomaticScores() {
    /* XP2 assembly
    0x20602e0: push   rbp
    0x20602e1: push   r15
    0x20602e3: push   r14
    0x20602e5: push   r13
    0x20602e7: push   r12
    0x20602e9: push   rbx
    0x20602ea: sub    rsp,0x48
    0x20602ee: mov    r15,rdi
    0x20602f1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20602f6: mov    rcx,QWORD PTR [rax]
    0x20602f9: mov    esi,0x63048aa5
    0x20602fe: mov    rdi,rax
    0x2060301: call   QWORD PTR [rcx+0x48]
    0x2060304: mov    r14,rax
    0x2060307: test   r14,r14
    0x206030a: je     2060572
    0x2060310: mov    rax,QWORD PTR [r14]
    0x2060313: mov    rdi,r14
    0x2060316: call   QWORD PTR [rax+0x38]
    0x2060319: test   al,al
    0x206031b: je     2060572
    0x2060321: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2060326: mov    rdi,rax
    0x2060329: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x206032e: mov    ebx,eax
    0x2060330: lea    rbp,[rip+0xd9ca1b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060337: lea    rdi,[rsp+0x20]
    0x206033c: mov    rsi,rbp
    0x206033f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060344: lea    rdi,[rsp+0x18]
    0x2060349: mov    rsi,rbp
    0x206034c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060351: lea    rsi,[rip+0xd9c9fa]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060358: lea    rdi,[rsp+0x10]
    0x206035d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060362: lea    rsi,[rip+0xd9c9e9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060369: lea    rdi,[rsp+0x8]
    0x206036e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060373: mov    rdi,QWORD PTR [r15+0xa0]
    0x206037a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206037f: mov    ecx,eax
    0x2060381: lea    rsi,[rip+0xda3dbd]        # 2e04145 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5a5>
    0x2060388: lea    rdi,[rsp+0x20]
    0x206038d: xor    eax,eax
    0x206038f: mov    edx,ebx
    0x2060391: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060396: mov    rdi,QWORD PTR [r15+0xa0]
    0x206039d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20603a2: mov    ecx,eax
    0x20603a4: lea    rsi,[rip+0xda3da4]        # 2e0414f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5af>
    0x20603ab: lea    rdi,[rsp+0x10]
    0x20603b0: xor    eax,eax
    0x20603b2: mov    edx,ebx
    0x20603b4: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20603b9: lea    rbx,[r15+0x2d38]
    0x20603c0: lea    rax,[r15+0x258]
    0x20603c7: mov    QWORD PTR [rsp+0x40],rax
    0x20603cc: lea    rax,[r15+0x6090]
    0x20603d3: mov    QWORD PTR [rsp+0x38],rax
    0x20603d8: lea    rax,[r15+0x60e0]
    0x20603df: mov    QWORD PTR [rsp+0x30],rax
    0x20603e4: xor    r12d,r12d
    0x20603e7: mov    rdi,rbx
    0x20603ea: mov    esi,r12d
    0x20603ed: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x20603f2: mov    rdi,rax
    0x20603f5: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x20603fa: test   al,al
    0x20603fc: je     20604c0
    0x2060402: mov    rdi,QWORD PTR [rsp+0x40]
    0x2060407: mov    rsi,r12
    0x206040a: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206040f: mov    rdi,rax
    0x2060412: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2060417: mov    r13d,eax
    0x206041a: mov    rdi,rbx
    0x206041d: mov    esi,r12d
    0x2060420: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2060425: mov    rdi,rax
    0x2060428: call   1f43ac0 <GameCore::AI::DiplomaticState::GetStateName() const@plt>
    0x206042d: mov    rcx,rax
    0x2060430: xor    eax,eax
    0x2060432: lea    rdi,[rsp+0x18]
    0x2060437: lea    rsi,[rip+0xda3d2b]        # 2e04169 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5c9>
    0x206043e: mov    edx,r13d
    0x2060441: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060446: mov    rdi,QWORD PTR [rsp+0x38]
    0x206044b: mov    rsi,r12
    0x206044e: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2060453: mov    rdi,rax
    0x2060456: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x206045b: movss  DWORD PTR [rsp+0x28],xmm0
    0x2060461: mov    rdi,r15
    0x2060464: mov    esi,r12d
    0x2060467: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x206046c: mov    ebp,eax
    0x206046e: movss  xmm0,DWORD PTR [rsp+0x28]
    0x2060474: cvtss2sd xmm0,xmm0
    0x2060478: movsd  QWORD PTR [rsp+0x28],xmm0
    0x206047e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2060483: mov    rsi,r12
    0x2060486: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x206048b: mov    rdi,rax
    0x206048e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2060493: cvtss2sd xmm1,xmm0
    0x2060497: mov    al,0x2
    0x2060499: lea    rdi,[rsp+0x8]
    0x206049e: lea    rsi,[rip+0xda3ccc]        # 2e04171 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5d1>
    0x20604a5: movsd  xmm0,QWORD PTR [rsp+0x28]
    0x20604ab: mov    edx,ebp
    0x20604ad: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20604b2: jmp    20604e2
    0x20604b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20604c0: lea    rdi,[rsp+0x18]
    0x20604c5: lea    rsi,[rip+0xda3c81]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20604cc: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20604d1: lea    rdi,[rsp+0x8]
    0x20604d6: lea    rsi,[rip+0xda3c70]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20604dd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20604e2: lea    rdi,[rsp+0x20]
    0x20604e7: lea    rsi,[rsp+0x18]
    0x20604ec: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20604f1: lea    rdi,[rsp+0x10]
    0x20604f6: lea    rsi,[rsp+0x8]
    0x20604fb: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2060500: add    r12,0x1
    0x2060504: cmp    r12,0x40
    0x2060508: jb     20603e7
    0x206050e: mov    rax,QWORD PTR [r14]
    0x2060511: mov    rbx,QWORD PTR [rax+0x10]
    0x2060515: lea    rdi,[rsp+0x20]
    0x206051a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206051f: mov    rcx,rax
    0x2060522: xor    eax,eax
    0x2060524: mov    rdi,r14
    0x2060527: mov    rsi,rcx
    0x206052a: call   rbx
    0x206052c: mov    rax,QWORD PTR [r14]
    0x206052f: mov    rbx,QWORD PTR [rax+0x10]
    0x2060533: lea    rdi,[rsp+0x10]
    0x2060538: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206053d: mov    rcx,rax
    0x2060540: xor    eax,eax
    0x2060542: mov    rdi,r14
    0x2060545: mov    rsi,rcx
    0x2060548: call   rbx
    0x206054a: lea    rdi,[rsp+0x8]
    0x206054f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060554: lea    rdi,[rsp+0x10]
    0x2060559: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206055e: lea    rdi,[rsp+0x18]
    0x2060563: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060568: lea    rdi,[rsp+0x20]
    0x206056d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060572: add    rsp,0x48
    0x2060576: pop    rbx
    0x2060577: pop    r12
    0x2060579: pop    r13
    0x206057b: pop    r14
    0x206057d: pop    r15
    0x206057f: pop    rbp
    0x2060580: ret
    0x2060581: mov    rbx,rax
    0x2060584: jmp    206059f
    0x2060586: mov    rbx,rax
    0x2060589: jmp    20605a9
    0x206058b: mov    rbx,rax
    0x206058e: jmp    20605b3
    0x2060590: jmp    2060592
    0x2060592: mov    rbx,rax
    0x2060595: lea    rdi,[rsp+0x8]
    0x206059a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206059f: lea    rdi,[rsp+0x10]
    0x20605a4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605a9: lea    rdi,[rsp+0x18]
    0x20605ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605b3: lea    rdi,[rsp+0x20]
    0x20605b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605bd: mov    rdi,rbx
    0x20605c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20602e0";
}
// XP2 pending 0x20605d0
void c6::city_transfer::Diplomacy::LogActionScores() {
    /* XP2 assembly
    0x20605d0: push   rbp
    0x20605d1: push   r15
    0x20605d3: push   r14
    0x20605d5: push   r13
    0x20605d7: push   r12
    0x20605d9: push   rbx
    0x20605da: sub    rsp,0x58
    0x20605de: mov    r14,rdi
    0x20605e1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20605e6: mov    rcx,QWORD PTR [rax]
    0x20605e9: mov    esi,0x63048aa5
    0x20605ee: mov    rdi,rax
    0x20605f1: call   QWORD PTR [rcx+0x48]
    0x20605f4: mov    r12,rax
    0x20605f7: test   r12,r12
    0x20605fa: je     2060835
    0x2060600: mov    rax,QWORD PTR [r12]
    0x2060604: mov    rdi,r12
    0x2060607: call   QWORD PTR [rax+0x38]
    0x206060a: test   al,al
    0x206060c: je     2060835
    0x2060612: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2060617: mov    rdi,rax
    0x206061a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x206061f: mov    DWORD PTR [rsp+0x2c],eax
    0x2060623: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2060628: mov    rbx,rax
    0x206062b: mov    rdi,rbx
    0x206062e: call   1ef4400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2060633: mov    rbp,rax
    0x2060636: mov    rdi,rbx
    0x2060639: call   1f25c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x206063e: mov    rbx,rax
    0x2060641: mov    QWORD PTR [rsp+0x10],rbp
    0x2060646: cmp    rbp,rbx
    0x2060649: je     2060835
    0x206064f: lea    rax,[r14+0xad0]
    0x2060656: mov    QWORD PTR [rsp+0x40],rax
    0x206065b: lea    rbp,[rip+0xd9c6f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060662: lea    r15,[rsp+0x18]
    0x2060667: lea    r13,[rsp+0x50]
    0x206066c: mov    QWORD PTR [rsp+0x38],rbx
    0x2060671: mov    QWORD PTR [rsp+0x30],r14
    0x2060676: mov    rdi,r15
    0x2060679: mov    rsi,rbp
    0x206067c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060681: mov    rdi,r13
    0x2060684: mov    rsi,rbp
    0x2060687: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x206068c: mov    rdi,QWORD PTR [r14+0xa0]
    0x2060693: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060698: mov    r15d,eax
    0x206069b: mov    ebp,DWORD PTR [rsp+0x2c]
    0x206069f: mov    rax,QWORD PTR [rsp+0x10]
    0x20606a4: mov    rdi,QWORD PTR [rax]
    0x20606a7: call   1ecda40 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionType() const@plt>
    0x20606ac: mov    rbx,rax
    0x20606af: xor    eax,eax
    0x20606b1: lea    rdi,[rsp+0x18]
    0x20606b6: lea    rsi,[rip+0xda3ac5]        # 2e04182 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5e2>
    0x20606bd: mov    edx,ebp
    0x20606bf: mov    ecx,r15d
    0x20606c2: mov    r8,rbx
    0x20606c5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20606ca: mov    rbp,r13
    0x20606cd: mov    rax,QWORD PTR [rsp+0x10]
    0x20606d2: mov    rdi,QWORD PTR [rax]
    0x20606d5: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x20606da: mov    DWORD PTR [rsp+0xc],eax
    0x20606de: xor    r14d,r14d
    0x20606e1: lea    r13,[rsp+0x18]
    0x20606e6: mov    rbx,QWORD PTR [rsp+0x40]
    0x20606eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20606f0: mov    rdi,rbx
    0x20606f3: mov    esi,r14d
    0x20606f6: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x20606fb: mov    rdi,rax
    0x20606fe: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2060703: test   al,al
    0x2060705: je     20607b0
    0x206070b: mov    rdi,rbx
    0x206070e: mov    esi,r14d
    0x2060711: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2060716: lea    r15,[rsp+0x48]
    0x206071b: xor    ecx,ecx
    0x206071d: xor    r8d,r8d
    0x2060720: xor    r9d,r9d
    0x2060723: mov    rdi,r15
    0x2060726: mov    rsi,rax
    0x2060729: mov    edx,DWORD PTR [rsp+0xc]
    0x206072d: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2060732: mov    rdi,r15
    0x2060735: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x206073a: movss  DWORD PTR [rsp+0x20],xmm0
    0x2060740: mov    rdi,rbx
    0x2060743: mov    esi,r14d
    0x2060746: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x206074b: xor    ecx,ecx
    0x206074d: xor    r8d,r8d
    0x2060750: mov    r9d,0x1
    0x2060756: lea    rdi,[rsp+0x28]
    0x206075b: mov    rsi,rax
    0x206075e: mov    edx,DWORD PTR [rsp+0xc]
    0x2060762: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2060767: movss  xmm0,DWORD PTR [rsp+0x20]
    0x206076d: cvtss2sd xmm0,xmm0
    0x2060771: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2060777: lea    rdi,[rsp+0x28]
    0x206077c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2060781: xorps  xmm1,xmm1
    0x2060784: cvtss2sd xmm1,xmm0
    0x2060788: mov    al,0x2
    0x206078a: mov    rdi,rbp
    0x206078d: lea    rsi,[rip+0xda39fb]        # 2e0418f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ef>
    0x2060794: movsd  xmm0,QWORD PTR [rsp+0x20]
    0x206079a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x206079f: mov    rdi,r13
    0x20607a2: mov    rsi,rbp
    0x20607a5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20607aa: jmp    20607ca
    0x20607ac: nop    DWORD PTR [rax+0x0]
    0x20607b0: mov    rdi,rbp
    0x20607b3: lea    rsi,[rip+0xda3993]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20607ba: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20607bf: mov    rdi,r13
    0x20607c2: mov    rsi,rbp
    0x20607c5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20607ca: add    r14d,0x1
    0x20607ce: cmp    r14d,0x40
    0x20607d2: jb     20606f0
    0x20607d8: mov    rax,QWORD PTR [r12]
    0x20607dc: mov    rbx,QWORD PTR [rax+0x10]
    0x20607e0: mov    rdi,r13
    0x20607e3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20607e8: mov    rcx,rax
    0x20607eb: xor    eax,eax
    0x20607ed: mov    rdi,r12
    0x20607f0: mov    rsi,rcx
    0x20607f3: call   rbx
    0x20607f5: mov    r13,rbp
    0x20607f8: mov    rdi,r13
    0x20607fb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060800: lea    r15,[rsp+0x18]
    0x2060805: mov    rdi,r15
    0x2060808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206080d: mov    rax,QWORD PTR [rsp+0x10]
    0x2060812: add    rax,0x8
    0x2060816: mov    QWORD PTR [rsp+0x10],rax
    0x206081b: mov    rbx,QWORD PTR [rsp+0x38]
    0x2060820: cmp    rax,rbx
    0x2060823: mov    r14,QWORD PTR [rsp+0x30]
    0x2060828: lea    rbp,[rip+0xd9c523]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x206082f: jne    2060676
    0x2060835: add    rsp,0x58
    0x2060839: pop    rbx
    0x206083a: pop    r12
    0x206083c: pop    r13
    0x206083e: pop    r14
    0x2060840: pop    r15
    0x2060842: pop    rbp
    0x2060843: ret
    0x2060844: jmp    2060851
    0x2060846: mov    rbx,rax
    0x2060849: jmp    206085e
    0x206084b: jmp    2060851
    0x206084d: jmp    2060851
    0x206084f: jmp    2060851
    0x2060851: mov    rbx,rax
    0x2060854: lea    rdi,[rsp+0x50]
    0x2060859: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206085e: lea    rdi,[rsp+0x18]
    0x2060863: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060868: mov    rdi,rbx
    0x206086b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20605d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy
// XP2 pending 0x281a550
c6::city_transfer::Destroy::~Destroy() {
    /* XP2 assembly
    0x281a550: push   rbx
    0x281a551: mov    rbx,rdi
    0x281a554: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281a559: mov    rdi,rbx
    0x281a55c: pop    rbx
    0x281a55d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281a550";
}
// XP2 pending 0x2819af0
void c6::city_transfer::Destroy::Register() {
    /* XP2 assembly
    0x2819af0: push   r14
    0x2819af2: push   rbx
    0x2819af3: push   rax
    0x2819af4: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2819af9: mov    rbx,rax
    0x2819afc: mov    rax,QWORD PTR [rbx]
    0x2819aff: mov    r14,QWORD PTR [rax+0xb0]
    0x2819b06: call   1ef9cf0 <GameCore::City::Commands::Destroy::Create()@plt>
    0x2819b0b: mov    rdi,rbx
    0x2819b0e: mov    rsi,rax
    0x2819b11: mov    rax,r14
    0x2819b14: add    rsp,0x8
    0x2819b18: pop    rbx
    0x2819b19: pop    r14
    0x2819b1b: jmp    rax
    */
    throw "TODO: reconstruct 0x2819af0";
}
// XP2 pending 0x2819b20
GameCore::City::Commands::Destroy * c6::city_transfer::Destroy::Create() {
    /* XP2 assembly
    0x2819b20: push   rbx
    0x2819b21: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2819b26: lea    rdx,[rip+0x6fde95]        # 2f179c2 <typeinfo name for GameCore::City::Commands::Destroy+0x22>
    0x2819b2d: mov    edi,0x10
    0x2819b32: mov    ecx,0x19
    0x2819b37: mov    r8d,0x33
    0x2819b3d: xor    r9d,r9d
    0x2819b40: mov    esi,eax
    0x2819b42: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2819b47: mov    rbx,rax
    0x2819b4a: mov    rdi,rbx
    0x2819b4d: call   1f702a0 <GameCore::City::Commands::Destroy::Destroy()@plt>
    0x2819b52: mov    rax,rbx
    0x2819b55: pop    rbx
    0x2819b56: ret
    */
    throw "TODO: reconstruct 0x2819b20";
}
// XP2 pending 0x2819b60
c6::city_transfer::Destroy::Destroy() {
    /* XP2 assembly
    0x2819b60: push   rbx
    0x2819b61: mov    rbx,rdi
    0x2819b64: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x2819b69: mov    rax,QWORD PTR [rip+0x12f5bb8]        # 3b0f728 <vtable for GameCore::City::Commands::Destroy+0x55f38>
    0x2819b70: add    rax,0x10
    0x2819b74: mov    QWORD PTR [rbx],rax
    0x2819b77: mov    DWORD PTR [rbx+0xc],0x7b72d9ea
    0x2819b7e: pop    rbx
    0x2819b7f: ret
    */
    throw "TODO: reconstruct 0x2819b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Destroy
// XP2 pending 0x2820640
c6::city_transfer::Destroy::~Destroy() {
    /* XP2 assembly
    0x2820640: push   rbx
    0x2820641: mov    rbx,rdi
    0x2820644: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2820649: mov    rdi,rbx
    0x282064c: pop    rbx
    0x282064d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2820640";
}
// XP2 pending 0x281ff30
GameCore::City::Commands::XP1::Destroy * c6::city_transfer::Destroy::Create() {
    /* XP2 assembly
    0x281ff30: push   rbp
    0x281ff31: push   r14
    0x281ff33: push   rbx
    0x281ff34: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281ff39: mov    ebp,eax
    0x281ff3b: lea    rdx,[rip+0x6f8ba4]        # 2f18ae6 <typeinfo name for GameCore::City::Commands::XP1::Destroy+0x26>
    0x281ff42: mov    edi,0x10
    0x281ff47: mov    ecx,0x1b
    0x281ff4c: mov    r8d,0x33
    0x281ff52: xor    r9d,r9d
    0x281ff55: mov    esi,ebp
    0x281ff57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281ff5c: mov    rbx,rax
    0x281ff5f: mov    rdi,rbx
    0x281ff62: call   1f35bc0 <GameCore::City::Commands::XP1::Destroy::Destroy()@plt>
    0x281ff67: mov    rax,rbx
    0x281ff6a: pop    rbx
    0x281ff6b: pop    r14
    0x281ff6d: pop    rbp
    0x281ff6e: ret
    0x281ff6f: mov    r14,rax
    0x281ff72: lea    rdx,[rip+0x6f8b6d]        # 2f18ae6 <typeinfo name for GameCore::City::Commands::XP1::Destroy+0x26>
    0x281ff79: mov    ecx,0x1b
    0x281ff7e: mov    r8d,0x33
    0x281ff84: xor    r9d,r9d
    0x281ff87: mov    rdi,rbx
    0x281ff8a: mov    esi,ebp
    0x281ff8c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281ff91: mov    rdi,r14
    0x281ff94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281ff30";
}
// XP2 pending 0x281ffa0
c6::city_transfer::Destroy::Destroy() {
    /* XP2 assembly
    0x281ffa0: push   rbx
    0x281ffa1: mov    rbx,rdi
    0x281ffa4: call   1f702a0 <GameCore::City::Commands::Destroy::Destroy()@plt>
    0x281ffa9: mov    rax,QWORD PTR [rip+0x12fdc88]        # 3b1dc38 <vtable for GameCore::City::Commands::XP1::Destroy+0x638c8>
    0x281ffb0: add    rax,0x10
    0x281ffb4: mov    QWORD PTR [rbx],rax
    0x281ffb7: pop    rbx
    0x281ffb8: ret
    */
    throw "TODO: reconstruct 0x281ffa0";
}
#endif // XP2 scaffold
