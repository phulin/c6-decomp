#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Unit/Operations/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/Builder/Placement.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1ce00
Improvements::Improvements(const Instance*) {}

} // namespace GameCore::Player

namespace Simulation::Builder {

namespace {

namespace ops = SkipTurn;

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
bool neighbor(const GameCore::Map::Improvement::Yields& rules, const Plot& p, Predicate matches) {
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p.location, d);
        if (q && matches(rules.plots.at(q->index))) return true;
    }
    return false;
}

bool adjacent_required(const GameCore::Definition::Improvement_XP2& row) {
    return !row.adjacent_resource_rows.empty() || row.sea_resource || row.bonus_or_luxury || row.luxury;
}

} // namespace

}

namespace GameCore::Map::Improvement {

Builder::Builder(GameCore::City::Placement& game, Yields& yields)
    : game(game), yields(yields), tiles(yields.map.GetPlotCount()) {}

bool Builder::HasFallout(Simulation::Builder::Id plot) const {
    if (const auto* registry = game.grants.game.components)
        if (const auto* live = GameCore::Game::Fallout::Manager::Get(*registry))
            return live->HasFallout(plot);
    return fallout ? fallout->HasFallout(plot) : tiles.at(plot).fallout;
}

bool Builder::CanWorkFallout(Simulation::Builder::Id player, Simulation::Builder::Id plot) const {
    return cleanup && cleanup->IsAllowedToWorkFallout(player, plot);
}

const GameCore::Player::Improvements& Builder::State(Simulation::Builder::Id id) const {
    static const GameCore::Player::Improvements empty{};
    auto it = players.find(id);
    return it != players.end() ? it->second : empty;
}

GameCore::City::Instance* Builder::CityAt(const Simulation::Builder::Plot& p) const {
    const auto& plot = yields.plots.at(p.index);
    const auto player = game.players.find(plot.owner);
    if (player == game.players.end()) return nullptr;
    auto& cities = player->second.cities;
    auto it = cities.find(plot.city_id);
    return it == cities.end() ? nullptr : &it->second;
}

bool Builder::Prerequisites(Simulation::Builder::Id player, Simulation::Builder::Id tech, Simulation::Builder::Id civic) const {
    if (tech == -1 && civic == -1) return true;
    if (player == -1) return false;
    const auto& state = game.grants.players.at(player);
    return (tech == -1 || state.techs.HasTech(game.grants.techs, tech)) &&
           (civic == -1 || state.culture.HasCivic(game.grants.civics, civic));
}

bool Builder::MatchesUnit(const Simulation::Builder::BuildUnit& row, Simulation::Builder::Id unit) const {
    const auto& types = game.grants.types;
    return Simulation::Builder::valid(types, row.unit) && Simulation::Builder::valid(types, unit) && types[row.unit].hash == types[unit].hash;
}

bool Builder::Compatible(Simulation::Builder::Id type, Simulation::Builder::Id resource) const {
    return resource != -1 && Simulation::Builder::valid(definitions, type) &&
           std::ranges::any_of(definitions[type].resources,
               [resource](const Simulation::Builder::Resource& r) { return r.type == resource; });
}

// Linux XP2 RVA 0x2dc3150
Simulation::Builder::Id Builder::GetImprovementReference(Simulation::Builder::Id key) const {
    const auto& rows = yields.defs.improvements;
    const Simulation::Builder::Hash value = static_cast<Simulation::Builder::Hash>(key);
    if (value < 0x800) return Simulation::Builder::valid(rows, key) ? key : -1;
    if (key != -1) {
        for (auto i = rows.size(); i; --i) {
            if (rows[i - 1].hash == value) return static_cast<Simulation::Builder::Id>(i - 1);
        }
    }
    return -1;
}

bool Builder::IsDroughtRelatedImprovement(Simulation::Builder::Id event, Simulation::Builder::Id type) const {
    if (drought_improvements.empty())
        return Simulation::Weather::PillagesImprovement(RandomEventTypes{event}, ImprovementTypes{type});
    const auto it = drought_improvements.find(event);
    return it != drought_improvements.end() && Simulation::Builder::contains(it->second, type);
}

// Linux XP2 RVA 0x2a397f0
bool Builder::CanEverHave(Simulation::Builder::Id type, Simulation::Builder::Id player) const {
    if (player == -1 || !Simulation::Builder::valid(definitions, type)) return false;
    const auto trait = definitions[type].trait;
    if (trait == -1) return true;
    const auto* who = yields.players.GetValidPlayer(player);
    return who && who->civilization_traits && who->leader_traits &&
           (Simulation::Builder::contains(*who->civilization_traits, trait) || Simulation::Builder::contains(*who->leader_traits, trait));
}

} // namespace GameCore::Map::Improvement

