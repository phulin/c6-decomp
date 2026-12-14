#include "c6/plot_yield/plot_yield.hpp"
#include "c6/visibility/visibility.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "GameCore/Definition/feature_adjacent_yield.hpp"
#include "GameCore/Definition/feature_yield_change.hpp"
#include "GameCore/Definition/resource_yield_change.hpp"
#include "GameCore/Definition/terrain_yield_change.hpp"
#include "GameCore/Definition/yield.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace c6::plot_yield {
namespace {

const PropertyMap empty_properties{};

const Property* find_property(const PropertyMap& map, Hash key) {
    const auto found = map.find(key);
    return found == map.end() ? nullptr : &found->second;
}

bool integral_scalar(const Property& value) {
    if (value.flags & 0x20000000u) return false;
    switch (value.type) {
        case 1: case 5: case 3: case 2: case 21: case 20: return true;
        default: return false;
    }
}

Index add(Index a, Index b) {
    return static_cast<Index>(static_cast<std::uint32_t>(a) + b);
}

Index multiply(Index a, Index b) {
    return static_cast<Index>(static_cast<std::uint32_t>(a) * b);
}

Index q8(Index value) {
    return multiply(value, 256);
}

Index multiply_q8(Index a, Index b) {
    return static_cast<Index>((std::int64_t{a} * b) >> 8);
}

template<class T>
const T& required(const T* value) {
    if (!value) {
        throw std::invalid_argument("missing plot yield input");
    }
    return *value;
}

template<class T>
bool in_range(const std::vector<T>& rows, Index index) {
    return static_cast<Hash>(index) < rows.size();
}

Index lookup(const std::vector<Index>& rows, Index index) {
    return in_range(rows, index) ? rows[index] : 0;
}

// Native Find prioritizes direct indices, then the latest equal hash.
template<class T>
Index find_type(const std::vector<T>& types, Hash key) {
    if (key < types.size()) {
        return static_cast<Index>(key);
    }
    for (auto i = types.size(); i > 0; --i) {
        if (types[i - 1].hash == key) {
            return static_cast<Index>(i - 1);
        }
    }
    return -1;
}

template<class T>
bool contains(const std::vector<T>& values, T target) {
    return std::find(values.begin(), values.end(), target) != values.end();
}

template<class Definition>
bool matches(const BaseYieldRow<Definition>& row, Hash type, const YieldTypes& names, Index yield) {
    if (const auto* value = std::get_if<BaseChange>(&row.source))
        return value->type == type && names.NameToYieldType(value->change.yield) == yield;
    const auto* def = std::get<1>(row.source);
    if constexpr (requires { def->GetTerrainTypeHash(); }) {
        if (def->GetTerrainTypeHash() != type) return false;
    } else {
        if (def->GetFeatureTypeHash() != type) return false;
    }
    return names.NameToYieldType(def->GetYieldTypeHash()) == yield;
}

template<class Definition>
Index amount(const BaseYieldRow<Definition>& row) {
    if (const auto* value = std::get_if<BaseChange>(&row.source)) return value->change.amount;
    return std::get<1>(row.source)->GetYieldChange();
}

template<class Definition>
std::optional<Index> matching_amount(const ResolvedYieldRow<Definition>& row, Index yield) {
    if (const auto* value = std::get_if<Change>(&row.source)) {
        if (value->yield == -1 || value->yield != yield) return {};
        return value->amount;
    }
    const auto* def = std::get<1>(row.source);
    const auto* ref = def->GetYieldReference();
    if (!ref || static_cast<Index>(ref->GetCollectionIndex()) != yield) return {};
    return def->GetYieldChange();
}

bool matches(const Change& change, Index yield) {
    return change.yield != -1 && change.yield == yield;
}

} // namespace

// Linux XP2 RVA 0x2219c00
void Terrain::SetTerrainType(const char* value) {
    name = value ? value : "";
    hash = value ? initialization::MakeHash(name.c_str()) : 0;
}

// Linux XP2 RVA 0x2d61540
bool Terrain::IsMountain() const { return mountain; }

// Linux XP2 RVA 0x2271fe0
void Terrain::SetIsMountain(bool value) { mountain = value; }

// Linux XP2 RVA 0x21f8a80
void Feature::SetFeatureType(const char* value) {
    name = value ? value : "";
    hash = value ? initialization::MakeHash(name.c_str()) : 0;
}

// Linux XP2 RVA 0x2233950
void Feature::SetIsDoubleAdjacentTerrainYield(bool value) { double_adjacent_terrain = value; }

// Linux XP2 RVA 0x2233a30
void Feature::SetIsNaturalWonder(bool value) { natural_wonder = value; }

// Linux XP2 RVA 0x21d6720
const std::vector<const GameCore::Definition::Feature_YieldChange*>& Feature::GetYieldChanges() const {
    return yield_changes;
}

// Linux XP2 RVA 0x1fe7d70
Hash Resource::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20dfa00
Hash Resource::GetResourceTypeHash() const { return hash; }

// Linux XP2 RVA 0x20e33f0
const char* Resource::GetTypeName() const { return name.c_str(); }

// Linux XP2 RVA 0x1fe6ad0
const char* Resource::GetResourceType() const { return name.c_str(); }

// Linux XP2 RVA 0x20f3600
const char* Resource::GetResourceClassType() const { return class_name.c_str(); }

// Linux XP2 RVA 0x2be57d0
const char* Resource::GetPeakEra() const { return peak_era.c_str(); }

// Linux XP2 RVA 0x22152a0
void Resource::SetResourceType(const char* value) {
    name = value ? value : "";
    hash = value ? initialization::MakeHash(name.c_str()) : 0;
}

