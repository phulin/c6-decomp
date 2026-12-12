#include "c6/visibility.hpp"
#include "c6/builder.hpp"
#include "c6/fortify.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::builder {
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

// Linux XP2 RVA 0x2a3b270
bool World::CanBuildImprovement(Id type, Id player, Id unit, bool check_unit) const {
    if (!valid(definitions, type)) return false;
    const auto& state = State(player);
    if (player != -1 && !state.allowed.contains(type) &&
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

// Linux XP2 RVA 0x2a3afe0
bool World::ValidAdjacentResource(const Plot& p, Id type, Id player) const {
    const auto& row = definitions.at(type);
    if (!adjacent_required(row)) return false;
    bool result = false;
    const auto visit = [&](Id index) {
        yields.map.IterateNeighbors(p.location.x, p.location.y, 1, [&](const Plot* q) {
            if (!q) return;
            const auto& tile = yields.plots.at(q->index);
            if (index != -1) {
                // The native lambda captures the ValidAdjacentResource row index.
                result |= tile.resource == index;
                return;
            }
            if (row.sea_resource && !tile.IsWater(yields.defs)) return;
            const auto id = yields.ReadRevealedResource(player, q->index);
            if (id == -1) return;
            const Hash kind = yields.defs.resources.at(id).class_hash;
            if (row.sea_resource) result |= kind != plot_yield::artifact_class;
            else result |= kind == 0xa9f06a65 || (row.bonus_or_luxury && kind == 0xa3fcd07b);
        });
    };
    if (row.adjacent_resource_rows.empty()) visit(-1);
    for (Id index : row.adjacent_resource_rows) {
        if (index != -1 && !result) visit(index);
    }
    return result;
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

// Linux XP2 RVA 0x2a398f0
bool World::CanHaveImprovement(const Plot& p, Id type, Id player, bool potential) const {
    if (!valid(definitions, type)) return false;
    const auto& row = definitions[type];
    const auto& plot = yields.plots.at(p.index);
    const auto& tile = tiles.at(p.index);
    const auto& state = State(player);
    const auto* city = CityAt(p);
    const auto& city_allowed = State(plot.owner).city_allowed;
    if (player != -1 && !state.allowed.contains(type) &&
        !(city && city_allowed.contains(plot.city_id) && city_allowed.at(plot.city_id).contains(type)) &&
        !CanEverHave(type, player)) return false;
    if (plot.IsCity(yields.defs) || tile.national_park || tile.flooded) return false;
    if (!row.same_adjacent) {
        bool same = false;
        yields.map.IterateNeighbors(p.location.x, p.location.y, 1, [&](const Plot* q) {
            if (q) same |= yields.plots.at(q->index).improvement == type;
        });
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
    if (row.no_specialty && owner != -1 && neighbor(yields, p, [&](const auto& q) {
        return q.owner == owner && q.IsDistrictComplete() && specialty_districts.contains(q.GetDistrictType());
    })) return false;
    if (row.mode == Mode::ordinary || !state.economic_mode) {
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
        if (row.mode != Mode::ordinary && (!state.economic_mode ||
            !economic_allowed(player, type, p, row.mode))) return false;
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

// Linux XP2 RVA 0x2b1d000
void Player::AddImprovement(Id index) {
    if (index >= 0 && !contains(improved, index)) improved.push_back(index);
}

// Linux XP2 RVA 0x2b1d090
void Player::RemoveImprovement(Id index) {
    if (index >= 0) std::erase(improved, index);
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
    }
    if (owner != -1 && yields.players.IsValid(owner)) {
        old = static_cast<std::int8_t>(owner);
        sight(owner, 1);
        players[owner].AddImprovement(p.index);
    } else {
        old = -1;
    }
}

// Linux XP2 RVA 0x2a39130
void World::SetImprovementType(Id x, Id y, Id type, Id owner, Id direction, bool flag) {
    SetImprovementType(yields.map.GetPlot(x, y), type, owner, direction, flag);
}

// Linux XP2 RVA 0x2a39190
void World::SetImprovementType(const Plot* p, Id type, Id owner, Id direction, bool flag) {
    SetImprovementType(p, Parameters{type, owner, direction, flag});
}

// Partial. Selected construction and destruction subscribers. Visual updates omitted.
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
        if (plot.owner != -1 && State(plot.owner).stock)
            OnImprovementDestroyed(plot.owner, p, previous, old, pillaged);
        if (destroyed) destroyed(*p, previous, old, pillaged);
    }
    write(params.type);
    if (params.type == -1) return;
    tile.SetDirection(params.direction, true);
    if (area != areas.end()) area->second.ChangeImprovementCount(params.type, 1);
    if (city_plot.improvement_owner != params.owner) SetImprovementOwner(*p, params.owner);
    if (plot.owner != -1 && State(plot.owner).stock)
        OnImprovementConstructed(plot.owner, p, params);
    for (const auto& boost : boosts) OnImprovementConstructed(*p, params.type, boost);
    if (constructed) constructed(*p, params);
    if (calculate_monopolies) calculate_monopolies();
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

// XP2 has a separate parameter class for each operation. In the shared operation
// envelope only the integer field is used for a Build Improvement request.
// Linux XP2 RVA 0x2dc3740
Id BuildImprovement::GetRequestImprovementType(const ops::Request& request) {
    return request.parameters ? request.parameters->modifiers : -1;
}

// Linux XP2 RVA 0x2dc3760
void BuildImprovement::SetAsRequestImprovementType(ops::Request* request, Id type) const {
    if (!request) return;
    if (!request->parameters) request->parameters = std::make_shared<ops::Parameters>();
    request->parameters->modifiers = type;
}

// Linux XP2 RVA 0x2dc37f0
bool BuildImprovement::MakeRequest(const ops::Context& context, Id type, ops::Request& request) {
    for (auto [id, handler] : context.handlers) {
        if (const auto* builder = dynamic_cast<const BuildImprovement*>(handler);
            builder && builder->hash == GetOperationHash()) {
            request.runtime_id = id;
            request.parameters = std::make_shared<ops::Parameters>();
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

// Partial. Retain candidate IDs and positive yield previews, omit localized descriptions.
// Linux XP2 RVA 0x2dc2230
bool BuildImprovement::CanStart(const ops::Manager& manager, const ops::Operation& op,
                                std::optional<PlotCoord> location, bool visible_only, Preview* out) const {
    const auto owner = manager.context.owner;
    const auto& unit = world.game.grants.players.at(owner).units.at(manager.context.unit_id);
    if (GetBuildCharges(unit) <= 0 || !manager.unit.CanMove() || !location) return false;
    const auto* p = world.yields.map.GetPlot(*location);
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (world.tiles.at(p->index).fallout && !world.can_work_fallout(plot.owner, p->index)) return false;
    const Id key = op.parameters ? op.parameters->modifiers : -1;
    const Id type = world.GetImprovementReference(key);
    if (type != -1 && world.definitions.at(type).adjacent_plot) return false;
    if (visible_only) return true;
    const auto drought = world.yields.climate.GetActiveDroughtTypeAtPlot(p->index);
    if (drought != -1 && world.IsDroughtRelatedImprovement(drought, key)) return false;
    const auto matches = [&](const Improvement& definition) {
        return std::ranges::any_of(definition.units,
            [&](const BuildUnit& r) { return world.MatchesUnit(r, unit.type); });
    };
    if (type == -1) {
        if (!out) return false;
        out->candidates.clear();
        for (Id i = 0; valid(world.definitions, i); ++i) {
            const auto& row = world.definitions[i];
            if (world.Prerequisites(owner, row.tech, row.civic) && matches(row) && !row.adjacent_plot &&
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
            world.CanHaveImprovement(*p, type, owner, false)) {
            const Id rate = world.consumption[resource]->improved_rate;
            if (rate > 0) out->extraction = rate;
        }
    }
    if (!world.Prerequisites(owner, row.tech, row.civic)) return false;
    if (world.used_great_person_charges && world.used_great_person_charges(unit)) return false;
    if (row.mode != Mode::ordinary && world.State(owner).economic_mode &&
        !world.economic_allowed(owner, key, *p, row.mode)) return false;
    return matches(row) && world.CanHaveImprovement(*p, type, owner, false);
}

// Partial. Observer, local visibility and city reports omitted.
// Linux XP2 RVA 0x2dc32f0
void BuildImprovement::Start(ops::Manager& manager, const ops::Node& node, ops::StartData& data) const {
    const auto owner = manager.context.owner;
    auto& grants = world.game.grants;
    auto& player = grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Build Improvement requires the live unit and operation queue");
    const Id type = world.GetImprovementReference(node.parameters ? node.parameters->modifiers : -1);
    if (type != -1) {
        const auto& row = world.definitions.at(type);
        const auto& map = world.yields.map;
        const auto* p = map.GetPlot(unit.operations.location);
        if (!p) throw std::invalid_argument("Build Improvement requires a placed unit");
        world.SetImprovementType(p, type, owner, -1, false);
        const auto& bombs = world.State(owner).culture_bombs;
        if (const auto it = bombs.find(type); it != bombs.end())
            world.culture_bomb(unit.operations.location, it->second);
        manager.Send({ops::EventType::started, hash, type});
        (void)world.yields.GetVisibleResource(owner, world.yields.plots.at(p->index).resource);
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
