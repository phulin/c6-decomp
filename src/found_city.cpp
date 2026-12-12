#include "c6/improvement_entry.hpp"
#include "c6/visibility.hpp"
#include "c6/found_city.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::found_city {
namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(std::int64_t{a} + b);
}

} // namespace

Record::Record(WorkerCityID key, const religion::PlayerReligion& player)
    : key(key), identity{city, key.owner, initialization::invalid},
      view{city, player, initialization::invalid} {}

// Linux XP2 RVA 0x1fe6e30
std::uint32_t CityHexspace::ComputePlotsFromRadius(Id radius) {
    if (radius < 0) return 0;
    // Center plus 6 plots per side length in each successive ring.
    const auto r = static_cast<std::uint32_t>(radius);
    return 1 + 3 * r * (r + 1);
}

// Linux XP2 RVA 0x1fe3bf0
std::uint32_t CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}

// Linux XP2 RVA 0x28c9260
const Map::Plot* CityHexspace::GetPlotFromCenterLocation(const Map& map, PlotCoord center, Id index) {
    if (!center.IsValid() || static_cast<std::uint32_t>(index) >= GetNumPlots()) return nullptr;
    if (index == 0) return map.GetPlot(center);
    // Generate the axial offsets in city index order, including missing
    // positions on clipped rings. Interpolate between adjacent corners.
    Id radius = 1;
    while (static_cast<std::uint32_t>(index) >= ComputePlotsFromRadius(radius)) ++radius;
    const Id offset = index - static_cast<Id>(ComputePlotsFromRadius(radius - 1));
    const Id side = offset / radius;
    const Id step = offset % radius;
    constexpr PlotCoord corners[]{{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    const auto a = corners[side], b = corners[(side + 1) % 6];
    return map.GetPlotFromDelta(center, (radius - step) * a.x + step * b.x,
        (radius - step) * a.y + step * b.y);
}

// Linux XP2 RVA 0x28c9230
const Map::Plot* CityHexspace::GetPlotFromCityIndex(const Map& map, const Record& city, Id index) {
    return GetPlotFromCenterLocation(map, city.identity.location, index);
}

// Linux XP2 RVA 0x28c90d0
Id CityHexspace::GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
    bool wrap_x, bool wrap_y) {
    const Id dx = Map::WrapCoordDifference(target.x - center.x, width, wrap_x);
    const Id dr = Map::WrapCoordDifference(target.y - center.y, height, wrap_y);
    const Id dq = Map::WrapCoordDifference(dx + (center.y >> 1) - ((center.y + dr) >> 1), width, wrap_x);
    const Id radius = Hexspace::Distance(dq, dr);
    if (radius > 4) return -1;
    if (radius == 0) return 0;
    // Invert the six sides of the native radius-four index table.
    const Id first = static_cast<Id>(ComputePlotsFromRadius(radius - 1));
    if (dq >= 0 && dr > 0) return first + dq;
    if (dq == radius) return first + radius - dr;
    if (dr < 0) return first + 3 * radius - dq;
    if (dq == -radius) return first + 4 * radius + dr;
    return first + 6 * radius + dq;
}

// Linux XP2 RVA 0x28c9190
Id CityHexspace::GetCityIndexFromPlot(const Map& map, const Record& city, const Map::Plot& plot) {
    return GetCityIndexFromPlot(city.identity.location, plot.location, map.GetGridWidth(),
        map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

const Map& World::Geometry() const {
    if (!grants.game.map) throw std::logic_error("founding requires a map");
    return *grants.game.map;
}

void World::Signal(Step step, Record* city, StartingUnit* unit, Id plot) {
    if (dispatch) dispatch(step, city, unit, plot);
}

WorkerInputs World::Workers(Record& city) const {
    auto inputs = workers(city);
    inputs.city = city.key;
    return inputs;
}

const Feature* World::Removable(const Plot& plot) const {
    const auto it = features.find(plot.feature);
    if (plot.feature == -1 || it == features.end() || !it->second.removable) return nullptr;
    return &it->second;
}

const Era* World::StartingEra() const {
    const auto& config = grants.game.config;
    const auto it = std::ranges::find(config.eras, config.start_era, &initialization::Era::type);
    if (it == config.eras.end()) return nullptr;
    const auto row = eras.find(static_cast<Id>(it - config.eras.begin()));
    return row == eras.end() ? nullptr : &row->second;
}

// Linux XP2 RVA 0x2b2bcd0
Id World::GetStartingCapitalPopulation() const {
    const auto* era = StartingEra();
    return era ? era->capital_population : 1;
}

// Linux XP2 RVA 0x2b2bd10
Id World::GetStartingOtherPopulation() const {
    const auto* era = StartingEra();
    return era ? era->other_population : 1;
}

// Linux XP2 RVA 0x2b2bd50
Id World::GetStartingCapitalHousing() const {
    const auto* era = StartingEra();
    return era ? era->capital_housing : 1;
}

// Linux XP2 RVA 0x2b2bd90
Id World::GetStartingOtherHousing() const {
    const auto* era = StartingEra();
    return era ? era->other_housing : 1;
}

// Linux XP2 RVA 0x2b2bdd0
Id World::GetStartingCapitalAmenities() const {
    const auto* era = StartingEra();
    return era ? era->capital_amenities : 0;
}

// Linux XP2 RVA 0x2b2be00
Id World::GetStartingOtherAmenities() const {
    const auto* era = StartingEra();
    return era ? era->other_amenities : 0;
}

// Linux XP2 RVA 0x2b2be30
Id World::GetNumTiles() const {
    const auto* era = StartingEra();
    return era ? era->tiles : 0;
}

// Linux XP2 RVA 0x28bdec0
void Record::ChangeHousingFromStartingEraModifier(Id delta) {
    auto& amount = growth.housing.starting_era;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x28bded0
void Record::ChangeAmenitiesFromStartingEra(Id delta) {
    auto& amount = growth.amenities.starting_era;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2d9e7a0
bool Player::IsSettlingDisabled() const {
    return settling_disabled;
}

// Linux XP2 RVA 0x2a59a90
const Record* World::GetOriginalCapitalCity(Id owner) const {
    for (Id id : grants.game.lists.ever_alive) {
        const auto player = players.find(id);
        if (player == players.end()) continue;
        for (const auto& [key, city] : player->second.cities) {
            if (city.original_capital && city.identity.original_owner == owner) return &city;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bf1580
bool World::CanSetOriginalCapital(Id owner) const {
    return owner != -1 && !GetOriginalCapitalCity(owner);
}

// Every same-landmass plot in range counts. A different landmass excludes
// the outermost ring only. The distance query takes the neighbor first.
const Map::Plot* World::Near(const Map::Plot& center, Id dq, Id dr) const {
    const auto& map = Geometry();
    const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, minimum_range);
    if (p && plots.at(p->index).landmass != plots.at(center.index).landmass &&
        map.GetPlotDistance(p->index, center.index) >= minimum_range) return nullptr;
    return p;
}

// Linux XP2 RVA 0x2bd57d0
std::optional<WorkerCityID> World::FindCityWithinMinimumDistanceToCity(
    const Map::Plot& center) const {
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            const auto* p = Near(center, dq, dr);
            if (p && plots.at(p->index).city) return plots.at(p->index).purchased;
        }
    }
    return {};
}

// Linux XP2 RVA 0x2bd5680
void World::EnumerateCityMinimumDistancePlots(const Record* city, const Map::Visitor& visit) const {
    if (!city) return;
    const auto* center = Geometry().GetPlot(city->identity.location);
    if (!center) return;
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            if (const auto* p = Near(*center, dq, dr)) visit(p);
        }
    }
}

// Linux XP2 RVA 0x28bda20
bool World::IsValidFoundLocation(Id owner, Id x, Id y) const {
    const auto* map = grants.game.map;
    const auto* center = map ? map->GetPlot(x, y) : nullptr;
    if (!center) return false;
    const auto& tile = plots.at(center->index);
    if (tile.impassable || (tile.feature != -1 && !features.at(tile.feature).settlement) ||
        tile.district != -1 || (tile.owner != -1 && tile.owner != owner) || tile.water) return false;
    if (FindCityWithinMinimumDistanceToCity(*center)) return false;
    // XP2 repeats the scan, rejecting city plots even with no valid owning ID.
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            const auto* p = Near(*center, dq, dr);
            if (p && plots.at(p->index).city) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21269c0
bool World::IsValidFoundLocation(Id owner, PlotCoord location) const {
    return IsValidFoundLocation(owner, location.x, location.y);
}

// Linux XP2 RVA 0x28bd7a0
bool World::IsValidLocation(const Record& city, Id x, Id y) const {
    return !city.identity.location.IsValid() && IsValidFoundLocation(city.key.owner, x, y);
}

// Linux XP2 RVA 0x287fff0
Id World::GetNumStartingPlots(const Record* city) const {
    if (!city || city->key.owner == -1) return 0;
    const auto& slot = grants.game.config.slots.at(city->key.owner);
    const auto row = starting_tiles.find(slot.level);
    Id total = row == starting_tiles.end() ? 0 : row->second;
    total = add(total, players.at(city->key.owner).modified_tiles);
    return slot.IsMajor() ? add(total, GetNumTiles()) : total;
}

// Linux XP2 RVA 0x2bc8390
void Plot::SetDomainValid(Id mask, bool enabled) {
    valid_domains = static_cast<std::int16_t>(enabled ? valid_domains | mask : valid_domains & ~mask);
}

// Linux XP2 RVA 0x2bc9710
bool World::IsCoastalLand(const Map::Plot& p, Id minimum) const {
    if (plots.at(p.index).water) return false;
    if (minimum == -1) minimum = 10; // OCEAN_MIN_WATER_SIZE
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* neighbor = Geometry().GetAdjacentPlot(p.location, direction);
        if (!neighbor) continue;
        const auto& tile = plots.at(neighbor->index);
        if (!tile.water || tile.impassable) continue;
        if (minimum <= 0) return true;
        const auto it = landmass_sizes.find(tile.landmass);
        if (it != landmass_sizes.end() && it->second >= minimum) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a41b40
bool World::IsValidForDomain(const Map::Plot& p, Id domain) const {
    const auto& tile = plots.at(p.index);
    switch (domain) {
    case 0: return tile.water || (tile.city && IsCoastalLand(p, 1));
    case 1: case 4: return true;
    case 2: return !tile.water;
    default: return false;
    }
}

// Linux XP2 RVA 0x2a41a80
void World::SetValidDomains(const Map::Plot& p) {
    auto& tile = plots.at(p.index);
    tile.valid_domains = 0;
    for (Id domain : {0, 2, 4, 1}) {
        if (IsValidForDomain(p, domain)) tile.SetDomainValid(movement::Plot::GetDomainMask(domain), true);
    }
}

// Partial. The grant roster resolves valid players. The visibility manager
// and event listeners receive calls in order. Sparse allocation is omitted.
// Linux XP2 RVA 0x2bc8db0
void World::SetOwner(const Map::Plot& p, Id player, Hash city) {
    if (!grants.players.contains(player)) player = -1;
    auto& tile = plots.at(p.index);
    const auto old = tile.purchased;
    const Id before = tile.owner;
    if (before == player && (player == -1 || (old && old->id == city))) return;
    const auto sight = [&](Id owner, Id delta) {
        if (owner == -1) return;
        const auto change = [&](Id plot) {
            if (auto* manager = grants.game.visibility) manager->ChangeVisibilityCount(owner, plot, delta, -1, true);
            else if (visibility) visibility(owner, plot, delta);
        };
        change(p.index);
        for (Id direction = 0; direction < 6; ++direction) {
            if (const auto* neighbor = Geometry().GetAdjacentPlot(p.location, direction))
                change(neighbor->index);
        }
    };
    if (before != player) sight(before, -1);
    tile.owner = player;
    if (grants.entry) {
        auto& live = grants.entry->build.yields.plots.at(p.index);
        live.owner = static_cast<std::int8_t>(player);
        live.city_id = player == -1 ? initialization::none : city;
    }
    if (player == -1) {
        tile.purchased.reset();
        tile.working.reset();
        tile.district = -1;
        tile.city = false;
        tile.valid_domains = 0;
        tile.yield_effect = 0;
    } else {
        tile.purchased = WorkerCityID{player, city};
        if (tile.working) tile.working->owner = player;
    }
    if (owner_report) owner_report(p.location, before);
    if (owner_signal) owner_signal(p.location, tile.purchased, old);
    if (before != player) sight(player, 1);
}

// Partial. The collection records the owner and plot. Object construction,
// modifier requirements and effect subscribers are supplied separately.
// Linux XP2 RVA 0x23f1840
Hash World::AddPlotYields(const Map::Plot& p, const Record& city, Id improvement) {
    const PlotYieldEffect effect{++yield_serial, p.index, city.key, improvement};
    yield_effects.push_back(effect);
    if (yield_added) yield_added(effect);
    return effect.id;
}

// Linux XP2 RVA 0x23f1970
void World::RemovePlotYields(Hash id) {
    const auto it = std::ranges::lower_bound(yield_effects, id, {}, &PlotYieldEffect::id);
    if (it == yield_effects.end() || it->id != id) return;
    const auto effect = *it;
    yield_effects.erase(it);
    if (yield_destroyed) yield_destroyed(effect);
}

// Linux XP2 RVA 0x2a41e70
void World::SetPurchasedByCity(PlotCoord location, Id owner, Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    SetOwner(*p, owner, city);
    if (!grants.players.contains(owner) || !players.contains(owner)) return;
    const auto& cities = players.at(owner).cities;
    const auto it = cities.find(city);
    if (it == cities.end()) return;
    const auto effect = AddPlotYields(*p, it->second, -1);
    auto& tile = plots.at(p->index);
    if (tile.yield_effect) RemovePlotYields(tile.yield_effect);
    tile.yield_effect = effect;
    SetValidDomains(*p);
}

// Linux XP2 RVA 0x2a41ca0
void World::SetWorkingCity(PlotCoord location, Id owner, Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (p) plots.at(p->index).SetWorkingCity(owner, city);
}

// Linux XP2 RVA 0x2a42630
void Plot::SetWorkingCity(Id, Hash city) {
    // Only the city ID is stored. The player comes from the owning city.
    if (city == initialization::none) working.reset();
    else working = WorkerCityID{owner, city};
}

// Partial. Expulsion and plot subscribers remain external.
// Linux XP2 RVA 0x28805e0
void World::AnnexPlot(Record& city, PlotCoord location) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    auto& tile = plots.at(p->index);
    const auto prior = tile.purchased;
    SetPurchasedByCity(location, city.key.owner, city.key.id);
    SetWorkingCity(location, city.key.owner, city.key.id);
    if (tile.improvement != -1 && tile.improvement_owner != tile.owner) {
        if (capturable_improvements.contains(tile.improvement)) {
            if (grants.entry) grants.entry->build.SetImprovementOwner(*p, tile.owner);
            else tile.improvement_owner = tile.owner;
        } else if (grants.entry) {
            grants.entry->build.SetImprovementType(p, -1, -1, -1, false);
        } else {
            tile.improvement = tile.improvement_owner = -1;
        }
    }
    if (grants.layer_zero_counts.contains(p->index) && grants.layer_zero_counts.at(p->index)) {
        Signal(Step::expel, &city, nullptr, p->index);
    }
    if (grants.entry) grants.entry->UnitActivateImprovement(nullptr, p);
    else Signal(Step::activate_improvement, &city, nullptr, p->index);
    city.turn.culture.next_plot = -1;
    city.turn.culture.plots_acquired = add(city.turn.culture.plots_acquired, 1);
    city.citizens.ReallocateCitizens(city.city, Workers(city));
    Signal(Step::annexed, &city, nullptr, p->index);
    if (!prior || !players.contains(prior->owner)) return;
    auto& previous = players.at(prior->owner).cities;
    if (auto it = previous.find(prior->id); it != previous.end()) {
        auto& old = it->second;
        old.turn.culture.plots_acquired = add(old.turn.culture.plots_acquired, -1);
        old.citizens.ReallocateCitizens(old.city, Workers(old));
    }
}

// Linux XP2 RVA 0x28826f0
void World::AcquireRingPlot(Record& city, const Map::Plot& p, Id& remaining) {
    const auto& tile = plots.at(p.index);
    if (tile.owner == -1 || (tile.owner == city.key.owner && tile.district == -1)) {
        AnnexPlot(city, p.location);
        remaining = add(remaining, -1);
    }
}

// Linux XP2 RVA 0x28800d0
void World::AcquirePlots(Record& city, Id count, bool include_ring) {
    const auto& map = Geometry();
    const auto location = city.identity.location;
    if (include_ring) {
        // No early exit, even with a zero starting count.
        map.IterateRing(location.x, location.y, 1, [&](const Map::Plot* p) {
            AcquireRingPlot(city, *p, count);
        });
    }
    BorderExpansion border{map, grants.game.gameplay};
    border.buyable_plots = [&] { return buyable(city); };
    for (Id i = 0; i < count; ++i) {
        if (const auto* p = city.turn.culture.GetNextBuyablePlot(border)) AnnexPlot(city, p->location);
    }
}

// Linux XP2 RVA 0x28801d0
void World::OnPlayerGaveInfluenceToken(Record* city, Id, Id count) {
    if (count <= 0 || !city) return;
    const auto& owner = players.at(city->key.owner);
    if (!owner.annex_with_tokens) return;
    const Id extra = static_cast<Id>(std::int64_t{owner.most_tokens} -
        city->turn.culture.plots_acquired + GetNumStartingPlots(city));
    if (extra > 0) AcquirePlots(*city, extra, false);
}

// Linux XP2 RVA 0x287ff20
void World::DoFoundCity(Record& city) {
    AcquirePlots(city, std::max(0, GetNumStartingPlots(&city)), true);
    const auto& tokens = players.at(city.key.owner).tokens;
    for (Id major : grants.game.lists.majors) {
        if (auto it = tokens.find(major); it != tokens.end() && it->second > 0) {
            OnPlayerGaveInfluenceToken(&city, major, it->second);
        }
    }
}

// Partial. Fresh stores only, with yield modifiers, AI and other resets omitted.
// Linux XP2 RVA 0x2894390
void World::Initialize(Record& city, const Parameters& params) {
    city.identity.location = city.view.location = initialization::invalid;
    city.city.population = 0;
    city.transfer = params.transfer;
    city.founded = params.founded < 0 ? grants.game.GetCurrentGameTurn() : params.founded;
    city.buildings.entries.resize(capital_buildings.size());
    city.queue.buildings_q8.resize(capital_buildings.size());
    city.queue.construction_plots.resize(capital_buildings.size(), -1);
    city.queue.units_q8.resize(grants.types.size());
    city.queue.unit_modifiers.resize(grants.types.size());
    city.faith.Initialize(city.view);
    Signal(Step::initialized, &city);
}

// Partial. Fresh slots only. Failed placements leave the serial advanced.
// Linux XP2 RVA 0x2a58e10
Record* World::Create(Id owner, const Parameters& params) {
    auto& player = players[owner];
    auto& cities = player.cities;
    if (cities.size() >= 65536) return nullptr;
    const auto id = (++player.serial << 16) | static_cast<Hash>(cities.size());
    auto& city = cities.try_emplace(id, WorkerCityID{owner, id}, grants.State(owner).religion)
                     .first->second;
    player.peak = std::max(player.peak, static_cast<Hash>(cities.size()));
    grants.game.players.at(owner).city_order.push_back(static_cast<Id>(id));
    city.identity.original_owner = params.original_owner == -1 ? owner : params.original_owner;
    city.original_capital = params.original_capital;
    Initialize(city, params);
    return &city;
}

// Linux XP2 RVA 0x2894da0
void World::SetAsCapital(Record& city, bool value) {
    if (city.identity.capital == value) return;
    city.identity.capital = value;
    auto& capital = grants.game.players.at(city.key.owner).capital;
    if (value) capital = city.identity.location;
    else if (capital == city.identity.location) capital.reset();
    Signal(Step::capital_changed, &city);
}

// Partial. The free, complete palace path uses existing ordinary building
// placement. It assumes no conflicting or queued orders in a fresh capital.
// Linux XP2 RVA 0x2a59150
void World::AddPalace(Record& city) {
    BuildingWork work;
    work.center = Geometry().GetPlotIndex(city.identity.location);
    BuildingCompletion completion{city.buildings, game_era, stats};
    completion.work = &work;
    for (Id i = 0; i < static_cast<Id>(capital_buildings.size()); ++i) {
        if (capital_buildings[i] && city.queue.PreCreateBuilding(i, work.center, {}, completion)) {
            city.queue.PostCreateBuilding(i, work.center, completion);
        }
    }
}

// Linux XP2 RVA 0x2a5c7a0
bool World::Set(Record& city, PlotCoord location, bool transfer) {
    return Set(city, location.x, location.y, transfer);
}

// Partial. Ordinary center placement. XP2's reporting-only minimum-distance
// visitor, visibility messages and district builder internals are omitted.
// Linux XP2 RVA 0x28bd1c0
bool World::Set(Record& city, Id x, Id y, bool transfer) {
    if (!IsValidLocation(city, x, y)) return false;
    const bool loading = unserializing;
    city.identity.location = city.view.location = {x, y};
    const auto center = Geometry().GetPlot(x, y)->index;
    auto& tile = plots.at(center);
    SetPurchasedByCity(city.identity.location, city.key.owner, city.key.id);
    SetWorkingCity(city.identity.location, city.key.owner, city.key.id);
    if (Removable(tile)) {
        tile.feature = -1;
        Signal(Step::feature_removed, &city, nullptr, center);
    }
    Signal(Step::appeal, &city, nullptr, center);
    auto& player = players.at(city.key.owner);
    Id population = GetStartingOtherPopulation();
    if (player.cities.size() == 1) {
        population = GetStartingCapitalPopulation();
        city.ChangeHousingFromStartingEraModifier(GetStartingCapitalHousing());
        city.ChangeAmenitiesFromStartingEra(GetStartingCapitalAmenities());
    } else {
        city.ChangeHousingFromStartingEraModifier(GetStartingOtherHousing());
        city.ChangeAmenitiesFromStartingEra(GetStartingOtherAmenities());
    }
    city.identity.continent = tile.continent;
    if (tile.continent != -1 && player.home_continent != -1 &&
        tile.continent != player.home_continent) {
        population = add(population, player.extra_off_continent);
    }
    if (center_district != -1) {
        tile.district = center_district;
        tile.city = city.center_complete = true;
        Signal(Step::district_complete, &city, nullptr, center);
        SetValidDomains(*Geometry().GetPlot(center));
        Signal(Step::valid_domains, &city, nullptr, center);
    }
    if (!city.center_complete) return false;

    PopulationEffects effects{city.citizens, Workers(city)};
    city.citizens.plots.resize(effects.workers.plots.size());
    effects.religion = [&](City&, Id delta) { city.faith.DoPopulationChange(delta, religions); };
    effects.signal = [&](const City&, Id) { Signal(Step::population, &city); };
    city.city.ChangePopulation(population, &effects);
    if (!loading) {
        // Growth, Buildings, BuildQueue and TurnManager::DoFoundCity are
        // empty returns at 0x288a2a0, 0x2863e60, 0x284de90 and 0x28c8f40.
        DoFoundCity(city);
        city.citizens.DoFoundCity(city.city, Workers(city));
    }
    if (grants.entry) grants.entry->UnitActivateImprovement(nullptr, Geometry().GetPlot(center));
    else Signal(Step::activate_improvement, &city, nullptr, center);
    Signal(Step::district_costs, &city);
    if (grants.game.effects.AIActive()) Signal(Step::city_ai, &city);
    if (!loading && !transfer) Signal(Step::starting_buildings, &city, nullptr, center);
    city.citizens.AssignCitizens(city.city, Workers(city));
    Signal(Step::expel, &city, nullptr, center);
    return true;
}

// Partial. Naming and game signals are supplied. Failed placement drops the
// new record and restores its center, without replaying general city teardown.
// Linux XP2 RVA 0x2a58ef0
Record* World::Create(Id owner, const Parameters& params, PlotCoord location, bool transfer) {
    auto* city = Create(owner, params);
    if (!city) return nullptr;
    if (!params.name.empty()) {
        city->name = params.name;
        if (mark_name) mark_name(city->name);
    } else if (generate_name) {
        city->name = generate_name(owner, params.capital, location);
    }
    auto& player = players.at(owner);
    const auto* p = grants.game.map ? grants.game.map->GetPlot(location) : nullptr;
    const auto prior = p ? plots.at(p->index) : Plot{};
    // The local failed-placement path restores the previous center. Keep
    // its effect as well, since SetPurchasedByCity can replace that entry.
    std::optional<PlotYieldEffect> prior_effect;
    if (prior.yield_effect) {
        const auto it = std::ranges::lower_bound(yield_effects, prior.yield_effect, {}, &PlotYieldEffect::id);
        if (it != yield_effects.end() && it->id == prior.yield_effect) prior_effect = *it;
    }
    if (!Set(*city, location, transfer)) {
        const auto id = city->key.id;
        Signal(Step::failed_placement, city);
        if (p && city->identity.location.IsValid()) {
            auto& tile = plots.at(p->index);
            if (tile.yield_effect != prior.yield_effect) {
                RemovePlotYields(tile.yield_effect);
                if (prior_effect) {
                    const auto pos = std::ranges::lower_bound(yield_effects, prior.yield_effect,
                        {}, &PlotYieldEffect::id);
                    yield_effects.insert(pos, *prior_effect);
                }
            }
            tile = prior;
        }
        std::erase(grants.game.players.at(owner).city_order, static_cast<Id>(id));
        player.cities.erase(id);
        return nullptr;
    }
    Signal(Step::created, city);
    const Id continent = plots.at(p->index).continent;
    if (player.cities.size() == 1) player.home_continent = continent;
    if (std::ranges::find(player.continents, continent) == player.continents.end()) {
        player.continents.push_back(continent);
        if (!transfer) Signal(Step::new_continent, city);
    }
    if (params.capital && grants.game.config.slots.at(owner).level != initialization::free_cities) {
        SetAsCapital(*city, true);
        if (city->identity.capital) AddPalace(*city);
    }
    if (identities) city->identity.DoCityCreated(*identities);
    Signal(Step::identity_created, city);
    city->queue.CheckProduction();
    return city;
}

// Placement removes the unit's sight while its old location is still valid.
// The formation retains its location.
// Linux XP2 RVA 0x2c42bb0
void World::Remove(StartingUnit& unit) {
    const auto location = unit.operations.location;
    if (!location.IsValid() || !grants.game.map) return;
    const initialization::Occupant key{unit.owner, unit.id};
    const bool present = grants.occupants.IsUnitAt(key, location.x, location.y, 0);
    if (grants.occupants.RemoveUnit(key, location, -1) == -1) return;
    const auto index = Geometry().GetPlotIndex(location);
    if (present) --grants.layer_zero_counts[index];
    if (grants.unit_sight) grants.unit_sight->UpdateMap(unit, location, false);
    else Signal(Step::remove_sight, nullptr, &unit, index);
    unit.operations.SetLocation(initialization::invalid);
    if (!removal_report) return;
    removal_report(0xd8adfd71, key, location);
    const auto* previous = Geometry().GetPlot(location);
    if (!previous) return;
    const auto& tile = plots.at(previous->index);
    if (tile.city) removal_report(0x8ee31e6f, key, location);
    else if (tile.district != -1) removal_report(0x4ce3627a, key, location);
}

// Partial. Update the surviving members and dispatch the split signal.
// XP2 also sends reports for members of the former group.
// Linux XP2 RVA 0x293c5c0
void World::RemoveUnit(Id owner, movement::Id formation, movement::Id unit) {
    auto& player = grants.players.at(owner);
    auto& roster = player.movement;
    auto& members = roster.formations.at(formation).members;
    const auto it = std::ranges::find(members, unit);
    if (it == members.end()) return;
    if (roster.units.contains(unit)) roster.units.at(unit).formation.reset();
    members.erase(it);
    if (members.empty()) return;
    roster.UpdateAttributes(formation, grants.reports);
    if (player.units.contains(unit)) Signal(Step::formation_changed, nullptr, &player.units.at(unit));
}

// Linux XP2 RVA 0x2b04ee0
void World::DestroyFormation(Id owner, std::optional<movement::Id> formation) {
    if (!formation) return;
    auto& player = grants.players.at(owner);
    if (player.movement.formations.erase(*formation)) {
        player.formation_slots.released.push_back(static_cast<std::uint16_t>(*formation));
    }
    player.formation_locations.erase(*formation);
}

// The caller supplies the destruction boundary and promotion lookup.
// Linux XP2 RVA 0x2ba5310
void World::Destroy(StartingUnit* unit) {
    if (!unit) return;
    if (!unit->operations.IsDelayedDeath()) {
        unit->health.delayed_death = unit->operations.delayed_death = true;
        Signal(Step::delayed_death, nullptr, unit);
    }
    const auto id = unit->id;
    auto& player = grants.players.at(unit->owner);
    Remove(*unit);
    if (const auto group = player.movement.units.at(id).formation) {
        RemoveUnit(unit->owner, *group, id);
        if (player.movement.formations.at(*group).members.empty()) {
            DestroyFormation(unit->owner, group);
        }
    }
    if (grants.game.config.slots.at(unit->owner).IsHuman() && find_promotion) {
        if (auto* notice = find_promotion(unit->owner)) {
            unit_lifetime::RemovePromotableUnit(*notice, unit_lifetime::GetComponentID(*unit));
        }
    }
    player.movement.units.erase(id);
    player.units.erase(id);
    player.unit_slots.released.push_back(static_cast<std::uint16_t>(id));
}

// Split a grouped unit now, but retain its own formation until disposal.
// Linux XP2 RVA 0x2ba54b0
void World::DelayedDestroy(StartingUnit* unit) {
    if (!unit || unit->operations.IsDelayedDeath()) return;
    unit->health.delayed_death = unit->operations.delayed_death = true;
    Signal(Step::delayed_death, nullptr, unit);
    auto& roster = grants.players.at(unit->owner).movement;
    auto& moving = roster.units.at(unit->id);
    if (moving.formation) {
        const auto id = *moving.formation;
        auto& members = roster.formations.at(id).members;
        if (members.size() >= 2) {
            RemoveUnit(unit->owner, id, unit->id);
            grants.CreateFormation(*unit);
        }
    }
    Remove(*unit);
}

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity(World& world, std::map<Hash, Id>* results)
    : BaseHandler(GetOperationHash()), world(world), results(results) {}

// Linux XP2 RVA 0x2d9e790
Hash FoundCity::GetOperationHash() {
    return 0x5733ac6c;
}

// Linux XP2 RVA 0x2d9e1a0
bool FoundCity::CanStart(const skip_turn::Manager& manager, const skip_turn::Operation&,
                         std::optional<PlotCoord> location, bool visible_only) const {
    const auto owner = manager.context.owner;
    const auto player = world.players.find(owner);
    if (player != world.players.end() && player->second.IsSettlingDisabled()) return false;
    const auto& unit = world.grants.players.at(owner).units.at(manager.context.unit_id);
    if (static_cast<std::size_t>(unit.type) >= world.grants.types.size() ||
        !world.founders.contains(unit.type) || !manager.unit.CanMove() || !location) return false;
    const auto* p = world.grants.game.map ? world.grants.game.map->GetPlot(*location) : nullptr;
    if (!p || (!visible_only && !world.IsValidFoundLocation(unit.owner, p->location))) return false;
    const auto& tile = world.plots.at(p->index);
    if (world.Removable(tile) && results) (*results)[0x947248c1] = tile.feature;
    return true;
}

// Partial. Non-gameplay observer, visibility and consumption reports omitted.
// Linux XP2 RVA 0x2d9e2b0
void FoundCity::Start(skip_turn::Manager& manager, const skip_turn::Node&,
                      skip_turn::StartData& data) const {
    const auto owner = manager.context.owner;
    auto& player = world.grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit) {
        throw std::invalid_argument("Found City requires a manager bound to the live roster");
    }
    const auto* p = world.Geometry().GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Found City requires a placed unit");
    auto& tile = world.plots.at(p->index);
    if (world.Removable(tile)) {
        tile.feature = -1;
        world.Signal(Step::feature_removed, nullptr, &unit, p->index);
    }
    manager.Send({skip_turn::EventType::started, hash, 0});
    const auto majority = player.religion.GetReligionInMajorityOfCities(world.religions);
    Parameters params;
    params.original_owner = owner;
    params.capital = world.players[owner].cities.empty();
    params.original_capital = params.capital && world.CanSetOriginalCapital(owner);
    params.transfer = 0x61723064;
    auto* city = world.Create(owner, params, unit.operations.location, false);
    if (majority != religion::none && world.religions.GetReligion(majority) &&
        world.auto_spread.contains(majority) && city) {
        const auto needed = city->faith.PressureNeededForMajority(majority);
        city->faith.AddReligiousPressure(majority, add(needed, needed), -1, world.religions);
    }
    world.DelayedDestroy(&unit);
    data.action = true;
}

} // namespace c6::found_city
