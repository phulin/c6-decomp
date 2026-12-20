#include "GameCore/City/Growth.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/City/Districts.hpp"

#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Id = std::int32_t;

bool valid(auto&& rows, Id id) {
    return static_cast<std::size_t>(id) < rows.size();
}

Id add(Id value, Id delta) {
    return static_cast<Id>(std::int64_t{value} + delta);
}

bool specialty(const GameCore::Player::Districts& player, Id district) {
    return valid(player.definitions, district) && player.definitions[district].requires_population;
}
} // namespace

} // namespace Simulation

namespace GameCore::City {
using Simulation::DistrictWork;
using Simulation::FoundCity::Hash;

// Linux XP2 RVA 0x1fe56c0
const std::vector<Hash>& Districts::GetList() const { return ids; }

// Linux XP2 RVA 0x285fa70
std::vector<Hash>::const_iterator Districts::Begin() const { return ids.begin(); }

// Linux XP2 RVA 0x285fa80
std::vector<Hash>::const_iterator Districts::End() const { return ids.end(); }

// Linux XP2 RVA 0x200dd00
std::vector<Hash>::const_iterator Districts::begin() const { return ids.begin(); }

// Linux XP2 RVA 0x200dd10
std::vector<Hash>::const_iterator Districts::end() const { return ids.end(); }

// Linux XP2 RVA 0x2884c20
void Districts::InitializeLists() const {
    // The native body only queries the definition count. It leaves the ID vector intact.
    if (production) (void)production->Roster().definitions.size();
}

// Linux XP2 RVA 0x2884d90
void Districts::Initialize(GameCore::City::Instance& city, GameCore::City::Placement& context) {
    parent = &city;
    world = &context;
    SetExtraDistricts(0);
    InitializeLists();
}

// Linux XP2 RVA 0x2886de0
const GameCore::City::Instance& Districts::GetCity() const { return *parent; }

// Linux XP2 RVA 0x2886e90
GameCore::City::Instance& Districts::EditCity() { return *parent; }

// Linux XP2 RVA 0x2884dd0
const GameCore::Player::Instance* Districts::GetPlayer() const {
    const auto& game = world->grants.game;
    return game.GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884c30
GameCore::Player::Instance* Districts::EditPlayer() {
    return world->grants.game.GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28852e0
const GameCore::Player::Districts& Districts::GetOwnerDistricts() const {
    if (auto* player = GetPlayer(); player && player->GetDistricts()) return *player->GetDistricts();
    // Isolated production contexts can bind the player roster without a full player instance.
    if (!production) throw std::logic_error("missing player district roster");
    return production->Roster();
}

// Linux XP2 RVA 0x2884ed0
GameCore::Player::Districts& Districts::EditOwnerDistricts() {
    if (auto* player = EditPlayer(); player && player->EditDistricts()) return *player->EditDistricts();
    if (!production) throw std::logic_error("missing player district roster");
    return production->Roster();
}

namespace {
// The player container compares only the occupied slot, even for stale generations.
DistrictWork* lookup(const GameCore::Player::Districts& owner, Hash id) {
    if (id == UINT32_MAX) return nullptr;
    const auto slot = static_cast<std::uint16_t>(id);
    const auto it = owner.GetList().lower_bound(slot);
    return it != owner.End() && static_cast<std::uint16_t>(it->first) == slot ? it->second : nullptr;
}
} // namespace

// Linux XP2 RVA 0x2884cf0
void Districts::DestroyAll() {
    if (!parent || ids.empty()) return;
    if (!world || &parent->districts != this) {
        ids.clear();
        return;
    }
    if (production && production->sites) {
        auto& owner = EditOwnerDistricts();
        while (!ids.empty()) {
            if (auto* district = lookup(owner, ids.back()))
                production->sites->world.terrain.DestroyDistrict(*parent, district);
            else ids.pop_back();
        }
        production->districts.clear();
    } else if (production && world && world->transfers) {
        world->transfers->DestroyAll(*parent);
    } else {
        ids.clear();
    }
}

// Linux XP2 RVA 0x28852c0
const DistrictWork* Districts::Find(Hash id) const { return lookup(GetOwnerDistricts(), id); }

// Linux XP2 RVA 0x28863c0
const DistrictWork* Districts::GetDistrictByID(Hash id) const { return lookup(GetOwnerDistricts(), id); }

// Linux XP2 RVA 0x28863e0
DistrictWork* Districts::EditDistrictByID(Hash id) { return lookup(EditOwnerDistricts(), id); }

// Linux XP2 RVA 0x2886400
const DistrictWork* Districts::GetDistrictByIndex(Hash index) const {
    if (sites) return sites->city.districts.GetDistrictByIndex(index);
    if (roster) return index < districts.size() ? districts[index] : nullptr;
    return index < ids.size() ? lookup(GetOwnerDistricts(), ids[index]) : nullptr;
}

// Linux XP2 RVA 0x2886450
DistrictWork* Districts::EditDistrictByIndex(Hash index) {
    if (sites) return sites->city.districts.EditDistrictByIndex(index);
    if (roster) return index < districts.size() ? districts[index] : nullptr;
    return index < ids.size() ? lookup(EditOwnerDistricts(), ids[index]) : nullptr;
}

// Linux XP2 RVA 0x2885230
DistrictWork* Districts::EditDistrict(Id type) {
    auto& owner = EditOwnerDistricts();
    const auto index = owner.GetDistrictIndex(type);
    if (index == -1) return nullptr;
    for (Hash id : ids) {
        auto* district = lookup(owner, id);
        if (district && district->GetType() == index) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28850e0
void Districts::RemoveDistrict(Id type) { RemoveDistrict(EditDistrict(type)); }

// Linux XP2 RVA 0x2885100
void Districts::RemoveDistrict(DistrictWork* district) {
    if (!district) return;
    auto& city = EditCity();
    auto* transfers = world->transfers;
    Simulation::CityTransfer::CityRules local;
    auto& rules = transfers ? transfers->city_rules.at(city.GetOwner()) : local;
    if (!district->IsComplete()) return rules.OnDistrictRemoved(city, district);
    std::vector<Id> buildings;
    city.buildings.GetBuildingsAtLocation(district->plot, buildings);
    for (Id type : buildings) {
        city.buildings.RemoveBuilding(type, [&](Id building) {
            const auto* binding = city.queue.effects.buildings;
            if (transfers && (!binding || !binding->great_works))
                transfers->GreatWorks(city).RemoveGreatWorkSlots(building);
        }, &city.queue);
    }
    rules.OnDistrictRemoved(city, district);
    if (!production || !production->sites) throw std::logic_error("missing placement for district destruction");
    production->sites->world.terrain.DestroyDistrict(city, district);
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae1a10
void Districts::AwardDistrictCreateYield(Simulation::Id district, Simulation::Id improvement,
    const GameCore::Map::IInstance::Plot& plot, const GameCore::Map::Improvement::Yields& rules) const {
    for (const auto& row : CreationYields()) {
        if (row.m_eDistrict != DistrictTypes{district} ||
            (row.m_bMustReplaceImprovement && row.m_eImprovement != ImprovementTypes{improvement})) continue;
        const auto scale = row.m_bYieldBasedOnAppeal ? rules.GetAppeal(plot) : 1;
        if (scale <= 0) continue;
        const auto amount = static_cast<Simulation::Id>(std::int64_t{scale} * row.m_iAmount);
        if (amount <= 0) continue;
        if (!grant_yield) throw std::invalid_argument("missing district creation yield sink");
        grant_yield(int(row.m_eYield), static_cast<Simulation::Id>(std::int64_t{amount} * 256));
    }
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x285c160
void BuildQueue::SetModifierValidFeatureDistricts(Simulation::Id district, Simulation::Id feature) {
    valid_district_features.emplace_back(district, feature);
}

// Linux XP2 RVA 0x285c180
std::vector<BuildQueue::FeatureOverride> BuildQueue::GetModifierValidFeatureDistricts() const {
    return valid_district_features;
}

// Linux XP2 RVA 0x285c1a0
void BuildQueue::RemoveModifierValidFeatureDistricts(Simulation::Id district, Simulation::Id feature) {
    std::erase(valid_district_features, FeatureOverride{district, feature});
}

// Linux XP2 RVA 0x2857780
bool BuildQueue::GetValidFeatureForDistrict(Simulation::Id district, Simulation::Id feature) const {
    return std::ranges::find(valid_district_features, FeatureOverride{district, feature}) !=
        valid_district_features.end();
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x24244f0
void Districts::AddDistrictCannotBeBuiltAdjacentToCity(Simulation::Id district) {
    auto& count = no_adjacent_city.at(district);
    count = Simulation::add(count, 1);
}

// Linux XP2 RVA 0x2424510
void Districts::RemoveDistrictCannotBeBuiltAdjacentToCity(Simulation::Id district) {
    auto& count = no_adjacent_city.at(district);
    count = Simulation::add(count, -1);
}

// Linux XP2 RVA 0x2ae2100
bool Districts::GetDistrictCannotBeBuiltAdjacentToCity(Simulation::Id district) const {
    return Simulation::valid(no_adjacent_city, district) && no_adjacent_city[district] > 0;
}

// Linux XP2 RVA 0x2424410
void Districts::AddFeatureRequiredForSpecialtyDistricts(Simulation::Id feature) {
    auto& count = required_features.at(feature);
    count = Simulation::add(count, 1);
}

// Linux XP2 RVA 0x2424430
void Districts::RemoveFeatureRequiredForSpecialtyDistricts(Simulation::Id feature) {
    auto& count = required_features.at(feature);
    count = Simulation::add(count, -1);
}

// Linux XP2 RVA 0x2ae2130
bool Districts::HasAnyRequiredFeatures() const {
    return std::ranges::any_of(required_features, [](Simulation::Id count) { return count > 0; });
}

// Linux XP2 RVA 0x2ae21a0
bool Districts::HasThisRequiredFeatureForSpecialtyDistrict(Simulation::Id feature, Simulation::Id district) const {
    return Simulation::valid(required_features, feature) && Simulation::specialty(*this, district) && required_features[feature] > 0;
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x1fe24b0
bool DistrictWork::IsComplete() const noexcept {
    return state.complete;
}

// Linux XP2 RVA 0x291eb70
bool DistrictWork::IsSpecialty(const GameCore::Player::Districts& player) const {
    return specialty(player, GetType());
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x24200d0
void Districts::ChangeExtraDistricts(Simulation::Id delta) {
    SetExtraDistricts(Simulation::add(GetExtraDistricts(), delta));
}

// Linux XP2 RVA 0x285fd20
Simulation::Id Districts::GetExtraDistricts() const {
    return production ? production->extra_districts : extra_districts;
}

// Linux XP2 RVA 0x2885620
Simulation::Id Districts::GetNumAllowedDistricts(const Simulation::City& city, Simulation::Id population_per) const {
    if (population_per <= 0) return 1;
    return Simulation::add(Simulation::add(city.GetPopulation(), population_per - 1) / population_per, GetExtraDistricts());
}

// Linux XP2 RVA 0x28854e0
Simulation::Id Districts::GetNumDistricts(bool exclude_internal, bool complete, bool requires_population,
                                        bool specialty_only, bool intact) const {
    Simulation::Id count = 0;
    for (const auto* district : districts) {
        if (!district) continue;
        if (exclude_internal && Roster().definitions[district->GetType()].internal) continue;
        if (complete && !district->IsComplete()) continue;
        if (requires_population && !Roster().definitions[district->GetType()].requires_population) continue;
        if (specialty_only && !district->IsSpecialty(Roster())) continue;
        if (intact && district->IsPillaged()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2885670
Simulation::Id Districts::GetNumDistrictsOfType(Simulation::Id type, bool complete, bool replacements) const {
    const auto index = Roster().GetDistrictIndex(type);
    if (index == -1) return 0;
    Simulation::Id count = 0;
    for (const auto* district : districts) {
        if (!district || (complete && !district->state.complete)) continue;
        if (district->GetType() == index ||
            (replacements && Yields().defs.AreSameOrReplacement(district->GetType(), index))) ++count;
    }
    return count;
}

} // namespace GameCore::City

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de56e0
Simulation::MapTurn::Id RiverDataModel::GetRiverForFloodplain(Simulation::MapTurn::Id plot) const {
    const auto* river = GetRiverInstanceForFloodplain(plot);
    return river ? river->GetType() : -1;
}

// Linux XP2 RVA 0x2de5c40
bool RiverDataModel::CanBeFlooded(Simulation::MapTurn::Id plot) const {
    return GetRiverForFloodplain(plot) != -1;
}

// Linux XP2 RVA 0x2de5bb0
Simulation::MapTurn::Id RiverDataModel::GetRiverEdgesAtPlot(Simulation::MapTurn::Id plot) const {
    const auto* river = GetRiverInstanceForFloodplain(plot);
    if (!river) return 0;
    return static_cast<Simulation::MapTurn::Id>(std::ranges::count_if(river->edges, [plot](Simulation::PlotCoord edge) {
        return edge.x == plot || edge.y == plot;
    }));
}

// Linux XP2 RVA 0x2de5c70
bool RiverDataModel::HasDistrictOnFloodplain(const GameCore::Map::Improvement::Yields& rules, Simulation::MapTurn::Id district, Simulation::MapTurn::Id river,
                                              bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const {
    const auto* row = GetRiver(river);
    if (!row) return false;
    if (!row->IsFloodable()) return true;
    for (auto index : row->floodplains) {
        const auto& plot = rules.plots.at(index);
        if (plot.GetDistrictType() != district || (player != -1 && plot.owner != player)) continue;
        if (!plot.district || (operational && (!plot.IsDistrictComplete() || plot.IsDistrictPillaged()))) continue;
        owner = plot.district->owner.value_or(plot.owner);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x285fe70
Simulation::MapTurn::Id Manager::GetRiverForFloodplain(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverForFloodplain(plot);
}

// Linux XP2 RVA 0x2a3e2c0
Simulation::MapTurn::Id Manager::GetRiverEdgesAtPlot(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverEdgesAtPlot(plot);
}

// Linux XP2 RVA 0x2a3e2e0
bool Manager::HasDistrictOnFloodplain(Simulation::MapTurn::Id district, Simulation::MapTurn::Id river, bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const {
    return GetRiverModel().HasDistrictOnFloodplain(Rules(), district, river, operational, player, owner);
}

} // namespace GameCore::Map::River

namespace Simulation {

namespace DistrictConstruction {
namespace {

CityRecord* find_city(const World& world, Id player, Hash id) {
    auto& players = world.terrain.builder.game.players;
    const auto owner = players.find(player);
    if (owner == players.end()) return nullptr;
    if (id == UINT32_MAX) return nullptr;
    // Native recycled lookup uses the low 16 bits, while subsequent identity checks use the full ID.
    for (auto&& [actual, city] : owner->second.cities) {
        if (static_cast<std::uint16_t>(actual) == static_cast<std::uint16_t>(id)) return &city;
    }
    return nullptr;
}

CityRecord* find_city(const World& world, const DistrictWork& district) {
    const Id owner = district.GetOwner(world.terrain.builder.yields);
    return owner == -1 ? nullptr : find_city(world, owner, district.GetCityID());
}

bool shallow(const World& world, const PlotYield::Plot& plot) {
    return plot.IsWater(world.terrain.builder.yields.defs) && world.terrain.shallow_terrains.contains(plot.terrain);
}

bool contains(std::span<const Id> values, Id value) {
    return std::ranges::find(values, value) != values.end();
}

bool aqueduct(const World& world, const Plot& p, Id player) {
    auto& builder = world.terrain.builder;
    const auto& rules = builder.yields;
    const auto id = rules.plots.at(p.index).city_id;
    if (id == UINT32_MAX) return false;
    const auto* city = find_city(world, player, id);
    if (!city) return false;
    const auto* center = rules.map.GetPlot(city->identity.location);
    if (!center || !rules.plots.at(center->index).IsCity(rules.defs)) return false;
    bool adjacent = false;
    for (Id d = 0; d < 6; ++d) {
        if (rules.map.GetAdjacentPlot(p.location, d) == center) {
            adjacent = true;
            break;
        }
    }
    if (!adjacent) return false;
    // XP2 tests crossings from the proposed site, excluding the edge to its city.
    const auto* map = builder.game.grants.game.map_instance;
    const auto* terrain = map ? &map->GetTerrainBuilder() : builder.game.terrain_builder;
    const Terrain::Edges* edges = nullptr;
    if (terrain && &terrain->world.build == &builder) {
        const auto it = terrain->edges.find(p.index);
        if (it != terrain->edges.end()) edges = &it->second;
    }
    const auto& features = rules.defs.features;
    const auto oasis = std::ranges::find(features, 0x621f53a3u, &GameCore::Definition::Feature::hash);
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p.location, d);
        if (!q || q == center) continue;
        if (world.terrain.IsLake(*q) || builder.tiles.at(q->index).mountain ||
            (oasis != features.end() && rules.plots.at(q->index).feature == oasis - features.begin()) ||
            (edges && edges->IsRiverCrossing(d))) return true;
    }
    return false;
}

} // namespace

bool World::flooded(Id plot) const {
    return terrain.climate ? terrain.climate->GetTerrain().IsFlooded(plot) : terrain.builder.tiles.at(plot).flooded;
}

// Linux XP2 RVA 0x2ae2530
Id World::GetNumDistrictsOfType(Id player, Id district, bool pillaged, bool incomplete) const {
    const auto matches = [&](const DistrictWork* entry) {
        return entry && entry->GetType() == district && (incomplete || entry->IsComplete()) &&
            (pillaged || !entry->IsPillaged());
    };
    const auto binding = players.find(player);
    if (binding != players.end() && binding->second->GetCount()) {
        Id count = 0;
        for (const auto& [id, entry] : binding->second->GetList())
            if (matches(entry)) ++count;
        return count;
    }
    // External synthetic records without assigned IDs have only the city projection.
    const auto& owners = terrain.builder.game.players;
    const auto owner = owners.find(player);
    if (owner == owners.end()) return 0;
    Id count = 0;
    for (const auto& [id, city] : owner->second.cities) {
        const auto* work = city.queue.effects.districts;
        if (!work) continue;
        for (const auto* current : work->districts)
            if (current && current->GetID() == UINT32_MAX && matches(current)) ++count;
    }
    return count;
}

// XP2 returns true for the prohibition, despite the name.
// Linux XP2 RVA 0x26ad7d0
bool World::CanBeBuiltAdjacentToCity(Id district, Id player) const {
    if (player == -1 || !valid(definitions, district)) return false;
    return definitions[district].no_adjacent_city ||
        (players.contains(player) && players.at(player)->GetDistrictCannotBeBuiltAdjacentToCity(district));
}

// Linux XP2 RVA 0x2bd64d0
Id World::GetCanalDistrict() const {
    if (!expansion_order.empty()) {
        for (auto index : expansion_order) {
            if (valid(definitions, index) && definitions[index].canal) return index;
        }
    } else {
        for (Id i = 0; valid(definitions, i); ++i) if (definitions[i].canal) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x2bd5bc0
bool World::CanHaveCanal(const Plot* p, const Plot* connection, bool allow_district) const {
    const auto canal = GetCanalDistrict();
    if (!p || canal == -1) return false;
    auto& builder = terrain.builder;
    const auto& rules = builder.yields;
    const auto& plot = rules.plots.at(p->index);
    if (plot.IsWater(rules.defs) || builder.tiles.at(p->index).mountain || hill_terrains.contains(plot.terrain))
        return false;
    const auto* city = find_city(*this, plot.owner, plot.city_id);
    if (!city || (!allow_district && plot.GetDistrictType() != -1)) return false;
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p->location, d);
        if (q && rules.plots.at(q->index).GetDistrictType() == canal) return false;
    }
    const bool feature_ok = plot.feature == -1 || terrain.CanCityRemoveFeature(p, *city, false) ||
        valid_district_placement.contains(plot.feature);
    if (rules.GetVisibleResource(plot.owner, plot.resource) != -1 &&
        !terrain.CanCityAutoHarvestResource(p, *city, false)) return false;
    if (!feature_ok) return false;

    bool previous = false;
    Id changes = 0;
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p->location, d);
        if (!q) continue;
        const auto& neighbor = rules.plots.at(q->index);
        if (neighbor.GetDistrictType() == canal && neighbor.IsDistrictComplete()) return false;
        const bool connected = neighbor.IsCity(rules.defs) || shallow(*this, neighbor) ||
            (connection && q->index == connection->index);
        // The native loop does not close the ring from direction five to zero.
        if (d && previous != connected) ++changes;
        previous = connected;
    }
    return changes == 3 || changes == 4;
}

// Linux XP2 RVA 0x2a3b780
bool World::CanHaveDistrict(const Plot* p, Id district, Id player, Permissions flags,
                            const CityRecord* city) const {
    if (!p || !valid(definitions, district)) return false;
    const auto& def = definitions[district];
    auto& builder = terrain.builder;
    const auto& rules = builder.yields;
    const auto& map = rules.map;
    const auto& plot = rules.plots.at(p->index);
    const auto& tile = builder.tiles.at(p->index);
    if (plot.IsCity(rules.defs) || tile.national_park || flooded(p->index)) return false;

    const auto* work = city ? city->queue.effects.districts : nullptr;
    const bool continuing = plot.GetDistrictType() == district && !plot.IsDistrictComplete();
    if (!continuing) {
        if (plot.GetDistrictType() != -1) {
            if (!work || plot.owner != city->key.owner || plot.city_id != city->key.id) return false;
            const auto* current = work->EditDistrictAt(p->location);
            return current && &current->state == plot.district && current->IsPillaged() &&
                current->GetType() == district;
        }
        // Any existing instance blocks a new site, even when the numeric cap exceeds one.
        if (def.max_per_player >= 0 && GetNumDistrictsOfType(player, district, true, true)) return false;
    }
    if (!flags.potential && (player == -1 || plot.owner != player)) return false;
    const bool unclaimed = flags.potential && plot.city_id == UINT32_MAX;
    if (city) {
        if (!unclaimed && plot.city_id != city->key.id) return false;
        if (map.GetPlotDistance(map.GetPlotIndex(city->identity.location), p->index) > 3) return false;
    }

    const auto* owner = player != -1 && players.contains(player) ? players.at(player) : nullptr;
    if (owner && !def.coast && owner->HasAnyRequiredFeatures() && def.requires_population) {
        if (!owner->HasThisRequiredFeatureForSpecialtyDistrict(plot.feature, district)) return false;
    } else if (!def.required_features.empty()) {
        if (plot.feature == -1 || !contains(def.required_features, plot.feature)) return false;
    } else if (!flags.valid_feature && plot.feature != -1 && !valid_district_placement.contains(plot.feature)) {
        const auto feature = builder.game.features.find(plot.feature);
        if (!flags.remove_feature || feature == builder.game.features.end() || !feature->second.removable)
            return false;
    }
    if (!continuing && rules.GetVisibleResource(player, plot.resource) != -1 &&
        (!flags.harvest || !builder.harvestable.contains(plot.resource))) return false;
    // XP2 IsCanyon is constant false.
    if (rules.IsWonderComplete(plot) || plot.impassable || tile.mountain) return false;
    if (def.coast ? !shallow(*this, plot) : plot.IsWater(rules.defs)) return false;
    const auto adjacent = [&](auto matches) {
        for (Id d = 0; d < 6; ++d) {
            const auto* q = map.GetAdjacentPlot(p->location, d);
            if (q && matches(rules.plots.at(q->index))) return true;
        }
        return false;
    };
    if (def.adjacent_land && !adjacent([&](const auto& q) { return !q.IsWater(rules.defs); })) return false;
    if (plot.improvement != -1 && !terrain.removable_improvements.contains(plot.improvement)) return false;
    if (terrain.fallout ? terrain.fallout->GetFalloutPreventsWork(p->index) : tile.fallout) return false;
    if (work) {
        if (def.one_per_city && !unclaimed && work->GetNumDistrictsOfType(district, false, true) > 0 &&
            !continuing) return false;
        for (auto other : def.exclusive) {
            if (other == -1) continue;
            if (owner && valid(owner->replacements, other)) other = int(owner->replacements[other]);
            else if (owner && valid(owner->build_districts, other)) other = owner->build_districts[other];
            if (work->GetDistrict(other)) return false;
        }
    }
    if (CanBeBuiltAdjacentToCity(district, player) &&
        adjacent([&](const auto& q) { return q.IsCity(rules.defs); })) return false;
    if (!def.valid_terrains.empty() && !contains(def.valid_terrains, plot.terrain)) return false;
    const auto* row = GameCore::Context::Globals::GetContext() && GameCore::Context::Globals::GetDefinitions()
        ? GameCore::Definitions::GetDistrictDefinitions().At(district) : nullptr;
    if (row ? row->IsAqueduct() : def.aqueduct) return aqueduct(*this, *p, player);
    if (def.canal && !CanHaveCanal(p, nullptr, true)) return false;
    if (!city || !def.one_per_river) return true;
    if (!rivers) return false;
    const auto river = rivers->GetRiverForFloodplain(p->index);
    if (river == -1 || rivers->GetRiverEdgesAtPlot(p->index) < 2) return false;
    Id found = -1;
    const bool active = rivers->HasDistrictOnFloodplain(district, river, true, -1, found);
    const bool own = rivers->HasDistrictOnFloodplain(district, river, false, city->key.owner, found);
    return !active && (!own || plot.GetDistrictType() == district);
}

// Linux XP2 RVA 0x2bd5920
bool World::CanHaveDistrict(const Plot* p, Id district, Id player, Hash city) const {
    const auto& rules = terrain.builder.yields;
    if (!p || !rules.players.IsValid(player)) return false;
    const auto* record = find_city(*this, player, city);
    if (!record) return false;
    p = rules.map.GetPlot(p->location);
    if (!p) return false;
    const bool feature = record->queue.GetValidFeatureForDistrict(district, rules.plots.at(p->index).feature);
    const bool remove = terrain.CanCityRemoveFeature(p, *record, true);
    const bool harvest = terrain.CanCityAutoHarvestResource(p, *record, true);
    return CanHaveDistrict(p, district, player, {true, remove, harvest, feature}, record);
}

// Linux XP2 RVA 0x2a3b740
void World::DestroyDistrict(PlotCoord location) {
    auto* district = EditDistrictAt(location);
    if (!district) return;
    if (auto* city = district->EditCity(*this)) terrain.DestroyDistrict(*city, district);
}

// Linux XP2 RVA 0x286e240
DistrictWork* World::EditDistrict(GameCore::Player::ComponentID key) const {
    return key.IsValid() ? EditDistrict(int(key.GetOwner()), key.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e280
DistrictWork* World::EditDistrict(Id owner, Hash id) const {
    if (Hash(owner) > Initialization::Initializer::scratch_id) return nullptr;
    auto it = players.find(owner);
    return it == players.end() || !it->second ? nullptr : GameCore::City::lookup(*it->second, id);
}

// Linux XP2 RVA 0x28cf0e0
DistrictWork* World::GetDefensibleDistrict(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto* plot = terrain.builder.yields.map.GetPlot(location);
    if (!plot) return nullptr;
    auto* district = EditDistrictAt(Hash(plot->index));
    return district && district->combat && IsDefensible(*district) ? district : nullptr;
}

// Linux XP2 RVA 0x286e340
DistrictWork* World::EditDistrictAt(Hash index) const {
    const auto& rules = terrain.builder.yields;
    const auto* p = rules.map.GetPlot(Id(index));
    if (!p) return nullptr;
    const auto& plot = rules.plots.at(p->index);
    const auto id = terrain.builder.game.plots.at(p->index).district_id;
    return EditDistrict({GameCore::PlayerTypes(plot.owner), id, GameCore::Player::ComponentID::DISTRICT});
}

// Linux XP2 RVA 0x286e2c0
DistrictWork* World::EditDistrictAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto& rules = terrain.builder.yields;
    const auto* p = rules.map.GetPlot(location);
    if (!p) return nullptr;
    const auto& plot = rules.plots.at(p->index);
    if (plot.owner == -1) return nullptr;
    const auto id = terrain.builder.game.plots.at(p->index).district_id;
    if (id != UINT32_MAX) return EditDistrict(plot.owner, id);
    if (!plot.district || plot.district->instance) return nullptr;
    auto* city = find_city(*this, plot.owner, plot.city_id);
    if (!city || !city->queue.effects.districts) return nullptr;
    auto* district = city->queue.effects.districts->EditDistrictAt(p->location);
    return district && &district->state == plot.district ? district : nullptr;
}

// Linux XP2 RVA 0x28b9f30
void World::RemoveOnePerRiverDistrictFromCities(Id district, Id river, WorkerCityID except) {
    if (!rivers) throw std::logic_error("missing floodplain river manager");
    auto& cities = terrain.builder.game;
    for (Id owner : cities.grants.game.lists.alive) {
        const auto it = cities.players.find(owner);
        if (it == cities.players.end()) continue;
        for (auto& city : it->second.cities.Native()) {
            if (city.key == except) continue;
            auto& roster = city.districts;
            for (auto current = roster.Begin(); current != roster.End(); ++current) {
                auto* entry = roster.GetDistrictByID(*current);
                if (!entry || entry->GetType() != district || entry->IsComplete()) continue;
                const Id other = rivers->GetRiverForFloodplain(entry->plot);
                if (other == -1 || other != river) continue;
                // Both calls resolve the type anew. The first can erase the current ID.
                roster.RemoveDistrict(district);
                CityTransfer::CityRules local;
                auto& rules = cities.transfers ? cities.transfers->city_rules.at(owner) : local;
                rules.RemoveDistrict(city, district);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2884ee0
DistrictWork* Construction::Create(Id x, Id y, Id district, bool complete, bool notify) {
    return Create(PlotCoord::FromXY(x, y), district, complete, notify);
}

// Linux XP2 RVA 0x2884e10
DistrictWork* Construction::Create(PlotCoord location, Id district, bool complete, bool notify) {
    auto& builder = world.terrain.builder;
    auto& rules = builder.yields;
    const auto* p = rules.map.GetPlot(location);
    if (!p || !valid(world.definitions, district) || !city.queue.effects.districts) return nullptr;
    auto& work = *city.queue.effects.districts;
    if (!city.districts.world || !city.districts.parent) city.districts.Initialize(city, builder.game);
    auto* instance = city.districts.EditOwnerDistricts().Create(world, PlotCoord::Copy(location), district, city);
    if (!instance) return nullptr;
    city.districts.ids.push_back(instance->GetID());
    work.districts.push_back(instance);
    city.plot_state.districts.push_back(&instance->state);
    for (auto& state : rules.cities) {
        if (state.key == city.key) state.districts.push_back(&instance->state);
    }
    rules.plots.at(p->index).district = &instance->state;
    auto& tile = builder.game.plots.at(p->index);
    tile.SetDistrict(instance->GetID());
    tile.district = district;
    instance->SetComplete(complete, notify, &world);
    if (world.set_complete) world.set_complete(*instance, complete, notify);
    return instance;
}

// Linux XP2 RVA 0x2a3b5b0
bool World::SetDistrictType(const Plot* p, Id district, Id player) {
    if (!p) return false;
    auto& builder = terrain.builder;
    auto& rules = builder.yields;
    auto& plot = rules.plots.at(p->index);
    const Id improvement = plot.improvement;
    if (plot.GetDistrictType() == district) return true;
    if (plot.owner != player) {
        if (district != -1) return false;
        DestroyDistrict(p->location);
        return true;
    }
    auto* city = find_city(*this, player, plot.city_id);
    if (!city || !city->queue.effects.districts || (district != -1 && !valid(definitions, district))) return false;
    DestroyDistrict(p->location);
    // The setter ignores the Create return. The queue subsequently looks the instance up.
    Construction{*this, *city}.Create(p->location, district, false, false);
    const auto owner = plot.owner;
    if (improvement != -1) {
        if (pillage) pillage->SetImprovementPillaged(p, false, -1);
        else if (!plot.impassable) plot.pillaged = false;
        builder.SetImprovementType(p, -1, player, -1, false);
    }
    if (award_create_yield) award_create_yield(owner, district, improvement, p->index);
    else if (const auto it = players.find(owner); it != players.end())
        it->second->AwardDistrictCreateYield(district, improvement, *p, rules);
    return true;
}

// Linux XP2 RVA 0x2a3b570
bool World::SetDistrictType(Id x, Id y, Id district, Id player) {
    return SetDistrictType(terrain.builder.yields.map.GetPlot(x, y), district, player);
}

void Construction::Bind(GameCore::City::Districts& work) {
    auto& rules = world.terrain.builder.yields;
    if (&work.Yields() != &rules || work.Roster().definitions.data() != world.definitions.data() ||
        work.Roster().definitions.size() != world.definitions.size())
        throw std::invalid_argument("district placement must share map and definitions with production");
    auto& game = world.terrain.builder.game;
    if (auto* player = game.grants.game.GetPlayer(city.GetOwner())) {
        if (player->districts && player->districts != &work.Roster())
            throw std::invalid_argument("district placement must share the owner roster");
        player->districts = &work.Roster();
        work.Roster().owner = player;
    }
    work.Roster().sites = &world;
    world.players[city.key.owner] = &work.Roster();
    city.queue.effects.districts = &work;
    if (!city.districts.world || !city.districts.parent) city.districts.Initialize(city, game);
    work.sites = this;
    work.Roster().no_adjacent_city.resize(world.definitions.size());
    work.Roster().free_building_exceptions.resize(world.definitions.size());
    work.Roster().district_envoys.resize(world.definitions.size());
    work.Roster().required_features.resize(rules.defs.features.size());
    // Cost models use the Stats count, which also includes the player's replacement.
    // Keep the shared player callback independent of any one city's lifetime.
    if (!work.Roster().district_count) {
        work.Roster().district_count = [sites = &world, owner = city.key.owner](Id type) {
            const auto replacement = sites->players.at(owner)->GetBuildDistrict(type);
            auto count = sites->GetNumDistrictsOfType(owner, type, true, true);
            if (replacement != type && replacement != -1)
                count = add(count, sites->GetNumDistrictsOfType(owner, replacement, true, true));
            return count;
        };
    }
    work.flooded = [this](Id plot) { return world.flooded(plot); };
    work.fallout_turns = [this](Id plot) {
        const auto& terrain = world.terrain;
        return terrain.fallout ? terrain.fallout->GetFalloutTurnsRemaining(plot)
                               : static_cast<Id>(terrain.builder.tiles.at(plot).fallout);
    };
    work.population_allows_district = [this, &work] {
        return work.GetNumDistricts(true, false, true, false, false) <
            work.GetNumAllowedDistricts(city.city, world.population_per);
    };
    work.meets_population_threshold = [this, &work] {
        const auto count = work.GetNumDistricts(true, false, true, false, false);
        const auto required = static_cast<Id>((std::int64_t{count} + 1) * world.population_per);
        return city.city.GetPopulation() >= required;
    };
}

Permissions Construction::permissions(const Plot* p, Id district) const {
    const auto& terrain = world.terrain;
    const bool remove = terrain.CanCityRemoveFeature(p, city, false);
    const bool harvest = terrain.CanCityAutoHarvestResource(p, city, false);
    const auto feature = terrain.builder.yields.plots.at(p->index).feature;
    return {false, remove, harvest, city.queue.GetValidFeatureForDistrict(district, feature)};
}

// Linux XP2 RVA 0x2bd6610
bool World::IsAdjacentToCanalWonder(PlotCoord location, bool complete) const {
    Id canal = -1;
    for (const auto& [index, definition] : terrain.definitions) {
        if (definition.canal) canal = index;
    }
    if (canal == -1) return false;
    const auto& rules = terrain.builder.yields;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* p = rules.map.GetAdjacentPlot(location, direction);
        if (!p) continue;
        const auto& plot = rules.plots.at(p->index);
        if (plot.owner != -1 && plot.wonder == canal) return rules.IsWonderComplete(plot) == complete;
    }
    return false;
}

// Linux XP2 RVA 0x28577e0
bool Construction::Allows(Id district, Id plot, ProductionDiagnostics* diagnostics) const {
    const auto& rules = world.terrain.builder.yields;
    const auto owner = city.key.owner;
    if (plot >= 0) {
        const auto* p = rules.map.GetPlot(plot);
        return p && world.CanHaveDistrict(p, district, owner, permissions(p, district), &city);
    }

    using FoundCity::CityHexspace;
    using D = ProductionDiagnostics;
    D::Plots valid, potential, mountains;
    for (std::uint32_t i = 1; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* p = CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        if (!p) continue;
        auto flags = permissions(p, district);
        if (world.CanHaveDistrict(p, district, owner, flags, &city)) {
            valid.push_back(p->index);
        } else if (rules.plots.at(p->index).owner == owner) {
            if (world.terrain.builder.tiles.at(p->index).mountain) mountains.push_back(p->index);
            flags.potential = flags.remove_feature = flags.harvest = true;
            if (world.CanHaveDistrict(p, district, owner, flags, &city)) potential.push_back(p->index);
        }
    }
    const bool found = !valid.empty();
    if (diagnostics) {
        if (!mountains.empty()) diagnostics->values[D::mountains] = std::move(mountains);
        if (!potential.empty()) diagnostics->values[D::potential_sites] = std::move(potential);
        if (found) diagnostics->values[D::valid_sites] = std::move(valid);
    }
    return found;
}

// Admission short-circuits on a failed first probe. Pre-creation always runs all three.
// Linux XP2 RVA 0x285b640
DistrictPlacement Construction::Probe(Id district, Id plot, bool admission) const {
    const auto* p = world.terrain.builder.yields.map.GetPlot(plot);
    if (!p) return {false};
    const auto owner = city.key.owner;
    auto flags = permissions(p, district);
    const bool allowed = world.CanHaveDistrict(p, district, owner, flags, &city);
    if (admission && !allowed) return {false};
    auto no_removal = flags;
    no_removal.remove_feature = false;
    const bool keep_feature = world.CanHaveDistrict(p, district, owner, no_removal, &city);
    flags.harvest = false;
    const bool keep_resource = world.CanHaveDistrict(p, district, owner, flags, &city);
    return {allowed, keep_feature, keep_resource};
}

} // namespace DistrictConstruction

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4cb0
void Districts::AddBlock() {
    RecycledIDContainer<Simulation::DistrictWork>::AddBlock(slot_capacity, free_slots);
}

// Linux XP2 RVA 0x2ae4bd0
void Districts::Reserve(std::uint32_t count) {
    if (count <= slot_capacity) return;
    const auto delta = count - slot_capacity;
    const auto blocks = (delta >> 3) + ((delta & 7) != 0);
    for (std::uint32_t i = 0; i < blocks && slot_capacity <= 0xffffu; ++i) AddBlock();
}

// Linux XP2 RVA 0x2ae3b30
void Districts::Clear() {
    districts.clear();
    RecycledIDContainer<Simulation::DistrictWork>::ClearFreeSlots(free_slots, slot_capacity);
    peak_slot = district_serial = 0;
}

} // namespace GameCore::Player

namespace Simulation {

namespace {
auto occupied_slot(GameCore::Player::Districts::List& list, std::uint16_t slot) {
    auto it = list.lower_bound(slot);
    return it != list.end() && std::uint16_t(it->first) == slot ? it : list.end();
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae3db0
bool Districts::Add(Simulation::DistrictWork& work) {
    // A loader may have supplied occupied rows directly before the first allocation.
    do {
        if (free_slots.empty()) AddBlock();
        if (free_slots.empty()) return false;
        if (Simulation::occupied_slot(districts, free_slots.front()) == districts.end()) break;
        free_slots.pop_front();
    } while (true);
    const auto slot = free_slots.front();
    free_slots.pop_front();
    peak_slot = std::max(peak_slot, std::uint32_t{slot});
    district_serial += 0x10000u;
    work.id = district_serial | slot;
    districts.emplace(work.id, &work);
    return true;
}

// Linux XP2 RVA 0x2ae3f60
const Simulation::DistrictWork* Districts::AddAt(std::uint32_t id, Simulation::DistrictWork& work) {
    const auto slot = static_cast<std::uint16_t>(id);
    Reserve(std::uint32_t{slot} + 1);
    const auto current = Simulation::occupied_slot(districts, slot);
    if (current != districts.end()) return current->second;
    const auto it = std::ranges::find(free_slots, slot);
    if (it == free_slots.end()) throw std::logic_error("unlinked district slot");
    free_slots.erase(it);
    peak_slot = std::max(peak_slot, std::uint32_t{slot});
    work.id = id;
    districts.emplace(id, &work);
    return &work;
}

// Linux XP2 RVA 0x2ae4190
bool Districts::Remove(std::uint32_t id) {
    const auto slot = static_cast<std::uint16_t>(id);
    const auto it = Simulation::occupied_slot(districts, slot);
    if (it == districts.end()) return false;
    districts.erase(it);
    if (slot < slot_capacity) {
        std::erase(free_slots, slot); // Directly loaded records can predate the free list.
        free_slots.push_front(slot);
    }
    return true;
}

// Linux XP2 RVA 0x2ae12a0
const Simulation::DistrictWork* Districts::CreateAt(std::uint32_t id, Simulation::DistrictWork& work) {
    return AddAt(id, work);
}

// Linux XP2 RVA 0x2ae11c0
Simulation::DistrictWork* Districts::Create(Simulation::DistrictConstruction::World& world, Simulation::Id x, Simulation::Id y,
                                               Simulation::Id district, GameCore::City::Instance& city) {
    auto& builder = world.terrain.builder;
    auto& rules = builder.yields;
    const auto* p = rules.map.GetPlot(x, y);
    if (!p || !Simulation::valid(world.definitions, district)) return nullptr;
    if (world.allocate && !world.allocate(city.key.owner, district, p->index)) return nullptr;
    const auto [it, inserted] = world.placed.try_emplace(p->index, rules, *p, world.person_unit_hashes.size(), &world);
    if (!inserted) return nullptr;
    auto& entry = it->second;
    if (world.register_district) world.register_district(city.key.owner, entry.work);
    const bool allocated = entry.work.id == UINT32_MAX ? Add(entry.work)
        : CreateAt(entry.work.id, entry.work) == &entry.work;
    if (!allocated) {
        world.placed.erase(it);
        return nullptr;
    }
    entry.damage.id = entry.work.id;
    entry.work.SetLocation(rules.map, x, y);
    entry.work.SetCity(city);
    entry.work.SetType(district);
    auto& combat = *entry.work.GetCombat();
    combat.hit_points = world.definitions[district].hit_points;
    combat.has_city = entry.work.GetCity(world) != nullptr;
    entry.damage.city_center = entry.work.IsCityCenter(world);
    entry.damage.garrison_max = combat.GetMaxDamage(Simulation::Defense::garrison, 0);
    const auto& local = city.GetCombat();
    const auto defense = world.city_defenses ? world.city_defenses(city) : Simulation::CityDefenses{};
    const auto outer_hp = local.GetOuterDefenseHitPoints(defense, city.buildings);
    entry.damage.outer_max = combat.GetMaxDamage(Simulation::Defense::outer, outer_hp);
    combat.Restore(outer_hp, builder.game.grants.State(city.key.owner).max_ranged, local);
    entry.instance.GetAutoArchive().SetID(entry.work.GetComponentID(rules).GetBits());
    return &entry.work;
}

// Linux XP2 RVA 0x2ae1280
Simulation::DistrictWork* Districts::Create(Simulation::DistrictConstruction::World& world, Simulation::PlotCoord location,
                                               Simulation::Id type, GameCore::City::Instance& city) {
    return Create(world, location.x, location.y, type, city);
}

// Linux XP2 RVA 0x2ae12b0
void Districts::Destroy(const Simulation::DistrictWork* instance) {
    if (instance) (void)Remove(instance->GetID());
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x291e6f0
const GameCore::City::Instance* DistrictWork::GetCity(const DistrictConstruction::World& world) const {
    return DistrictConstruction::find_city(world, *this);
}

GameCore::City::Instance* DistrictWork::EditCity(DistrictConstruction::World& world) {
    return DistrictConstruction::find_city(world, *this);
}

} // namespace Simulation

namespace GameCore::District {

// Linux XP2 RVA 0x291e740
GameCore::City::Instance* Instance::EditCity() {
    return world ? Simulation::DistrictConstruction::find_city(*world, work) : nullptr;
}

} // namespace GameCore::District
