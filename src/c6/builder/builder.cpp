#include "c6/builder/builder.hpp"
#include "c6/cleanup_orders/cleanup_orders.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/visibility/visibility.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/builder/improvement_rules.hpp"
#include "c6/player_effects/player_grants.hpp"
#include "c6/world/fallout.hpp"
#include "c6/fortify/fortify.hpp"
#include "c6/monopolies/monopolies.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"
#include "c6/requirements/relation.hpp"
#include "c6/diplomacy/relations.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

namespace c6::builder {

// Linux XP2 RVA 0x2b1ce00
Player::Player(const initialization::Player*) {}

namespace {

namespace ops = skip_turn;

bool valid(const auto& rows, Id index) {
    return static_cast<std::size_t>(index) < rows.size();
}

bool contains(const auto& rows, Id value) {
    return std::ranges::find(rows, value) != rows.end();
}

Id add(Id a, Id b) {
    return static_cast<Id>(static_cast<Hash>(a) + static_cast<Hash>(b));
}

template<class Predicate>
bool neighbor(const plot_yield::Rules& rules, const Plot& p, Predicate matches) {
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p.location, d);
        if (q && matches(rules.plots.at(q->index))) return true;
    }
    return false;
}

bool adjacent_required(const Improvement& row) {
    return !row.adjacent_resource_rows.empty() || row.sea_resource || row.bonus_or_luxury || row.luxury;
}

} // namespace

World::World(found_city::World& game, plot_yield::Rules& yields)
    : game(game), yields(yields), tiles(yields.map.GetPlotCount()) {}

bool World::HasFallout(Id plot) const {
    return fallout ? fallout->HasFallout(plot) : tiles.at(plot).fallout;
}

bool World::CanWorkFallout(Id player, Id plot) const {
    return cleanup && cleanup->IsAllowedToWorkFallout(player, plot);
}

const Player& World::State(Id id) const {
    static const Player empty{};
    auto it = players.find(id);
    return it != players.end() ? it->second : empty;
}

found_city::Record* World::CityAt(const Plot& p) const {
    const auto& plot = yields.plots.at(p.index);
    const auto player = game.players.find(plot.owner);
    if (player == game.players.end()) return nullptr;
    auto& cities = player->second.cities;
    auto it = cities.find(plot.city_id);
    return it == cities.end() ? nullptr : &it->second;
}

bool World::Prerequisites(Id player, Id tech, Id civic) const {
    if (tech == -1 && civic == -1) return true;
    if (player == -1) return false;
    const auto& state = game.grants.players.at(player);
    return (tech == -1 || state.techs.HasTech(game.grants.techs, tech)) &&
           (civic == -1 || state.culture.HasCivic(game.grants.civics, civic));
}

bool World::MatchesUnit(const BuildUnit& row, Id unit) const {
    const auto& types = game.grants.types;
    return valid(types, row.unit) && valid(types, unit) && types[row.unit].hash == types[unit].hash;
}

bool World::Compatible(Id type, Id resource) const {
    return resource != -1 && valid(definitions, type) &&
           std::ranges::any_of(definitions[type].resources,
               [resource](const Resource& r) { return r.type == resource; });
}

// Linux XP2 RVA 0x2dc3150
Id World::GetImprovementReference(Id key) const {
    const auto& rows = yields.defs.improvements;
    const Hash value = static_cast<Hash>(key);
    if (value < 0x800) return valid(rows, key) ? key : -1;
    if (key != -1) {
        for (auto i = rows.size(); i; --i) {
            if (rows[i - 1].hash == value) return static_cast<Id>(i - 1);
        }
    }
    return -1;
}

// Linux XP2 RVA 0x296a6e0
bool World::IsDroughtRelatedImprovement(Id event, Id type) const {
    const auto it = drought_improvements.find(event);
    return it != drought_improvements.end() && contains(it->second, type);
}

// Linux XP2 RVA 0x2a397f0
bool World::CanEverHave(Id type, Id player) const {
    if (player == -1 || !valid(definitions, type)) return false;
    const auto trait = definitions[type].trait;
    if (trait == -1) return true;
    const auto* who = yields.players.GetValidPlayer(player);
    return who && who->civilization_traits && who->leader_traits &&
           (contains(*who->civilization_traits, trait) || contains(*who->leader_traits, trait));
}

static bool has_grant(const World& world, Id player, Id type) {
    if (static_cast<Hash>(player) > initialization::Initializer::scratch_id) return false;
    auto* instance = world.game.grants.game.GetPlayer(player);
    return instance && player_effects::Grants{*instance}.GetSpecialAllowedImprovement(type);
}