// Linux XP2 RVA 0x2215260
void Resource::SetResourceClassType(const char* value) {
    class_name = value ? value : "";
    class_hash = value ? initialization::MakeHash(class_name.c_str()) : 0;
}

// Linux XP2 RVA 0x2215180
void Resource::SetPeakEra(const char* value) { peak_era = value ? value : ""; }

// Linux XP2 RVA 0x2d85380
Index Resource::GetFrequency() const { return frequency; }

// Linux XP2 RVA 0x226b670
void Resource::SetFrequency(Index value) { frequency = value; }

// Linux XP2 RVA 0x2be57c0
Index Resource::GetHappiness() const { return happiness; }

// Linux XP2 RVA 0x226b680
void Resource::SetHappiness(Index value) { happiness = value; }

// Linux XP2 RVA 0x2d85390
Index Resource::GetSeaFrequency() const { return sea_frequency; }

// Linux XP2 RVA 0x226b6d0
void Resource::SetSeaFrequency(Index value) { sea_frequency = value; }

// Linux XP2 RVA 0x2b74d70
const char* Resource::GetPrereqCivic() const {
    return prereq_civic ? prereq_civic->c_str() : nullptr;
}

// Linux XP2 RVA 0x22151a0
void Resource::SetPrereqCivic(const char* value) {
    if (value) prereq_civic = value;
    else prereq_civic.reset();
}

// Linux XP2 RVA 0x2b74860
const civics::Civic* Resource::GetPrereqCivicReference() const { return civic_reference; }

// Linux XP2 RVA 0x231fc70
void Resource::SetPrereqCivicReference(const civics::Civic* value) { civic_reference = value; }

// Linux XP2 RVA 0x242bf60
const char* Resource::GetPrereqTech() const { return prereq_tech ? prereq_tech->c_str() : nullptr; }

// Linux XP2 RVA 0x2215200
void Resource::SetPrereqTech(const char* value) {
    if (value) prereq_tech = value;
    else prereq_tech.reset();
}

// Linux XP2 RVA 0x242bf90
const research::Technology* Resource::GetPrereqTechReference() const { return tech_reference; }

// Linux XP2 RVA 0x231fca0
void Resource::SetPrereqTechReference(const research::Technology* value) { tech_reference = value; }

// Linux XP2 RVA 0x21d5560
const std::vector<const GameCore::Definition::Resource_Harvest*>& Resource::GetHarvests() const {
    return harvests;
}

// Linux XP2 RVA 0x2194c70
const std::vector<const GameCore::Definition::Improvement_ValidResource*>& Resource::GetImprovementCollection() const {
    return improvements;
}

// Linux XP2 RVA 0x2d0cc80
const std::vector<Index>& Resource::GetValidTerrains() const { return valid_terrains; }

// Linux XP2 RVA 0x21d6820
const std::vector<std::optional<ResourceYield>>& Resource::GetYieldChangeCollection() const {
    return changes;
}

// Linux XP2 RVA 0x23ee2e0
const Map::Plot* PlotYieldData::GetPlot() const { return plot; }

// Linux XP2 RVA 0x2342580
Index PlotYieldData::GetPlotIndex(const Map& map) const { return plot ? plot->GetIndex(map) : -1; }

