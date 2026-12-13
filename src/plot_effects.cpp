#include "c6/plot_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/starting_grants.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedImprovement
// XP2 pending 0x24359b0
c6::plot_effects::AdjustCityAllowedImprovement::~AdjustCityAllowedImprovement() {
    throw "TODO: reconstruct 0x24359b0";
}
// XP2 pending 0x25771f0
c6::plot_effects::AdjustCityAllowedImprovement::AdjustCityAllowedImprovement() {
    throw "TODO: reconstruct 0x25771f0";
}
// XP2 pending 0x23a2740
const char * c6::plot_effects::AdjustCityAllowedImprovement::GetTypeName() {
    throw "TODO: reconstruct 0x23a2740";
}
// XP2 pending 0x23a2750
void c6::plot_effects::AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerFlood
// XP2 pending 0x24377b0
c6::plot_effects::AdjustCityYieldPerFlood::~AdjustCityYieldPerFlood() {
    throw "TODO: reconstruct 0x24377b0";
}
// XP2 pending 0x25eea80
c6::plot_effects::AdjustCityYieldPerFlood::AdjustCityYieldPerFlood() {
    throw "TODO: reconstruct 0x25eea80";
}
// XP2 pending 0x23cf6f0
const char * c6::plot_effects::AdjustCityYieldPerFlood::GetTypeName() {
    throw "TODO: reconstruct 0x23cf6f0";
}
// XP2 pending 0x23cf700
void c6::plot_effects::AdjustCityYieldPerFlood::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement
// XP2 pending 0x24377f0
c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::~AdjustCityYieldPerTerrainClassCitiesImprovement() {
    throw "TODO: reconstruct 0x24377f0";
}
// XP2 pending 0x25ef540
c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::AdjustCityYieldPerTerrainClassCitiesImprovement() {
    throw "TODO: reconstruct 0x25ef540";
}
// XP2 pending 0x23cf930
const char * c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() {
    throw "TODO: reconstruct 0x23cf930";
}
// XP2 pending 0x23cf940
void c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementProperty
// XP2 pending 0x2431ee0
c6::plot_effects::AdjustImprovementProperty::~AdjustImprovementProperty() {
    throw "TODO: reconstruct 0x2431ee0";
}
// XP2 pending 0x2490b80
c6::plot_effects::AdjustImprovementProperty::AdjustImprovementProperty() {
    throw "TODO: reconstruct 0x2490b80";
}
// XP2 pending 0x234d810
const char * c6::plot_effects::AdjustImprovementProperty::GetTypeName() {
    throw "TODO: reconstruct 0x234d810";
}
// XP2 pending 0x234d820
void c6::plot_effects::AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementValidTerrain
// XP2 pending 0x2437b20
c6::plot_effects::AdjustImprovementValidTerrain::~AdjustImprovementValidTerrain() {
    throw "TODO: reconstruct 0x2437b20";
}
// XP2 pending 0x25f7930
c6::plot_effects::AdjustImprovementValidTerrain::AdjustImprovementValidTerrain() {
    throw "TODO: reconstruct 0x25f7930";
}
// XP2 pending 0x23d1bd0
const char * c6::plot_effects::AdjustImprovementValidTerrain::GetTypeName() {
    throw "TODO: reconstruct 0x23d1bd0";
}
// XP2 pending 0x23d1be0
void c6::plot_effects::AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource
// XP2 pending 0x24326e0
c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::~AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    throw "TODO: reconstruct 0x24326e0";
}
// XP2 pending 0x24a50b0
c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    throw "TODO: reconstruct 0x24a50b0";
}
// XP2 pending 0x2352640
const char * c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeName() {
    throw "TODO: reconstruct 0x2352640";
}
// XP2 pending 0x2352650
void c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2352650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements
// XP2 pending 0x2438360
c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::~AdjustTerrainYieldFromAdjacentImprovements() {
    throw "TODO: reconstruct 0x2438360";
}
// XP2 pending 0x260d7e0
c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::AdjustTerrainYieldFromAdjacentImprovements() {
    throw "TODO: reconstruct 0x260d7e0";
}
// XP2 pending 0x23d6e10
const char * c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() {
    throw "TODO: reconstruct 0x23d6e10";
}
// XP2 pending 0x23d6e20
void c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DistrictAdjacency
// XP2 pending 0x2436be0
c6::plot_effects::DistrictAdjacency::~DistrictAdjacency() {
    throw "TODO: reconstruct 0x2436be0";
}
// XP2 pending 0x2436c10
c6::plot_effects::DistrictAdjacency::~DistrictAdjacency() {
    throw "TODO: reconstruct 0x2436c10";
}
// XP2 pending 0x259e900
c6::plot_effects::DistrictAdjacency::DistrictAdjacency() {
    throw "TODO: reconstruct 0x259e900";
}
// XP2 pending 0x23ad3a0
const char * c6::plot_effects::DistrictAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x23ad3a0";
}
// XP2 pending 0x23ad3b0
void c6::plot_effects::DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ad3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::FeatureAdjacency
// XP2 pending 0x2436c30
c6::plot_effects::FeatureAdjacency::~FeatureAdjacency() {
    throw "TODO: reconstruct 0x2436c30";
}
// XP2 pending 0x2436c60
c6::plot_effects::FeatureAdjacency::~FeatureAdjacency() {
    throw "TODO: reconstruct 0x2436c60";
}
// XP2 pending 0x259eed0
c6::plot_effects::FeatureAdjacency::FeatureAdjacency() {
    throw "TODO: reconstruct 0x259eed0";
}
// XP2 pending 0x23ad6f0
const char * c6::plot_effects::FeatureAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x23ad6f0";
}
// XP2 pending 0x23ad700
void c6::plot_effects::FeatureAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ad700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantImprovementAdjacentYields
// XP2 pending 0x2436d50
c6::plot_effects::GrantImprovementAdjacentYields::~GrantImprovementAdjacentYields() {
    throw "TODO: reconstruct 0x2436d50";
}
// XP2 pending 0x25a14b0
c6::plot_effects::GrantImprovementAdjacentYields::GrantImprovementAdjacentYields() {
    throw "TODO: reconstruct 0x25a14b0";
}
// XP2 pending 0x23ae1f0
const char * c6::plot_effects::GrantImprovementAdjacentYields::GetTypeName() {
    throw "TODO: reconstruct 0x23ae1f0";
}
// XP2 pending 0x23ae200
void c6::plot_effects::GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ae200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ImprovementAdjacency
// XP2 pending 0x2434af0
c6::plot_effects::ImprovementAdjacency::~ImprovementAdjacency() {
    throw "TODO: reconstruct 0x2434af0";
}
// XP2 pending 0x2434b20
c6::plot_effects::ImprovementAdjacency::~ImprovementAdjacency() {
    throw "TODO: reconstruct 0x2434b20";
}
// XP2 pending 0x24f4630
c6::plot_effects::ImprovementAdjacency::ImprovementAdjacency() {
    throw "TODO: reconstruct 0x24f4630";
}
// XP2 pending 0x236f690
const char * c6::plot_effects::ImprovementAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x236f690";
}
// XP2 pending 0x236f6a0
void c6::plot_effects::ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236f6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::RiverAdjacency
// XP2 pending 0x2436e50
c6::plot_effects::RiverAdjacency::~RiverAdjacency() {
    throw "TODO: reconstruct 0x2436e50";
}
// XP2 pending 0x2436e80
c6::plot_effects::RiverAdjacency::~RiverAdjacency() {
    throw "TODO: reconstruct 0x2436e80";
}
// XP2 pending 0x25a2fd0
c6::plot_effects::RiverAdjacency::RiverAdjacency() {
    throw "TODO: reconstruct 0x25a2fd0";
}
// XP2 pending 0x23aef40
const char * c6::plot_effects::RiverAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x23aef40";
}
// XP2 pending 0x23aef50
void c6::plot_effects::RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aef50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TerrainAdjacency
// XP2 pending 0x2436ea0
c6::plot_effects::TerrainAdjacency::~TerrainAdjacency() {
    throw "TODO: reconstruct 0x2436ea0";
}
// XP2 pending 0x2436ed0
c6::plot_effects::TerrainAdjacency::~TerrainAdjacency() {
    throw "TODO: reconstruct 0x2436ed0";
}
// XP2 pending 0x25a35a0
c6::plot_effects::TerrainAdjacency::TerrainAdjacency() {
    throw "TODO: reconstruct 0x25a35a0";
}
// XP2 pending 0x23af240
const char * c6::plot_effects::TerrainAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x23af240";
}
// XP2 pending 0x23af250
void c6::plot_effects::TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23af250";
}
#endif // XP2 scaffold