// Linux XP2 RVA 0x2a3b270
bool World::CanBuildImprovement(Id type, Id player, Id unit, bool check_unit) const {
    if (!valid(definitions, type)) return false;
    const auto& state = State(player);
    if (player != -1 && !state.allowed.contains(type) && !has_grant(*this, player, type) &&
        !std::ranges::any_of(state.city_allowed, [type](const auto& c) { return c.second.contains(type); })
        && !CanEverHave(type, player)) return false;
    if (!check_unit) return true;
    for (const auto& row : definitions[type].units) {
        if (!valid(game.grants.types, row.unit)) continue;
        // A concrete unit returns on the first resolved reference, even on mismatch.
        if (unit != -1) return unit == row.unit;
        if (state.trainable.contains(row.unit) || game.grants.players.at(player).Find(row.unit)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca5a0
Id World::GetCountImprovementsAdjacent(const Plot& p, Id type) const {
    Id count = 0;
    for (Id d = 0; d < 6; ++d) {
        const auto* q = yields.map.GetAdjacentPlot(p.location, d);
        if (q && yields.plots.at(q->index).improvement == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bca4a0
bool World::IsAdjacentNotOwnedByPlayer(const Plot& p, Id player) const {
    return neighbor(yields, p, [player](const auto& q) { return q.owner != player; });
}

// Linux XP2 RVA 0x2a3a9d0
bool World::ValidAdjacentTerrain(const Plot& p, Id type) const {
    const auto& row = definitions.at(type);
    if (row.adjacent_terrains.empty()) return false;
    Id count = 0;
    for (Id terrain : row.adjacent_terrains) {
        if (terrain == -1) continue;
        for (Id d = 0; d < 6; ++d) {
            const auto* q = yields.map.GetAdjacentPlot(p.location, d);
            if (q && yields.plots.at(q->index).terrain == terrain) count = add(count, 1);
        }
    }
    return count >= row.terrain_amount;
}

// Linux XP2 RVA 0x2a3aae0
bool World::InvalidAdjacentFeature(const Plot& p, Id type) const {
    for (Id feature : definitions.at(type).invalid_adjacent_features) {
        if (feature != -1 && neighbor(yields, p, [feature](const auto& q) {
            return q.feature == feature;
        })) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a3d530
void AdjacentImprovement::operator()(const Plot* p) const {
    if (p) found |= rules.plots.at(p->index).GetImprovementType() == type;
}

// Linux XP2 RVA 0x2a3d620
void AdjacentSpecialty::operator()(const Plot* p) const {
    if (!p) return;
    const auto& tile = world.yields.plots.at(p->index);
    if (tile.GetOwner() == owner && tile.IsDistrictComplete() &&
        world.specialty_districts.contains(tile.GetDistrictType())) found = true;
}

// Linux XP2 RVA 0x2a3d690
bool valid_terrain::MatchesTerrain(const plot_yield::Terrain& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6b0
bool valid_terrain::MatchesImprovement(const plot_yield::Improvement& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6d0
bool valid_terrain::MatchesCivic(const civics::Civic& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6f0
bool valid_terrain::MatchesTechnology(Hash technology, Hash key) {
    return technology == key;
}

// Linux XP2 RVA 0x2a3d940
void AdjacentResource::operator()(const Plot* p) const {
    if (p && !found) found |= rules.plots.at(p->index).resource == row;
}

// Linux XP2 RVA 0x2a3da40
void RevealedResource::Sea(const Plot* p) const {
    if (!rules.plots.at(p->index).IsWater(rules.defs)) return;
    const Id id = rules.ReadRevealedResource(player, p->index);
    if (id != -1 && rules.defs.resources.at(id).class_hash != plot_yield::artifact_class)
        found = true;
}

// Linux XP2 RVA 0x2a3db90
void RevealedResource::BonusOrLuxury(const Plot* p) const {
    const Id id = rules.ReadRevealedResource(player, p->index);
    if (id == -1) return;
    const Hash kind = rules.defs.resources.at(id).class_hash;
    if (kind == 0xa9f06a65 || kind == 0xa3fcd07b) found = true;
}

// Linux XP2 RVA 0x2a3dcd0
void RevealedResource::Luxury(const Plot* p) const {
    const Id id = rules.ReadRevealedResource(player, p->index);
    if (id != -1 && rules.defs.resources.at(id).class_hash == 0xa9f06a65) found = true;
}

// Linux XP2 RVA 0x2a3dd40
bool valid_feature::MatchesFeature(const plot_yield::Feature& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dd60
bool valid_feature::MatchesImprovement(const plot_yield::Improvement& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dd80
bool valid_feature::MatchesCivic(const civics::Civic& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dda0
bool valid_feature::MatchesTechnology(Hash technology, Hash key) {
    return technology == key;
}

void LoadPlacementRows(World& world, std::span<const PlacementRow> terrains,
                       std::span<const PlacementRow> features, std::span<const Hash> technologies) {
    const auto& defs = world.yields.defs;
    const auto& grants = world.game.grants;
    if (technologies.size() != grants.techs.definitions.size() ||
        defs.improvements.size() != world.definitions.size())
        throw std::invalid_argument("placement definition counts disagree");
    const auto resolve = [](const auto& rows, Hash key, auto matches) {
        const auto it = std::ranges::find_if(rows, [&](const auto& row) { return matches(row, key); });
        return it == rows.end() ? -1 : Id(it - rows.begin());
    };
    const auto load = [&](auto rows, const auto& types, auto output, auto match_type,
                          auto match_improvement, auto match_civic, auto match_tech) {
        for (auto& def : world.definitions) (def.*output).clear();
        for (const auto& row : rows) {
            const Id type = resolve(types, row.type, match_type);
            if (type == -1) continue;
            const Id improvement = resolve(defs.improvements, row.improvement, match_improvement);
            if (improvement == -1) continue;
            const Id civic = row.civic ? resolve(grants.civics.definitions, *row.civic, match_civic) : -1;
            const Id tech = row.tech ? resolve(technologies, *row.tech, match_tech) : -1;
            (world.definitions[improvement].*output).push_back({type, tech, civic});
        }
    };
    load(terrains, defs.terrains, &Improvement::terrains, valid_terrain::MatchesTerrain,
         valid_terrain::MatchesImprovement, valid_terrain::MatchesCivic, valid_terrain::MatchesTechnology);
    load(features, defs.features, &Improvement::features, valid_feature::MatchesFeature,
         valid_feature::MatchesImprovement, valid_feature::MatchesCivic, valid_feature::MatchesTechnology);
}

// Linux XP2 RVA 0x2a3afe0
bool World::ValidAdjacentResource(const Plot& p, Id type, Id player) const {
    const auto& row = definitions.at(type);
    bool found = false;
    if (!row.adjacent_resource_rows.empty()) {
        for (Id index : row.adjacent_resource_rows) {
            if (!found && index != -1)
                yields.map.IterateNeighbors(&p, 1, AdjacentResource{yields, index, found});
        }
    } else {
        const RevealedResource check{yields, player, found};
        if (row.sea_resource) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.Sea(q); });
        else if (row.bonus_or_luxury) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.BonusOrLuxury(q); });
        else if (row.luxury) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.Luxury(q); });
    }
    return found;
}

// Linux XP2 RVA 0x2a3abc0
bool World::ValidFeature(Id player, Id type, Id feature) const {
    if (!valid(yields.defs.features, feature) || !valid(definitions, type)) return false;
    for (const auto& row : definitions[type].features) {
        if (row.type != feature) continue;
        if (row.tech == -1 && row.civic == -1) return true;
        if (player != -1) return Prerequisites(player, -1, row.civic) &&
                                  Prerequisites(player, row.tech, -1);
    }
    return false;
}

bool World::EconomicMode(Id player) const {
    return economy ? economy->manager.IsAllowedToUse(player) : State(player).economic_mode;
}

// Linux XP2 RVA 0x2649140
bool World::CanHaveIndustry(Id player, Id resource, Preview* out) const {
    if (player == -1 || !economy || !EconomicMode(player)) return false;
    const auto& business = economy->manager;
    if (business.HasIndustryOf(player, resource)) {
        if (out) out->business = BusinessFailure::industry_present;
        return false;
    }
    if (business.HasCorporationOf(player, resource)) {
        if (out) out->business = BusinessFailure::corporation_present;
        return false;
    }
    if (economy->currency == -1 || !Prerequisites(player, economy->currency, -1) ||
        !valid(yields.defs.resources, resource) || !valid(business.map_resources, resource)) return false;
    if (yields.defs.resources[resource].class_hash != 0xa9f06a65) {
        if (out) out->business = BusinessFailure::not_luxury;
        return false;
    }
    const Id count = business.GetNumControlledResources(player, resource);
    if (count >= economy->industry_required) return true;
    if (out) {
        out->business = BusinessFailure::insufficient_resources;
        out->required = economy->industry_required;
        out->controlled = count;
    }
    return false;
}

// Linux XP2 RVA 0x26494f0
bool World::CanHaveCorporation(Id player, Id resource, Preview* out) const {
    if (player == -1 || resource == -1 || !economy || !EconomicMode(player)) return false;
    const auto& business = economy->manager;
    for (const auto& rival : business.corporations) {
        if (rival.resource != resource) continue;
        if (rival.player == player) {
            if (out) out->business = BusinessFailure::corporation_present;
            return false;
        }
        const Id theirs = business.GetNumControlledResources(rival.player, resource);
        const Id ours = business.GetNumControlledResources(player, resource);
        if (theirs >= ours) {
            if (out) {
                out->business = BusinessFailure::rival_corporation;
                out->required = theirs;
                out->controlled = ours;
            }
            return false;
        }
    }
    if (!business.HasIndustryOf(player, resource)) {
        if (out) out->business = BusinessFailure::missing_industry;
        return false;
    }
    if (!valid(yields.defs.resources, resource) || economy->economics == -1 ||
        !Prerequisites(player, economy->economics, -1) || !valid(business.map_resources, resource) ||
        yields.defs.resources[resource].class_hash != 0xa9f06a65) return false;
    const Id required = std::min(economy->corporation_required, business.GetNumResourceType(resource));
    const Id count = business.GetNumControlledResources(player, resource);
    if (count >= required) return true;
    if (out) {
        out->business = BusinessFailure::insufficient_resources;
        out->required = required;
        out->controlled = count;
    }
    return false;
}

// Linux XP2 RVA 0x264a730
bool World::CanCreateIndustryAt(Id player, Id type, const Plot* p, Preview* out) const {
    if (!EconomicMode(player) || player == -1 || !p) return false;
    if (!economy) return economic_allowed(player, type, *p, Mode::industry);
    const auto& plot = yields.plots.at(p->index);
    if (plot.owner != player || !CanHaveIndustry(player, plot.resource, out)) return false;
    const auto* city = CityAt(*p);
    if (type == -1 || !city) return false;
    const auto* cities = economy->manager.cities;
    if (!cities || &cities->cities != &game) throw std::logic_error("missing matching city plots");
    std::vector<Id> purchased;
    cities->GetPurchasedPlots(city->key, purchased);
    for (Id index : purchased) {
        const auto& other = yields.plots.at(index);
        if (other.owner != player || other.city_id != city->key.id || other.improvement == -1) continue;
        if (definitions.at(other.improvement).mode != Mode::ordinary) {
            if (out) out->city_has_business = true;
            return false;
        }
    }
    return valid(definitions, type) && definitions[type].mode == Mode::industry &&
           Compatible(type, plot.resource);
}

// Linux XP2 RVA 0x264aa30
bool World::CanFoundCorporationAt(Id player, Id type, const Plot* p, Preview* out) const {
    if (!EconomicMode(player) || player == -1 || !p) return false;
    if (!economy) return economic_allowed(player, type, *p, Mode::corporation);
    const auto& plot = yields.plots.at(p->index);
    if (!CanHaveCorporation(player, plot.resource, out) ||
        plot.improvement == -1 || plot.pillaged) return false;
    const Id existing = GetImprovementReference(plot.improvement);
    return existing != -1 && definitions.at(existing).mode == Mode::industry &&
           valid(definitions, type) && definitions[type].mode == Mode::corporation &&
           Compatible(type, plot.resource);
}

// Linux XP2 RVA 0x2a398f0
bool World::CanHaveImprovement(const Plot& p, Id type, Id player, bool potential) const {
    if (!valid(definitions, type)) return false;
    const auto& row = definitions[type];
    const auto& plot = yields.plots.at(p.index);
    const auto& tile = tiles.at(p.index);
    const auto& state = State(player);
    const auto* city = CityAt(p);
    const auto& city_allowed = State(plot.owner).city_allowed;
    if (player != -1 && !state.allowed.contains(type) && !has_grant(*this, player, type) &&
        !(city && city_allowed.contains(plot.city_id) && city_allowed.at(plot.city_id).contains(type)) &&
        !CanEverHave(type, player)) return false;
    if (plot.IsCity(yields.defs) || tile.national_park || tile.flooded) return false;
    if (!row.same_adjacent) {
        bool same = false;
        yields.map.IterateNeighbors(&p, 1, AdjacentImprovement{yields, type, same});
        if (same) return false;
    }

    const auto owner = plot.owner;
    if (!potential && player != -1 && player != owner) {
        if (row.outside) {
            if (owner != -1) return false;
        } else {
            const auto* other = yields.players.GetValidPlayer(owner);
            if ((!other || other->suzerain != player) && !row.only_open_borders) return false;
        }
    }
    if (!potential && row.only_open_borders && (player == -1 || owner == player || owner == -1 ||
        !state.open_borders_from.contains(owner))) return false;
    if ((owner == player || (potential && owner == -1)) && row.frontier &&
        !IsAdjacentNotOwnedByPlayer(p, player)) return false;
    if (row.in_line) {
        const auto count = GetCountImprovementsAdjacent(p, type);
        if (count > 2) return false;
        const Plot* first = nullptr;
        for (Id d = 0; count > 0 && d < 6; ++d) {
            const auto* q = yields.map.GetAdjacentPlot(p.location, d);
            if (!q || yields.plots.at(q->index).improvement != type) continue;
            if (GetCountImprovementsAdjacent(*q, type) > 1 ||
                (first && yields.map.GetPlotDistance(first->index, q->index) == 1)) return false;
            first = q;
        }
    }
    if ((plot.impassable || tile.mountain || tile.canyon) && !row.adjacent_plot) return false;
    if (plot.IsNaturalWonder(yields.defs) || plot.GetDistrictType() != -1 ||
        (row.river && !plot.river) || yields.IsWonderComplete(plot)) return false;
    if (!potential && (plot.improvement == type ||
        (plot.improvement != -1 && row.mode == Mode::ordinary))) return false;
    if ((row.minimum_appeal && yields.GetAppeal(p) < *row.minimum_appeal) ||
        (row.coast && !tile.coastal_land)) return false;
    if (row.no_specialty && owner != -1) {
        bool found = false;
        yields.map.IterateNeighbors(&p, 1, AdjacentSpecialty{*this, owner, found});
        if (found) return false;
    }
    if (row.mode == Mode::ordinary || !EconomicMode(player)) {
        if ((row.domain == Domain::land && plot.IsWater(yields.defs)) ||
            (row.domain == Domain::sea && !plot.IsWater(yields.defs))) return false;
    }
    if (row.adjacent_land && !neighbor(yields, p, [&](const auto& q) {
        return !q.IsWater(yields.defs);
    })) return false;
    if (row.one_per_city && yields.players.IsValid(player) && city && player == owner) {
        for (Id index : state.improved) {
            if (!valid(yields.plots, index)) continue;
            const auto& other = yields.plots[index];
            if (other.improvement == type && other.owner == owner && other.city_id == plot.city_id)
                return false;
        }
    }
    if (!row.adjacent_terrains.empty() && !ValidAdjacentTerrain(p, type)) return false;
    if (InvalidAdjacentFeature(p, type)) return false;

    const auto feature = plot.feature;
    const auto removable = [&] {
        const auto it = game.features.find(feature);
        return it != game.features.end() && it->second.removable;
    };
    const Id resource = yields.GetVisibleResource(player, plot.resource);
    if (valid(yields.defs.resources, resource)) {
        if (row.mode == Mode::industry && !CanCreateIndustryAt(player, type, &p, nullptr)) return false;
        if (row.mode == Mode::corporation && !CanFoundCorporationAt(player, type, &p, nullptr)) return false;
        for (const auto& match : row.resources) {
            if (!valid(yields.defs.resources, match.type) ||
                yields.defs.resources[match.type].hash != yields.defs.resources[resource].hash) continue;
            if (row.enforce_terrain && valid(yields.defs.terrains, plot.terrain) &&
                std::ranges::find(row.terrains, plot.terrain, &Prerequisite::type) == row.terrains.end())
                return false;
            if (feature == -1 || !match.must_remove_feature || ValidFeature(player, type, feature)) return true;
            if (row.buildable && (!potential || !removable())) return false;
        }
        if (!potential || !harvestable.contains(resource)) return false;
    }
    if (feature != -1) {
        if (valid(yields.defs.features, feature)) {
            if (ValidFeature(player, type, feature)) return true;
            if (!row.buildable) return false;
        }
        if (row.buildable && (!potential || !removable())) return false;
    }
    if (!row.resources.empty() && row.enforce_terrain) return false;
    if (player >= 0 && player <= 63 && game.players.contains(player) &&
        game.players.at(player).cities.contains(plot.city_id) && state.city_terrains.contains(plot.city_id) &&
        state.city_terrains.at(plot.city_id).contains({type, plot.terrain})) return true;
    for (const auto& terrain : row.terrains) {
        if (terrain.type != plot.terrain) continue;
        if (player == -1 && (terrain.tech != -1 || terrain.civic != -1)) continue;
        if (!Prerequisites(player, -1, terrain.civic) ||
            !Prerequisites(player, terrain.tech, -1)) return false;
        if (!adjacent_required(row) || ValidAdjacentResource(p, type, player)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b6cc50
Id World::GetResourceExtractableAt(Id player, const Plot* p) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    return GetResourceExtractableAt(player, p, plot.pillaged ? -1 : plot.improvement);
}

// Linux XP2 RVA 0x2b6ce30
Id World::GetResourceExtractableAt(Id player, const Plot* p, Id improvement) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    const auto district = plot.IsDistrictComplete() && !plot.IsDistrictPillaged()
        ? plot.GetDistrictType() : -1;
    return GetResourceExtractableAt(player, p, improvement, district);
}

// Linux XP2 RVA 0x2b6cd30
Id World::GetResourceExtractableAt(Id player, const Plot* p, Id improvement, Id district) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    if (plot.resource == -1 || !tiles.at(p->index).resource_count || plot.owner != player ||
        yields.GetVisibleResource(player, plot.resource) == -1) return -1;
    return district != -1 || Compatible(improvement, plot.resource) ? plot.resource : -1;
}

// Adapter for the purchased-plot input of PlayerResources::IncrementAccumulatedResources.
// Extraction rates use the visible resource even when the deposit count is zero.
ResourcePlot World::StockpilePlot(Id player, const Plot& p) const {
    const auto& plot = yields.plots.at(p.index);
    const auto visible = yields.GetVisibleResource(player, plot.resource);
    bool compatible = false;
    if (visible != -1 && valid(definitions, plot.improvement)) {
        const auto hash = yields.defs.resources.at(visible).hash;
        for (const auto& row : definitions[plot.improvement].resources) {
            if (valid(yields.defs.resources, row.type) && yields.defs.resources[row.type].hash == hash) {
                compatible = true;
                break;
            }
        }
    }
    return {visible, compatible, plot.pillaged, plot.GetDistrictType() != -1, plot.IsDistrictPillaged()};
}

// Linux XP2 RVA 0x2b708c0
void World::HandleResourceChangeOnTile(Id player, const Plot* p, Id before, Id after) {
    if (!p || before == after || (before != -1 && after != -1)) return;
    const auto resource = before == -1 ? after : before;
    if (!valid(yields.defs.resources, resource)) return;
    if (valid(consumption, resource) && consumption[resource] && consumption[resource]->accumulate) return;
    auto& state = players.at(player);
    if (!state.stock) throw std::logic_error("missing plot owner resource account");
    const Id count = tiles.at(p->index).resource_count;
    state.stock->ChangeResourceAmount(resource, ResourceOwnership::Owned,
                                     before == -1 ? count : -count, state.effects);
}

// Linux XP2 RVA 0x2b70840
void World::OnImprovementConstructed(Id player, const Plot* p, const Parameters& params) {
    if (!p || yields.plots.at(p->index).owner != player) return;
    const auto after = GetResourceExtractableAt(player, p, params.type);
    const auto before = GetResourceExtractableAt(player, p, -1);
    HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x2b70ac0
void World::OnImprovementDestroyed(Id player, const Plot* p, Id, Id old_type, bool pillaged) {
    if (!p || yields.plots.at(p->index).owner != player || pillaged) return;
    const auto after = GetResourceExtractableAt(player, p, -1);
    const auto before = GetResourceExtractableAt(player, p, old_type);
    HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x2b82640
Id World::GetNumImprovementsOfType(Id player, Id type) const {
    Id count = 0;
    for (const auto& plot : yields.plots) {
        if (plot.owner == player && plot.improvement == type && !plot.pillaged) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28448f0
void World::OnImprovementConstructed(const Plot& p, Id type, const Boost& boost) {
    const Id owner = yields.plots.at(p.index).owner;
    if (boost.improvement == -1 || owner == -1) return;
    const auto resource = yields.ReadRevealedResource(owner, p.index);
    if (boost.improvement != type || GetNumImprovementsOfType(owner, type) < boost.count) return;
    if ((boost.kind == 0x15 && (resource != -1 || !boost.requires_resource)) ||
        (boost.kind == 0xb && boost.resource != -1 && boost.resource == resource)) {
        trigger_boost(owner, boost);
    }
}

// Linux XP2 RVA 0x2525e80
Parameters::Parameters(Id type) : type(type), owner(-1), direction(-1), flag(false) {}

// Linux XP2 RVA 0x2a3ddc0
Parameters::Parameters(Id type, Id owner, Id direction, bool flag)
    : type(type), owner(owner), direction(direction), flag(flag) {}

// Linux XP2 RVA 0x2a3e820
void Tile::SetDirection(Id direction, bool replace) {
    if (direction == -1) {
        if (replace) directions.reset();
        return;
    }
    const Hash bit = 1u << (static_cast<Hash>(direction) & 31u);
    directions = replace ? bit : (directions.value_or(0) | bit);
}

// Linux XP2 RVA 0x2d01570
void Area::ChangeImprovementCount(Id type, Id delta) {
    if (type != -1) counts.at(type) = add(counts.at(type), delta);
}

// Linux XP2 RVA 0x2b1d570
const initialization::Player& Player::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2b1cfb0
void Player::Reset() {
    improved.clear();
    improvement_array_size = 0;
}

// Linux XP2 RVA 0x2b1cf40
void Player::Initialize(const initialization::Player& player) {
    parent = &player;
    Reset();
    archive_id = NotificationTarget{static_cast<std::int16_t>(GetPlayer().GetID()), 0x2a, 0}.GetBits();
}

// Linux XP2 RVA 0x2b1cff0
void Player::Uninitialize() {
    archive_id = initialization::none;
}

// Linux XP2 RVA 0x27dcaf0
Hash Player::GetImprovementPlotListSize() const {
    return static_cast<Hash>(improved.size());
}

// Linux XP2 RVA 0x2b1d180
bool Player::OwnsImprovementAtPlot(Id index) const {
    return contains(improved, index);
}

// Linux XP2 RVA 0x2b1d110
void Player::GetImprovementPlots(Id* plots, Hash capacity) const {
    if (!plots) return;
    for (Hash i = 0; i < capacity && i < improved.size(); ++i) plots[i] = improved[i];
}

// Linux XP2 RVA 0x2b1d000
void Player::AddImprovement(Id index) {
    if (index >= 0 && !contains(improved, index)) improved.push_back(index);
}

// Linux XP2 RVA 0x2b1d090
void Player::RemoveImprovement(Id index) {
    if (index >= 0) std::erase(improved, index);
}

// Linux XP2 RVA 0x2be4a30
CultureBombRecord::CultureBombRecord() : center(PlotCoord::Default()) {}

// Linux XP2 RVA 0x2be5410
CultureBombRecord::CultureBombRecord(const CultureBombRecord& other)
    : previous(other.previous), center(PlotCoord::Copy(other.center)) {}

// Linux XP2 RVA 0x2be5540
CultureBombRecord::CultureBombRecord(CultureBombRecord&& other) noexcept
    : previous(other.previous), center(PlotCoord::Copy(other.center)) {}

// Linux XP2 RVA 0x2be5400
bool CultureBombRecord::SamePlayer(const CultureBombRecord& other) const {
    return previous == other.previous;
}

// Linux XP2 RVA 0x2be55b0
CultureBombRecord* CultureBombRecord::UninitializedMove(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return std::uninitialized_move(first, last, out);
}

// Linux XP2 RVA 0x2be5560
CultureBombRecord* CultureBombRecord::MoveBackward(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return MoveBackwardGeneric(first, last, out);
}

// Linux XP2 RVA 0x2be5650
CultureBombRecord* CultureBombRecord::MoveBackwardGeneric(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return MoveBackwardChooser(first, last, out);
}

// Linux XP2 RVA 0x2be5660
CultureBombRecord* CultureBombRecord::MoveBackwardChooser(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return MoveBackwardImpl(first, last, out);
}

// Linux XP2 RVA 0x2be5670
CultureBombRecord* CultureBombRecord::MoveBackwardImpl(
    CultureBombRecord* first, CultureBombRecord* last, CultureBombRecord* out) {
    return std::move_backward(first, last, out);
}

void CultureBomb::BindImprovements() {
    world.culture_bomb = [this](PlotCoord center, bool capture) { DoCultureBombAt(center, capture); };
}

void CultureBomb::BindConstruction(found_city::Record& city, BuildingProduction& buildings) {
    buildings.culture_bomb_trigger = [this, &city](Id type) -> std::optional<bool> {
        const auto& culture = world.game.grants.players.at(city.key.owner).culture;
        bool capture;
        if (culture.IsBuildingCultureBombTrigger(type, &capture)) return capture;
        return std::nullopt;
    };
    buildings.culture_bomb = [this](Id index, bool capture) {
        if (const auto* plot = world.yields.map.GetPlot(index)) DoCultureBombAt(plot->location, capture);
    };
}

void CultureBomb::BindConstruction(found_city::Record& city, DistrictProduction& districts) {
    districts.culture_bomb = [this, &city, &districts](Id type, Id index) {
        const auto& culture = world.game.grants.players.at(city.key.owner).culture;
        bool capture;
        if (!culture.IsDistrictCultureBombTrigger(districts.player, type, &capture)) return;
        if (const auto* plot = world.yields.map.GetPlot(index)) DoCultureBombAt(plot->location, capture);
    };
}

// Linux XP2 RVA 0x2be4ab0
bool CultureBomb::AcquireCultureBombTile(found_city::Record& city, PlotCoord target, PlotCoord center) {
    const auto* p = world.yields.map.GetPlot(target);
    if (!p) return false;
    auto& plot = world.yields.plots.at(p->index);
    const Id previous = plot.owner;
    const Id owner = city.key.owner;
    const auto annex = [&] {
        world.game.AnnexPlot(city, target);
        // Without the improvement entry manager, founding only updates its own plot view.
        if (!world.game.grants.entry) {
            const auto& live = world.game.plots.at(p->index);
            plot.owner = static_cast<std::int8_t>(live.owner);
            plot.city_id = live.purchased ? live.purchased->id : initialization::none;
            plot.improvement = static_cast<std::int16_t>(live.improvement);
        }
    };
    if (previous == -1) {
        annex();
        return true;
    }
    auto* prior = world.CityAt(*p);
    const auto& player = world.game.grants.players.at(owner);
    const auto& religion = player.religion;
    auto& religions = world.game.religions;
    const Id majority = religion.GetReligionInMajorityOfCities(religions);
    const bool convert = player.culture.DoesCultureBombConvertsCity() && religion.HasCreatedReligion(religions) &&
                         prior && prior->faith.GetMajorityReligion() != majority;
    Id wonder = -1, improvement = -1;
    const Id district = plot.GetDistrictType();
    if (district != -1 || world.tiles.at(p->index).national_park) {
        if (plot.wonder != -1) {
            if (world.yields.IsWonderComplete(plot) || !prior) return false;
            wonder = plot.wonder;
            if (remove_wonder) remove_wonder(*prior, wonder);
            else prior->queue.RemoveBuilding(wonder);
        } else {
            if (district == -1 || plot.IsDistrictComplete() || !prior) return false;
            if (remove_district) remove_district(*prior, district);
            else {
                if (!prior->districts.world) throw std::logic_error("missing culture bomb district roster");
                prior->districts.RemoveDistrict(district);
            }
            if (dequeue_district) dequeue_district(*prior, district);
            else {
                city_transfer::CityRules local;
                auto* transfers = world.game.transfers;
                auto& rules = transfers ? transfers->city_rules.at(previous) : local;
                rules.RemoveDistrict(*prior, district);
            }
        }
        annex();
    } else if (plot.improvement != -1) {
        improvement = plot.improvement;
        const bool damaged = plot.pillaged;
        world.SetImprovementType(p, -1, -1, -1, false);
        annex();
        if (world.CanBuildImprovement(improvement, owner, -1, false)) {
            world.SetImprovementType(p, improvement, owner, -1, false);
            if (damaged) {
                if (!pillage) throw std::logic_error("culture bomb requires improvement pillage handler");
                pillage->SetImprovementPillaged(p, true, -1);
            }
            auto inputs = world.game.workers(city);
            inputs.city = city.key;
            city.citizens.ReallocateCitizens(city.city, inputs);
        }
    } else {
        annex();
    }
    if (convert) {
        const Id pressure = prior->faith.PressureNeededForMajority(majority);
        prior->faith.AddReligiousPressure(majority, add(pressure, pressure), -1, religions);
    }
    if (relations) {
        relations->relations.player(owner).ChangeNumTilesCultureBombed(previous, 1);
        relations->culture_bombed.Emit(city.key.owner, target, center, wonder, improvement, previous);
    } else if (change_tiles_bombed) change_tiles_bombed(owner, previous, 1);
    if (acquired) acquired(owner, target, center, wonder, improvement, previous);
    return true;
}

// Linux XP2 RVA 0x2be46c0
void CultureBomb::DoCultureBombAt(PlotCoord center, bool capture_owned) {
    const auto& map = world.yields.map;
    const auto* source = map.GetPlot(center);
    auto* city = source ? world.CityAt(*source) : nullptr;
    if (!city) return;
    const Id owner = city->key.owner;
    std::vector<CultureBombRecord> recipients;
    for (Id d = 0; d < 6; ++d) {
        const auto* target = map.GetAdjacentPlot(center, d);
        if (!target) continue;
        const Id previous = world.yields.plots.at(target->index).owner;
        if (previous == owner || (!capture_owned && previous != -1) ||
            map.GetPlotDistance(city->identity.location, target->location) > max_buy_range) continue;
        CultureBombRecord record;
        record.center = center;
        record.previous = previous;
        const auto found = std::ranges::find_if(recipients,
            [&](const auto& other) { return record.SamePlayer(other); });
        if (AcquireCultureBombTile(*city, target->location, center) && found == recipients.end())
            recipients.push_back(record);
    }
    if (notify) {
        for (const auto& record : recipients) notify(0x67fc6cfc, record.previous, record.center, owner);
    }
}

// Linux XP2 RVA 0x2bc9260
void World::SetImprovementOwner(const Plot& p, Id owner) {
    auto& old = game.plots.at(p.index).improvement_owner;
    if (old == owner) return;
    const auto sight = [&](Id player, Id delta) {
        const auto change = [&](Id plot) {
            if (auto* manager = game.grants.game.visibility) manager->ChangeVisibilityCount(player, plot, delta, -1, true);
            else if (visibility) visibility(player, plot, delta);
        };
        change(p.index);
        for (Id d = 0; d < 6; ++d) {
            if (const auto* q = yields.map.GetAdjacentPlot(p.location, d))
                change(q->index);
        }
    };
    if (old != -1) {
        sight(old, -1);
        players.at(old).RemoveImprovement(p.index);
        if (plot_report) plot_report(0xa625c726, p.location, old);
    }
    if (owner != -1 && yields.players.IsValid(owner)) {
        old = static_cast<std::int8_t>(owner);
        sight(owner, 1);
        players[owner].AddImprovement(p.index);
    } else {
        old = -1;
    }
    if (plot_report) plot_report(0xa625c726, p.location, old);
}

// Linux XP2 RVA 0x2a39130
void World::SetImprovementType(Id x, Id y, Id type, Id owner, Id direction, bool flag) {
    SetImprovementType(yields.map.GetPlot(x, y), type, owner, direction, flag);
}

// Linux XP2 RVA 0x2a39190
void World::SetImprovementType(const Plot* p, Id type, Id owner, Id direction, bool flag) {
    SetImprovementType(p, Parameters{type, owner, direction, flag});
}

// Linux XP2 RVA 0x2a3d150
bool World::RestoreVisibility(const Plot& p) const {
    const Id type = yields.plots.at(p.index).GetImprovementType();
    if (type == -1) return true;
    const auto& game_state = game.grants.game;
    const auto* sight = game_state.visibility;
    if (!sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    const Id observer = game_state.local_observer;
    if (sight->GetRevealedImprovementType(observer, p.index) == type && plot_report) {
        const auto state = sight->GetVisibility(observer).GetRevealedState(p.index);
        plot_report(0xf391d7b3, p.location, static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a3d210
bool World::RestoreVisibility() const {
    for (Hash i = 0; i < yields.map.GetPlotCount(); ++i)
        RestoreVisibility(*yields.map.GetPlot(Id(i)));
    return true;
}

// Linux XP2 RVA 0x2a3d260
bool World::SwapVisibility(Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const auto& game_state = game.grants.game;
    const Id observer = game_state.local_observer;
    const auto* sight = game_state.visibility;
    if (observer == previous || !sight) return true;
    const auto& current = sight->GetVisibility(observer);
    const auto& old = sight->GetVisibility(previous);
    for (Hash i = 0; i < yields.map.GetPlotCount(); ++i) {
        const Id type = sight->GetRevealedImprovementType(observer, Id(i));
        const Id before = sight->GetRevealedImprovementType(previous, Id(i));
        if (type == -1 && before == -1) continue;
        const auto old_state = old.GetRevealedState(i);
        const auto state = current.GetRevealedState(i);
        if ((before != type || old_state != state) && plot_report)
            plot_report(0xf391d7b3, yields.map.GetPlotXY(Id(i)), static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a39380
bool World::RestoreVisualState(const Plot& p) {
    const Id type = yields.plots.at(p.index).improvement;
    if (type == -1) return true;
    auto& setup = game.grants.game;
    if (!setup.visibility_disabled && plot_report)
        plot_report(0xe5b20b82, p.location, game.plots.at(p.index).improvement_owner);
    auto* sight = setup.visibility;
    if (!sight) return true;
    for (Id player : setup.lists.alive) {
        if (sight->GetVisibility(player).IsRevealed(p.location))
            sight->SetRevealedImprovementType(player, p.index, type);
    }
    sight->SetRevealedImprovementType(1000, p.index, type);
    const Id local = setup.local_observer;
    if (!sight->AreVisibilityUpdateMessagesDisabled() &&
        sight->GetRevealedImprovementType(local, p.index) == type && plot_report) {
        const auto state = sight->GetVisibility(local).GetRevealedState(p.index);
        plot_report(0xf391d7b3, p.location, static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a391d0
void World::SetImprovementType(const Plot* p, const Parameters& params) {
    if (!p) return;
    auto& plot = yields.plots.at(p->index);
    const Id old = plot.improvement;
    if (old == params.type) return;
    auto& city_plot = game.plots.at(p->index);
    auto& tile = tiles.at(p->index);
    const auto area = areas.find(tile.area);
    const auto write = [&](Id type) {
        tile.visibility_count.reset();
        city_plot.improvement = plot.improvement = static_cast<std::int16_t>(type);
        plot.pillaged = false;
    };
    if (old != -1) {
        const bool pillaged = plot.pillaged;
        if (area != areas.end()) area->second.ChangeImprovementCount(old, -1);
        const Id previous = city_plot.improvement_owner;
        SetImprovementOwner(*p, -1);
        write(-1);
        auto& signals = game.grants.game.GetSignals();
        if (signals.build == this) signals.improvement_destroyed.Emit(p, previous, old, pillaged);
        else if (plot.owner != -1 && State(plot.owner).stock)
            OnImprovementDestroyed(plot.owner, p, previous, old, pillaged);
        if (destroyed) destroyed(*p, previous, old, pillaged);
        if (!game.grants.game.visibility_disabled && plot_report)
            plot_report(0xb1a27578, p->location, previous);
    }
    write(params.type);
    if (params.type == -1) return;
    tile.SetDirection(params.direction, true);
    if (area != areas.end()) area->second.ChangeImprovementCount(params.type, 1);
    if (city_plot.improvement_owner != params.owner) SetImprovementOwner(*p, params.owner);
    auto& signals = game.grants.game.GetSignals();
    if (signals.build == this) signals.improvement_constructed.Emit(p, params);
    else if (plot.owner != -1 && State(plot.owner).stock)
        OnImprovementConstructed(plot.owner, p, params);
    for (const auto& boost : boosts) OnImprovementConstructed(*p, params.type, boost);
    if (constructed) constructed(*p, params);
    RestoreVisualState(*p);
    if (economy) economy->manager.CalculateResourceMonopolies();
    else if (calculate_monopolies) calculate_monopolies();
}

// Linux XP2 RVA 0x20deef0
Id GetBuildCharges(const StartingUnit& unit) {
    return unit.build_charges;
}

// Linux XP2 RVA 0x2d81920
void SetBuildCharges(StartingUnit& unit, Id value) {
    unit.build_charges = value;
}

// Linux XP2 RVA 0x2c28ae0
void ChangeBuildCharges(StartingUnit& unit, Id delta, ops::Effects& effects) {
    const Id old = unit.build_charges;
    unit.build_charges = std::max(0, add(old, delta));
    if (delta) effects.Send(unit.owner, unit.id,
        {static_cast<ops::EventType>(0xb2176dc4), 0, unit.build_charges, old});
}

// Linux XP2 RVA 0x2dc2200
BuildImprovement::BuildImprovement(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc3950
Hash BuildImprovement::GetOperationHash() {
    return 0x1d60e778;
}

// Linux XP2 RVA 0x2dc3740
Id BuildImprovement::GetRequestImprovementType(const ops::Request& request) {
    return request.parameters ? request.parameters->improvement : -1;
}

// Linux XP2 RVA 0x2dc3760
void BuildImprovement::SetAsRequestImprovementType(ops::Request* request, Id type) const {
    if (!request) return;
    if (!request->parameters) request->parameters = MakeParameters();
    request->parameters->improvement = type;
}

// Linux XP2 RVA 0x2dc37f0
bool BuildImprovement::MakeRequest(const ops::Context& context, Id type, ops::Request& request) {
    for (auto [id, handler] : context.handlers) {
        if (const auto* builder = dynamic_cast<const BuildImprovement*>(handler);
            builder && builder->hash == GetOperationHash()) {
            request.runtime_id = id;
            request.parameters = builder->MakeParameters();
            builder->SetAsRequestImprovementType(&request, type);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dc31b0
Id BuildImprovement::GetBestValidImprovement(const Plot& p, const StartingUnit& unit, Id player) const {
    const auto& plot = world.yields.plots.at(p.index);
    if (plot.improvement != -1 || plot.GetDistrictType() != -1 || !world.CityAt(p)) return -1;
    if (world.city_build_ai) {
        const Id choice = world.city_build_ai(p, unit, true);
        if (choice != -1) return choice;
    }
    for (Id type = 0; valid(world.definitions, type); ++type) {
        if (world.definitions[type].buildable && world.CanHaveImprovement(p, type, player, false))
            return type;
    }
    return -1;
}

// Local adapter for the operation manager, which supplies no preview result map.
bool BuildImprovement::CanStart(const ops::Manager& manager, const ops::Operation& op,
                                std::optional<PlotCoord> location, bool visible_only) const {
    return CanStart(manager, op, location, visible_only, nullptr);
}

// Common suffix of the two explicit improvement previews.
void World::Describe(const Plot& p, Id type, Description& result) const {
    const auto& def = yields.defs.improvements.at(type);
    const Id yield = yields.defs.types.NameToYieldType(def.appeal_yield);
    if (valid(yields.defs.yields, yield)) {
        const Id product = Id(Hash(yields.GetAppeal(p)) * Hash(def.appeal_percent) * 256u);
        const Id amount = (product / 100) >> 8;
        if (amount > 0) {
            result.yields.push_back({yield, amount});
            result.last_yield_from_appeal = true;
        }
    }
    const auto& row = definitions.at(type);
    if (Id housing = row.housing.GetHousing(); housing > 0) {
        const Id tiles = row.housing.GetTilesRequired();
        if (tiles > 0) result.housing = float(housing) / float(tiles);
        else result.housing = housing;
    }
    if (row.defense_modifier > 0) result.defense = row.defense_modifier;
    // XP2 sends the defense value again when GrantFortification is nonzero.
    if (row.fortification != 0) result.fortification = row.defense_modifier;
    if (row.air_slots > 0) result.air_slots = row.air_slots;
}

// Linux XP2 RVA 0x2dc2230
bool BuildImprovement::CanStart(const ops::Manager& manager, const ops::Operation& op,
                                std::optional<PlotCoord> location, bool visible_only, Preview* out) const {
    const auto owner = manager.context.owner;
    const auto& unit = world.game.grants.players.at(owner).units.at(manager.context.unit_id);
    if (GetBuildCharges(unit) <= 0 || !manager.unit.CanMove() || !location) return false;
    const auto* p = world.yields.map.GetPlot(*location);
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (world.HasFallout(p->index) && !world.CanWorkFallout(plot.owner, p->index)) return false;
    const Id key = op.parameters ? op.parameters->improvement : -1;
    const Id type = world.GetImprovementReference(key);
    if (type != -1 && world.definitions.at(type).IsBuildOnAdjacentPlot()) return false;
    if (visible_only) return true;
    const auto drought = world.yields.climate.GetActiveDroughtTypeAtPlot(p->index);
    if (drought != -1 && world.IsDroughtRelatedImprovement(drought, key)) {
        if (out) out->drought = true;
        return false;
    }
    const auto matches = [&](const Improvement& definition) {
        return std::ranges::any_of(definition.units,
            [&](const BuildUnit& r) { return world.MatchesUnit(r, unit.type); });
    };
    if (type == -1) {
        if (!out) return false;
        out->candidates.clear();
        for (Id i = 0; valid(world.definitions, i); ++i) {
            const auto& row = world.definitions[i];
            if (world.Prerequisites(owner, row.tech, row.civic) && matches(row) && !row.IsBuildOnAdjacentPlot() &&
                world.CanBuildImprovement(i, owner, unit.type, false)) out->candidates.push_back(i);
        }
        out->best = GetBestValidImprovement(*p, unit, owner);
        return !out->candidates.empty();
    }
    const auto& row = world.definitions.at(type);
    if (out) {
        for (Id i = 0; valid(world.yields.defs.yields, i); ++i) {
            std::vector<plot_yield::Contribution> contributions;
            const auto amount = world.yields.GetYieldFrom(key, i, p, &contributions);
            if (amount > 0) out->yields.push_back({i, amount});
        }
        const Id resource = world.yields.GetVisibleResource(owner, plot.resource);
        if (valid(world.yields.defs.resources, resource) &&
            world.Prerequisites(owner, world.yields.defs.resources[resource].tech, -1) &&
            valid(world.consumption, resource) && world.consumption[resource] &&
            world.CanHaveImprovement(*p, key, owner, false)) {
            const Id rate = world.consumption[resource]->improved_rate;
            if (rate > 0) {
                out->extraction = rate;
                out->resource = resource;
            }
        }
        world.Describe(*p, type, *out);
        if (row.mode != Mode::ordinary && valid(world.yields.defs.resources, plot.resource)) {
            const auto it = world.resource_effects.find({row.mode, plot.resource});
            if (it != world.resource_effects.end()) out->resource_effect = it->second;
        }
    }
    if (!world.Prerequisites(owner, row.tech, -1)) {
        if (out) out->missing_tech = row.tech;
        return false;
    }
    if (!world.Prerequisites(owner, -1, row.civic)) {
        if (out) out->missing_civic = row.civic;
        return false;
    }
    if (unit.IsGreatPerson()) {
        if (world.used_great_person_charges(unit)) {
            if (out) out->used_action = true;
            return false;
        }
        if (out) out->will_retire = true;
    }
    if (row.mode != Mode::ordinary && world.EconomicMode(owner)) {
        if (row.mode == Mode::industry && !world.CanCreateIndustryAt(owner, key, p, out)) return false;
        if (row.mode == Mode::corporation && !world.CanFoundCorporationAt(owner, key, p, out)) {
            // The failure branch retests the requested mode even on an existing industry.
            if (out) out->needs_industry = true;
            return false;
        }
    }
    return matches(row) && world.CanHaveImprovement(*p, type, owner, false);
}

// Linux XP2 RVA 0x290b9f0
const visibility::Instance* World::GetLocalPlayerVisibility() const {
    const auto& setup = game.grants.game;
    Id player = setup.processor.local_player;
    if (player == -1) player = setup.local_observer;
    return setup.visibility ? &setup.visibility->GetVisibility(player) : nullptr;
}

// Shared report sequence in the operation handlers.
void World::ReportObserver(ops::Manager& manager, const StartingUnit& unit) const {
    const Id observer = game.grants.game.local_observer;
    const auto location = unit.operations.location;
    if (observer == unit.owner || observer == 1000)
        manager.Send({ops::EventType(0xb6b48d9c), 0, location.x, location.y});
}

void World::ReportBuild(ops::Manager& manager, StartingUnit& unit) const {
    const auto* local = GetLocalPlayerVisibility();
    if (!local || !game.grants.game.visibility->effects.team_visibility) return;
    const TurnUnit view{manager.unit, unit.health, unit.operations, {}, nullptr,
                        unit.operations.location, unit.type};
    if (local->IsVisible(&view)) manager.Send({ops::EventType(0x981a9186), 0xe74dc69d});
}

// Linux XP2 RVA 0x2dc32f0
void BuildImprovement::Start(ops::Manager& manager, const ops::Node& node, ops::StartData& data) const {
    const auto owner = manager.context.owner;
    auto& grants = world.game.grants;
    auto& player = grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Build Improvement requires the live unit and operation queue");
    world.ReportObserver(manager, unit);
    const Id type = world.GetImprovementReference(node.parameters ? node.parameters->improvement : -1);
    if (type != -1) {
        const auto& row = world.definitions.at(type);
        const auto& map = world.yields.map;
        const auto* p = map.GetPlot(unit.operations.location);
        if (!p) throw std::invalid_argument("Build Improvement requires a placed unit");
        world.SetImprovementType(p, type, owner, -1, false);
        bool capture_owned;
        if (player.culture.IsImprovementCultureBombTrigger(type, &capture_owned))
            world.culture_bomb(unit.operations.location, capture_owned);
        manager.Send({ops::EventType::started, hash, type});
        world.ReportBuild(manager, unit);
        const auto* source = map.GetPlot(unit.operations.location);
        if (!source) throw std::invalid_argument("Build Improvement requires a placed unit");
        (void)world.yields.GetVisibleResource(owner, world.yields.plots.at(source->index).resource);
        if (row.fortification > 0) {
            for (auto occupant : grants.occupants.GetUnits(unit.operations.location, 0)) {
                auto& other = grants.players.at(occupant.owner).units.at(occupant.id);
                fortify::SetFortifyTurns(other.operations, row.fortification);
                manager.effects.Send(other.owner, other.id, {static_cast<ops::EventType>(0xf90fc0eb)});
            }
        }
        if (const auto* current = map.GetPlot(unit.operations.location)) {
            if (auto* city = world.CityAt(*current)) {
                auto inputs = world.game.workers(*city);
                inputs.city = city->key;
                city->citizens.ReallocateCitizens(city->city, inputs);
                if (world.city_report) world.city_report(0xe808a01e, city->key);
            }
        }
        const auto match = std::ranges::find_if(row.units,
            [&](const BuildUnit& r) { return world.MatchesUnit(r, unit.type); });
        if (match == row.units.end() || match->consumes_charge) ChangeBuildCharges(unit, -1, manager.effects);
        if (GetBuildCharges(unit) > 0 || (!manager.unit.embarked && fortify::IsCombat(manager.unit))) {
            player.movement.FinishUnitMoves(unit.id, grants.reports);
        } else {
            manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
            world.game.DelayedDestroy(&unit);
        }
        data.action = true;
    }
    data.remove = true;
}

} // namespace c6::builder

namespace c6 {

// Linux XP2 RVA 0x2dc3a30
unit_operations::BuildParameters* builder::BuildImprovement::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::BuildParameters*>(parameters);
}

// Linux XP2 RVA 0x2dc3a40
const unit_operations::BuildParameters* builder::BuildImprovement::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::BuildParameters*>(parameters);
}

}  // namespace c6

namespace c6::builder {

// XP2 pending 0x2200f00
void Improvement::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200f00: push   r14
    0x2200f02: push   rbx
    0x2200f03: push   rax
    0x2200f04: mov    rbx,rsi
    0x2200f07: mov    r14,rdi
    0x2200f0a: lea    rdi,[r14+0x20]
    0x2200f0e: test   rbx,rbx
    0x2200f11: je     2200f25
    0x2200f13: mov    rsi,rbx
    0x2200f16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200f1b: mov    rdi,rbx
    0x2200f1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2200f23: jmp    2200f2c
    0x2200f25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2200f2a: xor    eax,eax
    0x2200f2c: mov    DWORD PTR [r14+0x18],eax
    0x2200f30: add    rsp,0x8
    0x2200f34: pop    rbx
    0x2200f35: pop    r14
    0x2200f37: ret
    */
    ::xp2::unimplemented(0x2200f00);
}

// XP2 pending 0x223d5a0
void Improvement::Construct() {
    /* XP2 assembly
    0x223d5a0: push   r14
    0x223d5a2: push   rbx
    0x223d5a3: push   rax
    0x223d5a4: mov    rbx,rdi
    0x223d5a7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d5ac: mov    rax,QWORD PTR [rip+0x18da7ed]        # 3b17da0 <vtable for GameCore::Definition::Improvement_XP2+0xf20b8>
    0x223d5b3: add    rax,0x10
    0x223d5b7: mov    QWORD PTR [rbx],rax
    0x223d5ba: lea    rdi,[rbx+0x20]
    0x223d5be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d5c3: add    rsp,0x8
    0x223d5c7: pop    rbx
    0x223d5c8: pop    r14
    0x223d5ca: ret
    0x223d5cb: mov    r14,rax
    0x223d5ce: mov    rdi,rbx
    0x223d5d1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d5d6: mov    rdi,r14
    0x223d5d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223d5a0);
}

// XP2 pending 0x223d5e0
void Improvement::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d5e0: mov    DWORD PTR [rdi+0x10],esi
    0x223d5e3: ret
    */
    ::xp2::unimplemented(0x223d5e0);
}

// XP2 pending 0x223d5f0
void Improvement::SetIsAllowImpassableMovement(bool allowImpassableMovement) {
    /* XP2 assembly
    0x223d5f0: mov    al,BYTE PTR [rdi+0x28]
    0x223d5f3: and    al,0xfe
    0x223d5f5: or     al,sil
    0x223d5f8: mov    BYTE PTR [rdi+0x28],al
    0x223d5fb: ret
    */
    ::xp2::unimplemented(0x223d5f0);
}

// XP2 pending 0x223d600
void Improvement::SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot) {
    /* XP2 assembly
    0x223d600: mov    al,BYTE PTR [rdi+0x28]
    0x223d603: add    sil,sil
    0x223d606: and    al,0xfd
    0x223d608: or     al,sil
    0x223d60b: mov    BYTE PTR [rdi+0x28],al
    0x223d60e: ret
    */
    ::xp2::unimplemented(0x223d600);
}

// XP2 pending 0x223d610
void Improvement::SetIsDisasterResistant(bool disasterResistant) {
    /* XP2 assembly
    0x223d610: mov    al,BYTE PTR [rdi+0x28]
    0x223d613: shl    sil,0x2
    0x223d617: and    al,0xfb
    0x223d619: or     al,sil
    0x223d61c: mov    BYTE PTR [rdi+0x28],al
    0x223d61f: ret
    */
    ::xp2::unimplemented(0x223d610);
}

// XP2 pending 0x223d620
void Improvement::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x223d620: mov    al,BYTE PTR [rdi+0x28]
    0x223d623: shl    sil,0x3
    0x223d627: and    al,0xf7
    0x223d629: or     al,sil
    0x223d62c: mov    BYTE PTR [rdi+0x28],al
    0x223d62f: ret
    */
    ::xp2::unimplemented(0x223d620);
}

// XP2 pending 0x227d9d0
// XP2 pending 0x227da00
void Improvement::Destruct() {
    /* XP2 assembly
    0x227d9d0: push   rbx
    0x227d9d1: mov    rbx,rdi
    0x227d9d4: mov    rax,QWORD PTR [rip+0x189a3c5]        # 3b17da0 <vtable for GameCore::Definition::Improvement_XP2+0xf20b8>
    0x227d9db: add    rax,0x10
    0x227d9df: mov    QWORD PTR [rbx],rax
    0x227d9e2: lea    rdi,[rbx+0x20]
    0x227d9e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d9eb: mov    rdi,rbx
    0x227d9ee: pop    rbx
    0x227d9ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227da00: push   rbx
    0x227da01: mov    rbx,rdi
    0x227da04: call   1e46850 <GameCore::Definition::Improvement_XP2::~Improvement_XP2()@plt>
    0x227da09: mov    rdi,rbx
    0x227da0c: pop    rbx
    0x227da0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d9d0);
}

// XP2 pending 0x22e0c10
void Improvement::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e0c10: mov    DWORD PTR [rdi+0x14],esi
    0x22e0c13: ret
    */
    ::xp2::unimplemented(0x22e0c10);
}

// XP2 pending 0x231cbb0
void Improvement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cbb0: push   r14
    0x231cbb2: push   rbx
    0x231cbb3: push   rax
    0x231cbb4: mov    r14,rsi
    0x231cbb7: mov    rbx,rdi
    0x231cbba: call   1ee6930 <GameCore::Definition::Improvement_XP2::GetTypeName() const@plt>
    0x231cbbf: mov    rdi,rbx
    0x231cbc2: mov    rsi,r14
    0x231cbc5: mov    rdx,rax
    0x231cbc8: add    rsp,0x8
    0x231cbcc: pop    rbx
    0x231cbcd: pop    r14
    0x231cbcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cbb0);
}

// XP2 pending 0x231cbe0
const char * Improvement::GetTypeName() const {
    /* XP2 assembly
    0x231cbe0: add    rdi,0x20
    0x231cbe4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231cbe0);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x28bcf70
void Parameters::Construct() {
    /* XP2 assembly
    0x28bcf70: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x28bcf77: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x28bcf7e: mov    BYTE PTR [rdi+0xc],0x0
    0x28bcf82: ret
    */
    ::xp2::unimplemented(0x28bcf70);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2a39530
void World::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    /* XP2 assembly
    0x2a39530: push   rbp
    0x2a39531: push   r15
    0x2a39533: push   r14
    0x2a39535: push   rbx
    0x2a39536: push   rax
    0x2a39537: mov    r14d,r8d
    0x2a3953a: mov    r15d,ecx
    0x2a3953d: mov    ebx,edx
    0x2a3953f: mov    ebp,esi
    0x2a39541: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2a39546: mov    rcx,QWORD PTR [rax]
    0x2a39549: mov    rdi,rax
    0x2a3954c: mov    esi,ebp
    0x2a3954e: mov    edx,ebx
    0x2a39550: call   QWORD PTR [rcx+0x60]
    0x2a39553: mov    rsi,rax
    0x2a39556: mov    edx,r15d
    0x2a39559: mov    ecx,r14d
    0x2a3955c: add    rsp,0x8
    0x2a39560: pop    rbx
    0x2a39561: pop    r14
    0x2a39563: pop    r15
    0x2a39565: pop    rbp
    0x2a39566: jmp    1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    */
    ::xp2::unimplemented(0x2a39530);
}

// XP2 pending 0x2a3d000
int World::GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2a3d000: push   rbp
    0x2a3d001: push   r15
    0x2a3d003: push   r14
    0x2a3d005: push   r13
    0x2a3d007: push   r12
    0x2a3d009: push   rbx
    0x2a3d00a: push   rax
    0x2a3d00b: mov    r15d,ecx
    0x2a3d00e: mov    r13d,edx
    0x2a3d011: mov    DWORD PTR [rsp+0x4],esi
    0x2a3d015: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3d01a: mov    rbx,rax
    0x2a3d01d: mov    rdi,rbx
    0x2a3d020: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d025: xor    r12d,r12d
    0x2a3d028: test   eax,eax
    0x2a3d02a: jle    2a3d091
    0x2a3d02c: xor    ebp,ebp
    0x2a3d02e: xchg   ax,ax
    0x2a3d030: mov    rax,QWORD PTR [rbx]
    0x2a3d033: mov    rdi,rbx
    0x2a3d036: mov    esi,ebp
    0x2a3d038: call   QWORD PTR [rax+0x58]
    0x2a3d03b: mov    r14,rax
    0x2a3d03e: cmp    r13d,0xffffffff
    0x2a3d042: je     2a3d051
    0x2a3d044: mov    rdi,r14
    0x2a3d047: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2a3d04c: cmp    eax,r13d
    0x2a3d04f: jne    2a3d082
    0x2a3d051: cmp    r15d,0xffffffff
    0x2a3d055: je     2a3d06e
    0x2a3d057: mov    rdi,r14
    0x2a3d05a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2a3d05f: mov    edi,r13d
    0x2a3d062: mov    esi,eax
    0x2a3d064: call   1fb8520 <GameCore::Map::Resource::Manager::GetVisibleResource(GameCore::PlayerTypes, GameCore::ResourceTypes)@plt>
    0x2a3d069: cmp    eax,r15d
    0x2a3d06c: jne    2a3d082
    0x2a3d06e: mov    rdi,r14
    0x2a3d071: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2a3d076: xor    ecx,ecx
    0x2a3d078: cmp    eax,DWORD PTR [rsp+0x4]
    0x2a3d07c: sete   cl
    0x2a3d07f: add    r12d,ecx
    0x2a3d082: add    ebp,0x1
    0x2a3d085: mov    rdi,rbx
    0x2a3d088: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d08d: cmp    ebp,eax
    0x2a3d08f: jl     2a3d030
    0x2a3d091: mov    eax,r12d
    0x2a3d094: add    rsp,0x8
    0x2a3d098: pop    rbx
    0x2a3d099: pop    r12
    0x2a3d09b: pop    r13
    0x2a3d09d: pop    r14
    0x2a3d09f: pop    r15
    0x2a3d0a1: pop    rbp
    0x2a3d0a2: ret
    */
    ::xp2::unimplemented(0x2a3d000);
}

// XP2 pending 0x2a3d100
bool World::RestoreVisualState() {
    /* XP2 assembly
    0x2a3d100: push   rbp
    0x2a3d101: push   rbx
    0x2a3d102: push   rax
    0x2a3d103: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a3d108: mov    rbx,rax
    0x2a3d10b: mov    rdi,rbx
    0x2a3d10e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d113: test   eax,eax
    0x2a3d115: jle    2a3d142
    0x2a3d117: xor    ebp,ebp
    0x2a3d119: nop    DWORD PTR [rax+0x0]
    0x2a3d120: mov    rax,QWORD PTR [rbx]
    0x2a3d123: mov    rdi,rbx
    0x2a3d126: mov    esi,ebp
    0x2a3d128: call   QWORD PTR [rax+0x58]
    0x2a3d12b: mov    rsi,rax
    0x2a3d12e: call   1eda000 <GameCore::Map::Improvement::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*)@plt>
    0x2a3d133: add    ebp,0x1
    0x2a3d136: mov    rdi,rbx
    0x2a3d139: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2a3d13e: cmp    ebp,eax
    0x2a3d140: jl     2a3d120
    0x2a3d142: mov    al,0x1
    0x2a3d144: add    rsp,0x8
    0x2a3d148: pop    rbx
    0x2a3d149: pop    rbp
    0x2a3d14a: ret
    */
    ::xp2::unimplemented(0x2a3d100);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2b1cf00
void Player::Destruct() {
    /* XP2 assembly
    0x2b1cf00: push   rbx
    0x2b1cf01: mov    rbx,rdi
    0x2b1cf04: lea    rdi,[rbx+0xd8]
    0x2b1cf0b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b1cf10: lea    rdi,[rbx+0xc0]
    0x2b1cf17: call   1e6a8f0 <FAutoVariable<unsigned int, GameCore::Player::Improvements>::~FAutoVariable()@plt>
    0x2b1cf1c: lea    rdi,[rbx+0x98]
    0x2b1cf23: call   1e5a870 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Improvements>::~FAutoVariable()@plt>
    0x2b1cf28: mov    rdi,rbx
    0x2b1cf2b: pop    rbx
    0x2b1cf2c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b1cf00);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2dc2090
GameCore::UnitOperationTypes BuildImprovement::GetOperationType() {
    /* XP2 assembly
    0x2dc2090: push   r14
    0x2dc2092: push   rbx
    0x2dc2093: push   rax
    0x2dc2094: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc2099: mov    rbx,rax
    0x2dc209c: mov    rax,QWORD PTR [rbx]
    0x2dc209f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc20a6: call   1ec20d0 <GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash()@plt>
    0x2dc20ab: mov    rdi,rbx
    0x2dc20ae: mov    esi,eax
    0x2dc20b0: mov    rax,r14
    0x2dc20b3: add    rsp,0x8
    0x2dc20b7: pop    rbx
    0x2dc20b8: pop    r14
    0x2dc20ba: jmp    rax
    */
    ::xp2::unimplemented(0x2dc2090);
}

// XP2 pending 0x2dc3a10
void BuildImprovement::Destruct() {
    /* XP2 assembly
    0x2dc3a10: push   rbx
    0x2dc3a11: mov    rbx,rdi
    0x2dc3a14: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc3a19: mov    rdi,rbx
    0x2dc3a1c: pop    rbx
    0x2dc3a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc3a10);
}

// XP2 pending 0x2dc2180
bool BuildImprovement::ClassParameters::Write(::xp2::Type<"Data::TypedVariantMap"> & kParameters) const {
    /* XP2 assembly
    0x2dc2180: push   rax
    0x2dc2181: mov    rax,rsi
    0x2dc2184: mov    rcx,QWORD PTR [rax]
    0x2dc2187: mov    edx,DWORD PTR [rdi+0xc]
    0x2dc218a: mov    esi,0xcbcb6fb5
    0x2dc218f: mov    rdi,rax
    0x2dc2192: call   QWORD PTR [rcx+0x98]
    0x2dc2198: mov    al,0x1
    0x2dc219a: pop    rcx
    0x2dc219b: ret
    */
    ::xp2::unimplemented(0x2dc2180);
}

// XP2 pending 0x2dc21a0
std::string BuildImprovement::ClassParameters::toString() const {
    /* XP2 assembly
    0x2dc21a0: push   rbp
    0x2dc21a1: push   r14
    0x2dc21a3: push   rbx
    0x2dc21a4: mov    r14,rsi
    0x2dc21a7: mov    rbx,rdi
    0x2dc21aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dc21af: mov    esi,0x80
    0x2dc21b4: mov    rdi,rbx
    0x2dc21b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dc21bc: mov    ebp,DWORD PTR [r14+0xc]
    0x2dc21c0: mov    edi,ebp
    0x2dc21c2: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2dc21c7: mov    rcx,rax
    0x2dc21ca: mov    r8d,DWORD PTR [r14+0x8]
    0x2dc21ce: lea    rsi,[rip+0x1d2d8e]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2dc21d5: xor    eax,eax
    0x2dc21d7: mov    rdi,rbx
    0x2dc21da: mov    edx,ebp
    0x2dc21dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dc21e1: mov    rax,rbx
    0x2dc21e4: pop    rbx
    0x2dc21e5: pop    r14
    0x2dc21e7: pop    rbp
    0x2dc21e8: ret
    0x2dc21e9: mov    rbp,rax
    0x2dc21ec: mov    rdi,rbx
    0x2dc21ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dc21f4: mov    rdi,rbp
    0x2dc21f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dc21a0);
}

// XP2 pending 0x2dc3960
BuildImprovement::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2dc3960: push   rbx
    0x2dc3961: mov    rbx,rdi
    0x2dc3964: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2dc3969: mov    rax,QWORD PTR [rip+0xd5afe8]        # 3b1e958 <vtable for GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters+0x1b548>
    0x2dc3970: add    rax,0x10
    0x2dc3974: mov    QWORD PTR [rbx],rax
    0x2dc3977: pop    rbx
    0x2dc3978: ret
    */
    ::xp2::unimplemented(0x2dc3960);
}

// XP2 pending 0x2dc39f0
BuildImprovement::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2dc39f0: push   rbx
    0x2dc39f1: mov    rbx,rdi
    0x2dc39f4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2dc39f9: mov    rdi,rbx
    0x2dc39fc: pop    rbx
    0x2dc39fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc39f0);
}

} // namespace c6::builder
