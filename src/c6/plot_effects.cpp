#include "c6/plot_effects.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <algorithm>

namespace c6 {
namespace {

std::int32_t negate_amount(std::int32_t amount) {
    return static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(amount));
}

// Each native loop clears the list, then copies entries until the first match.
// Its matched flag also suppresses copying all subsequent entries.
template<class Row, class Match>
void retain_prefix(std::vector<Row>& rows, Match matches) {
    rows.erase(std::ranges::find_if(rows, matches), rows.end());
}

} // namespace

namespace plot_yield {

// Linux XP2 RVA 0x242b550
void CityState::ChangeYieldPerFlood(Index yield, Index amount) {
    auto& value = static_cast<Hash>(yield) < per_flood.size() ? per_flood[yield] : per_flood_fallback;
    value = static_cast<Index>(static_cast<Hash>(value) + amount);
}

// Linux XP2 RVA 0x2897f90
void CityState::AddCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount) {
    if (improvement != -1 && amount > 0) {
        terrain_modifiers.push_back({terrain, improvement, {yield, amount}});
    }
}

// Linux XP2 RVA 0x2897fd0
void CityState::RemoveCityTerrainModifier(Index terrain, Index improvement, Index, Index amount) {
    if (improvement == -1 || amount <= 0) return;
    // At 0x2898058 any one of these three comparisons stops the copy. Yield is unused.
    retain_prefix(terrain_modifiers, [&](const TerrainModifier& row) {
        return row.terrain == terrain || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x2898350
void CityState::AddYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield != -1 && improvement != -1) class_modifiers.push_back({improvement, {yield, amount}});
}

// Linux XP2 RVA 0x2898390
void CityState::RemoveYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield == -1 || improvement == -1) return;
    retain_prefix(class_modifiers, [&](const TerrainClassModifier& row) {
        return row.change.yield == yield || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x28981d0
void CityState::AddCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement != -1 && terrain != -1) valid_terrains.push_back({terrain, improvement});
}