// Linux XP2 RVA 0x23ee420
PlotCoord PlotYieldData::GetPlotLocation() const {
    return plot ? plot->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23f1ce0
std::vector<Change> PlotYieldData::GetPlotYields() const { return changes; }

Index Resource::TechIndex() const {
    const auto* ref = GetPrereqTechReference();
    return ref ? static_cast<Index>(ref->GetCollectionIndex()) : tech;
}

Index Resource::CivicIndex() const {
    const auto* ref = GetPrereqCivicReference();
    return ref ? static_cast<Index>(ref->GetCollectionIndex()) : civic;
}

// Linux XP2 RVA 0x1fcd1c0
std::uint32_t Resource::GetCollectionIndex() const noexcept { return collection_index; }

// Linux XP2 RVA 0x20e3240
std::uint32_t Terrain::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x20f4080
Hash Terrain::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20e3230
const char* Terrain::GetTypeName() const { return name.c_str(); }

// Linux XP2 RVA 0x2961070
Index Terrain::GetAntiquityPriority() const { return antiquity_priority; }

// Linux XP2 RVA 0x2bcad90
Index Terrain::GetDefenseModifier() const { return defense_modifier; }

// Linux XP2 RVA 0x2d19d50
bool Terrain::IsImpassable() const { return impassable; }

// Linux XP2 RVA 0x2bcadd0
bool Terrain::IsShallowWater() const { return shallow_water; }

// Linux XP2 RVA 0x2bf69d0
Hash Terrain::GetTerrainTypeHash() const { return hash; }

// Linux XP2 RVA 0x2bcadc0
bool Terrain::IsWater() const { return water; }

// Linux XP2 RVA 0x2427270
const std::vector<Index>& Terrain::GetTerrainClasses() const { return classes; }

// Linux XP2 RVA 0x1fe8250
std::uint32_t Feature::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x1fe7fb0
Hash Feature::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20e32b0
const char* Feature::GetTypeName() const { return name.c_str(); }

// Linux XP2 RVA 0x2961080
Index Feature::GetAntiquityPriority() const { return antiquity_priority; }

// Linux XP2 RVA 0x2d19be0
bool Feature::IsCoast() const { return coast; }

// Linux XP2 RVA 0x2d19cf0
const char* Feature::GetCustomPlacement() const {
    return custom_placement ? custom_placement->c_str() : nullptr;
}

// Linux XP2 RVA 0x2143420
Index Feature::GetDangerValue() const { return danger_value; }

// Linux XP2 RVA 0x2bcada0
Index Feature::GetDefenseModifier() const { return defense_modifier; }

// Linux XP2 RVA 0x2bf6a00
bool Feature::IsDoubleAdjacentTerrainYield() const { return double_adjacent_terrain; }

// Linux XP2 RVA 0x20a11a0
Hash Feature::GetFeatureTypeHash() const { return hash; }

// Linux XP2 RVA 0x2d19bc0
bool Feature::IsFollowRulesInWB() const { return follow_rules_in_wb; }

// Linux XP2 RVA 0x2d19d60
bool Feature::IsImpassable() const { return impassable; }

// Linux XP2 RVA 0x2d19920
bool Feature::IsLake() const { return lake; }

// Linux XP2 RVA 0x2d19c20
Index Feature::GetMaxDistanceLand() const { return max_distance_land; }

// Linux XP2 RVA 0x2d19c30
Index Feature::GetMinDistanceLand() const { return min_distance_land; }

// Linux XP2 RVA 0x2d19cc0
Index Feature::GetMinDistanceNW() const { return min_distance_wonder; }

// Linux XP2 RVA 0x2bcad70
Index Feature::GetMovementChange() const { return movement_change; }

// Linux XP2 RVA 0x2194af0
bool Feature::IsNaturalWonder() const { return natural_wonder; }

// Linux XP2 RVA 0x2d19c10
bool Feature::IsNoAdjacentFeatures() const { return no_adjacent_features; }

// Linux XP2 RVA 0x2d19bd0
bool Feature::IsNoCoast() const { return no_coast; }

// Linux XP2 RVA 0x2d19bf0
bool Feature::IsNoRiver() const { return no_river; }

// Linux XP2 RVA 0x1fe25e0
bool Feature::IsRemovable() const { return removable; }

// Linux XP2 RVA 0x2d19c00
bool Feature::IsRequiresRiver() const { return requires_river; }

// Linux XP2 RVA 0x28bdf10
bool Feature::IsSettlement() const { return settlement; }

// Linux XP2 RVA 0x2d19910
Index Feature::GetTiles() const { return tiles; }

// Linux XP2 RVA 0x2d19c70
const std::vector<Index>& Feature::GetAdjacentFeatures() const { return adjacent_features; }

// Linux XP2 RVA 0x2d19c40
const std::vector<Index>& Feature::GetAdjacentTerrains() const { return adjacent_terrains; }

// Linux XP2 RVA 0x2bf6a90
const std::vector<AdjacentYield>& Feature::GetAdjacentYields() const { return adjacent; }

// Linux XP2 RVA 0x21d6780
const std::vector<Change>& Feature::GetFeatureRemoveCollection() const { return removal_yields; }

// Linux XP2 RVA 0x2d19c80
const std::vector<Index>& Feature::GetNotAdjacentTerrains() const {
    return not_adjacent_terrains;
}

// Linux XP2 RVA 0x2d19ca0
const std::vector<Index>& Feature::GetNotNearFeatures() const { return not_near_features; }

// Linux XP2 RVA 0x26d1570
const research::Technology* Feature::GetRemoveTechReference() const { return remove_tech; }

// Linux XP2 RVA 0x2d19cb0
const std::vector<Index>& Feature::GetValidTerrains() const { return valid_terrains; }

Rules::Rules(const Map& map, const Definitions& defs)
    : map(map), defs(defs), plots(map.GetPlotCount()) {}

// Linux XP2 RVA 0x2a5cc90
const CityState* Rules::FindCity(Index player, Hash id) const {
    if (id == 0xffffffffu) return nullptr;
    // The owner's occupied slots are represented by cities. The native
    // container indexes the slot without comparing generation bits.
    for (const auto& city : cities) {
        if (city.key.owner == player && (city.key.id & 0xffffu) == (id & 0xffffu)) return &city;
    }
    return nullptr;
}

const CityState* Rules::owning_city(const Plot& plot) const {
    return FindCity(plot.owner, plot.city_id);
}

const Player& Rules::player_at(Index player) const {
    return required(players.slots.at(player).player);
}

bool Rules::has_tech(const Player& player, Index tech) const {
    return required(player.techs).HasTech(required(techs), tech);
}

bool Rules::has_civic(const Player& player, Index civic) const {
    return required(player.culture).HasCivic(required(culture), civic);
}

// Linux XP2 RVA 0x21f1070
Index YieldTypes::NameToYieldType(Hash name) const {
    switch (name) {
        case plot_yield::food: return food;
        case plot_yield::production: return production;
        case plot_yield::gold: return gold;
        case plot_yield::science: return science;
        case plot_yield::culture: return culture;
        case plot_yield::faith: return faith;
        default: return -1;
    }
}

// Linux XP2 RVA 0x21c4950
Index Definitions::NormalizeYields(Index value_q8, Index yield,
    std::optional<Index> strategic_bonus_q8) const {
    if (yield == -1) {
        return 0;
    }
    const float weight = yields.at(yield).default_value;
    const float whole = std::floor(weight);
    if (!(whole >= -0x1p31f && whole < 0x1p31f)) {
        throw std::invalid_argument("invalid default yield value");
    }
    const auto fraction = static_cast<Index>((weight - whole) * 256.0f) & 255;
    value_q8 = multiply_q8(value_q8, q8(static_cast<Index>(whole)) | fraction);
    if (strategic_bonus_q8) {
        value_q8 = multiply_q8(value_q8, add(std::min(q8(9), *strategic_bonus_q8), q8(1)));
    }
    return value_q8;
}

// Linux XP2 RVA 0x2005000
bool Players::IsValidRange(Index id) const {
    return static_cast<Hash>(id) < slots.size();
}

// Linux XP2 RVA 0x2004fc0
bool Players::IsValid(Index id) const {
    return IsValidRange(id) && slots[id].mapping != -1;
}

// Linux XP2 RVA 0x2003940
const Player* Players::GetValidPlayer(Index id) const {
    return IsValid(id) ? slots[id].player : nullptr;
}

// Linux XP2 RVA 0x2bc1990
Index Player::GetRevealedResourceType(Index plot) const {
    if (!revealed) {
        return -1;
    }
    return in_range(*revealed, plot) ? static_cast<std::int16_t>((*revealed)[plot]) : 0;
}

Index Rules::ReadRevealedResource(Index player, Index plot) const {
    if (visibility) return visibility->GetRevealedResourceType(player, plot);
    const auto* viewer = players.GetValidPlayer(player);
    return viewer ? viewer->GetRevealedResourceType(plot) : -1;
}

// Linux XP2 RVA 0x2870f70
bool Player::GetTerrainWorkImpassable(Index terrain) const {
    return (terrain_work_source ? *terrain_work_source : terrain_work).at(terrain) > 0;
}

// Linux XP2 RVA 0x2b6c6c0
bool Rules::IsResourceVisible(const Player& player, Index resource) const {
    if (resource == -1) {
        return false;
    }
    const auto index = find_type(defs.resources, resource);
    if (index == -1) {
        return false;
    }
    if (player.unlocked.at(index)) {
        return true;
    }
    if (player.suzerain != -1 && IsResourceVisible(player_at(player.suzerain), resource)) {
        return true;
    }
    const auto& type = defs.resources[index];
    for (const auto& row : defs.conditions) {
        if (row && row->resource == type.GetResourceTypeHash() && row->unlocks_from_effect) {
            return false;
        }
    }
    const auto tech = type.TechIndex();
    const auto civic = type.CivicIndex();
    return (tech == -1 || has_tech(player, tech)) && (civic == -1 || has_civic(player, civic));
}

// Linux XP2 RVA 0x2b6c8b0
Index Rules::GetPlayerVisibleResource(const Player& player, Index resource) const {
    return IsResourceVisible(player, resource) ? resource : -1;
}

// Linux XP2 RVA 0x2bcba50
Index Rules::GetVisibleResource(const Player& player, Index resource) const {
    return GetPlayerVisibleResource(player, resource);
}

// Linux XP2 RVA 0x2bcba20
Index Rules::GetVisibleResource(Index player, Index resource) const {
    return player == -1 || player == 1000 ? resource : GetVisibleResource(player_at(player), resource);
}

// Linux XP2 RVA 0x206f0d0
Index Property::AsInt() const {
    return integral_scalar(*this) ? static_cast<Index>(bits) : 0;
}

// Linux XP2 RVA 0x206f270
Hash Property::AsUnsigned() const {
    return integral_scalar(*this) ? static_cast<Hash>(bits) : 0;
}

// Linux XP2 RVA 0x28e3e40
const PropertyMap* Property::AsMap() const {
    return type == 10 ? entries.get() : nullptr;
}

// Linux XP2 RVA 0x206fd60
void Property::Set(Index value) {
    type = 2;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x24295b0
void Property::Clear() {
    type = modifiers = 0;
    ClearValue();
}

// Linux XP2 RVA 0x2bc8d80
bool Plot::IsFinalKindOf(Hash type) {
    return type == 0;
}

// Linux XP2 RVA 0x27f7e80
bool CachedPlot::IsFinalKindOf(Hash type) {
    return type == 0x49ec56a8;
}

// Linux XP2 RVA 0x2bca7f0
const PropertyMap& Plot::GetDynamicProperties() const {
    return properties ? *properties : empty_properties;
}

// Linux XP2 RVA 0x2bca810
const PropertyMap& Plot::GetDynamicProperties(Hash key) const {
    const auto& root = GetDynamicProperties();
    if (key == root_properties) return root;
    // The host keyed-container conversion (Civ6 0x39673c0) also accepts tag 22.
    const auto* value = find_property(root, key);
    if (value && (value->type == 10 || value->type == 22) && value->entries) {
        return *value->entries;
    }
    return empty_properties;
}

// Linux XP2 RVA 0x2bca6d0
ImprovementInstance Plot::GetImprovement() const {
    return ImprovementInstance(this);
}

// Linux XP2 RVA 0x2bcaa30
ImprovementInstance Plot::EditImprovement() {
    ImprovementInstance result(this);
    result.editable = this;
    return result;
}

// Linux XP2 RVA 0x2bca850
PropertyMap& Plot::EditDynamicProperties() {
    if (!properties) properties = std::make_shared<PropertyMap>();
    return *properties;
}

// Linux XP2 RVA 0x2bca8d0
PropertyMap* Plot::EditDynamicProperties(Hash key) {
    auto [it, inserted] = EditDynamicProperties().try_emplace(key);
    auto& value = it->second;
    if (inserted) {
        value.type = 10;
        value.entries = std::make_shared<PropertyMap>();
    }
    return value.type == 10 || value.type == 22 ? value.entries.get() : nullptr;
}

// Linux XP2 RVA 0x2bcae70
ImprovementInstance::ImprovementInstance(const Plot* owner) : plot(owner) {}

// Linux XP2 RVA 0x2421440
bool ImprovementInstance::IsValid() const {
    return plot != nullptr;
}

// Linux XP2 RVA 0x2a3e750
Index ImprovementInstance::GetType() const {
    return required(plot).GetImprovementType();
}

// Linux XP2 RVA 0x2a3e790
bool ImprovementInstance::IsPillaged() const {
    return required(plot).IsImprovementPillaged();
}

// Linux XP2 RVA 0x2a3e7d0
const PropertyMap& ImprovementInstance::GetProperties() const {
    return required(plot).GetDynamicProperties(improvement_properties);
}

// Linux XP2 RVA 0x2a3e8c0
PropertyMap* ImprovementInstance::EditProperties() {
    if (!editable) throw std::invalid_argument("improvement is read-only");
    return editable->EditDynamicProperties(improvement_properties);
}

// Linux XP2 RVA 0x2a3e7f0
Hash ImprovementInstance::GetDirections() const {
    const auto* value = find_property(GetProperties(), directions);
    return value ? value->AsUnsigned() : 0;
}

// Linux XP2 RVA 0x2a3e7a0
bool ImprovementInstance::HasDirection(Index direction) const {
    const auto* value = find_property(GetProperties(), directions);
    return value && (value->AsUnsigned() & (1u << (direction & 31)));
}

// Linux XP2 RVA 0x2bc81b0
Index Plot::GetDistrictType() const {
    return district ? district->type : -1;
}

// Linux XP2 RVA 0x2bc8200
bool Plot::IsDistrictComplete() const {
    return district && district->complete;
}

// Linux XP2 RVA 0x2bc8250
bool Plot::IsDistrictPillaged() const {
    return district && district->pillaged;
}

// Linux XP2 RVA 0x2bc8170
bool Plot::IsCity(const Definitions& defs) const {
    const auto type = GetDistrictType();
    return type != -1 && defs.districts.at(type).hash == city_center;
}

// Linux XP2 RVA 0x2bc97d0
bool Plot::IsWater(const Definitions& defs) const {
    return terrain == 15 || terrain == 16
        || (in_range(defs.terrains, terrain) && defs.terrains[terrain].IsWater());
}

// Linux XP2 RVA 0x2bca640
bool Plot::IsNaturalWonder(const Definitions& defs) const {
    return in_range(defs.features, feature) && defs.features[feature].IsNaturalWonder();
}

// Linux XP2 RVA 0x2bc8100
bool Rules::IsWonderComplete(const Plot& plot) const {
    if (plot.GetWonderType() == -1) {
        return false;
    }
    const auto* city = owning_city(plot);
    return city && required(city->buildings).HasBuilding(plot.GetWonderType());
}

// Linux XP2 RVA 0x2bc96c0
Index Rules::GetAppeal(const Map::Plot& plot) const {
    const auto& data = plots.at(plot.index);
    if (data.IsOwned()) {
        return data.GetCachedAppeal();
    }
    if (!unowned_appeal) {
        throw std::invalid_argument("missing unowned appeal calculation");
    }
    return unowned_appeal(plot);
}

// Linux XP2 RVA 0x23f1cb0
Index PlotYieldData::GetPlotYield(Index yield) const {
    for (const auto& row : changes) {
        if (row.yield == yield) {
            return row.amount;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2dd39b0
Index FeatureManager::GetPlotYield(Index plot, Index yield) const {
    const auto found = changes.find(plot);
    return lookup(found != changes.end() && plot >= 0 ? found->second : fallback, yield);
}

// Linux XP2 RVA 0x2de4080
Index River::GetFloods(Index severity) const {
    return static_cast<Index>(std::ranges::count_if(floods,
        [severity](const Flood& flood) { return severity < 0 || flood.severity == severity; }));
}

// Linux XP2 RVA 0x2969e40
Index Climate::GetActiveDroughtTypeAtPlot(Index plot) const {
    for (const auto& row : droughts) {
        if (row && row->active && contains(row->plots, plot)) {
            return row->type;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x26ad560
bool Definitions::AreSameOrReplacement(Index first, Index second) const {
    const auto replaced = [&](Index type, Index replacement) {
        return in_range(districts, type) && replacement != -1
            && contains(districts[type].replaced_by, replacement);
    };
    return first == second || replaced(first, second) || replaced(second, first);
}

// Linux XP2 RVA 0x2885790
bool CityState::HasDistrict(const Definitions& defs, Index type, bool complete,
    bool replacements) const {
    if (!in_range(defs.districts, type) && static_cast<Hash>(type) <= 0x7ff) {
        return false;
    }
    type = find_type(defs.districts, type);
    if (type == -1) {
        return false;
    }
    for (const auto* district : districts) {
        if (!district) {
            return false;
        }
        if ((district->type == type || (replacements && defs.AreSameOrReplacement(district->type, type)))
            && (!complete || district->complete)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x288b060
bool Rules::HasDroughtPrevention(const CityState& city) const {
    for (const auto& row : defs.district_xp2) {
        if (row.prevents) {
            const auto type = find_type(defs.districts, row.type);
            if (type != -1 && city.HasDistrict(defs, type, true, true)) {
                return true;
            }
        }
    }
    for (const auto& row : defs.improvement_xp2) {
        if (!row.prevents) {
            continue;
        }
        const auto type = find_type(defs.improvements, row.type);
        if (type == -1) {
            continue;
        }
        for (auto index : city.plots) {
            if (!map.GetPlot(index)) {
                continue;
            }
            const auto& plot = plots.at(index);
            const auto* owner = owning_city(plot);
            // XP2 compares city IDs alone after resolving the owning city.
            if (owner && owner->key.id == city.key.id && plot.improvement == type && !plot.pillaged) {
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x28645d0
Index Rules::GetBuildingsAtLocation(const CityBuildings& buildings,
    Index plot, std::vector<Index>& result) const {
    result.clear();
    for (Index i = 0; in_range(defs.buildings, i); ++i) {
        if (buildings.GetBuildingLocation(i) == plot) {
            result.push_back(i);
        }
    }
    return static_cast<Index>(result.size());
}

// Linux XP2 RVA 0x2bf6b70
Index CityState::GetYieldPerFlood(Index yield) const {
    return in_range(per_flood, yield) ? per_flood[yield] : per_flood_fallback;
}

// Linux XP2 RVA 0x2898170
bool CityState::HasCityTerrainAdjacentImprovementModifier(Index terrain, Index yield) const {
    for (const auto& row : terrain_modifiers) {
        if (row.terrain == terrain && row.change.yield == yield) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28980d0
Index CityState::GetCityTerrainAdjacentImprovementModifier(
    Index terrain, Index improvement, Index yield) const {
    Index total = 0;
    for (const auto& row : terrain_modifiers) {
        if (row.terrain == terrain && row.improvement == improvement && row.change.yield == yield) {
            total = add(total, q8(row.change.amount));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2898490
Index CityState::GetYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement) const {
    Index total = 0;
    for (const auto& row : class_modifiers) {
        if (row.change.yield == yield && row.improvement == improvement) {
            total = add(total, row.change.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b80470
Index Rules::GetNumDifferentTerrainTypesForCities(Index player) const {
    std::vector<bool> present(defs.terrain_class_count);
    for (const auto& city : cities) {
        if (city.key.owner != player || !map.GetPlot(city.center)) {
            continue;
        }
        const auto type = find_type(defs.terrains, plots.at(city.center).terrain);
        if (type != -1) {
            for (auto index : defs.terrains[type].GetTerrainClasses()) {
                present.at(index) = true;
            }
        }
    }
    return static_cast<Index>(std::ranges::count(present, true));
}

// Linux XP2 RVA 0x29cec50
Index GreatPeople::CountPeopleReceivedByPlayer(Index person_class, Index player) const {
    Index count = 0;
    for (const auto& entry : timeline) {
        if ((person_class == -1 || entry.person_class == person_class) && entry.player == player) {
            count = add(count, 1);
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b13060
Index Player::GetYieldChangePerEarnedGreatPersonClassOnResource(
    Index yield, Index person_class, Index resource) const {
    Index total = 0;
    for (const auto& row : resource_modifiers) {
        if (row.yield == yield && row.person_class == person_class && row.resource == resource) {
            total = add(total, row.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b130e0
Index Rules::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    Index player, Index yield, Index resource) const {
    Index total = 0;
    if (great_people) {
        for (auto type : defs.great_person_classes) {
            const auto amount = player_at(player).GetYieldChangePerEarnedGreatPersonClassOnResource(
                yield, type, resource);
            if (amount > 0) {
                total = add(total, multiply(amount, great_people->CountPeopleReceivedByPlayer(type, player)));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Rules::IsBonusValid(Index player, const Adjacency* row) const {
    if (!row) {
        return false;
    }
    const auto& owner = player_at(player);
    if (row->change.amount == 0
        || (row->civic != -1 && !has_civic(owner, row->civic))
        || (row->obsolete_civic != -1 && has_civic(owner, row->obsolete_civic))
        || (row->tech != -1 && !has_tech(owner, row->tech))
        || (row->obsolete_tech != -1 && has_tech(owner, row->obsolete_tech))) {
        return false;
    }
    for (const auto& exclusion : defs.excluded) {
        if (exclusion.id == row->id
            && (!owner.civilization_traits || contains(*owner.civilization_traits, exclusion.trait)
                || !owner.leader_traits || contains(*owner.leader_traits, exclusion.trait))) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a41070
bool MapChange::MatchesOtherDistrictPlot(const Map::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a41090
bool MapChange::MatchesSpecificDistrictPlot(const Map::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a3f150
Index Rules::GetPlayerYieldFrom(Index player, const Adjacency* row, Index yield,
    const Map::Plot* plot, std::span<const MapChange> changes, std::vector<Index>* tiles) const {
    if (!row || !plot || !IsBonusValid(player, row)
        || (yield != -1 && row->change.yield != yield)) {
        return 0;
    }
    const auto amount = q8(row->change.amount);
    Index total = row->self ? amount : 0;
    if (row->river && plots.at(plot->index).river) {
        total = add(total, amount);
        if (tiles) {
            tiles->push_back(plot->index);
        }
    }
    for (Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot->location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        bool include = false;
        const auto contribute = [&] {
            total = add(total, amount);
            include = true;
        };
        const auto resource = ReadRevealedResource(player, neighbor->index);
        if (row->sea_resource && other.IsWater(defs) && resource != -1
            && defs.resources.at(resource).class_hash != artifact_class) {
            contribute();
        }
        if (resource != -1) {
            const auto& type = defs.resources.at(resource);
            if (row->resource && type.class_hash != artifact_class) {
                contribute();
            }
            if (type.GetResourceClassType() == row->resource_class) {
                contribute();
            }
        }
        if (row->wonder && IsWonderComplete(other)) {
            contribute();
        }
        const auto district = other.GetDistrictType();
        if (row->other_district && other.owner == player && district != -1) {
            const auto found = std::ranges::find_if(changes, [&](const MapChange& change) {
                return change.MatchesOtherDistrictPlot(*neighbor);
            });
            if (found != changes.end() && found->district == district) {
                contribute();
            }
            if (!other.IsInternalOnlyDistrict(defs) && other.IsDistrictComplete()
                && !other.IsDistrictPillaged()) {
                contribute();
            }
        }
        if (row->natural_wonder && other.IsNaturalWonder(defs)) {
            contribute();
        }
        if (row->feature != -1 && row->feature == other.feature) {
            contribute();
        }
        if (row->improvement != -1 && row->improvement == other.improvement) {
            // A pillaged match is still present in the optional tile output.
            include = true;
            if (!other.pillaged) {
                contribute();
            }
        }
        if (row->terrain != -1 && row->terrain == other.terrain) {
            contribute();
        }
        if (row->district != -1) {
            if (!changes.empty()) {
                const auto found = std::ranges::find_if(changes, [&](const MapChange& change) {
                    return change.MatchesSpecificDistrictPlot(*neighbor);
                });
                if (found != changes.end() && found->district == row->district) {
                    contribute();
                }
            } else if (row->district == district && other.IsDistrictComplete()
                && !other.IsDistrictPillaged()) {
                contribute();
            }
        }
        if (tiles && include) {
            tiles->push_back(neighbor->index);
        }
    }
    if (row->tiles_required > 1) {
        const auto divisor = q8(row->tiles_required);
        if (divisor == 0) {
            throw std::domain_error("zero adjacency divisor in Q8");
        }
        total = static_cast<Index>((std::int64_t{total} * 256) / divisor);
    }
    if (yield == -1) {
        total = defs.NormalizeYields(total, yield);
    }
    return total >> 8;
}

// Linux XP2 RVA 0x2a3fd30
Index Rules::GetPlayerBonusTechYieldFrom(Index player, Index improvement, Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = find_type(defs.improvements, improvement);
    Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && matches(row->change, yield) && row->tech != -1 && has_tech(owner, row->tech)) {
                total = add(total, q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fe40
Index Rules::GetPlayerBonusCivicYieldFrom(Index player, Index improvement, Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = find_type(defs.improvements, improvement);
    Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && matches(row->change, yield) && row->civic != -1 && has_civic(owner, row->civic)) {
                total = add(total, q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fc60
Index Rules::GetPlayerBonusYieldFromModifiers(Index improvement, const Map::Plot& plot, Index yield) const {
    if (!effects) {
        return 0;
    }
    const auto handle = effects->add(plot, owning_city(plots.at(plot.index)), improvement);
    const auto result = q8(effects->get(handle).GetPlotYield(yield));
    effects->remove(handle);
    return result;
}

// Linux XP2 RVA 0x2a3ee50
Index Rules::GetPlayerYieldFrom(Index player, Index improvement, Index yield,
    const Map::Plot* plot, std::vector<Contribution>* contributions) const {
    if (!in_range(defs.improvements, improvement)) {
        return 0;
    }
    const auto& type = defs.improvements[improvement];
    Index total = 0;
    for (const auto& row : type.changes) {
        if (row.yield == -1) {
            throw std::invalid_argument("missing improvement yield reference");
        }
        if (yield == -1) {
            total = add(total, defs.NormalizeYields(q8(row.amount), row.yield));
        } else if (row.yield == yield) {
            total = add(total, q8(row.amount));
            break;
        }
    }
    for (const auto& ref : type.adjacency) {
        std::vector<Index> tiles;
        const auto* row = ref.row == -1 ? nullptr : &defs.adjacency.at(ref.row);
        const auto amount = GetPlayerYieldFrom(player, row, yield, plot, {},
            contributions ? &tiles : nullptr);
        total = add(total, q8(amount));
        if (contributions && !tiles.empty()) {
            contributions->push_back({ref.id_hash, std::move(tiles)});
        }
    }
    if (contributions) {
        total = add(total, GetPlayerBonusYieldFromModifiers(improvement, required(plot), yield));
    }
    total = add(total, GetPlayerBonusTechYieldFrom(player, improvement, yield));
    total = add(total, GetPlayerBonusCivicYieldFrom(player, improvement, yield));
    return total >> 8;
}

// Linux XP2 RVA 0x2a3ed90
Index Rules::GetYieldFrom(Index improvement, Index yield, const Map::Plot* plot,
    std::vector<Contribution>* contributions) const {
    if (improvement == -1 || !plot) {
        return 0;
    }
    const auto owner = plots.at(plot->index).owner;
    return owner == -1 ? 0 : GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2bf5ad0
Index Rules::GetYield(PlotInput input, Index yield, Index player, bool natural_only) const {
    const auto& plot = input.is_final_kind_of(0) ? input.plot
        : required(map.GetPlot(input.plot.GetLocation()));
    const auto& data = plots.at(plot.index);
    if (data.owner != -1) {
        player = data.owner;
    }
    if (data.wonder != -1 || (data.impassable && (data.owner == -1
        || !player_at(data.owner).GetTerrainWorkImpassable(data.terrain)))) {
        return 0;
    }

    const auto& names = defs.types;
    Index total = 0;
    if (!data.IsCity(defs) && data.GetDistrictType() != -1) {
        if (natural_only || !data.IsDistrictComplete()) {
            return 0;
        }
        const auto citizens = [&](const CitizenChanges& rows) {
            for (const auto& row : rows) {
                if (row && names.NameToYieldType(row->yield) == yield) {
                    total = add(total, row->amount);
                }
            }
        };
        citizens(defs.districts.at(data.GetDistrictType()).citizens);
        if (const auto* city = owning_city(data)) {
            std::vector<Index> buildings;
            (void)GetBuildingsAtLocation(required(city->buildings), plot.index, buildings);
            for (auto type : buildings) {
                citizens(defs.buildings.at(type).citizens);
            }
        }
        return total;
    }

    if (data.terrain != -1) {
        const auto type = defs.terrains.at(data.terrain).GetTerrainTypeHash();
        for (const auto& entry : defs.terrain_changes) {
            if (!matches(entry, type, names, yield)) {
                continue;
            }
            Index multiplier = 1;
            for (Index dir = 0; dir < 6; ++dir) {
                const auto* adjacent = map.GetAdjacentPlot(plot.location.x, plot.location.y, dir);
                if (adjacent) {
                    const auto feature = plots.at(adjacent->index).feature;
                    if (feature != -1 && defs.features.at(feature).IsDoubleAdjacentTerrainYield()) {
                        multiplier = 2;
                    }
                }
            }
            total = multiply(amount(entry), multiplier);
            break;
        }
    }
    if (data.feature != -1) {
        const auto& feature = defs.features.at(data.feature);
        if (feature.IsNaturalWonder()) {
            total = 0;
        }
        for (const auto& entry : defs.feature_changes) {
            if (matches(entry, feature.GetFeatureTypeHash(), names, yield)) {
                total = add(total, amount(entry));
                break;
            }
        }
    }
    total = add(total, features.GetPlotYield(plot.index, yield));
    const auto visible = GetVisibleResource(player, data.resource);
    if (visible != -1) {
        for (const auto& entry : defs.resources.at(visible).GetYieldChangeCollection()) {
            if (!entry) continue;
            if (const auto change = matching_amount(*entry, yield)) {
                total = add(total, *change);
                break;
            }
        }
    }
    if (!natural_only) {
        if (data.improvement != -1 && !data.pillaged) {
            const auto& type = defs.improvements.at(data.improvement);
            for (const auto& row : type.changes) {
                if (matches(row, yield)) {
                    total = add(total, GetYieldFrom(data.improvement, yield, &plot));
                    break;
                }
            }
            if (names.NameToYieldType(type.appeal_yield) == yield) {
                const auto value = multiply(GetAppeal(plot), type.appeal_percent) / 100;
                total = add(total, q8(value) >> 8);
            }
            const auto instance = data.GetImprovement();
            if (instance.IsValid() && in_range(defs.yields, yield)) {
                const auto* changes = find_property(instance.GetProperties(), yield_changes);
                if (const auto* values = changes ? changes->AsMap() : nullptr) {
                    if (const auto* property = find_property(*values, defs.yields[yield].hash)) {
                        total = add(total, property->AsInt());
                    }
                }
            }
        }
        if (data.IsCity(defs)) {
            if (yield == names.food) {
                total = std::max(total, defs.city_food);
            } else if (yield == names.production) {
                total = std::max(total, defs.city_production);
            }
        }
        if (data.effects) {
            total = add(total, data.effects->GetPlotYield(yield));
        }
    }
    for (Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        if (other.feature != -1) {
            for (const auto& entry : defs.features.at(other.feature).GetAdjacentYields()) {
                if (const auto change = matching_amount(entry, yield)) {
                    total = add(total, *change);
                }
            }
        }
        const auto district = find_type(defs.districts, other.GetDistrictType());
        if (district == -1 || natural_only) {
            continue;
        }
        const auto* city = owning_city(other);
        if (!city || city->key.owner != data.owner) {
            continue;
        }
        for (const auto& row : defs.districts[district].adjacent) {
            if (!matches(row.change, yield) || (data.improvement != -1 && row.unimproved)) {
                continue;
            }
            const auto building = find_type(defs.buildings, row.building);
            if (building != -1) {
                const auto& buildings = required(city->buildings);
                if (buildings.GetBuildingLocation(building) != neighbor->index
                    || buildings.IsPillaged(building)) {
                    continue;
                }
            }
            const auto appeal = GetAppeal(plot);
            if (appeal >= row.minimum && appeal <= row.maximum) {
                total = add(total, row.change.amount);
            }
        }
    }
    if (!natural_only) {
        if (players.IsValid(player) && data.resource != -1 && players.GetValidPlayer(player)) {
            total = add(total,
                CalculateYieldChangePerEarnedGreatPersonClassOnResource(player, yield, data.resource));
        }
        if (const auto* city = owning_city(data)) {
            if (city->GetYieldPerFlood(yield) > 0 && data.floodplain_river) {
                const auto floods = data.floodplain_river->GetFloods(-1);
                total = add(total, multiply(floods, city->GetYieldPerFlood(yield)));
            }
            if (city->HasCityTerrainAdjacentImprovementModifier(data.terrain, yield)) {
                for (Index dir = 0; dir < 6; ++dir) {
                    const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
                    if (!neighbor) {
                        continue;
                    }
                    const auto& other = plots.at(neighbor->index);
                    if (other.owner == data.owner && other.improvement != -1) {
                        total = add(total, city->GetCityTerrainAdjacentImprovementModifier(
                            data.terrain, other.improvement, yield) >> 8);
                    }
                }
            }
            if (data.owner != -1 && city->GetYieldPerTerrainClassCitiesImprovement(
                yield, data.improvement) > 0) {
                const auto amount = city->GetYieldPerTerrainClassCitiesImprovement(yield, data.improvement);
                total = add(total, multiply(amount, GetNumDifferentTerrainTypesForCities(data.owner)));
            }
        }
    }
    if (yield == names.food && climate.GetActiveDroughtTypeAtPlot(plot.index) != -1) {
        const auto* city = data.owner == -1 ? nullptr : owning_city(data);
        if (!city || !HasDroughtPrevention(*city)) {
            total = std::max(0, static_cast<Index>(static_cast<Hash>(total) - defs.drought_loss));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2bc9650
Index Rules::GetPlotYield(const Map::Plot& plot, Index yield, Index player, bool natural_only) const {
    return GetYield(plot, yield, player, natural_only);
}

// Linux XP2 RVA 0x2bc9690
Index Rules::GetPlotYield(const Map::Plot& plot, Index yield) const {
    return GetPlotYield(plot, yield, local_observer, false);
}

Index WorkerQuery::operator()(Index plot, Index yield, Index player) const {
    if (static_cast<Hash>(plot) >= plots.size() || !plots[plot].present) {
        return 0;
    }
    const auto* actual = rules.map.GetPlot(plots[plot].location);
    return actual ? rules.GetPlotYield(*actual, yield, player, false) : 0;
}

} // namespace c6::plot_yield