namespace Simulation::Builder {

static bool has_grant(const GameCore::Map::Improvement::Builder& world, Id player, Id type) {
    if (static_cast<Hash>(player) > Initialization::Initializer::scratch_id) return false;
    auto* instance = world.game.grants.game.GetPlayer(player);
    return instance && instance->GetSpecialAllowedImprovement(GameCore::ImprovementTypes(type));
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3b270
bool Builder::CanBuildImprovement(Simulation::Builder::Id type, Simulation::Builder::Id player, Simulation::Builder::Id unit, bool check_unit) const {
    if (!Simulation::Builder::valid(definitions, type)) return false;
    const auto& state = State(player);
    if (player != -1 && !state.allowed.contains(type) && !Simulation::Builder::has_grant(*this, player, type) &&
        !std::ranges::any_of(state.city_allowed, [type](const auto& c) { return c.second.contains(type); })
        && !CanEverHave(type, player)) return false;
    if (!check_unit) return true;
    for (const auto& row : definitions[type].units) {
        if (!Simulation::Builder::valid(game.grants.types, row.unit)) continue;
        // A concrete unit returns on the first resolved reference, even on mismatch.
        if (unit != -1) return unit == row.unit;
        if (state.trainable.contains(row.unit) || game.grants.players.at(player).Find(row.unit)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca5a0
Simulation::Builder::Id Builder::GetCountImprovementsAdjacent(const Simulation::Builder::Plot& p, Simulation::Builder::Id type) const {
    Simulation::Builder::Id count = 0;
    for (Simulation::Builder::Id d = 0; d < 6; ++d) {
        const auto* q = yields.map.GetAdjacentPlot(p.location, d);
        if (q && yields.plots.at(q->index).improvement == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2bca4a0
bool Builder::IsAdjacentNotOwnedByPlayer(const Simulation::Builder::Plot& p, Simulation::Builder::Id player) const {
    return Simulation::Builder::neighbor(yields, p, [player](const auto& q) { return q.owner != player; });
}

// Linux XP2 RVA 0x2a3a9d0
bool Builder::ValidAdjacentTerrain(const Simulation::Builder::Plot& p, Simulation::Builder::Id type) const {
    const auto& row = definitions.at(type);
    if (row.adjacent_terrains.empty()) return false;
    Simulation::Builder::Id count = 0;
    for (Simulation::Builder::Id terrain : row.adjacent_terrains) {
        if (terrain == -1) continue;
        for (Simulation::Builder::Id d = 0; d < 6; ++d) {
            const auto* q = yields.map.GetAdjacentPlot(p.location, d);
            if (q && yields.plots.at(q->index).terrain == terrain) count = Simulation::Builder::add(count, 1);
        }
    }
    return count >= row.terrain_amount;
}

// Linux XP2 RVA 0x2a3aae0
bool Builder::InvalidAdjacentFeature(const Simulation::Builder::Plot& p, Simulation::Builder::Id type) const {
    for (Simulation::Builder::Id feature : definitions.at(type).invalid_adjacent_features) {
        if (feature != -1 && Simulation::Builder::neighbor(yields, p, [feature](const auto& q) {
            return q.feature == feature;
        })) return true;
    }
    return false;
}

} // namespace GameCore::Map::Improvement

namespace Simulation::Builder {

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
bool ValidTerrain::MatchesTerrain(const GameCore::Definition::Terrain& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6b0
bool ValidTerrain::MatchesImprovement(const PlotYield::Improvement& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6d0
bool ValidTerrain::MatchesCivic(const GameCore::Definition::Civic& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3d6f0
bool ValidTerrain::MatchesTechnology(Hash technology, Hash key) {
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
    if (id != -1 && rules.defs.resources.at(id).class_hash != PlotYield::artifact_class)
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
bool ValidFeature::MatchesFeature(const GameCore::Definition::Feature& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dd60
bool ValidFeature::MatchesImprovement(const PlotYield::Improvement& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dd80
bool ValidFeature::MatchesCivic(const GameCore::Definition::Civic& row, Hash key) {
    return row.hash == key;
}

// Linux XP2 RVA 0x2a3dda0
bool ValidFeature::MatchesTechnology(Hash technology, Hash key) {
    return technology == key;
}

void LoadPlacementRows(GameCore::Map::Improvement::Builder& world, std::span<const PlacementRow> terrains,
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
    load(terrains, defs.terrains, &GameCore::Definition::Improvement_XP2::terrains, ValidTerrain::MatchesTerrain,
         ValidTerrain::MatchesImprovement, ValidTerrain::MatchesCivic, ValidTerrain::MatchesTechnology);
    load(features, defs.features, &GameCore::Definition::Improvement_XP2::features, ValidFeature::MatchesFeature,
         ValidFeature::MatchesImprovement, ValidFeature::MatchesCivic, ValidFeature::MatchesTechnology);
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3afe0
bool Builder::ValidAdjacentResource(const Simulation::Builder::Plot& p, Simulation::Builder::Id type, Simulation::Builder::Id player) const {
    const auto& row = definitions.at(type);
    bool found = false;
    if (!row.adjacent_resource_rows.empty()) {
        for (Simulation::Builder::Id index : row.adjacent_resource_rows) {
            if (!found && index != -1)
                yields.map.IterateNeighbors(&p, 1, Simulation::Builder::AdjacentResource{yields, index, found});
        }
    } else {
        const Simulation::Builder::RevealedResource check{yields, player, found};
        if (row.sea_resource) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.Sea(q); });
        else if (row.bonus_or_luxury) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.BonusOrLuxury(q); });
        else if (row.luxury) yields.map.IterateNeighbors(&p, 1, [&](auto q) { check.Luxury(q); });
    }
    return found;
}

// Linux XP2 RVA 0x2a3abc0
bool Builder::ValidFeature(Simulation::Builder::Id player, Simulation::Builder::Id type, Simulation::Builder::Id feature) const {
    if (!Simulation::Builder::valid(yields.defs.features, feature) || !Simulation::Builder::valid(definitions, type)) return false;
    for (const auto& row : definitions[type].features) {
        if (row.type != feature) continue;
        if (row.tech == -1 && row.civic == -1) return true;
        if (player != -1) return Prerequisites(player, -1, row.civic) &&
                                  Prerequisites(player, row.tech, -1);
    }
    return false;
}

bool Builder::EconomicMode(Simulation::Builder::Id player) const {
    return economy ? economy->manager.IsAllowedToUse(player) : State(player).economic_mode;
}

// Linux XP2 RVA 0x2649140
bool Builder::CanHaveIndustry(Simulation::Builder::Id player, Simulation::Builder::Id resource, Simulation::Builder::Preview* out) const {
    if (player == -1 || !economy || !EconomicMode(player)) return false;
    const auto& business = economy->manager;
    if (business.HasIndustryOf(player, resource)) {
        if (out) out->business = Simulation::Builder::BusinessFailure::industry_present;
        return false;
    }
    if (business.HasCorporationOf(player, resource)) {
        if (out) out->business = Simulation::Builder::BusinessFailure::corporation_present;
        return false;
    }
    if (economy->currency == -1 || !Prerequisites(player, economy->currency, -1) ||
        !Simulation::Builder::valid(yields.defs.resources, resource) || !Simulation::Builder::valid(business.map_resources, resource)) return false;
    if (yields.defs.resources[resource].class_hash != 0xa9f06a65) {
        if (out) out->business = Simulation::Builder::BusinessFailure::not_luxury;
        return false;
    }
    const Simulation::Builder::Id count = business.GetNumControlledResources(player, resource);
    if (count >= economy->industry_required) return true;
    if (out) {
        out->business = Simulation::Builder::BusinessFailure::insufficient_resources;
        out->required = economy->industry_required;
        out->controlled = count;
    }
    return false;
}

// Linux XP2 RVA 0x26494f0
bool Builder::CanHaveCorporation(Simulation::Builder::Id player, Simulation::Builder::Id resource, Simulation::Builder::Preview* out) const {
    if (player == -1 || resource == -1 || !economy || !EconomicMode(player)) return false;
    const auto& business = economy->manager;
    for (const auto& rival : business.corporations) {
        if (rival.resource != resource) continue;
        if (rival.player == player) {
            if (out) out->business = Simulation::Builder::BusinessFailure::corporation_present;
            return false;
        }
        const Simulation::Builder::Id theirs = business.GetNumControlledResources(rival.player, resource);
        const Simulation::Builder::Id ours = business.GetNumControlledResources(player, resource);
        if (theirs >= ours) {
            if (out) {
                out->business = Simulation::Builder::BusinessFailure::rival_corporation;
                out->required = theirs;
                out->controlled = ours;
            }
            return false;
        }
    }
    if (!business.HasIndustryOf(player, resource)) {
        if (out) out->business = Simulation::Builder::BusinessFailure::missing_industry;
        return false;
    }
    if (!Simulation::Builder::valid(yields.defs.resources, resource) || economy->economics == -1 ||
        !Prerequisites(player, economy->economics, -1) || !Simulation::Builder::valid(business.map_resources, resource) ||
        yields.defs.resources[resource].class_hash != 0xa9f06a65) return false;
    const Simulation::Builder::Id required = std::min(economy->corporation_required, business.GetNumResourceType(resource));
    const Simulation::Builder::Id count = business.GetNumControlledResources(player, resource);
    if (count >= required) return true;
    if (out) {
        out->business = Simulation::Builder::BusinessFailure::insufficient_resources;
        out->required = required;
        out->controlled = count;
    }
    return false;
}

// Linux XP2 RVA 0x264a730
bool Builder::CanCreateIndustryAt(Simulation::Builder::Id player, Simulation::Builder::Id type, const Simulation::Builder::Plot* p, Simulation::Builder::Preview* out) const {
    if (!EconomicMode(player) || player == -1 || !p) return false;
    if (!economy) return economic_allowed(player, type, *p, Simulation::Builder::Mode::industry);
    const auto& plot = yields.plots.at(p->index);
    if (plot.owner != player || !CanHaveIndustry(player, plot.resource, out)) return false;
    const auto* city = CityAt(*p);
    if (type == -1 || !city) return false;
    const auto* cities = economy->manager.cities;
    if (!cities || &cities->cities != &game) throw std::logic_error("missing matching city plots");
    std::vector<Simulation::Builder::Id> purchased;
    cities->GetPurchasedPlots(city->key, purchased);
    for (Simulation::Builder::Id index : purchased) {
        const auto& other = yields.plots.at(index);
        if (other.owner != player || other.city_id != city->key.id || other.improvement == -1) continue;
        if (definitions.at(other.improvement).mode != Simulation::Builder::Mode::ordinary) {
            if (out) out->city_has_business = true;
            return false;
        }
    }
    return Simulation::Builder::valid(definitions, type) && definitions[type].mode == Simulation::Builder::Mode::industry &&
           Compatible(type, plot.resource);
}

// Linux XP2 RVA 0x264aa30
bool Builder::CanFoundCorporationAt(Simulation::Builder::Id player, Simulation::Builder::Id type, const Simulation::Builder::Plot* p, Simulation::Builder::Preview* out) const {
    if (!EconomicMode(player) || player == -1 || !p) return false;
    if (!economy) return economic_allowed(player, type, *p, Simulation::Builder::Mode::corporation);
    const auto& plot = yields.plots.at(p->index);
    if (!CanHaveCorporation(player, plot.resource, out) ||
        plot.improvement == -1 || plot.pillaged) return false;
    const Simulation::Builder::Id existing = GetImprovementReference(plot.improvement);
    return existing != -1 && definitions.at(existing).mode == Simulation::Builder::Mode::industry &&
           Simulation::Builder::valid(definitions, type) && definitions[type].mode == Simulation::Builder::Mode::corporation &&
           Compatible(type, plot.resource);
}

// Linux XP2 RVA 0x2a398f0
bool Builder::CanHaveImprovement(const Simulation::Builder::Plot& p, Simulation::Builder::Id type, Simulation::Builder::Id player, bool potential) const {
    if (!Simulation::Builder::valid(definitions, type)) return false;
    const auto& row = definitions[type];
    const auto& plot = yields.plots.at(p.index);
    const auto& tile = tiles.at(p.index);
    const auto& state = State(player);
    const auto* city = CityAt(p);
    const auto& city_allowed = State(plot.owner).city_allowed;
    if (player != -1 && !state.allowed.contains(type) && !Simulation::Builder::has_grant(*this, player, type) &&
        !(city && city_allowed.contains(plot.city_id) && city_allowed.at(plot.city_id).contains(type)) &&
        !CanEverHave(type, player)) return false;
    if (plot.IsCity(yields.defs) || tile.national_park || tile.flooded) return false;
    if (!row.same_adjacent) {
        bool same = false;
        yields.map.IterateNeighbors(&p, 1, Simulation::Builder::AdjacentImprovement{yields, type, same});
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
        const Simulation::Builder::Plot* first = nullptr;
        for (Simulation::Builder::Id d = 0; count > 0 && d < 6; ++d) {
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
        (plot.improvement != -1 && row.mode == Simulation::Builder::Mode::ordinary))) return false;
    if ((row.minimum_appeal && yields.GetAppeal(p) < *row.minimum_appeal) ||
        (row.coast && !tile.coastal_land)) return false;
    if (row.no_specialty && owner != -1) {
        bool found = false;
        yields.map.IterateNeighbors(&p, 1, Simulation::Builder::AdjacentSpecialty{*this, owner, found});
        if (found) return false;
    }
    if (row.mode == Simulation::Builder::Mode::ordinary || !EconomicMode(player)) {
        if ((row.domain == Simulation::Builder::Domain::land && plot.IsWater(yields.defs)) ||
            (row.domain == Simulation::Builder::Domain::sea && !plot.IsWater(yields.defs))) return false;
    }
    if (row.adjacent_land && !Simulation::Builder::neighbor(yields, p, [&](const auto& q) {
        return !q.IsWater(yields.defs);
    })) return false;
    if (row.one_per_city && yields.players.IsValid(player) && city && player == owner) {
        for (Simulation::Builder::Id index : state.improved) {
            if (!Simulation::Builder::valid(yields.plots, index)) continue;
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
    const Simulation::Builder::Id resource = yields.GetVisibleResource(player, plot.resource);
    if (Simulation::Builder::valid(yields.defs.resources, resource)) {
        if (row.mode == Simulation::Builder::Mode::industry && !CanCreateIndustryAt(player, type, &p, nullptr)) return false;
        if (row.mode == Simulation::Builder::Mode::corporation && !CanFoundCorporationAt(player, type, &p, nullptr)) return false;
        for (const auto& match : row.resources) {
            if (!Simulation::Builder::valid(yields.defs.resources, match.type) ||
                yields.defs.resources[match.type].hash != yields.defs.resources[resource].hash) continue;
            if (row.enforce_terrain && Simulation::Builder::valid(yields.defs.terrains, plot.terrain) &&
                std::ranges::find(row.terrains, plot.terrain, &Simulation::Builder::Prerequisite::type) == row.terrains.end())
                return false;
            if (feature == -1 || !match.must_remove_feature || ValidFeature(player, type, feature)) return true;
            if (row.buildable && (!potential || !removable())) return false;
        }
        if (!potential || !harvestable.contains(resource)) return false;
    }
    if (feature != -1) {
        if (Simulation::Builder::valid(yields.defs.features, feature)) {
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
        if (!Simulation::Builder::adjacent_required(row) || ValidAdjacentResource(p, type, player)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b6cc50
Simulation::Builder::Id Builder::GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot* p) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    return GetResourceExtractableAt(player, p, plot.pillaged ? -1 : plot.improvement);
}

// Linux XP2 RVA 0x2b6ce30
Simulation::Builder::Id Builder::GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot* p, Simulation::Builder::Id improvement) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    const auto district = plot.IsDistrictComplete() && !plot.IsDistrictPillaged()
        ? plot.GetDistrictType() : -1;
    return GetResourceExtractableAt(player, p, improvement, district);
}

// Linux XP2 RVA 0x2b6cd30
Simulation::Builder::Id Builder::GetResourceExtractableAt(Simulation::Builder::Id player, const Simulation::Builder::Plot* p, Simulation::Builder::Id improvement, Simulation::Builder::Id district) const {
    if (!p) return -1;
    const auto& plot = yields.plots.at(p->index);
    if (plot.resource == -1 || !tiles.at(p->index).resource_count || plot.owner != player ||
        yields.GetVisibleResource(player, plot.resource) == -1) return -1;
    return district != -1 || Compatible(improvement, plot.resource) ? plot.resource : -1;
}

// Adapter for the purchased-plot input of PlayerResources::IncrementAccumulatedResources.
// Extraction rates use the visible resource even when the deposit count is zero.
Simulation::ResourcePlot Builder::StockpilePlot(Simulation::Builder::Id player, const Simulation::Builder::Plot& p) const {
    const auto& plot = yields.plots.at(p.index);
    const auto visible = yields.GetVisibleResource(player, plot.resource);
    bool compatible = false;
    if (visible != -1 && Simulation::Builder::valid(definitions, plot.improvement)) {
        const auto hash = yields.defs.resources.at(visible).hash;
        for (const auto& row : definitions[plot.improvement].resources) {
            if (Simulation::Builder::valid(yields.defs.resources, row.type) && yields.defs.resources[row.type].hash == hash) {
                compatible = true;
                break;
            }
        }
    }
    return {visible, compatible, plot.pillaged, plot.GetDistrictType() != -1, plot.IsDistrictPillaged()};
}

// Linux XP2 RVA 0x2b708c0
void Builder::HandleResourceChangeOnTile(Simulation::Builder::Id player, const Simulation::Builder::Plot* p, Simulation::Builder::Id before, Simulation::Builder::Id after) {
    if (!p || before == after || (before != -1 && after != -1)) return;
    const auto resource = before == -1 ? after : before;
    if (!Simulation::Builder::valid(yields.defs.resources, resource)) return;
    if (Simulation::Builder::valid(consumption, resource) && consumption[resource] && consumption[resource]->accumulate) return;
    auto& state = players.at(player);
    if (!state.stock) throw std::logic_error("missing plot owner resource account");
    const Simulation::Builder::Id count = tiles.at(p->index).resource_count;
    state.stock->ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned,
                                     before == -1 ? count : -count, state.effects);
}

// Linux XP2 RVA 0x2b70840
void Builder::OnImprovementConstructed(Simulation::Builder::Id player, const Simulation::Builder::Plot* p, const GameCore::ImprovementInitializationParameters& params) {
    if (!p || yields.plots.at(p->index).owner != player) return;
    const auto after = GetResourceExtractableAt(player, p, params.type);
    const auto before = GetResourceExtractableAt(player, p, -1);
    HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x2b70ac0
void Builder::OnImprovementDestroyed(Simulation::Builder::Id player, const Simulation::Builder::Plot* p, Simulation::Builder::Id, Simulation::Builder::Id old_type, bool pillaged) {
    if (!p || yields.plots.at(p->index).owner != player || pillaged) return;
    const auto after = GetResourceExtractableAt(player, p, -1);
    const auto before = GetResourceExtractableAt(player, p, old_type);
    HandleResourceChangeOnTile(player, p, before, after);
}

// Linux XP2 RVA 0x28448f0
void Builder::OnImprovementConstructed(const Simulation::Builder::Plot& p, Simulation::Builder::Id type, const Simulation::Builder::Boost& boost) {
    const Simulation::Builder::Id owner = yields.plots.at(p.index).owner;
    if (boost.improvement == -1 || owner == -1) return;
    const auto resource = yields.ReadRevealedResource(owner, p.index);
    if (boost.improvement != type || GetNumImprovementsOfType(owner, type) < boost.count) return;
    if ((boost.kind == 0x15 && (resource != -1 || !boost.requires_resource)) ||
        (boost.kind == 0xb && boost.resource != -1 && boost.resource == resource)) {
        trigger_boost(owner, boost);
    }
}

} // namespace GameCore::Map::Improvement

namespace GameCore {

// Linux XP2 RVA 0x2525e80
ImprovementInitializationParameters::ImprovementInitializationParameters(Simulation::Builder::Id type) : type(type), owner(-1), direction(-1), flag(false) {}

// Linux XP2 RVA 0x2a3ddc0
ImprovementInitializationParameters::ImprovementInitializationParameters(Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag)
    : type(type), owner(owner), direction(direction), flag(flag) {}

} // namespace GameCore

namespace Simulation::Builder {

// Linux XP2 RVA 0x2d01570
void Area::ChangeImprovementCount(Id type, Id delta) {
    if (type != -1) counts.at(type) = add(counts.at(type), delta);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1d570
const Instance& Improvements::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2b1cfb0
void Improvements::Reset() {
    improved.clear();
    improvement_array_size = 0;
}

// Linux XP2 RVA 0x2b1cf40
void Improvements::Initialize(const Instance& player) {
    parent = &player;
    Reset();
    archive_id = ComponentID{GameCore::PlayerTypes(GetPlayer().GetID()), 0, ComponentID::PLAYER_IMPROVEMENTS}.GetBits();
}

// Linux XP2 RVA 0x2b1cff0
void Improvements::Uninitialize() {
    archive_id = Simulation::Initialization::none;
}

// Linux XP2 RVA 0x27dcaf0
Simulation::Builder::Hash Improvements::GetImprovementPlotListSize() const {
    return static_cast<Simulation::Builder::Hash>(improved.size());
}

// Linux XP2 RVA 0x2b1d180
bool Improvements::OwnsImprovementAtPlot(Simulation::Builder::Id index) const {
    return Simulation::Builder::contains(improved, index);
}

// Linux XP2 RVA 0x2b1d110
void Improvements::GetImprovementPlots(Simulation::Builder::Id* plots, Simulation::Builder::Hash capacity) const {
    if (!plots) return;
    for (Simulation::Builder::Hash i = 0; i < capacity && i < improved.size(); ++i) plots[i] = improved[i];
}

// Linux XP2 RVA 0x2b1d000
void Improvements::AddImprovement(Simulation::Builder::Id index) {
    if (index >= 0 && !Simulation::Builder::contains(improved, index)) improved.push_back(index);
}

// Linux XP2 RVA 0x2b1d090
void Improvements::RemoveImprovement(Simulation::Builder::Id index) {
    if (index >= 0) std::erase(improved, index);
}

} // namespace GameCore::Player

namespace Simulation::Builder {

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

void CultureBomb::BindConstruction(GameCore::City::Instance& city, BuildingProduction& buildings) {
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

void CultureBomb::BindConstruction(GameCore::City::Instance& city, GameCore::City::Districts& districts) {
    districts.culture_bomb = [this, &city, &districts](Id type, Id index) {
        const auto& culture = world.game.grants.players.at(city.key.owner).culture;
        bool capture;
        if (!culture.IsDistrictCultureBombTrigger(districts.player, type, &capture)) return;
        if (const auto* plot = world.yields.map.GetPlot(index)) DoCultureBombAt(plot->location, capture);
    };
}

// Linux XP2 RVA 0x2be4ab0
bool CultureBomb::AcquireCultureBombTile(GameCore::City::Instance& city, PlotCoord target, PlotCoord center) {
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
            plot.city_id = live.purchased ? live.purchased->id : Initialization::none;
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
                CityTransfer::CityRules local;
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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2bc9260
void Builder::SetImprovementOwner(const Simulation::Builder::Plot& p, Simulation::Builder::Id owner) {
    auto& old = game.plots.at(p.index).improvement_owner;
    if (old == owner) return;
    const auto sight = [&](Simulation::Builder::Id player, Simulation::Builder::Id delta) {
        const auto change = [&](Simulation::Builder::Id plot) {
            if (auto* manager = game.grants.game.visibility) manager->ChangeVisibilityCount(player, plot, delta, -1, true);
            else if (visibility) visibility(player, plot, delta);
        };
        change(p.index);
        for (Simulation::Builder::Id d = 0; d < 6; ++d) {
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
void Builder::SetImprovementType(Simulation::Builder::Id x, Simulation::Builder::Id y, Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag) {
    SetImprovementType(yields.map.GetPlot(x, y), type, owner, direction, flag);
}

// Linux XP2 RVA 0x2a39190
void Builder::SetImprovementType(const Simulation::Builder::Plot* p, Simulation::Builder::Id type, Simulation::Builder::Id owner, Simulation::Builder::Id direction, bool flag) {
    SetImprovementType(p, GameCore::ImprovementInitializationParameters{type, owner, direction, flag});
}

// Linux XP2 RVA 0x2a3d150
bool Builder::RestoreVisibility(const Simulation::Builder::Plot& p) const {
    const Simulation::Builder::Id type = yields.plots.at(p.index).GetImprovementType();
    if (type == -1) return true;
    const auto& game_state = game.grants.game;
    const auto* sight = game_state.visibility;
    if (!sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    const Simulation::Builder::Id observer = game_state.local_observer;
    if (sight->GetRevealedImprovementType(observer, p.index) == type && plot_report) {
        const auto state = sight->GetVisibility(observer).GetRevealedState(p.index);
        plot_report(0xf391d7b3, p.location, static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a3d210
bool Builder::RestoreVisibility() const {
    for (Simulation::Builder::Hash i = 0; i < yields.map.GetPlotCount(); ++i)
        RestoreVisibility(*yields.map.GetPlot(Simulation::Builder::Id(i)));
    return true;
}

// Linux XP2 RVA 0x2a3d260
bool Builder::SwapVisibility(Simulation::Builder::Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const auto& game_state = game.grants.game;
    const Simulation::Builder::Id observer = game_state.local_observer;
    const auto* sight = game_state.visibility;
    if (observer == previous || !sight) return true;
    const auto& current = sight->GetVisibility(observer);
    const auto& old = sight->GetVisibility(previous);
    for (Simulation::Builder::Hash i = 0; i < yields.map.GetPlotCount(); ++i) {
        const Simulation::Builder::Id type = sight->GetRevealedImprovementType(observer, Simulation::Builder::Id(i));
        const Simulation::Builder::Id before = sight->GetRevealedImprovementType(previous, Simulation::Builder::Id(i));
        if (type == -1 && before == -1) continue;
        const auto old_state = old.GetRevealedState(i);
        const auto state = current.GetRevealedState(i);
        if ((before != type || old_state != state) && plot_report)
            plot_report(0xf391d7b3, yields.map.GetPlotXY(Simulation::Builder::Id(i)), static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a39380
bool Builder::RestoreVisualState(const Simulation::Builder::Plot& p) {
    const Simulation::Builder::Id type = yields.plots.at(p.index).improvement;
    if (type == -1) return true;
    auto& setup = game.grants.game;
    if (!setup.visibility_disabled && plot_report)
        plot_report(0xe5b20b82, p.location, game.plots.at(p.index).improvement_owner);
    auto* sight = setup.visibility;
    if (!sight) return true;
    for (Simulation::Builder::Id player : setup.lists.alive) {
        if (sight->GetVisibility(player).IsRevealed(p.location))
            sight->SetRevealedImprovementType(player, p.index, type);
    }
    sight->SetRevealedImprovementType(1000, p.index, type);
    const Simulation::Builder::Id local = setup.local_observer;
    if (!sight->AreVisibilityUpdateMessagesDisabled() &&
        sight->GetRevealedImprovementType(local, p.index) == type && plot_report) {
        const auto state = sight->GetVisibility(local).GetRevealedState(p.index);
        plot_report(0xf391d7b3, p.location, static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

namespace {
void writeDirection(Data::TypedVariantKeyedContainer& properties, DirectionTypes direction, unsigned prior) {
    constexpr auto key = static_cast<Data::VariantKey>(Properties::Types::Directions);
    if (direction == DirectionTypes{-1}) properties.RemoveVariant(key);
    else properties.SetVariant(key, prior | (1u << (unsigned(direction) & 31)));
}
}

// Linux XP2 RVA 0x2a3e820
void Instance::SetDirection(DirectionTypes eDirection, bool bExclusive) {
    if (!bExclusive && eDirection == DirectionTypes{-1}) return;
    auto& properties = EditProperties();
    writeDirection(properties, eDirection, bExclusive ? 0 : GetDirections());
}

// Linux XP2 RVA 0x2a391d0
void Builder::SetImprovementType(const Simulation::Builder::Plot* p, const GameCore::ImprovementInitializationParameters& params) {
    if (!p) return;
    auto& plot = yields.plots.at(p->index);
    auto* map = game.grants.game.GetMap();
    std::optional<Plot::Instance> owner;
    if (map) owner.emplace(map->GetTerrainBuilder(), *p, map->GetRegionBuilder().owners);
    auto improvement = owner ? owner->EditImprovement() : Instance(nullptr);
    const auto old = improvement.IsValid() ? int(improvement.GetType()) : plot.GetImprovementType();
    if (old == params.type) return;
    auto& city_plot = game.plots.at(p->index);
    auto& tile = tiles.at(p->index);
    const auto area = areas.find(tile.area);
    const auto write = [&](Simulation::Builder::Id type) {
        city_plot.improvement = plot.improvement = static_cast<std::int16_t>(type);
        plot.pillaged = false;
    };
    if (old != -1) {
        const bool pillaged = improvement.IsValid() ? improvement.IsPillaged() : plot.IsImprovementPillaged();
        if (area != areas.end()) area->second.ChangeImprovementCount(old, -1);
        const auto previous = improvement.IsValid() ? int(improvement.GetOwner()) : city_plot.GetImprovementOwner();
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
    if (improvement.IsValid()) {
        improvement.SetDirection(DirectionTypes{params.direction}, true);
    } else {
        // Isolated builder worlds have the plot storage but no terrain view.
        auto* properties = plot.EditDynamicProperties(Simulation::PlotYield::improvement_properties);
        if (!properties) throw std::logic_error("invalid improvement properties");
        writeDirection(*properties, DirectionTypes{params.direction}, 0);
    }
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

} // namespace GameCore::Map::Improvement

namespace Simulation::Builder {

// Linux XP2 RVA 0x20deef0
Id GetBuildCharges(const GameCore::Unit::Instance& unit) {
    return unit.build_charges;
}

// Linux XP2 RVA 0x2d81920
void SetBuildCharges(GameCore::Unit::Instance& unit, Id value) {
    unit.build_charges = value;
}

// Linux XP2 RVA 0x2c28ae0
void ChangeBuildCharges(GameCore::Unit::Instance& unit, Id delta, ops::Effects& effects) {
    const Id old = unit.build_charges;
    unit.build_charges = std::max(0, add(old, delta));
    if (delta) effects.Send(unit.owner, unit.id,
        {static_cast<ops::EventType>(0xb2176dc4), 0, unit.build_charges, old});
}

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc2200
BuildImprovement::BuildImprovement(GameCore::Map::Improvement::Builder& world) : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc3950
Simulation::Builder::Hash BuildImprovement::GetOperationHash() {
    return 0x1d60e778;
}

// Linux XP2 RVA 0x2dc3740
Simulation::Builder::Id BuildImprovement::GetRequestImprovementType(const Simulation::SkipTurn::Request& request) {
    return request.parameters ? request.parameters->improvement : -1;
}

// Linux XP2 RVA 0x2dc3760
void BuildImprovement::SetAsRequestImprovementType(Simulation::SkipTurn::Request* request, Simulation::Builder::Id type) const {
    if (!request) return;
    if (!request->parameters) request->parameters = MakeParameters();
    request->parameters->improvement = type;
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

// Both handlers derive directly from BaseHandler. The two MakeRequest entries
// dispatch the factory and setter through the same slots (0x80 and 0xc8).
namespace {
bool make_improvement_request(const ops::Context& context, Id type, ops::Request& request) {
    const Id id = context.GetHandlerIDFromHash(GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash());
    if (id == -1) return false;
    const auto* handler = context.registry ? context.registry->GetHandler(id) : context.handlers.at(id);
    const auto make = [&](const auto& builder) {
        request.runtime_id = id;
        request.parameters = builder.MakeParameters();
        builder.SetAsRequestImprovementType(&request, type);
        return true;
    };
    if (auto* xp = dynamic_cast<const GameCore::Unit::Operations::XP2::BuildImprovement*>(handler)) return make(*xp);
    if (auto* base = dynamic_cast<const GameCore::Unit::Operations::BuildImprovement*>(handler))
        return make(*base);
    return false;
}
} // namespace

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc37f0
bool BuildImprovement::MakeRequest(const Simulation::SkipTurn::Context& context, Simulation::Builder::Id type, Simulation::SkipTurn::Request& request) {
    return Simulation::Builder::make_improvement_request(context, type, request);
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

// The base and XP2 handlers have identical selection and start sequences.
// Only XP2 filters adjacent builds, checks droughts and previews extraction.
struct ImprovementOperation {
    GameCore::Map::Improvement::Builder& world;
    bool expansion;
    Id best(const Plot&, const GameCore::Unit::Instance&, Id) const;
    bool can_start(const GameCore::Unit::Operations::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool, Preview*,
                   UnitOperations::Results* = nullptr) const;
    void start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, ops::StartData&, Hash) const;
    Id resolve(Id key) const {
        return expansion ? world.GetImprovementReference(key)
                         : GameCore::Unit::Operations::GetImprovementReference(world, key);
    }
};

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc31b0
Simulation::Builder::Id BuildImprovement::GetBestValidImprovement(const Simulation::Builder::Plot& p, const GameCore::Unit::Instance& unit, Simulation::Builder::Id player) const {
    return Simulation::Builder::ImprovementOperation{world, true}.best(p, unit, player);
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

Id ImprovementOperation::best(const Plot& p, const GameCore::Unit::Instance& unit, Id player) const {
    const auto& plot = world.yields.plots.at(p.index);
    if (plot.improvement != -1 || plot.GetDistrictType() != -1) return -1;
    const auto* city = world.CityAt(p);
    if (!city) return -1;
    if (city->HasCityBuildAI() && city->m_pCityBuildAI) {
        const auto choice = city->GetCityBuildAI().GetBestImprovementFor(p.GetLocation(), &unit, true);
        if (choice != GameCore::ImprovementTypes{-1}) return static_cast<Id>(choice);
    }
    for (Id type = 0; valid(world.definitions, type); ++type) {
        if (world.definitions[type].buildable && world.CanHaveImprovement(p, type, player, false))
            return type;
    }
    return -1;
}

}

namespace GameCore::Unit::Operations::XP2 {

// Local adapter for the operation manager, which supplies no preview result map.
bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    return CanStart(manager, op, location, visible_only, static_cast<Simulation::Builder::Preview*>(nullptr));
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Map::Improvement {

// Common suffix of the two explicit improvement previews.
void Builder::Describe(const Simulation::Builder::Plot& p, Simulation::Builder::Id type, Simulation::Builder::Description& result) const {
    const auto& def = yields.defs.improvements.at(type);
    const Simulation::Builder::Id yield = yields.defs.types.NameToYieldType(def.appeal_yield);
    if (Simulation::Builder::valid(yields.defs.yields, yield)) {
        const Simulation::Builder::Id product = Simulation::Builder::Id(Simulation::Builder::Hash(yields.GetAppeal(p)) * Simulation::Builder::Hash(def.appeal_percent) * 256u);
        const Simulation::Builder::Id amount = (product / 100) >> 8;
        if (amount > 0) {
            result.yields.push_back({yield, amount});
            result.last_yield_from_appeal = true;
        }
    }
    const auto& row = definitions.at(type);
    if (Simulation::Builder::Id housing = row.housing.GetHousing(); housing > 0) {
        const Simulation::Builder::Id tiles = row.housing.GetTilesRequired();
        if (tiles > 0) result.housing = float(housing) / float(tiles);
        else result.housing = housing;
    }
    if (row.defense_modifier > 0) result.defense = row.defense_modifier;
    // XP2 sends the defense value again when GrantFortification is nonzero.
    if (row.fortification != 0) result.fortification = row.defense_modifier;
    if (row.air_slots > 0) result.air_slots = row.air_slots;
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc2230
bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible_only, Simulation::Builder::Preview* out) const {
    return Simulation::Builder::ImprovementOperation{world, true}.can_start(manager, op, location, visible_only, out);
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

bool ImprovementOperation::can_start(const GameCore::Unit::Operations::Manager& manager, const ops::Operation& op,
                                     std::optional<PlotCoord> location, bool visible_only, Preview* out,
                                     UnitOperations::Results* results) const {
    const auto owner = manager.context.owner;
    const auto& unit = world.game.grants.players.at(owner).units.at(manager.context.unit_id);
    if (GetBuildCharges(unit) <= 0 || !manager.unit.CanMove() || !location) return false;
    const auto* p = world.yields.map.GetPlot(*location);
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (world.HasFallout(p->index) && !world.CanWorkFallout(plot.owner, p->index)) return false;
    const Id key = op.parameters ? op.parameters->improvement : -1;
    if (!expansion && visible_only) return true;
    const Id type = resolve(key);
    if (expansion && type != -1 && world.definitions.at(type).IsBuildOnAdjacentPlot()) return false;
    if (visible_only) return true;
    const auto drought = expansion ? world.yields.climate.GetActiveDroughtTypeAtPlot(p->index) : -1;
    if (drought != -1 && world.IsDroughtRelatedImprovement(drought, key)) {
        if (out) out->drought = true;
        return false;
    }
    const auto matches = [&](const GameCore::Definition::Improvement_XP2& definition) {
        return std::ranges::any_of(definition.units,
            [&](const BuildUnit& r) { return world.MatchesUnit(r, unit.type); });
    };
    if (type == -1) {
        if (!out) return false;
        out->candidates.clear();
        for (Id i = 0; valid(world.definitions, i); ++i) {
            const auto& row = world.definitions[i];
            if (world.Prerequisites(owner, row.tech, row.civic) && matches(row) &&
                (!expansion || !row.IsBuildOnAdjacentPlot()) &&
                world.CanBuildImprovement(i, owner, unit.type, false)) out->candidates.push_back(i);
        }
        out->best = best(*p, unit, owner);
        if (results) {
            results->arrays[0x85339de1].assign(out->candidates.begin(), out->candidates.end());
            results->scalars[0xab9bf27c] = out->best;
        }
        return !out->candidates.empty();
    }
    const auto& row = world.definitions.at(type);
    if (out) {
        for (Id i = 0; valid(world.yields.defs.yields, i); ++i) {
            std::vector<PlotYield::Contribution> contributions;
            const auto amount = world.yields.GetYieldFrom(key, i, p, &contributions);
            if (amount > 0) out->yields.push_back({i, amount});
        }
        const Id resource = expansion ? world.yields.GetVisibleResource(owner, plot.resource) : -1;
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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x290b9f0
const GameCore::Map::Player::Visibility::Instance* Builder::GetLocalPlayerVisibility() const {
    const auto& setup = game.grants.game;
    Simulation::Builder::Id player = setup.processor.local_player;
    if (player == -1) player = setup.local_observer;
    return setup.visibility ? &setup.visibility->GetVisibility(player) : nullptr;
}

// Shared report sequence in the operation handlers.
void Builder::ReportObserver(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Instance& unit) const {
    const Simulation::Builder::Id observer = game.grants.game.local_observer;
    const auto location = unit.operations.location;
    if (observer == unit.owner || observer == 1000)
        manager.Send({Simulation::SkipTurn::EventType(0xb6b48d9c), 0, location.x, location.y});
}

void Builder::ReportBuild(GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit) const {
    const auto* local = GetLocalPlayerVisibility();
    if (!local || !game.grants.game.visibility->effects.team_visibility) return;
    const Simulation::TurnUnit view{manager.unit, unit.health, unit.operations, {}, nullptr,
                        unit.operations.location, unit.type};
    if (local->IsVisible(&view)) manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0xe74dc69d});
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc32f0
void BuildImprovement::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node& node, Simulation::SkipTurn::StartData& data) const {
    Simulation::Builder::ImprovementOperation{world, true}.start(manager, node, data, hash);
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

void ImprovementOperation::start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node& node, ops::StartData& data,
                                 Hash hash) const {
    const auto owner = manager.context.owner;
    auto& grants = world.game.grants;
    auto& player = grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Build Improvement requires the live unit and operation queue");
    world.ReportObserver(manager, unit);
    const Id type = resolve(node.parameters ? node.parameters->improvement : -1);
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
            for (auto occupant : grants.occupants.GetUnits(unit.operations.location)) {
                auto& other = grants.players.at(int(occupant.GetOwner())).units.at(occupant.GetID());
                Fortify::SetFortifyTurns(other.operations, row.fortification);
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
        if (GetBuildCharges(unit) > 0 || (!manager.unit.embarked && Fortify::IsCombat(manager.unit))) {
            player.movement.FinishUnitMoves(unit.id, grants.reports);
        } else {
            manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
            world.game.DelayedDestroy(&unit);
        }
        data.action = true;
    }
    data.remove = true;
}

}

namespace GameCore::Unit::Operations::XP2 {

// Only enumeration writes the two numeric result keys. Descriptions and
// rejection text stay in the structured Preview used by direct callers.
bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible, Simulation::UnitOperations::Results* out) const {
    Simulation::Builder::Preview preview;
    return Simulation::Builder::ImprovementOperation{world, true}.can_start(manager, op, location, visible, out ? &preview : nullptr, out);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {
namespace ops = Simulation::SkipTurn;
using Simulation::Builder::ImprovementOperation;

// Linux XP2 RVA 0x2d985d0
bool BuildImprovement::MakeRequest(const ops::Context& context, Id type, ops::Request& request) {
    return Simulation::Builder::make_improvement_request(context, type, request);
}

// Linux XP2 RVA 0x2d97f80
std::int32_t BuildImprovement::GetBestValidImprovement(const GameCore::Map::IInstance::Plot* plot,
                                                       const GameCore::Unit::Instance& unit, Id player) const {
    return plot ? ImprovementOperation{world, false}.best(*plot, unit, player) : -1;
}

bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible) const {
    return ImprovementOperation{world, false}.can_start(manager, op, location, visible, nullptr);
}

bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible,
                                Simulation::UnitOperations::Results* out) const {
    Simulation::Builder::Preview preview;
    return ImprovementOperation{world, false}.can_start(manager, op, location, visible, out ? &preview : nullptr, out);
}

// Linux XP2 RVA 0x2d972f0
bool BuildImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation& op,
                                std::optional<Simulation::PlotCoord> location, bool visible,
                                Simulation::Builder::Preview* out) const {
    return ImprovementOperation{world, false}.can_start(manager, op, location, visible, out);
}

// Linux XP2 RVA 0x2d980d0
void BuildImprovement::Start(GameCore::Unit::Operations::Manager& manager, const Node& node, ops::StartData& data) const {
    ImprovementOperation{world, false}.start(manager, node, data, hash);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc3a30
Simulation::UnitOperations::BuildParameters* BuildImprovement::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<Simulation::UnitOperations::BuildParameters*>(parameters);
}

// Linux XP2 RVA 0x2dc3a40
const Simulation::UnitOperations::BuildParameters* BuildImprovement::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const Simulation::UnitOperations::BuildParameters*>(parameters);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200f00
void Improvement_XP2::SetImprovementType(const char* value) {
    m_ImprovementType = value ? value : "";
    improvement_type_hash = value ? GameCore::Utilities::MakeHash(m_ImprovementType.c_str()) : 0;
}

// XP2 pending 0x223d5a0
void Improvement_XP2::Construct() {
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

// Linux XP2 RVA 0x223d5e0
void Improvement_XP2::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x223d5f0
void Improvement_XP2::SetIsAllowImpassableMovement(bool value) {
    allow_impassable_movement = value;
}

// Linux XP2 RVA 0x223d600
void Improvement_XP2::SetIsBuildOnAdjacentPlot(bool value) {
    adjacent_plot = value;
}

// Linux XP2 RVA 0x223d610
void Improvement_XP2::SetIsDisasterResistant(bool value) {
    disaster_resistant = value;
}

// Linux XP2 RVA 0x223d620
void Improvement_XP2::SetIsPreventsDrought(bool value) {
    prevents_drought = value;
}

// XP2 pending 0x227d9d0
// XP2 pending 0x227da00
void Improvement_XP2::Destruct() {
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

// Linux XP2 RVA 0x22e0c10
void Improvement_XP2::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231cbb0
void Improvement_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231cbe0
const char* Improvement_XP2::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition

namespace GameCore {

// XP2 pending 0x28bcf70
void ImprovementInitializationParameters::Construct() {
    /* XP2 assembly
    0x28bcf70: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x28bcf77: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x28bcf7e: mov    BYTE PTR [rdi+0xc],0x0
    0x28bcf82: ret
    */
    ::xp2::unimplemented(0x28bcf70);
}

} // namespace GameCore

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a39530
void Builder::SetImprovementPillaged(int x, int y, bool value, GameCore::PlayerTypes actor) {
    const auto* plot = yields.map.GetPlot(x, y);
    if (!plot) return;
    auto* pillage = game.grants.game.GetSignals().pillage;
    if (!pillage || &pillage->build != this) throw std::logic_error("improvement pillage requires the map's pillage handler");
    pillage->SetImprovementPillaged(plot, value, Simulation::Builder::Id(actor));
}

// Linux XP2 RVA 0x2a3d000
int Builder::GetNumImprovements(ImprovementTypes eImprovement, PlayerTypes ePlayer, ResourceTypes eResource) const {
    const auto& map = yields.map;
    int count = 0;
    for (int index = 0; index < static_cast<int>(map.GetPlotCount()); ++index) {
        const auto& plot = yields.plots.at(map.GetPlot(index)->index);
        if (ePlayer != PlayerTypes{-1} && plot.GetOwner() != int(ePlayer)) continue;
        if (eResource != ResourceTypes{-1} && yields.GetVisibleResource(int(ePlayer), plot.resource) != int(eResource))
            continue;
        if (plot.GetImprovementType() == int(eImprovement)) ++count;
    }
    return count;
}

// XP2 pending 0x2a3d100
bool Builder::RestoreVisualState() {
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

} // namespace GameCore::Map::Improvement

namespace GameCore::Player {

// XP2 pending 0x2b1cf00
void Improvements::Destruct() {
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

} // namespace GameCore::Player

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc2090
Simulation::Builder::Id BuildImprovement::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc3a10
BuildImprovement::~BuildImprovement() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x2dc3960
BuildParameters::BuildParameters(const GameCore::Map::Improvement::Builder& world) : definitions{world} {}

// Linux XP2 RVA 0x2dc39f0
BuildParameters::~BuildParameters() = default;

// Linux XP2 RVA 0x2dc21a0
std::string BuildParameters::toString() const {
    const auto& rows = definitions.world.definitions;
    const Id index = definitions.GetIndex(improvement);
    const char* name = Hash(index) < rows.size() ? rows[index].GetTypeName() : "";
    return "improvement type: " + std::to_string(improvement) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

} // namespace Simulation::UnitOperations

namespace GameCore::Definition {

// Linux XP2 RVA 0x22e1140
std::uint32_t Improvement_XP2::GetTypeHash() const { return improvement_type_hash; }

// Linux XP2 RVA 0x2a13850
bool Improvement_XP2::IsDisasterResistant() const { return disaster_resistant; }

// Linux XP2 RVA 0x288c650
std::uint32_t Improvement_XP2::GetImprovementTypeHash() const { return improvement_type_hash; }

// Linux XP2 RVA 0x288c640
bool Improvement_XP2::IsPreventsDrought() const { return prevents_drought; }

} // namespace GameCore::Definition