// Linux XP2 RVA 0x2898200
void CityState::RemoveCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement == -1 || terrain == -1) return;
    retain_prefix(valid_terrains, [&](const ValidTerrain& row) {
        return row.terrain == terrain || row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x28982f0
bool CityState::HasCityValidTerrainImprovement(Index improvement, Index terrain) const {
    return std::ranges::any_of(valid_terrains, [&](const ValidTerrain& row) {
        return row.terrain == terrain && row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x2898eb0
void CityState::AddCityAllowedImprovement(Index improvement) {
    allowed_improvements.push_back(improvement);
}

// Linux XP2 RVA 0x2898ed0
void CityState::RemoveCityAllowedImprovement(Index improvement) {
    auto found = std::ranges::find(allowed_improvements, improvement);
    if (found != allowed_improvements.end()) allowed_improvements.erase(found);
}

// Linux XP2 RVA 0x2898fb0
bool CityState::GetCityAllowedImprovement(Index improvement) const {
    return std::ranges::find(allowed_improvements, improvement) != allowed_improvements.end();
}

// Linux XP2 RVA 0x2b12ef0
void Player::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    Index yield, Index person_class, Index resource, Index amount) {
    if (amount < 0) {
        retain_prefix(resource_modifiers, [&](const ResourceModifier& row) {
            return row.yield == yield && row.person_class == person_class && row.resource == resource
                && row.amount == negate_amount(amount);
        });
    } else if (yield != -1 && person_class != -1 && resource != -1) {
        resource_modifiers.push_back({yield, person_class, resource, amount});
    }
}

} // namespace plot_yield

namespace plot_effects {
namespace {

plot_yield::ImprovementInstance resolve(const PlotTarget& target) {
    if (target.rules && target.location && target.location().IsValid()) {
        if (const auto* plot = target.rules->map.GetPlot(target.location())) {
            return target.rules->plots.at(plot->index).EditImprovement();
        }
    }
    return plot_yield::ImprovementInstance(nullptr);
}

bool adjust(const PlotTarget& target, Hash key, Index amount) {
    auto instance = resolve(target);
    if (!instance.IsValid()) return false;
    const auto& properties = instance.GetProperties();
    const auto found = properties.find(key);
    const auto previous = found == properties.end() ? 0 : found->second.AsInt();
    auto* values = instance.EditProperties();
    if (!values) return false;
    (*values)[key].Set(static_cast<Index>(static_cast<Hash>(previous) + amount));
    return true;
}

} // namespace

// Linux XP2 RVA 0x234d830
bool AdjustImprovementProperty::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    key = initialization::MakeHash(args.key.c_str());
    return true;
}

// Linux XP2 RVA 0x234d920
bool AdjustImprovementProperty::Apply(const PlotTarget& target) const {
    return adjust(target, key, amount);
}

// Linux XP2 RVA 0x234da10
bool AdjustImprovementProperty::Remove(const PlotTarget& target) const {
    return adjust(target, key, negate_amount(amount));
}

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const Arguments& args) {
    scaling_factor = player_effects::AsInt(args.scaling_factor_q8);
    return true;
}

// Linux XP2 RVA 0x23ae2a0
bool GrantImprovementAdjacentYields::Apply(const PlotTarget& target) const {
    auto instance = resolve(target);
    if (!instance.IsValid() || !instance.EditProperties()) return false;
    Property changes = target.create_map ? target.create_map()
        : Property{.type = 10, .entries = std::make_shared<plot_yield::PropertyMap>()};
    if ((changes.type != 10 && changes.type != 22) || !changes.entries) return false;
    const auto& rules = *target.rules;
    for (Index direction = 0; direction < 6; ++direction) {
        const auto* neighbor = rules.map.GetAdjacentPlot(target.location(), direction);
        if (!neighbor) continue;
        for (Index yield = 0; static_cast<Hash>(yield) < rules.defs.yields.size(); ++yield) {
            const auto hash = rules.defs.yields[yield].hash;
            const auto found = changes.entries->find(hash);
            const auto previous = found == changes.entries->end() ? 0 : found->second.AsInt();
            const auto value = rules.GetPlotYield(*neighbor, yield);
            const auto delta = std::int64_t{value} * scaling_factor / 100;
            (*changes.entries)[hash].Set(static_cast<Index>(previous + delta));
        }
    }
    // Commit only after the entire scan. Neighbor queries can still see the old grant.
    auto* properties = instance.EditProperties();
    if (!properties) return false;
    (*properties)[plot_yield::yield_changes] = std::move(changes);
    return true;
}

// Linux XP2 RVA 0x23ae500
bool GrantImprovementAdjacentYields::Remove(const PlotTarget& target) const {
    auto instance = resolve(target);
    if (!instance.IsValid()) return false;
    auto* properties = instance.EditProperties();
    if (!properties) return false;
    const auto found = properties->find(plot_yield::yield_changes);
    if (found != properties->end()) found->second.Clear();
    return true;
}

// Linux XP2 RVA 0x23cf710
bool AdjustCityYieldPerFlood::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23cf7d0
bool AdjustCityYieldPerFlood::Apply(CityState& city) const {
    city.ChangeYieldPerFlood(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf7f0
bool AdjustCityYieldPerFlood::Remove(CityState& city) const {
    city.ChangeYieldPerFlood(yield, negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x23d6e30
bool AdjustTerrainYieldFromAdjacentImprovements::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    terrain = args.terrain;
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d6f60
bool AdjustTerrainYieldFromAdjacentImprovements::Apply(CityState& city) const {
    city.AddCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d6f80
bool AdjustTerrainYieldFromAdjacentImprovements::Remove(CityState& city) const {
    city.RemoveCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf950
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    yield = args.yield;
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23cfa40
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Apply(CityState& city) const {
    city.AddYieldPerTerrainClassCitiesImprovement(yield, improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23cfa60
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Remove(CityState& city) const {
    city.RemoveYieldPerTerrainClassCitiesImprovement(yield, improvement, negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x2352660
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    person_class = args.person_class;
    resource = args.resource;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2352790
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Apply(Player& player) const {
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23527c0
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Remove(Player& player) const {
    // 0x23527d5 reloads the same signed amount as Apply.
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d1bf0
bool AdjustImprovementValidTerrain::Initialize(const Arguments& args) {
    improvement = args.improvement;
    terrain = args.terrain;
    return true;
}

// Linux XP2 RVA 0x23d1ca0
bool AdjustImprovementValidTerrain::Apply(CityState& city) const {
    city.AddCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23d1cc0
bool AdjustImprovementValidTerrain::Remove(CityState& city) const {
    city.RemoveCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23a2760
bool AdjustCityAllowedImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23a27d0
bool AdjustCityAllowedImprovement::Apply(CityState& city) const {
    city.AddCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x23a27f0
bool AdjustCityAllowedImprovement::Remove(CityState& city) const {
    city.RemoveCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x236f6b0
bool ImprovementAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    improvement = args.improvement;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x236f8a0
bool ImprovementAdjacency::Apply(CityState& city) const {
    city.AddImprovementAdjacencyBonus(district, improvement, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x236f920
bool ImprovementAdjacency::Remove(CityState& city) const {
    city.RemoveImprovementAdjacencyBonus(district, improvement, yield);
    return true;
}

// Linux XP2 RVA 0x23ad470
bool DistrictAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad620
bool DistrictAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad6b0
bool DistrictAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield);
    return true;
}

// Linux XP2 RVA 0x23ad710
bool FeatureAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    feature = args.feature;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad900
bool FeatureAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad990
bool FeatureAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af010
bool RiverAdjacency::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af170
bool RiverAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield, 1, amount);
    return true;
}

// Linux XP2 RVA 0x23af200
bool RiverAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af350
bool TerrainAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af540
bool TerrainAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23af5d0
bool TerrainAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield);
    return true;
}

} // namespace plot_effects
} // namespace c6
