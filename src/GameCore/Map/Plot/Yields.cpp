#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"


#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace Simulation::PlotYield {
namespace {

const PropertyMap empty_properties{};
const PropertyMap empty_cached_properties{};

const Property* find_property(const PropertyMap& map, Hash key) {
    return map.FindVariant(key);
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

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219c00
void Terrain::SetTerrainType(const char* value) {
    name = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(name.c_str()) : 0;
}

// Linux XP2 RVA 0x2d61540
bool Terrain::IsMountain() const { return mountain; }

// Linux XP2 RVA 0x2271fe0
void Terrain::SetIsMountain(bool value) { mountain = value; }

// Linux XP2 RVA 0x21f8a80
void Feature::SetFeatureType(const char* value) {
    name = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(name.c_str()) : 0;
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
Simulation::PlotYield::Hash Resource::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20dfa00
Simulation::PlotYield::Hash Resource::GetResourceTypeHash() const { return hash; }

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
    hash = value ? GameCore::Utilities::MakeHash(name.c_str()) : 0;
}

// Linux XP2 RVA 0x2215260
void Resource::SetResourceClassType(const char* value) {
    class_name = value ? value : "";
    class_hash = value ? GameCore::Utilities::MakeHash(class_name.c_str()) : 0;
}

// Linux XP2 RVA 0x2215180
void Resource::SetPeakEra(const char* value) { peak_era = value ? value : ""; }

// Linux XP2 RVA 0x2d85380
Simulation::PlotYield::Index Resource::GetFrequency() const { return frequency; }

// Linux XP2 RVA 0x226b670
void Resource::SetFrequency(Simulation::PlotYield::Index value) { frequency = value; }

// Linux XP2 RVA 0x2be57c0
Simulation::PlotYield::Index Resource::GetHappiness() const { return happiness; }

// Linux XP2 RVA 0x226b680
void Resource::SetHappiness(Simulation::PlotYield::Index value) { happiness = value; }

// Linux XP2 RVA 0x2d85390
Simulation::PlotYield::Index Resource::GetSeaFrequency() const { return sea_frequency; }

// Linux XP2 RVA 0x226b6d0
void Resource::SetSeaFrequency(Simulation::PlotYield::Index value) { sea_frequency = value; }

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
const Civic* Resource::GetPrereqCivicReference() const { return civic_reference; }

// Linux XP2 RVA 0x231fc70
void Resource::SetPrereqCivicReference(const Civic* value) { civic_reference = value; }

// Linux XP2 RVA 0x242bf60
const char* Resource::GetPrereqTech() const { return prereq_tech ? prereq_tech->c_str() : nullptr; }

// Linux XP2 RVA 0x2215200
void Resource::SetPrereqTech(const char* value) {
    if (value) prereq_tech = value;
    else prereq_tech.reset();
}

// Linux XP2 RVA 0x242bf90
const Technology* Resource::GetPrereqTechReference() const { return tech_reference; }

// Linux XP2 RVA 0x231fca0
void Resource::SetPrereqTechReference(const Technology* value) { tech_reference = value; }

// Linux XP2 RVA 0x21d5560
const std::vector<const GameCore::Definition::Resource_Harvest*>& Resource::GetHarvests() const {
    return harvests;
}

// Linux XP2 RVA 0x2194c70
const std::vector<const GameCore::Definition::Improvement_ValidResource*>& Resource::GetImprovementCollection() const {
    return improvements;
}

// Linux XP2 RVA 0x2d0cc80
const std::vector<Simulation::PlotYield::Index>& Resource::GetValidTerrains() const { return valid_terrains; }

// Linux XP2 RVA 0x21d6820
const std::vector<std::optional<Simulation::PlotYield::ResourceYield>>& Resource::GetYieldChangeCollection() const {
    return changes;
}

} // namespace GameCore::Definition

namespace GameEffects {

// Linux XP2 RVA 0x23ee2e0
const GameCore::Map::IInstance::Plot* PlotYieldData::GetPlot() const { return plot; }

// Linux XP2 RVA 0x2342580
Simulation::PlotYield::Index PlotYieldData::GetPlotIndex(const GameCore::Map::IInstance& map) const { return plot ? plot->GetIndex(map) : -1; }

// Linux XP2 RVA 0x23ee420
Simulation::PlotCoord PlotYieldData::GetPlotLocation() const {
    return plot ? plot->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x23f1ce0
std::vector<Simulation::PlotYield::Change> PlotYieldData::GetPlotYields() const { return changes; }

} // namespace GameEffects

namespace GameCore::Definition {

Simulation::PlotYield::Index Resource::TechIndex() const {
    const auto* ref = GetPrereqTechReference();
    return ref ? static_cast<Simulation::PlotYield::Index>(ref->GetCollectionIndex()) : tech;
}

Simulation::PlotYield::Index Resource::CivicIndex() const {
    const auto* ref = GetPrereqCivicReference();
    return ref ? static_cast<Simulation::PlotYield::Index>(ref->GetCollectionIndex()) : civic;
}

// Linux XP2 RVA 0x1fcd1c0
std::uint32_t Resource::GetCollectionIndex() const noexcept { return collection_index; }

// Linux XP2 RVA 0x20e3240
std::uint32_t Terrain::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x20f4080
Simulation::PlotYield::Hash Terrain::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20e3230
const char* Terrain::GetTypeName() const { return name.c_str(); }

// Linux XP2 RVA 0x2961070
Simulation::PlotYield::Index Terrain::GetAntiquityPriority() const { return antiquity_priority; }

// Linux XP2 RVA 0x2bcad90
Simulation::PlotYield::Index Terrain::GetDefenseModifier() const { return defense_modifier; }

// Linux XP2 RVA 0x2d19d50
bool Terrain::IsImpassable() const { return impassable; }

// Linux XP2 RVA 0x2bcadd0
bool Terrain::IsShallowWater() const { return shallow_water; }

// Linux XP2 RVA 0x2bf69d0
Simulation::PlotYield::Hash Terrain::GetTerrainTypeHash() const { return hash; }

// Linux XP2 RVA 0x2bcadc0
bool Terrain::IsWater() const { return water; }

// Linux XP2 RVA 0x2427270
const std::vector<Simulation::PlotYield::Index>& Terrain::GetTerrainClasses() const { return classes; }

// Linux XP2 RVA 0x1fe8250
std::uint32_t Feature::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x1fe7fb0
Simulation::PlotYield::Hash Feature::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x20e32b0
const char* Feature::GetTypeName() const { return name.c_str(); }

// Linux XP2 RVA 0x2961080
Simulation::PlotYield::Index Feature::GetAntiquityPriority() const { return antiquity_priority; }

// Linux XP2 RVA 0x2d19be0
bool Feature::IsCoast() const { return coast; }

// Linux XP2 RVA 0x2d19cf0
const char* Feature::GetCustomPlacement() const {
    return custom_placement ? custom_placement->c_str() : nullptr;
}

// Linux XP2 RVA 0x2143420
Simulation::PlotYield::Index Feature::GetDangerValue() const { return danger_value; }

// Linux XP2 RVA 0x2bcada0
Simulation::PlotYield::Index Feature::GetDefenseModifier() const { return defense_modifier; }

// Linux XP2 RVA 0x2bf6a00
bool Feature::IsDoubleAdjacentTerrainYield() const { return double_adjacent_terrain; }

// Linux XP2 RVA 0x20a11a0
Simulation::PlotYield::Hash Feature::GetFeatureTypeHash() const { return hash; }

// Linux XP2 RVA 0x2d19bc0
bool Feature::IsFollowRulesInWB() const { return follow_rules_in_wb; }

// Linux XP2 RVA 0x2d19d60
bool Feature::IsImpassable() const { return impassable; }

// Linux XP2 RVA 0x2d19920
bool Feature::IsLake() const { return lake; }

// Linux XP2 RVA 0x2d19c20
Simulation::PlotYield::Index Feature::GetMaxDistanceLand() const { return max_distance_land; }

// Linux XP2 RVA 0x2d19c30
Simulation::PlotYield::Index Feature::GetMinDistanceLand() const { return min_distance_land; }

// Linux XP2 RVA 0x2d19cc0
Simulation::PlotYield::Index Feature::GetMinDistanceNW() const { return min_distance_wonder; }

// Linux XP2 RVA 0x2bcad70
Simulation::PlotYield::Index Feature::GetMovementChange() const { return movement_change; }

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
Simulation::PlotYield::Index Feature::GetTiles() const { return tiles; }

// Linux XP2 RVA 0x2d19c70
const std::vector<Simulation::PlotYield::Index>& Feature::GetAdjacentFeatures() const { return adjacent_features; }

// Linux XP2 RVA 0x2d19c40
const std::vector<Simulation::PlotYield::Index>& Feature::GetAdjacentTerrains() const { return adjacent_terrains; }

// Linux XP2 RVA 0x2bf6a90
const std::vector<Simulation::PlotYield::AdjacentYield>& Feature::GetAdjacentYields() const { return adjacent; }

// Linux XP2 RVA 0x21d6780
const GameCore::Definition::Feature_RemoveReferenceCollection& Feature::GetFeatureRemoveCollection() const { return removal_yields; }

// Linux XP2 RVA 0x2d19c80
const std::vector<Simulation::PlotYield::Index>& Feature::GetNotAdjacentTerrains() const {
    return not_adjacent_terrains;
}

// Linux XP2 RVA 0x2d19ca0
const std::vector<Simulation::PlotYield::Index>& Feature::GetNotNearFeatures() const { return not_near_features; }

// Linux XP2 RVA 0x26d1570
const Technology* Feature::GetRemoveTechReference() const { return remove_tech; }

// Linux XP2 RVA 0x2d19cb0
const std::vector<Simulation::PlotYield::Index>& Feature::GetValidTerrains() const { return valid_terrains; }

} // namespace GameCore::Definition

namespace GameCore::Map::Improvement {

Yields::Yields(const GameCore::Map::IInstance& map, const GameCore::AI::ValueManager& defs)
    : map(map), defs(defs), plots(map.GetPlotCount()) {}

// Linux XP2 RVA 0x2a5cc90
const Simulation::PlotYield::CityState* Yields::FindCity(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash id) const {
    if (id == 0xffffffffu) return nullptr;
    // The owner's occupied slots are represented by cities. The native
    // container indexes the slot without comparing generation bits.
    for (const auto& city : cities) {
        if (city.key.owner == player && (city.key.id & 0xffffu) == (id & 0xffffu)) return &city;
    }
    return nullptr;
}

const Simulation::PlotYield::CityState* Yields::owning_city(const Simulation::PlotYield::Plot& plot) const {
    return FindCity(plot.owner, plot.city_id);
}

const Simulation::PlotYield::Player& Yields::player_at(Simulation::PlotYield::Index player) const {
    return Simulation::PlotYield::required(players.slots.at(player).player);
}

bool Yields::has_tech(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index tech) const {
    return Simulation::PlotYield::required(player.techs).HasTech(Simulation::PlotYield::required(techs), tech);
}

bool Yields::has_civic(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index civic) const {
    return Simulation::PlotYield::required(player.culture).HasCivic(Simulation::PlotYield::required(culture), civic);
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x21f1070
Index YieldTypes::NameToYieldType(Hash name) const {
    switch (name) {
        case PlotYield::food: return food;
        case PlotYield::production: return production;
        case PlotYield::gold: return gold;
        case PlotYield::science: return science;
        case PlotYield::culture: return culture;
        case PlotYield::faith: return faith;
        default: return -1;
    }
}

}

namespace GameCore::AI {

// Linux XP2 RVA 0x21c4950
FixedPointT<8> ValueManager::NormalizeYields(FixedPointT<8> initial, GameCore::YieldTypes yield, const GameCore::Player::Instance* player) {
    using namespace Simulation::PlotYield;
    if (yield == GameCore::YieldTypes{-1}) return {};
    const auto weight = Definitions::GetYieldDefinitions().At(unsigned(yield))->GetDefaultValue();
    initial.raw = multiply_q8(initial.raw, FixedPointT<8>::FromFloat(weight));
    if (player && player->grand_strategic_ai) {
        const int bonus = player->GetGrandStrategicAI().YieldBonus(yield).raw;
        initial.raw = multiply_q8(initial.raw, add(std::min(q8(9), bonus), q8(1)));
    }
    return initial;
}

// Plot-only callers hold a local definition view and may already have resolved the bonus.
Simulation::PlotYield::Index ValueManager::NormalizeYields(Simulation::PlotYield::Index value_q8, Simulation::PlotYield::Index yield,
    std::optional<Simulation::PlotYield::Index> strategic_bonus_q8) const {
    if (yield == -1) {
        return 0;
    }
    const float weight = yields.at(yield).default_value;
    const float whole = std::floor(weight);
    if (!(whole >= -0x1p31f && whole < 0x1p31f)) {
        throw std::invalid_argument("invalid default yield value");
    }
    const auto fraction = static_cast<Simulation::PlotYield::Index>((weight - whole) * 256.0f) & 255;
    value_q8 = Simulation::PlotYield::multiply_q8(value_q8, Simulation::PlotYield::q8(static_cast<Simulation::PlotYield::Index>(whole)) | fraction);
    if (strategic_bonus_q8) {
        value_q8 = Simulation::PlotYield::multiply_q8(value_q8, Simulation::PlotYield::add(std::min(Simulation::PlotYield::q8(9), *strategic_bonus_q8), Simulation::PlotYield::q8(1)));
    }
    return value_q8;
}

} // namespace GameCore::AI

namespace Simulation::PlotYield {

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

}

namespace GameCore::Map::Improvement {

Simulation::PlotYield::Index Yields::ReadRevealedResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index plot) const {
    if (visibility) return visibility->GetRevealedResourceType(player, plot);
    const auto* viewer = players.GetValidPlayer(player);
    return viewer ? viewer->GetRevealedResourceType(plot) : -1;
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2870f70
bool Player::GetTerrainWorkImpassable(Index terrain) const {
    return (terrain_work_source ? *terrain_work_source : terrain_work).at(terrain) > 0;
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2b6c6c0
bool Yields::IsResourceVisible(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const {
    if (resource == -1) {
        return false;
    }
    const auto index = Simulation::PlotYield::find_type(defs.resources, resource);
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
Simulation::PlotYield::Index Yields::GetPlayerVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const {
    return IsResourceVisible(player, resource) ? resource : -1;
}

// Linux XP2 RVA 0x2bcba50
Simulation::PlotYield::Index Yields::GetVisibleResource(const Simulation::PlotYield::Player& player, Simulation::PlotYield::Index resource) const {
    return GetPlayerVisibleResource(player, resource);
}

// Linux XP2 RVA 0x2bcba20
Simulation::PlotYield::Index Yields::GetVisibleResource(Simulation::PlotYield::Index player, Simulation::PlotYield::Index resource) const {
    return player == -1 || player == 1000 ? resource : GetVisibleResource(player_at(player), resource);
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2bc8d80
bool Plot::IsFinalKindOf(Hash type) {
    return type == 0;
}

}

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e80
bool Instance::IsFinalKindOf(Simulation::PlotYield::Hash type) {
    return type == 0x49ec56a8;
}

} // namespace GameCore::Cache::Map::Plot

namespace Simulation::PlotYield {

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
GameCore::Map::Improvement::Instance Plot::GetImprovement() const {
    return GameCore::Map::Improvement::Instance(this);
}

// Linux XP2 RVA 0x2bcaa30
GameCore::Map::Improvement::Instance Plot::EditImprovement() {
    GameCore::Map::Improvement::Instance result(this);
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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2bcae70
Instance::Instance(const Simulation::PlotYield::Plot* owner) : plot(owner) {}

// Linux XP2 RVA 0x2421440
bool Instance::IsValid() const {
    return plot != nullptr;
}

// Linux XP2 RVA 0x2a3e750
Simulation::PlotYield::Index Instance::GetType() const {
    return Simulation::PlotYield::required(plot).GetImprovementType();
}

// Linux XP2 RVA 0x2a3e790
bool Instance::IsPillaged() const {
    return Simulation::PlotYield::required(plot).IsImprovementPillaged();
}

// Linux XP2 RVA 0x2a3e7d0
const Simulation::PlotYield::PropertyMap& Instance::GetProperties() const {
    return Simulation::PlotYield::required(plot).GetDynamicProperties(Simulation::PlotYield::improvement_properties);
}

// Linux XP2 RVA 0x2a3e8c0
Simulation::PlotYield::PropertyMap* Instance::EditProperties() {
    if (!editable) throw std::invalid_argument("improvement is read-only");
    return editable->EditDynamicProperties(Simulation::PlotYield::improvement_properties);
}

// Linux XP2 RVA 0x2a3e7f0
Simulation::PlotYield::Hash Instance::GetDirections() const {
    const auto* value = Simulation::PlotYield::find_property(GetProperties(), Simulation::PlotYield::directions);
    return value ? value->AsUnsigned() : 0;
}

// Linux XP2 RVA 0x2a3e7a0
bool Instance::HasDirection(Simulation::PlotYield::Index direction) const {
    const auto* value = Simulation::PlotYield::find_property(GetProperties(), Simulation::PlotYield::directions);
    return value && (value->AsUnsigned() & (1u << (direction & 31)));
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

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
bool Plot::IsCity(const GameCore::AI::ValueManager& defs) const {
    const auto type = GetDistrictType();
    return type != -1 && defs.districts.at(type).hash == city_center;
}

// Linux XP2 RVA 0x2bc97d0
bool Plot::IsWater(const GameCore::AI::ValueManager& defs) const {
    return terrain == 15 || terrain == 16
        || (in_range(defs.terrains, terrain) && defs.terrains[terrain].IsWater());
}

// Linux XP2 RVA 0x2bca640
bool Plot::IsNaturalWonder(const GameCore::AI::ValueManager& defs) const {
    return in_range(defs.features, feature) && defs.features[feature].IsNaturalWonder();
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2bc8100
bool Yields::IsWonderComplete(const Simulation::PlotYield::Plot& plot) const {
    if (plot.GetWonderType() == -1) {
        return false;
    }
    const auto* city = owning_city(plot);
    return city && Simulation::PlotYield::required(city->buildings).HasBuilding(plot.GetWonderType());
}

// Linux XP2 RVA 0x2bc96c0
Simulation::PlotYield::Index Yields::GetAppeal(const GameCore::Map::IInstance::Plot& plot) const {
    const auto& data = plots.at(plot.index);
    if (data.IsOwned()) {
        return data.GetCachedAppeal();
    }
    if (!unowned_appeal) {
        throw std::invalid_argument("missing unowned appeal calculation");
    }
    return unowned_appeal(plot);
}

} // namespace GameCore::Map::Improvement

namespace GameEffects {

// Linux XP2 RVA 0x23f1cb0
Simulation::PlotYield::Index PlotYieldData::GetPlotYield(Simulation::PlotYield::Index yield) const {
    for (const auto& row : changes) {
        if (row.yield == yield) {
            return row.amount;
        }
    }
    return 0;
}

} // namespace GameEffects

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2dd39b0
Index FeatureManager::GetPlotYield(Index plot, Index yield) const {
    const auto found = changes.find(plot);
    return lookup(found != changes.end() && plot >= 0 ? found->second : fallback, yield);
}

}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4080
Simulation::PlotYield::Index Instance::GetFloods(Simulation::PlotYield::Index severity) const {
    return static_cast<Simulation::PlotYield::Index>(std::ranges::count_if(floods,
        [severity](const Simulation::PlotYield::Flood& flood) { return severity < 0 || flood.severity == severity; }));
}

} // namespace GameCore::Map::River

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2969e40
Index Climate::GetActiveDroughtTypeAtPlot(Index plot) const {
    for (const auto& row : droughts) {
        if (row && row->active && contains(row->plots, plot)) {
            return row->type;
        }
    }
    return -1;
}

}

namespace GameCore::AI {

// Linux XP2 RVA 0x26ad560
bool ValueManager::AreSameOrReplacement(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second) const {
    const auto replaced = [&](Simulation::PlotYield::Index type, Simulation::PlotYield::Index replacement) {
        return Simulation::PlotYield::in_range(districts, type) && replacement != -1
            && Simulation::PlotYield::contains(districts[type].replaced_by, replacement);
    };
    return first == second || replaced(first, second) || replaced(second, first);
}

} // namespace GameCore::AI

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2885790
bool CityState::HasDistrict(const GameCore::AI::ValueManager& defs, Index type, bool complete,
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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x288b060
bool Yields::HasDroughtPrevention(const Simulation::PlotYield::CityState& city) const {
    for (const auto& row : defs.district_xp2) {
        if (row.prevents) {
            const auto type = Simulation::PlotYield::find_type(defs.districts, row.type);
            if (type != -1 && city.HasDistrict(defs, type, true, true)) {
                return true;
            }
        }
    }
    for (const auto& row : defs.improvement_xp2) {
        if (!row.prevents) {
            continue;
        }
        const auto type = Simulation::PlotYield::find_type(defs.improvements, row.type);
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
Simulation::PlotYield::Index Yields::GetBuildingsAtLocation(const GameCore::City::Buildings& buildings,
    Simulation::PlotYield::Index plot, std::vector<Simulation::PlotYield::Index>& result) const {
    result.clear();
    for (Simulation::PlotYield::Index i = 0; Simulation::PlotYield::in_range(defs.buildings, i); ++i) {
        if (buildings.GetBuildingLocation(i) == plot) {
            result.push_back(i);
        }
    }
    return static_cast<Simulation::PlotYield::Index>(result.size());
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2b80470
Simulation::PlotYield::Index Yields::GetNumDifferentTerrainTypesForCities(Simulation::PlotYield::Index player) const {
    std::vector<bool> present(defs.terrain_class_count);
    for (const auto& city : cities) {
        if (city.key.owner != player || !map.GetPlot(city.center)) {
            continue;
        }
        const auto type = Simulation::PlotYield::find_type(defs.terrains, plots.at(city.center).terrain);
        if (type != -1) {
            for (auto index : defs.terrains[type].GetTerrainClasses()) {
                present.at(index) = true;
            }
        }
    }
    return static_cast<Simulation::PlotYield::Index>(std::ranges::count(present, true));
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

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

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2b130e0
Simulation::PlotYield::Index Yields::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    Simulation::PlotYield::Index player, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index resource) const {
    Simulation::PlotYield::Index total = 0;
    if (great_people) {
        for (auto type : defs.great_person_classes) {
            const auto amount = player_at(player).GetYieldChangePerEarnedGreatPersonClassOnResource(
                yield, type, resource);
            if (amount > 0) {
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::multiply(amount, great_people->CountPeopleReceivedByPlayer(type, player)));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Yields::IsBonusValid(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row) const {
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
            && (!owner.civilization_traits || Simulation::PlotYield::contains(*owner.civilization_traits, exclusion.trait)
                || !owner.leader_traits || Simulation::PlotYield::contains(*owner.leader_traits, exclusion.trait))) {
            return false;
        }
    }
    return true;
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2a41070
bool MapChange::MatchesOtherDistrictPlot(const GameCore::Map::IInstance::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a41090
bool MapChange::MatchesSpecificDistrictPlot(const GameCore::Map::IInstance::Plot& target) const {
    return plot == target.index;
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3f150
Simulation::PlotYield::Index Yields::GetPlayerYieldFrom(Simulation::PlotYield::Index player, const Simulation::PlotYield::Adjacency* row, Simulation::PlotYield::Index yield,
    const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes, std::vector<Simulation::PlotYield::Index>* tiles) const {
    if (!row || !plot || !IsBonusValid(player, row)
        || (yield != -1 && row->change.yield != yield)) {
        return 0;
    }
    const auto amount = Simulation::PlotYield::q8(row->change.amount);
    Simulation::PlotYield::Index total = row->self ? amount : 0;
    if (row->river && plots.at(plot->index).river) {
        total = Simulation::PlotYield::add(total, amount);
        if (tiles) {
            tiles->push_back(plot->index);
        }
    }
    for (Simulation::PlotYield::Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot->location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        bool include = false;
        const auto contribute = [&] {
            total = Simulation::PlotYield::add(total, amount);
            include = true;
        };
        const auto resource = ReadRevealedResource(player, neighbor->index);
        if (row->sea_resource && other.IsWater(defs) && resource != -1
            && defs.resources.at(resource).class_hash != Simulation::PlotYield::artifact_class) {
            contribute();
        }
        if (resource != -1) {
            const auto& type = defs.resources.at(resource);
            if (row->resource && type.class_hash != Simulation::PlotYield::artifact_class) {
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
            const auto found = std::ranges::find_if(changes, [&](const Simulation::PlotYield::MapChange& change) {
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
                const auto found = std::ranges::find_if(changes, [&](const Simulation::PlotYield::MapChange& change) {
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
        const auto divisor = Simulation::PlotYield::q8(row->tiles_required);
        if (divisor == 0) {
            throw std::domain_error("zero adjacency divisor in Q8");
        }
        total = static_cast<Simulation::PlotYield::Index>((std::int64_t{total} * 256) / divisor);
    }
    if (yield == -1) {
        total = defs.NormalizeYields(total, yield);
    }
    return total >> 8;
}

// Linux XP2 RVA 0x2a3fd30
Simulation::PlotYield::Index Yields::GetPlayerBonusTechYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = Simulation::PlotYield::find_type(defs.improvements, improvement);
    Simulation::PlotYield::Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && Simulation::PlotYield::matches(row->change, yield) && row->tech != -1 && has_tech(owner, row->tech)) {
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fe40
Simulation::PlotYield::Index Yields::GetPlayerBonusCivicYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = Simulation::PlotYield::find_type(defs.improvements, improvement);
    Simulation::PlotYield::Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && Simulation::PlotYield::matches(row->change, yield) && row->civic != -1 && has_civic(owner, row->civic)) {
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fc60
Simulation::PlotYield::Index Yields::GetPlayerBonusYieldFromModifiers(Simulation::PlotYield::Index improvement, const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const {
    if (!effects) {
        return 0;
    }
    const auto handle = effects->add(plot, owning_city(plots.at(plot.index)), improvement);
    const auto result = Simulation::PlotYield::q8(effects->get(handle).GetPlotYield(yield));
    effects->remove(handle);
    return result;
}

// Linux XP2 RVA 0x2a3ee50
Simulation::PlotYield::Index Yields::GetPlayerYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield,
    const GameCore::Map::IInstance::Plot* plot, std::vector<Simulation::PlotYield::Contribution>* contributions) const {
    if (!Simulation::PlotYield::in_range(defs.improvements, improvement)) {
        return 0;
    }
    const auto& type = defs.improvements[improvement];
    Simulation::PlotYield::Index total = 0;
    for (const auto& row : type.changes) {
        if (row.yield == -1) {
            throw std::invalid_argument("missing improvement yield reference");
        }
        if (yield == -1) {
            total = Simulation::PlotYield::add(total, defs.NormalizeYields(Simulation::PlotYield::q8(row.amount), row.yield));
        } else if (row.yield == yield) {
            total = Simulation::PlotYield::add(total, Simulation::PlotYield::q8(row.amount));
            break;
        }
    }
    for (const auto& ref : type.adjacency) {
        std::vector<Simulation::PlotYield::Index> tiles;
        const auto* row = ref.row == -1 ? nullptr : &defs.adjacency.at(ref.row);
        const auto amount = GetPlayerYieldFrom(player, row, yield, plot, {},
            contributions ? &tiles : nullptr);
        total = Simulation::PlotYield::add(total, Simulation::PlotYield::q8(amount));
        if (contributions && !tiles.empty()) {
            contributions->push_back({ref.id_hash, std::move(tiles)});
        }
    }
    if (contributions) {
        total = Simulation::PlotYield::add(total, GetPlayerBonusYieldFromModifiers(improvement, Simulation::PlotYield::required(plot), yield));
    }
    total = Simulation::PlotYield::add(total, GetPlayerBonusTechYieldFrom(player, improvement, yield));
    total = Simulation::PlotYield::add(total, GetPlayerBonusCivicYieldFrom(player, improvement, yield));
    return total >> 8;
}

// Linux XP2 RVA 0x2a3ed90
Simulation::PlotYield::Index Yields::GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
    std::vector<Simulation::PlotYield::Contribution>* contributions) const {
    if (improvement == -1 || !plot) {
        return 0;
    }
    const auto owner = plots.at(plot->index).owner;
    return owner == -1 ? 0 : GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2bf5ad0
Simulation::PlotYield::Index Yields::GetYield(Simulation::PlotYield::PlotInput input, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player, bool natural_only) const {
    const auto& plot = input.is_final_kind_of(0) ? input.plot
        : Simulation::PlotYield::required(map.GetPlot(input.plot.GetLocation()));
    const auto& data = plots.at(plot.index);
    if (data.owner != -1) {
        player = data.owner;
    }
    if (data.wonder != -1 || (data.impassable && (data.owner == -1
        || !player_at(data.owner).GetTerrainWorkImpassable(data.terrain)))) {
        return 0;
    }

    const auto& names = defs.types;
    Simulation::PlotYield::Index total = 0;
    if (!data.IsCity(defs) && data.GetDistrictType() != -1) {
        if (natural_only || !data.IsDistrictComplete()) {
            return 0;
        }
        const auto citizens = [&](const Simulation::PlotYield::CitizenChanges& rows) {
            for (const auto& row : rows) {
                if (row && names.NameToYieldType(row->yield) == yield) {
                    total = Simulation::PlotYield::add(total, row->amount);
                }
            }
        };
        citizens(defs.districts.at(data.GetDistrictType()).citizens);
        if (const auto* city = owning_city(data)) {
            std::vector<Simulation::PlotYield::Index> buildings;
            (void)GetBuildingsAtLocation(Simulation::PlotYield::required(city->buildings), plot.index, buildings);
            for (auto type : buildings) {
                citizens(defs.buildings.at(type).citizens);
            }
        }
        return total;
    }

    if (data.terrain != -1) {
        const auto type = defs.terrains.at(data.terrain).GetTerrainTypeHash();
        for (const auto& entry : defs.terrain_changes) {
            if (!Simulation::PlotYield::matches(entry, type, names, yield)) {
                continue;
            }
            Simulation::PlotYield::Index multiplier = 1;
            for (Simulation::PlotYield::Index dir = 0; dir < 6; ++dir) {
                const auto* adjacent = map.GetAdjacentPlot(plot.location.x, plot.location.y, dir);
                if (adjacent) {
                    const auto feature = plots.at(adjacent->index).feature;
                    if (feature != -1 && defs.features.at(feature).IsDoubleAdjacentTerrainYield()) {
                        multiplier = 2;
                    }
                }
            }
            total = Simulation::PlotYield::multiply(Simulation::PlotYield::amount(entry), multiplier);
            break;
        }
    }
    if (data.feature != -1) {
        const auto& feature = defs.features.at(data.feature);
        if (feature.IsNaturalWonder()) {
            total = 0;
        }
        for (const auto& entry : defs.feature_changes) {
            if (Simulation::PlotYield::matches(entry, feature.GetFeatureTypeHash(), names, yield)) {
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::amount(entry));
                break;
            }
        }
    }
    total = Simulation::PlotYield::add(total, features.GetPlotYield(plot.index, yield));
    const auto visible = GetVisibleResource(player, data.resource);
    if (visible != -1) {
        for (const auto& entry : defs.resources.at(visible).GetYieldChangeCollection()) {
            if (!entry) continue;
            if (const auto change = Simulation::PlotYield::matching_amount(*entry, yield)) {
                total = Simulation::PlotYield::add(total, *change);
                break;
            }
        }
    }
    if (!natural_only) {
        if (data.improvement != -1 && !data.pillaged) {
            const auto& type = defs.improvements.at(data.improvement);
            for (const auto& row : type.changes) {
                if (Simulation::PlotYield::matches(row, yield)) {
                    total = Simulation::PlotYield::add(total, GetYieldFrom(data.improvement, yield, &plot));
                    break;
                }
            }
            if (names.NameToYieldType(type.appeal_yield) == yield) {
                const auto value = Simulation::PlotYield::multiply(GetAppeal(plot), type.appeal_percent) / 100;
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::q8(value) >> 8);
            }
            const auto instance = data.GetImprovement();
            if (instance.IsValid() && Simulation::PlotYield::in_range(defs.yields, yield)) {
                const auto* changes = Simulation::PlotYield::find_property(instance.GetProperties(), Simulation::PlotYield::yield_changes);
                if (const auto* values = changes ? changes->AsMap() : nullptr) {
                    if (const auto* property = Simulation::PlotYield::find_property(*values, defs.yields[yield].hash)) {
                        total = Simulation::PlotYield::add(total, property->AsInt());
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
            total = Simulation::PlotYield::add(total, data.effects->GetPlotYield(yield));
        }
    }
    for (Simulation::PlotYield::Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        if (other.feature != -1) {
            for (const auto& entry : defs.features.at(other.feature).GetAdjacentYields()) {
                if (const auto change = Simulation::PlotYield::matching_amount(entry, yield)) {
                    total = Simulation::PlotYield::add(total, *change);
                }
            }
        }
        const auto district = Simulation::PlotYield::find_type(defs.districts, other.GetDistrictType());
        if (district == -1 || natural_only) {
            continue;
        }
        const auto* city = owning_city(other);
        if (!city || city->key.owner != data.owner) {
            continue;
        }
        for (const auto& row : defs.districts[district].adjacent) {
            if (!Simulation::PlotYield::matches(row.change, yield) || (data.improvement != -1 && row.unimproved)) {
                continue;
            }
            const auto building = Simulation::PlotYield::find_type(defs.buildings, row.building);
            if (building != -1) {
                const auto& buildings = Simulation::PlotYield::required(city->buildings);
                if (buildings.GetBuildingLocation(building) != neighbor->index
                    || buildings.IsPillaged(building)) {
                    continue;
                }
            }
            const auto appeal = GetAppeal(plot);
            if (appeal >= row.minimum && appeal <= row.maximum) {
                total = Simulation::PlotYield::add(total, row.change.amount);
            }
        }
    }
    if (!natural_only) {
        if (players.IsValid(player) && data.resource != -1 && players.GetValidPlayer(player)) {
            total = Simulation::PlotYield::add(total,
                CalculateYieldChangePerEarnedGreatPersonClassOnResource(player, yield, data.resource));
        }
        if (const auto* city = owning_city(data)) {
            if (city->GetYieldPerFlood(yield) > 0 && data.floodplain_river) {
                const auto floods = data.floodplain_river->GetFloods(-1);
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::multiply(floods, city->GetYieldPerFlood(yield)));
            }
            if (city->HasCityTerrainAdjacentImprovementModifier(data.terrain, yield)) {
                for (Simulation::PlotYield::Index dir = 0; dir < 6; ++dir) {
                    const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
                    if (!neighbor) {
                        continue;
                    }
                    const auto& other = plots.at(neighbor->index);
                    if (other.owner == data.owner && other.improvement != -1) {
                        total = Simulation::PlotYield::add(total, city->GetCityTerrainAdjacentImprovementModifier(
                            data.terrain, other.improvement, yield) >> 8);
                    }
                }
            }
            if (data.owner != -1 && city->GetYieldPerTerrainClassCitiesImprovement(
                yield, data.improvement) > 0) {
                const auto amount = city->GetYieldPerTerrainClassCitiesImprovement(yield, data.improvement);
                total = Simulation::PlotYield::add(total, Simulation::PlotYield::multiply(amount, GetNumDifferentTerrainTypesForCities(data.owner)));
            }
        }
    }
    if (yield == names.food && climate.GetActiveDroughtTypeAtPlot(plot.index) != -1) {
        const auto* city = data.owner == -1 ? nullptr : owning_city(data);
        if (!city || !HasDroughtPrevention(*city)) {
            total = std::max(0, static_cast<Simulation::PlotYield::Index>(static_cast<Simulation::PlotYield::Hash>(total) - defs.drought_loss));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2bc9650
Simulation::PlotYield::Index Yields::GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index player, bool natural_only) const {
    return GetYield(plot, yield, player, natural_only);
}

// Linux XP2 RVA 0x2bc9690
Simulation::PlotYield::Index Yields::GetPlotYield(const GameCore::Map::IInstance::Plot& plot, Simulation::PlotYield::Index yield) const {
    return GetPlotYield(plot, yield, local_observer, false);
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

Index WorkerQuery::operator()(Index plot, Index yield, Index player) const {
    if (static_cast<Hash>(plot) >= plots.size() || !plots[plot].present) {
        return 0;
    }
    const auto* actual = rules.map.GetPlot(plots[plot].location);
    return actual ? rules.GetPlotYield(*actual, yield, player, false) : 0;
}

} // namespace Simulation::PlotYield

namespace GameCore::AI {

// XP2 pending 0x21c2ee0
GameCore::FixedPoint ValueManager::Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21c2ee0: push   rbp
    0x21c2ee1: push   r15
    0x21c2ee3: push   r14
    0x21c2ee5: push   r12
    0x21c2ee7: push   rbx
    0x21c2ee8: sub    rsp,0x110
    0x21c2eef: mov    r12,r9
    0x21c2ef2: mov    ebp,r8d
    0x21c2ef5: mov    ebx,ecx
    0x21c2ef7: mov    r15,rdx
    0x21c2efa: mov    r14,rdi
    0x21c2efd: cmp    ebx,ebp
    0x21c2eff: jge    21c2fd7
    0x21c2f05: lea    rdi,[rsp+0x30]
    0x21c2f0a: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21c2f0f: mov    DWORD PTR [rsp+0xe4],ebx
    0x21c2f16: mov    DWORD PTR [rsp+0xe8],ebp
    0x21c2f1d: mov    QWORD PTR [rsp+0xb0],r12
    0x21c2f25: mov    rdi,r12
    0x21c2f28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c2f2d: mov    DWORD PTR [rsp+0x70],eax
    0x21c2f31: mov    rdi,r15
    0x21c2f34: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21c2f39: movss  DWORD PTR [rsp+0xec],xmm0
    0x21c2f42: mov    rdi,r12
    0x21c2f45: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21c2f4a: mov    rdi,rax
    0x21c2f4d: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x21c2f52: cmp    eax,0xffffffff
    0x21c2f55: jne    21c2f67
    0x21c2f57: mov    rdi,r12
    0x21c2f5a: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21c2f5f: mov    rdi,rax
    0x21c2f62: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x21c2f67: mov    DWORD PTR [rsp+0x78],eax
    0x21c2f6b: lea    rdi,[rsp+0x8]
    0x21c2f70: xor    esi,esi
    0x21c2f72: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c2f77: mov    rbx,QWORD PTR [rsp+0x140]
    0x21c2f7f: test   rbx,rbx
    0x21c2f82: je     21c2fbe
    0x21c2f84: lea    rdi,[rsp+0x18]
    0x21c2f89: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21c2f8e: lea    rdi,[rsp+0x10]
    0x21c2f93: lea    rsi,[rsp+0x30]
    0x21c2f98: lea    rcx,[rsp+0x18]
    0x21c2f9d: mov    rdx,rbx
    0x21c2fa0: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c2fa5: lea    rdi,[rsp+0x8]
    0x21c2faa: lea    rsi,[rsp+0x10]
    0x21c2faf: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c2fb4: lea    rdi,[rsp+0x18]
    0x21c2fb9: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c2fbe: lea    rsi,[rsp+0x8]
    0x21c2fc3: mov    rdi,r14
    0x21c2fc6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c2fcb: lea    rdi,[rsp+0x30]
    0x21c2fd0: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c2fd5: jmp    21c2fe6
    0x21c2fd7: mov    rsi,QWORD PTR [rip+0x19493aa]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c2fde: mov    rdi,r14
    0x21c2fe1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c2fe6: mov    rax,r14
    0x21c2fe9: add    rsp,0x110
    0x21c2ff0: pop    rbx
    0x21c2ff1: pop    r12
    0x21c2ff3: pop    r14
    0x21c2ff5: pop    r15
    0x21c2ff7: pop    rbp
    0x21c2ff8: ret
    0x21c2ff9: mov    rbx,rax
    0x21c2ffc: lea    rdi,[rsp+0x18]
    0x21c3001: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c3006: jmp    21c3011
    0x21c3008: jmp    21c300e
    0x21c300a: jmp    21c300e
    0x21c300c: jmp    21c300e
    0x21c300e: mov    rbx,rax
    0x21c3011: lea    rdi,[rsp+0x30]
    0x21c3016: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c301b: mov    rdi,rbx
    0x21c301e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c2ee0);
}

// XP2 pending 0x21c3030
GameCore::FixedPoint ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const ModList & mods, GameCore::AI::AiMapChanges & changes) {
    /* XP2 assembly
    0x21c3030: push   rbp
    0x21c3031: push   r15
    0x21c3033: push   r14
    0x21c3035: push   r13
    0x21c3037: push   r12
    0x21c3039: push   rbx
    0x21c303a: sub    rsp,0x108
    0x21c3041: mov    r14,rcx
    0x21c3044: mov    rbp,rdx
    0x21c3047: mov    QWORD PTR [rsp+0x18],rsi
    0x21c304c: xor    esi,esi
    0x21c304e: mov    QWORD PTR [rsp+0x8],rdi
    0x21c3053: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3058: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21c305d: mov    rdi,rax
    0x21c3060: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21c3065: mov    rdi,rax
    0x21c3068: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x21c306d: mov    rdi,rbp
    0x21c3070: call   1f93bd0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21c3075: mov    rbx,rax
    0x21c3078: mov    rdi,rbp
    0x21c307b: call   1eedd70 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21c3080: mov    r13,rax
    0x21c3083: cmp    rbx,r13
    0x21c3086: je     21c3175
    0x21c308c: lea    r15,[rsp+0x28]
    0x21c3091: lea    r12,[rsp+0x20]
    0x21c3096: cs nop WORD PTR [rax+rax*1+0x0]
    0x21c30a0: mov    rdi,r15
    0x21c30a3: mov    rsi,QWORD PTR [rsp+0x18]
    0x21c30a8: call   1e649c0 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x21c30ad: mov    rdi,r15
    0x21c30b0: mov    rsi,rbx
    0x21c30b3: mov    rdx,r14
    0x21c30b6: call   1e0e4d0 <GameCore::AI::GameEffectAnalyzer::AnalyzeModifier(GameCore::AI::GameModifierAnalysis&, GameCore::AI::ModifierAnalyzer const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c30bb: test   al,al
    0x21c30bd: je     21c3160
    0x21c30c3: cmp    DWORD PTR [rsp+0x8c],0xffffffff
    0x21c30cb: je     21c3115
    0x21c30cd: mov    rbp,r14
    0x21c30d0: mov    esi,DWORD PTR [rsp+0xe8]
    0x21c30d7: mov    rdi,r12
    0x21c30da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c30df: lea    r14,[rsp+0x10]
    0x21c30e4: mov    edx,DWORD PTR [rsp+0x8c]
    0x21c30eb: xor    ecx,ecx
    0x21c30ed: mov    rdi,r14
    0x21c30f0: mov    rsi,r12
    0x21c30f3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c30f8: mov    rdi,QWORD PTR [rsp+0x8]
    0x21c30fd: mov    rsi,r14
    0x21c3100: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3105: mov    DWORD PTR [rsp+0x8c],0xffffffff
    0x21c3110: mov    r14,rbp
    0x21c3113: jmp    21c3160
    0x21c3115: mov    esi,DWORD PTR [rsp+0xe8]
    0x21c311c: cmp    esi,0xff800000
    0x21c3122: mov    eax,0xff800001
    0x21c3127: cmovle esi,eax
    0x21c312a: cmp    esi,0x800000
    0x21c3130: mov    eax,0x7fffff
    0x21c3135: cmovge esi,eax
    0x21c3138: lea    rbp,[rsp+0x10]
    0x21c313d: mov    rdi,rbp
    0x21c3140: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3145: mov    rdi,QWORD PTR [rsp+0x8]
    0x21c314a: mov    rsi,rbp
    0x21c314d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3152: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21c3160: mov    rdi,r15
    0x21c3163: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c3168: add    rbx,0x38
    0x21c316c: cmp    r13,rbx
    0x21c316f: jne    21c30a0
    0x21c3175: mov    rax,QWORD PTR [rsp+0x8]
    0x21c317a: add    rsp,0x108
    0x21c3181: pop    rbx
    0x21c3182: pop    r12
    0x21c3184: pop    r13
    0x21c3186: pop    r14
    0x21c3188: pop    r15
    0x21c318a: pop    rbp
    0x21c318b: ret
    0x21c318c: jmp    21c3190
    0x21c318e: jmp    21c3190
    0x21c3190: mov    rbx,rax
    0x21c3193: lea    rdi,[rsp+0x28]
    0x21c3198: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c319d: mov    rdi,rbx
    0x21c31a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c3030);
}

// XP2 pending 0x21c31b0
GameCore::FixedPoint ValueManager::Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes) {
    /* XP2 assembly
    0x21c31b0: push   rbp
    0x21c31b1: push   r15
    0x21c31b3: push   r14
    0x21c31b5: push   r13
    0x21c31b7: push   r12
    0x21c31b9: push   rbx
    0x21c31ba: sub    rsp,0x2f8
    0x21c31c1: mov    r14,r9
    0x21c31c4: mov    QWORD PTR [rsp+0x68],rdx
    0x21c31c9: mov    r15d,esi
    0x21c31cc: mov    rbp,rdi
    0x21c31cf: mov    DWORD PTR [rsp+0x4c],r8d
    0x21c31d4: mov    DWORD PTR [rsp+0x44],ecx
    0x21c31d8: cmp    ecx,r8d
    0x21c31db: jge    21c3861
    0x21c31e1: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21c31e6: mov    rdi,rax
    0x21c31e9: mov    esi,r15d
    0x21c31ec: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x21c31f1: mov    r12,rax
    0x21c31f4: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x21c31f9: mov    rbx,rax
    0x21c31fc: mov    rdi,r12
    0x21c31ff: call   1f4ee10 <GameCore::Definition::Building::GetBuildingTypeHash() const@plt>
    0x21c3204: mov    rdi,rbx
    0x21c3207: mov    esi,eax
    0x21c3209: call   1ef6f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::Find(unsigned int) const@plt>
    0x21c320e: test   r12,r12
    0x21c3211: je     21c3861
    0x21c3217: mov    QWORD PTR [rsp+0x70],rax
    0x21c321c: mov    QWORD PTR [rsp+0x28],r14
    0x21c3221: mov    QWORD PTR [rsp+0x98],rbp
    0x21c3229: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21c322e: mov    rdi,rax
    0x21c3231: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21c3236: mov    rdi,rax
    0x21c3239: call   1e8c080 <GameCore::AI::GlobalAi::GetBuildingModifierAnalyzers() const@plt>
    0x21c323e: mov    DWORD PTR [rsp+0x5c],r15d
    0x21c3243: movsxd rsi,r15d
    0x21c3246: mov    rdi,rax
    0x21c3249: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21c324e: mov    QWORD PTR [rsp+0x90],rax
    0x21c3256: lea    rdi,[rsp+0x30]
    0x21c325b: xor    esi,esi
    0x21c325d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3262: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21c3267: mov    QWORD PTR [rsp+0x60],rax
    0x21c326c: mov    rdi,r12
    0x21c326f: call   1e83100 <GameCore::Definition::Building::GetYieldChanges() const@plt>
    0x21c3274: mov    rbx,rax
    0x21c3277: mov    rdi,rbx
    0x21c327a: call   1f35f60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::begin() const@plt>
    0x21c327f: mov    rbp,rax
    0x21c3282: mov    rdi,rbx
    0x21c3285: call   1f0b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::end() const@plt>
    0x21c328a: mov    QWORD PTR [rsp+0xa0],rax
    0x21c3292: cmp    rbp,rax
    0x21c3295: mov    r15,r12
    0x21c3298: mov    QWORD PTR [rsp+0x50],r15
    0x21c329d: je     21c35e3
    0x21c32a3: lea    r12,[rsp+0x20]
    0x21c32a8: lea    r13,[rsp+0x38]
    0x21c32ad: nop    DWORD PTR [rax]
    0x21c32b0: mov    rbx,QWORD PTR [rbp+0x0]
    0x21c32b4: test   rbx,rbx
    0x21c32b7: je     21c35d1
    0x21c32bd: mov    QWORD PTR [rsp+0x78],rbp
    0x21c32c2: mov    rdi,rbx
    0x21c32c5: call   1f9e8d0 <GameCore::Definition::Building_YieldChange::GetYieldReference() const@plt>
    0x21c32ca: mov    rdi,rax
    0x21c32cd: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c32d2: mov    r14d,eax
    0x21c32d5: mov    rbp,QWORD PTR [rsp+0x330]
    0x21c32dd: mov    rdi,rbp
    0x21c32e0: mov    esi,r14d
    0x21c32e3: call   1f8ad50 <GameCore::City::Instance::GetYieldModifier(GameCore::YieldTypes) const@plt>
    0x21c32e8: cvtsi2ss xmm0,eax
    0x21c32ec: movss  xmm1,DWORD PTR [rip+0xc3a890]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21c32f4: mulss  xmm0,xmm1
    0x21c32f8: movss  xmm1,DWORD PTR [rip+0xc3796c]        # 2dfac6c <_fini+0xc98>
    0x21c3300: addss  xmm0,xmm1
    0x21c3304: lea    r15,[rsp+0x168]
    0x21c330c: mov    rdi,r15
    0x21c330f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c3314: mov    rdi,rbp
    0x21c3317: mov    ebp,r14d
    0x21c331a: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c331f: mov    rdi,rax
    0x21c3322: mov    esi,DWORD PTR [rsp+0x5c]
    0x21c3326: mov    edx,ebp
    0x21c3328: call   1ef9130 <GameCore::City::Buildings::GetYieldModifier(GameCore::BuildingTypes, GameCore::YieldTypes) const@plt>
    0x21c332d: xorps  xmm0,xmm0
    0x21c3330: cvtsi2ss xmm0,eax
    0x21c3334: mulss  xmm0,DWORD PTR [rip+0xc3a848]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21c333c: addss  xmm0,DWORD PTR [rip+0xc37928]        # 2dfac6c <_fini+0xc98>
    0x21c3344: mov    r15,r12
    0x21c3347: lea    r12,[rsp+0x290]
    0x21c334f: mov    rdi,r12
    0x21c3352: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c3357: lea    r14,[rsp+0x158]
    0x21c335f: mov    rdi,r14
    0x21c3362: lea    rsi,[rsp+0x168]
    0x21c336a: mov    rdx,r12
    0x21c336d: mov    r12,r15
    0x21c3370: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c3375: mov    rdi,rbx
    0x21c3378: call   1fa3ba0 <GameCore::Definition::Building_YieldChange::GetYieldChange() const@plt>
    0x21c337d: mov    rdi,r12
    0x21c3380: mov    esi,eax
    0x21c3382: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3387: lea    rbx,[rsp+0x160]
    0x21c338f: mov    rdi,rbx
    0x21c3392: mov    rsi,r14
    0x21c3395: mov    rdx,r12
    0x21c3398: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c339d: mov    rdi,r13
    0x21c33a0: mov    rsi,rbx
    0x21c33a3: mov    edx,ebp
    0x21c33a5: mov    rbx,QWORD PTR [rsp+0x28]
    0x21c33aa: mov    rcx,rbx
    0x21c33ad: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c33b2: lea    rdi,[rsp+0x30]
    0x21c33b7: mov    rsi,r13
    0x21c33ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c33bf: xor    esi,esi
    0x21c33c1: mov    rdi,r13
    0x21c33c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c33c9: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c33ce: call   1f93ad0 <GameCore::Definition::Building::GetGreatWorkCollection() const@plt>
    0x21c33d3: mov    rdi,rax
    0x21c33d6: call   1f0bb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::GetCount() const@plt>
    0x21c33db: test   eax,eax
    0x21c33dd: je     21c3432
    0x21c33df: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c33e7: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c33ec: mov    rdi,QWORD PTR [rsp+0x60]
    0x21c33f1: mov    esi,eax
    0x21c33f3: call   1e90b20 <GameCore::Game::Eras::GetPlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x21c33f8: lea    r15,[rsp+0x150]
    0x21c3400: mov    rdi,r15
    0x21c3403: mov    esi,eax
    0x21c3405: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c340a: mov    rax,QWORD PTR [rip+0x195d2a7]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c3411: mov    edx,DWORD PTR [rax]
    0x21c3413: mov    r8d,0xffffffff
    0x21c3419: mov    rdi,r12
    0x21c341c: mov    rsi,r15
    0x21c341f: mov    rcx,rbx
    0x21c3422: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c3427: mov    rdi,r13
    0x21c342a: mov    rsi,r12
    0x21c342d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3432: mov    rax,QWORD PTR [rip+0x195060f]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x21c3439: cmp    ebp,DWORD PTR [rax]
    0x21c343b: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3443: jne    21c3495
    0x21c3445: mov    rdi,rbx
    0x21c3448: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c344d: mov    rdi,QWORD PTR [rsp+0x60]
    0x21c3452: mov    esi,eax
    0x21c3454: call   1f35520 <GameCore::Game::Eras::GetPlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x21c3459: lea    rbp,[rsp+0x148]
    0x21c3461: mov    rdi,rbp
    0x21c3464: mov    esi,eax
    0x21c3466: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c346b: mov    rax,QWORD PTR [rip+0x195d246]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c3472: mov    edx,DWORD PTR [rax]
    0x21c3474: mov    r8d,0xffffffff
    0x21c347a: mov    rdi,r12
    0x21c347d: mov    rsi,rbp
    0x21c3480: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c3485: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c348a: mov    rdi,r13
    0x21c348d: mov    rsi,r12
    0x21c3490: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3495: mov    r15,QWORD PTR [rsp+0x50]
    0x21c349a: mov    rdi,r15
    0x21c349d: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x21c34a2: test   rax,rax
    0x21c34a5: mov    rbp,QWORD PTR [rsp+0x78]
    0x21c34aa: je     21c3520
    0x21c34ac: mov    rdi,r15
    0x21c34af: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x21c34b4: mov    rdi,rax
    0x21c34b7: call   1e97070 <GameCore::Definition::District::GetMilitaryDomainHash() const@plt>
    0x21c34bc: mov    edi,eax
    0x21c34be: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21c34c3: cmp    eax,0x1
    0x21c34c6: jne    21c3520
    0x21c34c8: mov    rdi,rbx
    0x21c34cb: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c34d0: mov    rdi,QWORD PTR [rsp+0x60]
    0x21c34d5: mov    esi,eax
    0x21c34d7: call   1ea5780 <GameCore::Game::Eras::GetPlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x21c34dc: lea    rbx,[rsp+0x140]
    0x21c34e4: mov    rdi,rbx
    0x21c34e7: mov    esi,eax
    0x21c34e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c34ee: mov    rax,QWORD PTR [rip+0x195d1c3]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c34f5: mov    edx,DWORD PTR [rax]
    0x21c34f7: mov    r8d,0xffffffff
    0x21c34fd: mov    rdi,r12
    0x21c3500: mov    rsi,rbx
    0x21c3503: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c350b: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c3510: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c3515: mov    rdi,r13
    0x21c3518: mov    rsi,r12
    0x21c351b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3520: mov    rdi,r15
    0x21c3523: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21c3528: test   rax,rax
    0x21c352b: je     21c354a
    0x21c352d: mov    rdi,r15
    0x21c3530: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21c3535: mov    rdi,rax
    0x21c3538: call   1ed10c0 <GameCore::Definition::Technology::GetEraReference() const@plt>
    0x21c353d: mov    rdi,rax
    0x21c3540: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21c3545: cmp    eax,0x4
    0x21c3548: jg     21c3574
    0x21c354a: mov    rdi,r15
    0x21c354d: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x21c3552: test   rax,rax
    0x21c3555: je     21c35c4
    0x21c3557: mov    rdi,r15
    0x21c355a: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x21c355f: mov    rdi,rax
    0x21c3562: call   1f505d0 <GameCore::Definition::Civic::GetEraReference() const@plt>
    0x21c3567: mov    rdi,rax
    0x21c356a: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21c356f: cmp    eax,0x5
    0x21c3572: jl     21c35c4
    0x21c3574: mov    rdi,rbx
    0x21c3577: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c357c: mov    rdi,QWORD PTR [rsp+0x60]
    0x21c3581: mov    esi,eax
    0x21c3583: call   1e70090 <GameCore::Game::Eras::GetPlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x21c3588: lea    rbx,[rsp+0x138]
    0x21c3590: mov    rdi,rbx
    0x21c3593: mov    esi,eax
    0x21c3595: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c359a: mov    rax,QWORD PTR [rip+0x195d117]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c35a1: mov    edx,DWORD PTR [rax]
    0x21c35a3: mov    r8d,0xffffffff
    0x21c35a9: mov    rdi,r12
    0x21c35ac: mov    rsi,rbx
    0x21c35af: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c35b4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c35b9: mov    rdi,r13
    0x21c35bc: mov    rsi,r12
    0x21c35bf: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c35c4: lea    rdi,[rsp+0x30]
    0x21c35c9: mov    rsi,r13
    0x21c35cc: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c35d1: add    rbp,0x8
    0x21c35d5: cmp    QWORD PTR [rsp+0xa0],rbp
    0x21c35dd: jne    21c32b0
    0x21c35e3: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c35eb: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c35f0: mov    r14,rax
    0x21c35f3: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21c35f8: mov    rbx,rax
    0x21c35fb: mov    rdi,rbx
    0x21c35fe: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x21c3603: mov    rbp,rax
    0x21c3606: mov    rdi,rbx
    0x21c3609: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x21c360e: mov    rbx,rax
    0x21c3611: cmp    rbp,rbx
    0x21c3614: je     21c3682
    0x21c3616: lea    r15,[rsp+0x130]
    0x21c361e: lea    r12,[rsp+0x168]
    0x21c3626: cs nop WORD PTR [rax+rax*1+0x0]
    0x21c3630: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3634: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c3639: mov    r13d,eax
    0x21c363c: mov    rdi,r14
    0x21c363f: mov    esi,DWORD PTR [rsp+0x5c]
    0x21c3643: mov    edx,r13d
    0x21c3646: call   1e008f0 <GameCore::City::Buildings::GetYieldChange(GameCore::BuildingTypes, GameCore::YieldTypes) const@plt>
    0x21c364b: test   eax,eax
    0x21c364d: jle    21c3679
    0x21c364f: mov    rdi,r15
    0x21c3652: mov    esi,eax
    0x21c3654: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3659: mov    rdi,r12
    0x21c365c: mov    rsi,r15
    0x21c365f: mov    edx,r13d
    0x21c3662: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c3667: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c366c: lea    rdi,[rsp+0x30]
    0x21c3671: mov    rsi,r12
    0x21c3674: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3679: add    rbp,0x8
    0x21c367d: cmp    rbx,rbp
    0x21c3680: jne    21c3630
    0x21c3682: lea    rbx,[rsp+0x290]
    0x21c368a: mov    rdi,rbx
    0x21c368d: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x21c3692: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c369a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c369f: mov    DWORD PTR [rsp+0x8],0x0
    0x21c36a7: mov    DWORD PTR [rsp],0x0
    0x21c36ae: xor    ecx,ecx
    0x21c36b0: xor    r8d,r8d
    0x21c36b3: xor    r9d,r9d
    0x21c36b6: mov    rdi,rax
    0x21c36b9: mov    esi,DWORD PTR [rsp+0x5c]
    0x21c36bd: mov    rdx,rbx
    0x21c36c0: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x21c36c5: cmp    DWORD PTR [rsp+0x2a8],0xffffffff
    0x21c36cd: jne    21c370c
    0x21c36cf: cmp    DWORD PTR [rsp+0x2a4],0xffffffff
    0x21c36d7: jne    21c370c
    0x21c36d9: cmp    DWORD PTR [rsp+0x2b4],0xffffffff
    0x21c36e1: jne    21c370c
    0x21c36e3: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c36e8: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21c36ed: lea    rbx,[rsp+0x168]
    0x21c36f5: mov    rdi,rbx
    0x21c36f8: mov    esi,eax
    0x21c36fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c36ff: lea    rdi,[rsp+0x30]
    0x21c3704: mov    rsi,rbx
    0x21c3707: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c370c: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c3711: call   1eeb620 <GameCore::Definition::Building::GetGreatPersonPointsReference() const@plt>
    0x21c3716: mov    rbp,rax
    0x21c3719: mov    rdi,rbp
    0x21c371c: call   1f01b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::begin() const@plt>
    0x21c3721: mov    rbx,rax
    0x21c3724: mov    rdi,rbp
    0x21c3727: call   1ec5370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::end() const@plt>
    0x21c372c: mov    r13,rax
    0x21c372f: cmp    rbx,r13
    0x21c3732: je     21c37b3
    0x21c3734: lea    r15,[rsp+0x128]
    0x21c373c: lea    r14,[rsp+0x168]
    0x21c3744: lea    r12,[rsp+0x30]
    0x21c3749: nop    DWORD PTR [rax+0x0]
    0x21c3750: mov    rdi,QWORD PTR [rbx]
    0x21c3753: test   rdi,rdi
    0x21c3756: je     21c37aa
    0x21c3758: call   1e6b1b0 <GameCore::Definition::Building_GreatPersonPoint::GetGreatPersonClassReference() const@plt>
    0x21c375d: mov    rdi,rax
    0x21c3760: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21c3765: mov    rbp,rax
    0x21c3768: test   rbp,rbp
    0x21c376b: je     21c37aa
    0x21c376d: mov    rdi,QWORD PTR [rbx]
    0x21c3770: call   1f83df0 <GameCore::Definition::Building_GreatPersonPoint::GetPointsPerTurn() const@plt>
    0x21c3775: mov    rdi,r15
    0x21c3778: mov    esi,eax
    0x21c377a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c377f: mov    rdi,rbp
    0x21c3782: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21c3787: mov    r8d,0xffffffff
    0x21c378d: mov    rdi,r14
    0x21c3790: mov    rsi,r15
    0x21c3793: mov    edx,eax
    0x21c3795: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c379a: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c379f: mov    rdi,r12
    0x21c37a2: mov    rsi,r14
    0x21c37a5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c37aa: add    rbx,0x8
    0x21c37ae: cmp    r13,rbx
    0x21c37b1: jne    21c3750
    0x21c37b3: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c37b8: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21c37bd: test   al,al
    0x21c37bf: mov    r12,QWORD PTR [rsp+0x28]
    0x21c37c4: mov    r15d,DWORD PTR [rsp+0x5c]
    0x21c37c9: je     21c38de
    0x21c37cf: lea    rbx,[rsp+0x120]
    0x21c37d7: mov    esi,0x1
    0x21c37dc: mov    rdi,rbx
    0x21c37df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c37e4: mov    rax,QWORD PTR [rip+0x195379d]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x21c37eb: mov    edx,DWORD PTR [rax]
    0x21c37ed: lea    rbp,[rsp+0x168]
    0x21c37f5: mov    r8d,0xffffffff
    0x21c37fb: mov    rdi,rbp
    0x21c37fe: mov    rsi,rbx
    0x21c3801: mov    rcx,r12
    0x21c3804: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c3809: lea    rdi,[rsp+0x30]
    0x21c380e: mov    rsi,rbp
    0x21c3811: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3816: call   1f0b670 <GameCore::Rules::Era::Get()@plt>
    0x21c381b: mov    rdi,rax
    0x21c381e: mov    esi,r15d
    0x21c3821: call   1fb36a0 <GameCore::Rules::Era::Shared::Instance::GetEraOfPrereqs(GameCore::BuildingTypes)@plt>
    0x21c3826: mov    ebx,eax
    0x21c3828: cmp    ebx,0xffffffff
    0x21c382b: je     21c3875
    0x21c382d: mov    rdi,r12
    0x21c3830: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x21c3835: mov    rdi,rax
    0x21c3838: call   1e76e80 <GameCore::Player::Eras::GetGameEra() const@plt>
    0x21c383d: mov    ebp,eax
    0x21c383f: call   1f0b670 <GameCore::Rules::Era::Get()@plt>
    0x21c3844: mov    rdi,rax
    0x21c3847: mov    esi,ebp
    0x21c3849: mov    edx,ebx
    0x21c384b: call   1f4cce0 <GameCore::Rules::Era::Shared::Instance::GetMaxEra(GameCore::EraTypes, GameCore::EraTypes)@plt>
    0x21c3850: cmp    eax,ebx
    0x21c3852: mov    eax,0xd26a4edd
    0x21c3857: mov    ebx,0xd455d571
    0x21c385c: cmove  ebx,eax
    0x21c385f: jmp    21c387a
    0x21c3861: mov    rsi,QWORD PTR [rip+0x1948b20]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c3868: mov    rdi,rbp
    0x21c386b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c3870: jmp    21c48f7
    0x21c3875: mov    ebx,0xd455d571
    0x21c387a: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x21c387f: mov    rbp,rax
    0x21c3882: mov    rdi,r12
    0x21c3885: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c388a: mov    rdi,rbp
    0x21c388d: mov    esi,ebx
    0x21c388f: mov    edx,eax
    0x21c3891: call   1fa6400 <GameCore::Game::History::Manager::GetEraScore(GameCore::MomentTypes, GameCore::PlayerTypes) const@plt>
    0x21c3896: test   eax,eax
    0x21c3898: jle    21c38de
    0x21c389a: lea    rbx,[rsp+0x118]
    0x21c38a2: mov    rdi,rbx
    0x21c38a5: mov    esi,eax
    0x21c38a7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c38ac: mov    rax,QWORD PTR [rip+0x195ce05]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c38b3: mov    edx,DWORD PTR [rax]
    0x21c38b5: lea    rbp,[rsp+0x168]
    0x21c38bd: mov    r8d,0xffffffff
    0x21c38c3: mov    rdi,rbp
    0x21c38c6: mov    rsi,rbx
    0x21c38c9: mov    rcx,r12
    0x21c38cc: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c38d1: lea    rdi,[rsp+0x30]
    0x21c38d6: mov    rsi,rbp
    0x21c38d9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c38de: lea    rbx,[rsp+0x168]
    0x21c38e6: mov    rdi,rbx
    0x21c38e9: mov    rsi,QWORD PTR [rsp+0x50]
    0x21c38ee: call   1ed84a0 <GameCore::Definition::Building::GetOuterDefenseHitPoints() const@plt>
    0x21c38f3: mov    rdi,rbx
    0x21c38f6: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21c38fb: test   al,al
    0x21c38fd: je     21c3ccb
    0x21c3903: lea    rdi,[rsp+0x20]
    0x21c3908: xor    esi,esi
    0x21c390a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c390f: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3917: mov    rdi,rbx
    0x21c391a: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21c391f: mov    rdi,rax
    0x21c3922: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x21c3927: mov    rdi,rax
    0x21c392a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21c392f: cmp    eax,0x2
    0x21c3932: jb     21c395e
    0x21c3934: lea    rbx,[rsp+0x168]
    0x21c393c: mov    esi,0x1
    0x21c3941: mov    rdi,rbx
    0x21c3944: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3949: lea    rdi,[rsp+0x20]
    0x21c394e: mov    rsi,rbx
    0x21c3951: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3959: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c395e: mov    rdi,rbx
    0x21c3961: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x21c3966: test   al,al
    0x21c3968: je     21c3994
    0x21c396a: lea    rbx,[rsp+0x168]
    0x21c3972: mov    esi,0x2
    0x21c3977: mov    rdi,rbx
    0x21c397a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c397f: lea    rdi,[rsp+0x20]
    0x21c3984: mov    rsi,rbx
    0x21c3987: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c398f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3994: mov    rdi,rbx
    0x21c3997: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c399c: mov    rdi,rax
    0x21c399f: call   1fab0e0 <GameCore::City::Buildings::HasAnyWonders() const@plt>
    0x21c39a4: test   al,al
    0x21c39a6: je     21c39d2
    0x21c39a8: lea    rbx,[rsp+0x168]
    0x21c39b0: mov    esi,0x1
    0x21c39b5: mov    rdi,rbx
    0x21c39b8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c39bd: lea    rdi,[rsp+0x20]
    0x21c39c2: mov    rsi,rbx
    0x21c39c5: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c39cd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c39d2: mov    rdi,rbx
    0x21c39d5: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c39da: cdqe
    0x21c39dc: imul   rax,rax,0x66666667
    0x21c39e3: mov    rcx,rax
    0x21c39e6: sar    rcx,0x21
    0x21c39ea: shr    rax,0x3f
    0x21c39ee: lea    esi,[rcx+rax*1]
    0x21c39f1: add    esi,0x1
    0x21c39f4: lea    rbx,[rsp+0x168]
    0x21c39fc: mov    rdi,rbx
    0x21c39ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3a04: lea    rdi,[rsp+0x20]
    0x21c3a09: mov    rsi,rbx
    0x21c3a0c: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3a14: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3a19: mov    rdi,rbx
    0x21c3a1c: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c3a21: mov    rdi,rax
    0x21c3a24: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x21c3a29: test   al,al
    0x21c3a2b: je     21c3a64
    0x21c3a2d: mov    rdi,rbx
    0x21c3a30: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c3a35: mov    rdi,rax
    0x21c3a38: call   1fa2650 <GameCore::AI::CityBuild::GetCityThreat() const@plt>
    0x21c3a3d: lea    rbx,[rsp+0x168]
    0x21c3a45: mov    rdi,rbx
    0x21c3a48: mov    esi,eax
    0x21c3a4a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3a4f: lea    rdi,[rsp+0x20]
    0x21c3a54: mov    rsi,rbx
    0x21c3a57: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3a5f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3a64: mov    rdi,r12
    0x21c3a67: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c3a6c: mov    rdi,rax
    0x21c3a6f: call   1e7c360 <GameCore::Player::Diplomacy::IsAtWarWithAnyMajorCiv() const@plt>
    0x21c3a74: test   al,al
    0x21c3a76: je     21c3b4c
    0x21c3a7c: lea    rbx,[rsp+0x168]
    0x21c3a84: mov    esi,0x2
    0x21c3a89: mov    rdi,rbx
    0x21c3a8c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3a91: lea    rdi,[rsp+0x20]
    0x21c3a96: mov    rsi,rbx
    0x21c3a99: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3a9e: mov    rdi,r12
    0x21c3aa1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c3aa6: mov    rbx,rax
    0x21c3aa9: mov    rdi,rbx
    0x21c3aac: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21c3ab1: mov    QWORD PTR [rsp+0x168],rax
    0x21c3ab9: mov    rdi,rbx
    0x21c3abc: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21c3ac1: mov    QWORD PTR [rsp+0x38],rax
    0x21c3ac6: lea    rdi,[rsp+0x168]
    0x21c3ace: lea    rsi,[rsp+0x38]
    0x21c3ad3: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c3ad8: test   al,al
    0x21c3ada: je     21c3b44
    0x21c3adc: lea    rbx,[rsp+0x168]
    0x21c3ae4: lea    rbp,[rsp+0x38]
    0x21c3ae9: nop    DWORD PTR [rax+0x0]
    0x21c3af0: mov    rdi,rbx
    0x21c3af3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c3af8: mov    rdi,rax
    0x21c3afb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c3b00: mov    rdi,rax
    0x21c3b03: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x21c3b08: test   al,al
    0x21c3b0a: jne    21c3b25
    0x21c3b0c: mov    rdi,rbx
    0x21c3b0f: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c3b14: mov    rdi,rbx
    0x21c3b17: mov    rsi,rbp
    0x21c3b1a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c3b1f: test   al,al
    0x21c3b21: jne    21c3af0
    0x21c3b23: jmp    21c3b44
    0x21c3b25: lea    rbx,[rsp+0x48]
    0x21c3b2a: mov    esi,0x4
    0x21c3b2f: mov    rdi,rbx
    0x21c3b32: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3b37: lea    rdi,[rsp+0x20]
    0x21c3b3c: mov    rsi,rbx
    0x21c3b3f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3b44: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3b4c: mov    rdi,rbx
    0x21c3b4f: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c3b54: mov    rdi,rax
    0x21c3b57: mov    esi,r15d
    0x21c3b5a: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x21c3b5f: test   al,al
    0x21c3b61: je     21c3ba1
    0x21c3b63: mov    rdi,rbx
    0x21c3b66: call   1f2f720 <GameCore::City::Instance::GetCombat() const@plt>
    0x21c3b6b: mov    rdi,rax
    0x21c3b6e: call   1e86240 <GameCore::City::Combat::GetHighestOuterDefenseDamage() const@plt>
    0x21c3b73: test   eax,eax
    0x21c3b75: jle    21c3ba1
    0x21c3b77: lea    rbx,[rsp+0x168]
    0x21c3b7f: mov    esi,0x4
    0x21c3b84: mov    rdi,rbx
    0x21c3b87: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3b8c: lea    rdi,[rsp+0x20]
    0x21c3b91: mov    rsi,rbx
    0x21c3b94: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c3b9c: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c3ba1: mov    rdi,rbx
    0x21c3ba4: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x21c3ba9: lea    rbx,[rsp+0x168]
    0x21c3bb1: mov    edx,0x1
    0x21c3bb6: mov    rdi,rbx
    0x21c3bb9: mov    rsi,rax
    0x21c3bbc: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x21c3bc1: mov    rdi,rbx
    0x21c3bc4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21c3bc9: mov    r15d,eax
    0x21c3bcc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21c3bd1: mov    rdi,rax
    0x21c3bd4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21c3bd9: mov    rbx,rax
    0x21c3bdc: mov    rdi,rbx
    0x21c3bdf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21c3be4: mov    rbp,rax
    0x21c3be7: mov    rdi,rbx
    0x21c3bea: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21c3bef: mov    r14,rax
    0x21c3bf2: cmp    rbp,r14
    0x21c3bf5: je     21c3cb7
    0x21c3bfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c3c00: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c3c05: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c3c0a: mov    rbx,rax
    0x21c3c0d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3c11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c3c16: mov    rdi,rbx
    0x21c3c19: mov    esi,eax
    0x21c3c1b: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21c3c20: test   al,al
    0x21c3c22: jne    21c3c70
    0x21c3c24: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c3c29: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c3c2e: mov    rbx,rax
    0x21c3c31: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3c35: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c3c3a: mov    rdi,rbx
    0x21c3c3d: mov    esi,eax
    0x21c3c3f: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21c3c44: test   al,al
    0x21c3c46: jne    21c3c70
    0x21c3c48: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c3c4d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c3c52: mov    rbx,rax
    0x21c3c55: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3c59: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c3c5e: mov    rdi,rbx
    0x21c3c61: mov    esi,eax
    0x21c3c63: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x21c3c68: test   al,al
    0x21c3c6a: je     21c3c86
    0x21c3c6c: nop    DWORD PTR [rax+0x0]
    0x21c3c70: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3c74: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21c3c79: mov    rdi,rax
    0x21c3c7c: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21c3c81: cmp    eax,r15d
    0x21c3c84: jg     21c3c95
    0x21c3c86: add    rbp,0x8
    0x21c3c8a: cmp    r14,rbp
    0x21c3c8d: jne    21c3c00
    0x21c3c93: jmp    21c3cb7
    0x21c3c95: lea    rbx,[rsp+0x168]
    0x21c3c9d: mov    esi,0x2
    0x21c3ca2: mov    rdi,rbx
    0x21c3ca5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3caa: lea    rdi,[rsp+0x20]
    0x21c3caf: mov    rsi,rbx
    0x21c3cb2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c3cb7: lea    rdi,[rsp+0x30]
    0x21c3cbc: lea    rsi,[rsp+0x20]
    0x21c3cc1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3cc6: mov    r12,QWORD PTR [rsp+0x28]
    0x21c3ccb: mov    rbx,QWORD PTR [rsp+0x50]
    0x21c3cd0: mov    rdi,rbx
    0x21c3cd3: call   1e54180 <GameCore::Definition::Building::GetOuterDefenseStrength() const@plt>
    0x21c3cd8: lea    r15,[rsp+0x168]
    0x21c3ce0: mov    rdi,r15
    0x21c3ce3: mov    esi,eax
    0x21c3ce5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3cea: lea    rdi,[rsp+0x30]
    0x21c3cef: mov    rsi,r15
    0x21c3cf2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3cf7: mov    rdi,rbx
    0x21c3cfa: call   1f93ad0 <GameCore::Definition::Building::GetGreatWorkCollection() const@plt>
    0x21c3cff: mov    rbx,rax
    0x21c3d02: mov    rdi,rbx
    0x21c3d05: call   1f83bc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::begin() const@plt>
    0x21c3d0a: mov    rbp,rax
    0x21c3d0d: mov    rdi,rbx
    0x21c3d10: call   1ebebd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::end() const@plt>
    0x21c3d15: mov    QWORD PTR [rsp+0x78],rax
    0x21c3d1a: cmp    rbp,rax
    0x21c3d1d: je     21c3ef9
    0x21c3d23: lea    r13,[rsp+0x38]
    0x21c3d28: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c3d30: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3d34: test   rdi,rdi
    0x21c3d37: je     21c3eea
    0x21c3d3d: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x21c3d42: mov    rdi,r15
    0x21c3d45: mov    esi,eax
    0x21c3d47: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3d4c: mov    esi,0x23
    0x21c3d51: mov    rdi,r13
    0x21c3d54: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3d59: xor    ecx,ecx
    0x21c3d5b: lea    rdi,[rsp+0x20]
    0x21c3d60: mov    rsi,r15
    0x21c3d63: mov    rdx,r13
    0x21c3d66: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x21c3d6b: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3d6f: call   1f0cfa0 <GameCore::Definition::Building_GreatWork::GetGreatWorkSlotTypeHash() const@plt>
    0x21c3d74: mov    edi,eax
    0x21c3d76: call   1f5fe90 <GameCore::Definition::Utility::NameToGreatWorkSlotType(int)@plt>
    0x21c3d7b: mov    r14d,eax
    0x21c3d7e: mov    rdi,r12
    0x21c3d81: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c3d86: mov    rbx,rax
    0x21c3d89: mov    rdi,rbx
    0x21c3d8c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21c3d91: mov    QWORD PTR [rsp+0x168],rax
    0x21c3d99: mov    rdi,rbx
    0x21c3d9c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21c3da1: mov    QWORD PTR [rsp+0x38],rax
    0x21c3da6: jmp    21c3db8
    0x21c3da8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c3db0: mov    rdi,r15
    0x21c3db3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c3db8: mov    rdi,r15
    0x21c3dbb: mov    rsi,r13
    0x21c3dbe: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c3dc3: test   al,al
    0x21c3dc5: je     21c3e26
    0x21c3dc7: mov    rdi,r15
    0x21c3dca: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c3dcf: mov    rdi,rax
    0x21c3dd2: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c3dd7: mov    rdi,rax
    0x21c3dda: mov    esi,r14d
    0x21c3ddd: call   1ea9840 <GameCore::City::Buildings::GetNumFreeSlots(GameCore::GreatWorkSlotTypes) const@plt>
    0x21c3de2: test   eax,eax
    0x21c3de4: jle    21c3db0
    0x21c3de6: mov    esi,0x50
    0x21c3deb: mov    r12,rbp
    0x21c3dee: lea    r14,[rsp+0x88]
    0x21c3df6: mov    rdi,r14
    0x21c3df9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3dfe: xor    ecx,ecx
    0x21c3e00: lea    rbp,[rsp+0x48]
    0x21c3e05: mov    rdi,rbp
    0x21c3e08: lea    rbx,[rsp+0x20]
    0x21c3e0d: mov    rsi,rbx
    0x21c3e10: mov    rdx,r14
    0x21c3e13: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x21c3e18: mov    rdi,rbx
    0x21c3e1b: mov    rsi,rbp
    0x21c3e1e: mov    rbp,r12
    0x21c3e21: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c3e26: xor    esi,esi
    0x21c3e28: mov    rdi,r15
    0x21c3e2b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3e30: mov    QWORD PTR [rsp+0x60],rbp
    0x21c3e35: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3e39: call   1e06830 <GameCore::Definition::Building_GreatWork::GetValidObjectTypes() const@plt>
    0x21c3e3e: mov    rbx,rax
    0x21c3e41: mov    rdi,rbx
    0x21c3e44: call   1f83060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::begin() const@plt>
    0x21c3e49: mov    rbp,rax
    0x21c3e4c: mov    rdi,rbx
    0x21c3e4f: call   1ecf150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::end() const@plt>
    0x21c3e54: mov    rbx,rax
    0x21c3e57: cmp    rbp,rbx
    0x21c3e5a: mov    r12,QWORD PTR [rsp+0x28]
    0x21c3e5f: je     21c3ed8
    0x21c3e61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21c3e70: cmp    QWORD PTR [rbp+0x0],0x0
    0x21c3e75: je     21c3ecf
    0x21c3e77: lea    r14,[rsp+0x110]
    0x21c3e7f: mov    rdi,r14
    0x21c3e82: lea    rsi,[rsp+0x20]
    0x21c3e87: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c3e8c: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c3e90: call   1e5f250 <GameCore::Definition::GreatWorkObjectType::GetPseudoYieldReference() const@plt>
    0x21c3e95: mov    rdi,rax
    0x21c3e98: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21c3e9d: mov    r8d,0xffffffff
    0x21c3ea3: mov    rdi,r13
    0x21c3ea6: mov    rsi,r14
    0x21c3ea9: mov    edx,eax
    0x21c3eab: mov    rcx,r12
    0x21c3eae: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c3eb3: mov    rdi,r15
    0x21c3eb6: mov    rsi,r13
    0x21c3eb9: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c3ebe: test   al,al
    0x21c3ec0: mov    rsi,r15
    0x21c3ec3: cmovne rsi,r13
    0x21c3ec7: mov    rdi,r15
    0x21c3eca: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c3ecf: add    rbp,0x8
    0x21c3ed3: cmp    rbx,rbp
    0x21c3ed6: jne    21c3e70
    0x21c3ed8: lea    rdi,[rsp+0x30]
    0x21c3edd: mov    rsi,r15
    0x21c3ee0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c3ee5: mov    rbp,QWORD PTR [rsp+0x60]
    0x21c3eea: add    rbp,0x8
    0x21c3eee: cmp    rbp,QWORD PTR [rsp+0x78]
    0x21c3ef3: jne    21c3d30
    0x21c3ef9: mov    r15,QWORD PTR [rsp+0x50]
    0x21c3efe: mov    rdi,r15
    0x21c3f01: call   1fa5780 <GameCore::Definition::Building::GetPrereqBuildingCollection() const@plt>
    0x21c3f06: mov    rbx,rax
    0x21c3f09: mov    rdi,rbx
    0x21c3f0c: call   1eb8610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::GetCount() const@plt>
    0x21c3f11: xor    ebp,ebp
    0x21c3f13: test   eax,eax
    0x21c3f15: je     21c3f49
    0x21c3f17: nop    WORD PTR [rax+rax*1+0x0]
    0x21c3f20: xor    esi,esi
    0x21c3f22: mov    rdi,rbx
    0x21c3f25: call   1ef71a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x21c3f2a: test   rax,rax
    0x21c3f2d: je     21c3f49
    0x21c3f2f: add    ebp,0x1
    0x21c3f32: mov    rdi,rax
    0x21c3f35: call   1fa5780 <GameCore::Definition::Building::GetPrereqBuildingCollection() const@plt>
    0x21c3f3a: mov    rbx,rax
    0x21c3f3d: mov    rdi,rbx
    0x21c3f40: call   1eb8610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::GetCount() const@plt>
    0x21c3f45: test   eax,eax
    0x21c3f47: jne    21c3f20
    0x21c3f49: lea    esi,[rbp+rbp*1+0x1]
    0x21c3f4d: lea    rbp,[rsp+0x168]
    0x21c3f55: mov    rdi,rbp
    0x21c3f58: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3f5d: lea    r14,[rsp+0x30]
    0x21c3f62: mov    rdi,r14
    0x21c3f65: mov    rsi,rbp
    0x21c3f68: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c3f6d: mov    rdi,r15
    0x21c3f70: call   1f816f0 <GameCore::Definition::Building::GetMaintenance() const@plt>
    0x21c3f75: lea    rbp,[rsp+0x108]
    0x21c3f7d: mov    rdi,rbp
    0x21c3f80: mov    esi,eax
    0x21c3f82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c3f87: mov    rax,QWORD PTR [rip+0x1948a72]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21c3f8e: mov    edx,DWORD PTR [rax]
    0x21c3f90: lea    rbx,[rsp+0x168]
    0x21c3f98: mov    rdi,rbx
    0x21c3f9b: mov    rsi,rbp
    0x21c3f9e: mov    rcx,QWORD PTR [rsp+0x28]
    0x21c3fa3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c3fa8: mov    rdi,r14
    0x21c3fab: mov    rsi,rbx
    0x21c3fae: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c3fb3: lea    r12,[rsp+0x100]
    0x21c3fbb: mov    rdi,r12
    0x21c3fbe: mov    rsi,r14
    0x21c3fc1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c3fc6: lea    rbp,[rsp+0xf8]
    0x21c3fce: mov    rdi,rbp
    0x21c3fd1: mov    rbx,QWORD PTR [rsp+0x68]
    0x21c3fd6: mov    rsi,rbx
    0x21c3fd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c3fde: lea    r15,[rsp+0xf0]
    0x21c3fe6: mov    rdi,r15
    0x21c3fe9: mov    rsi,r12
    0x21c3fec: mov    rdx,rbp
    0x21c3fef: mov    ecx,DWORD PTR [rsp+0x4c]
    0x21c3ff3: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c3ff8: lea    r12,[rsp+0xe8]
    0x21c4000: mov    rdi,r12
    0x21c4003: mov    rsi,r14
    0x21c4006: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c400b: lea    rbp,[rsp+0xe0]
    0x21c4013: mov    rdi,rbp
    0x21c4016: mov    rsi,rbx
    0x21c4019: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c401e: lea    rbx,[rsp+0x168]
    0x21c4026: mov    rdi,rbx
    0x21c4029: mov    rsi,r12
    0x21c402c: mov    rdx,rbp
    0x21c402f: mov    ecx,DWORD PTR [rsp+0x44]
    0x21c4033: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c4038: lea    rdi,[rsp+0x20]
    0x21c403d: mov    rsi,r15
    0x21c4040: mov    rbp,QWORD PTR [rsp+0x50]
    0x21c4045: mov    rdx,rbx
    0x21c4048: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c404d: mov    rdi,rbp
    0x21c4050: call   1e7c630 <GameCore::Definition::Building::GetEntertainment() const@plt>
    0x21c4055: mov    ebx,eax
    0x21c4057: mov    rdi,rbp
    0x21c405a: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x21c405f: test   ebx,ebx
    0x21c4061: jle    21c40c4
    0x21c4063: cmp    eax,0x1
    0x21c4066: jg     21c413f
    0x21c406c: lea    r14,[rsp+0xd8]
    0x21c4074: mov    rdi,r14
    0x21c4077: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c407c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c4081: mov    eax,DWORD PTR [rsp+0x4c]
    0x21c4085: mov    DWORD PTR [rsp],eax
    0x21c4088: lea    rbx,[rsp+0x168]
    0x21c4090: mov    ecx,0x1
    0x21c4095: mov    rdi,rbx
    0x21c4098: mov    rsi,QWORD PTR [rsp+0x28]
    0x21c409d: mov    rdx,QWORD PTR [rsp+0x330]
    0x21c40a5: mov    r8,r14
    0x21c40a8: mov    r9d,DWORD PTR [rsp+0x44]
    0x21c40ad: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c40b2: lea    rdi,[rsp+0x20]
    0x21c40b7: mov    rsi,rbx
    0x21c40ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c40bf: jmp    21c43f4
    0x21c40c4: cmp    eax,0x2
    0x21c40c7: jl     21c43f4
    0x21c40cd: xor    r15d,r15d
    0x21c40d0: mov    rbx,QWORD PTR [rsp+0x70]
    0x21c40d5: test   rbx,rbx
    0x21c40d8: je     21c429f
    0x21c40de: mov    rdi,rbx
    0x21c40e1: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x21c40e6: test   rax,rax
    0x21c40e9: je     21c429f
    0x21c40ef: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c40f4: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c40f9: mov    r15,rax
    0x21c40fc: mov    rdi,rbx
    0x21c40ff: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x21c4104: mov    rdi,rax
    0x21c4107: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c410c: xor    edx,edx
    0x21c410e: mov    rdi,r15
    0x21c4111: xor    r15d,r15d
    0x21c4114: mov    esi,eax
    0x21c4116: call   1fa1bc0 <GameCore::Player::Resources::HasResource(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes) const@plt>
    0x21c411b: mov    cl,0x1
    0x21c411d: mov    DWORD PTR [rsp+0x60],ecx
    0x21c4121: test   al,al
    0x21c4123: jne    21c42a7
    0x21c4129: lea    rdi,[rsp+0x20]
    0x21c412e: xor    esi,esi
    0x21c4130: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c4135: mov    rbx,QWORD PTR [rsp+0x70]
    0x21c413a: jmp    21c4402
    0x21c413f: lea    rdi,[rsp+0x48]
    0x21c4144: xor    esi,esi
    0x21c4146: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c414b: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c4150: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c4155: mov    rbx,rax
    0x21c4158: mov    rdi,rbx
    0x21c415b: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21c4160: mov    QWORD PTR [rsp+0x168],rax
    0x21c4168: mov    rdi,rbx
    0x21c416b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21c4170: mov    QWORD PTR [rsp+0x38],rax
    0x21c4175: lea    rdi,[rsp+0x168]
    0x21c417d: lea    rsi,[rsp+0x38]
    0x21c4182: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c4187: test   al,al
    0x21c4189: je     21c4262
    0x21c418f: lea    r15,[rsp+0x168]
    0x21c4197: lea    r14,[rsp+0x38]
    0x21c419c: nop    DWORD PTR [rax+0x0]
    0x21c41a0: mov    rdi,r15
    0x21c41a3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c41a8: mov    rbx,rax
    0x21c41ab: mov    rdi,rbx
    0x21c41ae: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x21c41b3: test   al,al
    0x21c41b5: jne    21c4247
    0x21c41bb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c41c0: mov    r12,rax
    0x21c41c3: mov    rdi,rbx
    0x21c41c6: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c41cb: mov    r13,rax
    0x21c41ce: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c41d6: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c41db: mov    rdi,r12
    0x21c41de: mov    rsi,r13
    0x21c41e1: mov    rdx,rax
    0x21c41e4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21c41e9: mov    ebp,eax
    0x21c41eb: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c41f0: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x21c41f5: cmp    ebp,eax
    0x21c41f7: jg     21c4247
    0x21c41f9: lea    r12,[rsp+0xd0]
    0x21c4201: mov    rdi,r12
    0x21c4204: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c4209: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c420e: mov    eax,DWORD PTR [rsp+0x4c]
    0x21c4212: mov    DWORD PTR [rsp],eax
    0x21c4215: mov    ecx,0x1
    0x21c421a: lea    rbp,[rsp+0x88]
    0x21c4222: mov    rdi,rbp
    0x21c4225: mov    rsi,QWORD PTR [rsp+0x28]
    0x21c422a: mov    rdx,rbx
    0x21c422d: mov    r8,r12
    0x21c4230: mov    r9d,DWORD PTR [rsp+0x44]
    0x21c4235: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c423a: lea    rdi,[rsp+0x48]
    0x21c423f: mov    rsi,rbp
    0x21c4242: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4247: mov    rdi,r15
    0x21c424a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c424f: mov    rdi,r15
    0x21c4252: mov    rsi,r14
    0x21c4255: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c425a: test   al,al
    0x21c425c: jne    21c41a0
    0x21c4262: mov    esi,0x32
    0x21c4267: lea    rbp,[rsp+0x168]
    0x21c426f: mov    rdi,rbp
    0x21c4272: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c4277: mov    rdi,rbp
    0x21c427a: lea    rbx,[rsp+0x48]
    0x21c427f: mov    rsi,rbx
    0x21c4282: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c4287: test   al,al
    0x21c4289: cmovne rbx,rbp
    0x21c428d: lea    rdi,[rsp+0x20]
    0x21c4292: mov    rsi,rbx
    0x21c4295: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c429a: jmp    21c43ef
    0x21c429f: mov    DWORD PTR [rsp+0x60],0x0
    0x21c42a7: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c42ac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c42b1: mov    rbp,rax
    0x21c42b4: mov    rdi,rbp
    0x21c42b7: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21c42bc: mov    QWORD PTR [rsp+0x168],rax
    0x21c42c4: mov    rdi,rbp
    0x21c42c7: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21c42cc: mov    QWORD PTR [rsp+0x38],rax
    0x21c42d1: lea    rdi,[rsp+0x168]
    0x21c42d9: lea    rsi,[rsp+0x38]
    0x21c42de: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c42e3: test   al,al
    0x21c42e5: je     21c43cf
    0x21c42eb: xor    r15d,r15d
    0x21c42ee: lea    r14,[rsp+0x168]
    0x21c42f6: lea    rbp,[rsp+0x38]
    0x21c42fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c4300: mov    rdi,r14
    0x21c4303: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c4308: mov    r12,rax
    0x21c430b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c4310: mov    rbx,rax
    0x21c4313: mov    rdi,r12
    0x21c4316: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c431b: mov    r13,rax
    0x21c431e: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c4326: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c432b: mov    rdi,rbx
    0x21c432e: mov    rsi,r13
    0x21c4331: mov    rdx,rax
    0x21c4334: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21c4339: mov    ebx,eax
    0x21c433b: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c4340: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x21c4345: cmp    ebx,eax
    0x21c4347: jg     21c43b4
    0x21c4349: cmp    BYTE PTR [rsp+0x60],0x0
    0x21c434e: je     21c43b0
    0x21c4350: mov    r13d,r15d
    0x21c4353: mov    rdi,r12
    0x21c4356: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x21c435b: lea    rbx,[rsp+0xc8]
    0x21c4363: mov    rdi,rbx
    0x21c4366: mov    rsi,rax
    0x21c4369: call   1f70b80 <GameCore::City::Power::GetMissingPower() const@plt>
    0x21c436e: xor    esi,esi
    0x21c4370: lea    r15,[rsp+0x48]
    0x21c4375: mov    rdi,r15
    0x21c4378: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c437d: mov    rdi,rbx
    0x21c4380: mov    rsi,r15
    0x21c4383: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c4388: test   al,al
    0x21c438a: je     21c4391
    0x21c438c: mov    r15d,r13d
    0x21c438f: jmp    21c43b0
    0x21c4391: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c4399: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x21c439e: mov    ebx,eax
    0x21c43a0: mov    rdi,r12
    0x21c43a3: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x21c43a8: cmp    ebx,eax
    0x21c43aa: mov    r15d,r13d
    0x21c43ad: jne    21c43b4
    0x21c43af: nop
    0x21c43b0: add    r15d,0x1
    0x21c43b4: mov    rdi,r14
    0x21c43b7: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c43bc: mov    rdi,r14
    0x21c43bf: mov    rsi,rbp
    0x21c43c2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c43c7: test   al,al
    0x21c43c9: jne    21c4300
    0x21c43cf: lea    rbp,[rsp+0x168]
    0x21c43d7: mov    rdi,rbp
    0x21c43da: mov    esi,r15d
    0x21c43dd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c43e2: lea    rdi,[rsp+0x20]
    0x21c43e7: mov    rsi,rbp
    0x21c43ea: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c43ef: mov    rbp,QWORD PTR [rsp+0x50]
    0x21c43f4: mov    rbx,QWORD PTR [rsp+0x70]
    0x21c43f9: test   rbx,rbx
    0x21c43fc: je     21c455c
    0x21c4402: mov    rdi,rbx
    0x21c4405: call   1f8ad40 <GameCore::Definition::Building_XP2::GetRequiredPower() const@plt>
    0x21c440a: test   eax,eax
    0x21c440c: jle    21c446f
    0x21c440e: mov    rdi,rbx
    0x21c4411: call   1f8ad40 <GameCore::Definition::Building_XP2::GetRequiredPower() const@plt>
    0x21c4416: mov    ebx,eax
    0x21c4418: neg    ebx
    0x21c441a: lea    r14,[rsp+0xc0]
    0x21c4422: mov    rdi,r14
    0x21c4425: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c442a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c442f: mov    eax,DWORD PTR [rsp+0x4c]
    0x21c4433: mov    DWORD PTR [rsp],eax
    0x21c4436: lea    r15,[rsp+0x168]
    0x21c443e: mov    rdi,r15
    0x21c4441: mov    rsi,QWORD PTR [rsp+0x28]
    0x21c4446: mov    rdx,QWORD PTR [rsp+0x330]
    0x21c444e: mov    ecx,ebx
    0x21c4450: mov    rbx,QWORD PTR [rsp+0x70]
    0x21c4455: mov    r8,r14
    0x21c4458: mov    r9d,DWORD PTR [rsp+0x44]
    0x21c445d: call   1ea76c0 <GameCore::AI::ValueManager::PowerValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c4462: lea    rdi,[rsp+0x20]
    0x21c4467: mov    rsi,r15
    0x21c446a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c446f: mov    rdi,rbx
    0x21c4472: call   1e31ff0 <GameCore::Definition::Building_XP2::IsBlocksCoastalFlooding() const@plt>
    0x21c4477: test   al,al
    0x21c4479: je     21c455c
    0x21c447f: mov    DWORD PTR [rsp+0x38],0x0
    0x21c4487: mov    DWORD PTR [rsp+0x48],0x0
    0x21c448f: call   1f8bbc0 <GameCore::Map::Terrain::Manager::Get()@plt>
    0x21c4494: mov    rdi,rax
    0x21c4497: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x21c449c: mov    rbx,rax
    0x21c449f: lea    r14,[rsp+0x168]
    0x21c44a7: mov    rdi,r14
    0x21c44aa: mov    rsi,QWORD PTR [rsp+0x330]
    0x21c44b2: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21c44b7: lea    rax,[rsp+0x38]
    0x21c44bc: mov    QWORD PTR [rsp+0x248],rax
    0x21c44c4: lea    rax,[rsp+0x48]
    0x21c44c9: mov    QWORD PTR [rsp+0x250],rax
    0x21c44d1: mov    QWORD PTR [rsp+0x258],rbx
    0x21c44d9: mov    rax,QWORD PTR [rsp+0x258]
    0x21c44e1: mov    QWORD PTR [rsp+0x10],rax
    0x21c44e6: movups xmm0,XMMWORD PTR [rsp+0x248]
    0x21c44ee: movups XMMWORD PTR [rsp],xmm0
    0x21c44f2: lea    r15,[rsp+0x260]
    0x21c44fa: mov    rdi,r15
    0x21c44fd: call   21c5810 <std::__1::function<void (GameCore::PlotCoord)>::function<GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)::$_0, void>(GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)::$_0)>
    0x21c4502: mov    rdi,rbx
    0x21c4505: mov    rsi,r14
    0x21c4508: mov    rdx,r15
    0x21c450b: call   1e655b0 <GameCore::Map::Terrain::CoastalLowlandDataModel::EnumerateCityCoastalLowlands(GameCore::Player::CityID const&, std::__1::function<void (GameCore::PlotCoord)>) const@plt>
    0x21c4510: lea    rdi,[rsp+0x260]
    0x21c4518: call   1f16370 <std::__1::function<void (GameCore::PlotCoord)>::~function()@plt>
    0x21c451d: imul   eax,DWORD PTR [rsp+0x38],0x64
    0x21c4522: imul   esi,DWORD PTR [rsp+0x48],0x5dc
    0x21c452a: add    esi,eax
    0x21c452c: lea    rbx,[rsp+0x168]
    0x21c4534: mov    rdi,rbx
    0x21c4537: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c453c: lea    rdi,[rsp+0x20]
    0x21c4541: mov    rsi,rbx
    0x21c4544: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4549: cmp    DWORD PTR [rsp+0x38],0x0
    0x21c454e: jne    21c455c
    0x21c4550: lea    rdi,[rsp+0x20]
    0x21c4555: xor    esi,esi
    0x21c4557: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c455c: mov    rdi,rbp
    0x21c455f: call   1f464f0 <GameCore::Definition::Building::GetUnitsPermittedCollection() const@plt>
    0x21c4564: mov    rbp,rax
    0x21c4567: mov    rdi,rbp
    0x21c456a: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x21c456f: mov    rbx,rax
    0x21c4572: mov    rdi,rbp
    0x21c4575: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x21c457a: mov    r14,rax
    0x21c457d: cmp    rbx,r14
    0x21c4580: je     21c461f
    0x21c4586: lea    r15,[rsp+0xb8]
    0x21c458e: lea    r12,[rsp+0x168]
    0x21c4596: lea    r13,[rsp+0x20]
    0x21c459b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c45a0: mov    rdi,QWORD PTR [rbx]
    0x21c45a3: test   rdi,rdi
    0x21c45a6: je     21c4616
    0x21c45a8: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21c45ad: test   rax,rax
    0x21c45b0: je     21c45cd
    0x21c45b2: mov    rdi,QWORD PTR [rbx]
    0x21c45b5: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21c45ba: mov    rdi,rax
    0x21c45bd: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21c45c2: mov    rcx,QWORD PTR [rip+0x194d6b7]        # 3b11c80 <GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST-0xeea8c>
    0x21c45c9: cmp    eax,DWORD PTR [rcx]
    0x21c45cb: je     21c4616
    0x21c45cd: mov    rdi,QWORD PTR [rbx]
    0x21c45d0: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21c45d5: mov    ebp,eax
    0x21c45d7: mov    rdi,r15
    0x21c45da: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c45df: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c45e4: mov    rax,QWORD PTR [rsp+0x330]
    0x21c45ec: mov    QWORD PTR [rsp],rax
    0x21c45f0: mov    rdi,r12
    0x21c45f3: mov    esi,ebp
    0x21c45f5: mov    rdx,r15
    0x21c45f8: mov    ecx,DWORD PTR [rsp+0x44]
    0x21c45fc: mov    r8d,DWORD PTR [rsp+0x4c]
    0x21c4601: mov    r9,QWORD PTR [rsp+0x28]
    0x21c4606: call   1e8edf0 <GameCore::AI::ValueManager::Value(GameCore::UnitTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x21c460b: mov    rdi,r13
    0x21c460e: mov    rsi,r12
    0x21c4611: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4616: add    rbx,0x8
    0x21c461a: cmp    r14,rbx
    0x21c461d: jne    21c45a0
    0x21c461f: mov    rbp,QWORD PTR [rsp+0x50]
    0x21c4624: mov    rdi,rbp
    0x21c4627: call   1e97540 <GameCore::Definition::Building::GetHousing() const@plt>
    0x21c462c: test   eax,eax
    0x21c462e: jle    21c46b4
    0x21c4634: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c463c: mov    rdi,rbx
    0x21c463f: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c4644: mov    r15,rax
    0x21c4647: mov    rdi,rbx
    0x21c464a: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21c464f: mov    r13,rax
    0x21c4652: lea    r14,[rsp+0xb0]
    0x21c465a: mov    rdi,r14
    0x21c465d: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c4662: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c4667: mov    rdi,rbx
    0x21c466a: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c466f: mov    ebx,eax
    0x21c4671: mov    rdi,rbp
    0x21c4674: call   1e97540 <GameCore::Definition::Building::GetHousing() const@plt>
    0x21c4679: mov    ecx,DWORD PTR [rsp+0x4c]
    0x21c467d: mov    DWORD PTR [rsp+0x8],ecx
    0x21c4681: mov    ecx,DWORD PTR [rsp+0x44]
    0x21c4685: mov    DWORD PTR [rsp],ecx
    0x21c4688: lea    r12,[rsp+0x168]
    0x21c4690: mov    rdi,r12
    0x21c4693: mov    rsi,r15
    0x21c4696: mov    rdx,r13
    0x21c4699: mov    rcx,r14
    0x21c469c: mov    r8d,ebx
    0x21c469f: mov    r9d,eax
    0x21c46a2: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x21c46a7: lea    rdi,[rsp+0x20]
    0x21c46ac: mov    rsi,r12
    0x21c46af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c46b4: mov    r14,QWORD PTR [rsp+0x338]
    0x21c46bc: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c46c1: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21c46c6: xor    edx,edx
    0x21c46c8: mov    rdi,rax
    0x21c46cb: mov    r12d,DWORD PTR [rsp+0x5c]
    0x21c46d0: mov    esi,r12d
    0x21c46d3: call   1e18390 <GameCore::Player::Culture::IsCultureBombTrigger(GameCore::BuildingTypes, bool*) const@plt>
    0x21c46d8: test   al,al
    0x21c46da: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c46e2: je     21c4769
    0x21c46e8: mov    rdi,r14
    0x21c46eb: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21c46f0: mov    ebp,eax
    0x21c46f2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c46f7: mov    rbx,rax
    0x21c46fa: mov    rax,QWORD PTR [rbx]
    0x21c46fd: mov    r15,QWORD PTR [rax+0x78]
    0x21c4701: mov    rsi,r14
    0x21c4704: test   bpl,bpl
    0x21c4707: jne    21c4719
    0x21c4709: mov    rdi,QWORD PTR [rsp+0x330]
    0x21c4711: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c4716: mov    rsi,rax
    0x21c4719: mov    rdi,rbx
    0x21c471c: call   r15
    0x21c471f: mov    rbx,rax
    0x21c4722: lea    rbp,[rsp+0xa8]
    0x21c472a: mov    rdi,rbp
    0x21c472d: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c4732: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c4737: lea    r15,[rsp+0x168]
    0x21c473f: mov    rdi,r15
    0x21c4742: mov    rsi,rbp
    0x21c4745: mov    edx,DWORD PTR [rsp+0x44]
    0x21c4749: mov    r8,rbx
    0x21c474c: mov    rbx,QWORD PTR [rsp+0x330]
    0x21c4754: mov    r9,rbx
    0x21c4757: call   1f033b0 <GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)@plt>
    0x21c475c: lea    rdi,[rsp+0x20]
    0x21c4761: mov    rsi,r15
    0x21c4764: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4769: lea    rdi,[rsp+0x168]
    0x21c4771: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21c4776: mov    eax,DWORD PTR [rsp+0x44]
    0x21c477a: mov    DWORD PTR [rsp+0x21c],eax
    0x21c4781: mov    eax,DWORD PTR [rsp+0x4c]
    0x21c4785: mov    DWORD PTR [rsp+0x220],eax
    0x21c478c: mov    DWORD PTR [rsp+0x16c],r12d
    0x21c4794: mov    QWORD PTR [rsp+0x1d8],rbx
    0x21c479c: lea    rdi,[rsp+0x38]
    0x21c47a1: mov    rsi,rbx
    0x21c47a4: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21c47a9: lea    rdi,[rsp+0x178]
    0x21c47b1: lea    rsi,[rsp+0x38]
    0x21c47b6: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21c47bb: mov    rax,QWORD PTR [rsp+0x28]
    0x21c47c0: mov    QWORD PTR [rsp+0x1e8],rax
    0x21c47c8: mov    rdi,QWORD PTR [rsp+0x68]
    0x21c47cd: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21c47d2: movss  DWORD PTR [rsp+0x224],xmm0
    0x21c47db: mov    rdi,r14
    0x21c47de: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21c47e3: test   al,al
    0x21c47e5: mov    rbp,QWORD PTR [rsp+0x98]
    0x21c47ed: je     21c4808
    0x21c47ef: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c47f4: mov    rcx,QWORD PTR [rax]
    0x21c47f7: mov    rdi,rax
    0x21c47fa: mov    rsi,r14
    0x21c47fd: call   QWORD PTR [rcx+0x78]
    0x21c4800: mov    QWORD PTR [rsp+0x1f0],rax
    0x21c4808: mov    r15,QWORD PTR [rsp+0x340]
    0x21c4810: lea    rdi,[rsp+0x38]
    0x21c4815: lea    rsi,[rsp+0x168]
    0x21c481d: mov    rdx,QWORD PTR [rsp+0x90]
    0x21c4825: mov    rcx,r15
    0x21c4828: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c482d: lea    rdi,[rsp+0x20]
    0x21c4832: lea    rsi,[rsp+0x38]
    0x21c4837: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c483c: mov    rdi,r15
    0x21c483f: call   1f5aec0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21c4844: test   eax,eax
    0x21c4846: jne    21c48dd
    0x21c484c: mov    rdi,r14
    0x21c484f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21c4854: test   al,al
    0x21c4856: je     21c48dd
    0x21c485c: mov    rdi,r15
    0x21c485f: call   1e622c0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21c4864: mov    rbx,rax
    0x21c4867: mov    rax,QWORD PTR [r14]
    0x21c486a: mov    QWORD PTR [rbx],rax
    0x21c486d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c4872: mov    rdi,rax
    0x21c4875: mov    rsi,r14
    0x21c4878: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x21c487d: mov    DWORD PTR [rbx+0x8],eax
    0x21c4880: mov    DWORD PTR [rbx+0xc],r12d
    0x21c4884: lea    rdi,[rsp+0x80]
    0x21c488c: mov    rsi,QWORD PTR [rsp+0x68]
    0x21c4891: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c4896: mov    rax,QWORD PTR [rsp+0x330]
    0x21c489e: mov    QWORD PTR [rsp+0x8],rax
    0x21c48a3: mov    rax,QWORD PTR [rsp+0x28]
    0x21c48a8: mov    QWORD PTR [rsp],rax
    0x21c48ac: lea    rdi,[rsp+0x38]
    0x21c48b1: lea    rcx,[rsp+0x80]
    0x21c48b9: mov    rsi,r14
    0x21c48bc: mov    rdx,r15
    0x21c48bf: mov    r8d,DWORD PTR [rsp+0x44]
    0x21c48c4: mov    r9d,DWORD PTR [rsp+0x4c]
    0x21c48c9: call   1fa1c30 <GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x21c48ce: lea    rdi,[rsp+0x20]
    0x21c48d3: lea    rsi,[rsp+0x38]
    0x21c48d8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c48dd: lea    rsi,[rsp+0x20]
    0x21c48e2: mov    rdi,rbp
    0x21c48e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c48ea: lea    rdi,[rsp+0x168]
    0x21c48f2: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c48f7: mov    rax,rbp
    0x21c48fa: add    rsp,0x2f8
    0x21c4901: pop    rbx
    0x21c4902: pop    r12
    0x21c4904: pop    r13
    0x21c4906: pop    r14
    0x21c4908: pop    r15
    0x21c490a: pop    rbp
    0x21c490b: ret
    0x21c490c: mov    rbx,rax
    0x21c490f: lea    rdi,[rsp+0x260]
    0x21c4917: call   1f16370 <std::__1::function<void (GameCore::PlotCoord)>::~function()@plt>
    0x21c491c: mov    rdi,rbx
    0x21c491f: call   1f76d40 <_Unwind_Resume@plt>
    0x21c4924: jmp    21c492c
    0x21c4926: jmp    21c492c
    0x21c4928: jmp    21c492c
    0x21c492a: jmp    21c492c
    0x21c492c: mov    rbx,rax
    0x21c492f: lea    rdi,[rsp+0x168]
    0x21c4937: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c493c: mov    rdi,rbx
    0x21c493f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c31b0);
}

using Simulation::PlotYield::Index;
using Simulation::PlotYield::add;
using Simulation::PlotYield::multiply;
using Simulation::PlotYield::multiply_q8;
using Simulation::PlotYield::q8;
using Simulation::PlotYield::required;

Index ValueManager::PseudoYieldIndex(std::string_view name) const {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return -1;
    return GameCore::Definitions::GetPseudoYieldDefinitions().FindIndex(std::string(name).c_str());
}

// Linux XP2 RVA 0x21c4a50
FixedPointT<8> ValueManager::NormalizePseudoYields(FixedPointT<8> initial, Index yield, const GameCore::Player::Instance* player, Index opponent, FixedPointT<8> diplomatic) const {
    /* XP2 assembly
    0x21c4a50: push   rbp
    0x21c4a51: push   r15
    0x21c4a53: push   r14
    0x21c4a55: push   r13
    0x21c4a57: push   r12
    0x21c4a59: push   rbx
    0x21c4a5a: sub    rsp,0x38
    0x21c4a5e: mov    r15d,r8d
    0x21c4a61: mov    rbx,rcx
    0x21c4a64: mov    ebp,edx
    0x21c4a66: mov    r14,rsi
    0x21c4a69: mov    r12,rdi
    0x21c4a6c: cmp    ebp,0xffffffff
    0x21c4a6f: je     21c4b81
    0x21c4a75: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x21c4a7a: mov    rdi,rax
    0x21c4a7d: mov    esi,ebp
    0x21c4a7f: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x21c4a84: test   rax,rax
    0x21c4a87: je     21c4b81
    0x21c4a8d: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x21c4a92: mov    rdi,rax
    0x21c4a95: mov    esi,ebp
    0x21c4a97: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x21c4a9c: mov    rdi,rax
    0x21c4a9f: call   1e366c0 <GameCore::Definition::PseudoYield::GetDefaultValue() const@plt>
    0x21c4aa4: lea    rdi,[rsp+0x10]
    0x21c4aa9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c4aae: mov    rdi,rsp
    0x21c4ab1: mov    esi,0x1
    0x21c4ab6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c4abb: test   rbx,rbx
    0x21c4abe: je     21c4bac
    0x21c4ac4: mov    rdi,rbx
    0x21c4ac7: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c4acc: lea    r13,[rsp+0x8]
    0x21c4ad1: mov    rdi,r13
    0x21c4ad4: mov    rsi,rax
    0x21c4ad7: mov    edx,ebp
    0x21c4ad9: call   1fb48d0 <GameCore::AI::GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x21c4ade: mov    rdi,rsp
    0x21c4ae1: mov    rsi,r13
    0x21c4ae4: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4ae9: mov    rdi,rbx
    0x21c4aec: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x21c4af1: lea    rbx,[rsp+0x8]
    0x21c4af6: mov    rdi,rbx
    0x21c4af9: mov    rsi,rax
    0x21c4afc: mov    edx,ebp
    0x21c4afe: mov    ecx,r15d
    0x21c4b01: call   1e2a970 <GameCore::AI::Diplomatic::PseudoYieldBonus(GameCore::PseudoYieldTypes, GameCore::PlayerTypes) const@plt>
    0x21c4b06: lea    rbp,[rsp+0x30]
    0x21c4b0b: mov    rdi,rbp
    0x21c4b0e: mov    rsi,rsp
    0x21c4b11: mov    rdx,rbx
    0x21c4b14: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c4b19: lea    rbx,[rsp+0x28]
    0x21c4b1e: xor    esi,esi
    0x21c4b20: mov    rdi,rbx
    0x21c4b23: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c4b28: mov    rdi,rbp
    0x21c4b2b: mov    rsi,rbx
    0x21c4b2e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c4b33: test   al,al
    0x21c4b35: je     21c4b8d
    0x21c4b37: lea    rbx,[rsp+0x20]
    0x21c4b3c: lea    rsi,[rsp+0x8]
    0x21c4b41: mov    rdi,rbx
    0x21c4b44: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x21c4b49: lea    rbp,[rsp+0x18]
    0x21c4b4e: mov    rsi,rsp
    0x21c4b51: mov    rdi,rbp
    0x21c4b54: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x21c4b59: mov    rdi,rbx
    0x21c4b5c: mov    rsi,rbp
    0x21c4b5f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c4b64: test   al,al
    0x21c4b66: je     21c4b8d
    0x21c4b68: mov    rbx,rsp
    0x21c4b6b: mov    rdi,rbx
    0x21c4b6e: call   1e1f440 <FixedPointT<8u>::IsPositive() const@plt>
    0x21c4b73: test   al,al
    0x21c4b75: jne    21c4b9c
    0x21c4b77: movss  xmm0,DWORD PTR [rip+0xc4624d]        # 2e0adcc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x2c>
    0x21c4b7f: jmp    21c4ba4
    0x21c4b81: xor    esi,esi
    0x21c4b83: mov    rdi,r12
    0x21c4b86: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c4b8b: jmp    21c4bd7
    0x21c4b8d: mov    rdi,rsp
    0x21c4b90: lea    rsi,[rsp+0x8]
    0x21c4b95: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c4b9a: jmp    21c4bac
    0x21c4b9c: movss  xmm0,DWORD PTR [rip+0xc4622c]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x21c4ba4: mov    rdi,rbx
    0x21c4ba7: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21c4bac: lea    rbx,[rsp+0x8]
    0x21c4bb1: lea    rsi,[rsp+0x10]
    0x21c4bb6: mov    rdx,rsp
    0x21c4bb9: mov    rdi,rbx
    0x21c4bbc: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c4bc1: mov    rdi,r14
    0x21c4bc4: mov    rsi,rbx
    0x21c4bc7: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c4bcc: mov    rdi,r12
    0x21c4bcf: mov    rsi,r14
    0x21c4bd2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c4bd7: mov    rax,r12
    0x21c4bda: add    rsp,0x38
    0x21c4bde: pop    rbx
    0x21c4bdf: pop    r12
    0x21c4be1: pop    r13
    0x21c4be3: pop    r14
    0x21c4be5: pop    r15
    0x21c4be7: pop    rbp
    0x21c4be8: ret
    */
    using GameCore::Context::Globals;
    if (yield == -1 || !Globals::GetContext() || !Globals::GetDefinitions()) return {};
    const auto* row = GameCore::Definitions::GetPseudoYieldDefinitions().At(yield);
    if (!row) return {};

    Index factor = q8(1);
    if (player) {
        if (player->grand_strategic_ai) {
            const auto bonus = player->GetGrandStrategicAI().PseudoYieldBonus(
                static_cast<GameCore::PseudoYieldTypes>(yield), *player);
            factor = add(factor, bonus.raw);
        }
        // The caller supplies the resolved opponent bonus until Diplomatic is bound.
        if (opponent != -1 && yield == PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_BONUS")) {
            if (multiply_q8(factor, diplomatic.raw) < 0 &&
                std::abs(std::int64_t{diplomatic.raw}) > std::abs(std::int64_t{factor})) {
                factor = FixedPointT<8>::FromFloat(factor > 0 ? 0.1f : -0.1f);
            } else {
                factor = add(factor, diplomatic.raw);
            }
        }
    }
    const auto weight = FixedPointT<8>::FromFloat(row->GetDefaultValue());
    return {multiply_q8(initial.raw, multiply_q8(weight, factor))};
}

// Linux XP2 RVA 0x21c4bf0
FixedPointT<8> ValueManager::DiscountIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return {};
    if (!discount.raw) return {multiply_q8(initial.raw, q8(time))};

    const auto percent = FixedPointT<8>::FromFloat(0.01f);
    if (discount.raw >= q8(50) ||
        multiply_q8(multiply_q8(discount.raw, q8(time)), percent) >= q8(10)) {
        return {static_cast<Index>(std::int64_t{initial.raw} * 256 / multiply_q8(discount.raw, percent))};
    }

    // ScaleByPercentage divides by 100 in Q8 before narrowing. This differs
    // from multiplying by the Q8 approximation of 0.01 above.
    const auto scale = [discount](Index value) {
        return static_cast<Index>(std::int64_t{value} * discount.raw / q8(100));
    };
    const auto n = std::min(time, 400);
    const auto first = scale(q8(n));
    const auto second = multiply_q8(scale(first), q8(n - 1));
    const auto third = multiply_q8(scale(second), q8(n - 2));
    const auto growth = add(add(multiply_q8(third, FixedPointT<8>::FromFloat(0.16667f)),
        multiply_q8(second, 128)), first);
    const auto factor = add(growth, q8(1));
    if (factor < q8(1)) return {};
    const auto numerator = multiply_q8(initial.raw, growth);
    return {static_cast<Index>(std::int64_t{numerator} * 256 / std::max(scale(factor), percent))};
}

// XP2 pending 0x21c4f40
GameCore::FixedPoint ValueManager::AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    /* XP2 assembly
    0x21c4f40: push   rbp
    0x21c4f41: push   r15
    0x21c4f43: push   r14
    0x21c4f45: push   r13
    0x21c4f47: push   r12
    0x21c4f49: push   rbx
    0x21c4f4a: sub    rsp,0xd8
    0x21c4f51: mov    DWORD PTR [rsp+0x24],r9d
    0x21c4f56: mov    QWORD PTR [rsp+0x48],r8
    0x21c4f5b: mov    r13d,ecx
    0x21c4f5e: mov    r14,rdx
    0x21c4f61: mov    QWORD PTR [rsp+0x50],rdi
    0x21c4f66: mov    QWORD PTR [rsp+0x18],rsi
    0x21c4f6b: mov    rdi,rsi
    0x21c4f6e: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21c4f73: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21c4f78: mov    rdi,rax
    0x21c4f7b: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x21c4f80: mov    rdi,r14
    0x21c4f83: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21c4f88: mov    rdi,rax
    0x21c4f8b: call   1fb87b0 <GameCore::City::Growth::GetAmenities() const@plt>
    0x21c4f90: mov    r15d,eax
    0x21c4f93: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c4f98: mov    rbx,rax
    0x21c4f9b: mov    rdi,r14
    0x21c4f9e: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c4fa3: mov    rdi,rbx
    0x21c4fa6: mov    esi,eax
    0x21c4fa8: call   1ecea80 <GameCore::Rules::Economic::Instance::GetAmenitiesNeeded(int)@plt>
    0x21c4fad: sub    r15d,eax
    0x21c4fb0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c4fb5: mov    rdi,rax
    0x21c4fb8: mov    esi,r15d
    0x21c4fbb: call   1f32ec0 <GameCore::Rules::Economic::Instance::GetHappinessFromSurplusAmenities(int)@plt>
    0x21c4fc0: mov    r12d,eax
    0x21c4fc3: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c4fc8: mov    QWORD PTR [rsp+0x60],r15
    0x21c4fcd: lea    esi,[r15+r13*1]
    0x21c4fd1: mov    rbx,r13
    0x21c4fd4: mov    rdi,rax
    0x21c4fd7: call   1f32ec0 <GameCore::Rules::Economic::Instance::GetHappinessFromSurplusAmenities(int)@plt>
    0x21c4fdc: mov    ebp,eax
    0x21c4fde: lea    rdi,[rsp+0x8]
    0x21c4fe3: xor    esi,esi
    0x21c4fe5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c4fea: mov    QWORD PTR [rsp+0x70],r14
    0x21c4fef: mov    rdi,r14
    0x21c4ff2: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c4ff7: mov    QWORD PTR [rsp+0x78],rax
    0x21c4ffc: mov    DWORD PTR [rsp+0x40],ebp
    0x21c5000: mov    DWORD PTR [rsp+0x44],r12d
    0x21c5005: sub    ebp,r12d
    0x21c5008: jne    21c5061
    0x21c500a: lea    r14,[rsp+0xa0]
    0x21c5012: mov    rdi,r14
    0x21c5015: mov    esi,ebx
    0x21c5017: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c501c: mov    rax,QWORD PTR [rip+0x195b5d5]        # 3b205f8 <GameCore::PSEUDOYIELD_HAPPINESS-0xe0100>
    0x21c5023: mov    edx,DWORD PTR [rax]
    0x21c5025: lea    rbp,[rsp+0x10]
    0x21c502a: mov    r8d,0xffffffff
    0x21c5030: mov    rdi,rbp
    0x21c5033: mov    rsi,r14
    0x21c5036: mov    rcx,QWORD PTR [rsp+0x18]
    0x21c503b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c5040: lea    rdi,[rsp+0x8]
    0x21c5045: mov    rsi,rbp
    0x21c5048: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c504d: mov    r15d,DWORD PTR [rsp+0x24]
    0x21c5052: mov    r13,QWORD PTR [rsp+0x48]
    0x21c5057: mov    r12,QWORD PTR [rsp+0x50]
    0x21c505c: jmp    21c52ae
    0x21c5061: mov    QWORD PTR [rsp+0x58],rbx
    0x21c5066: lea    rbx,[rsp+0xd0]
    0x21c506e: mov    rdi,rbx
    0x21c5071: mov    esi,ebp
    0x21c5073: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5078: mov    rax,QWORD PTR [rip+0x195b579]        # 3b205f8 <GameCore::PSEUDOYIELD_HAPPINESS-0xe0100>
    0x21c507f: mov    edx,DWORD PTR [rax]
    0x21c5081: lea    rbp,[rsp+0x10]
    0x21c5086: mov    r8d,0xffffffff
    0x21c508c: mov    rdi,rbp
    0x21c508f: mov    rsi,rbx
    0x21c5092: mov    rcx,QWORD PTR [rsp+0x18]
    0x21c5097: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c509c: lea    rdi,[rsp+0x8]
    0x21c50a1: mov    rsi,rbp
    0x21c50a4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c50a9: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21c50ae: mov    rbx,rax
    0x21c50b1: mov    rdi,rbx
    0x21c50b4: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x21c50b9: mov    rbp,rax
    0x21c50bc: mov    rdi,rbx
    0x21c50bf: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x21c50c4: mov    rbx,rax
    0x21c50c7: cmp    rbp,rbx
    0x21c50ca: je     21c526a
    0x21c50d0: lea    r14,[rsp+0x20]
    0x21c50d5: lea    r12,[rsp+0xc8]
    0x21c50dd: mov    QWORD PTR [rsp+0x68],rbx
    0x21c50e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21c50f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c50f4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c50f9: mov    r15d,eax
    0x21c50fc: mov    rax,QWORD PTR [rip+0x19516ad]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21c5103: cmp    r15d,DWORD PTR [rax]
    0x21c5106: je     21c525d
    0x21c510c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c5111: mov    rbx,r14
    0x21c5114: lea    r13,[rsp+0x10]
    0x21c5119: mov    rdi,r13
    0x21c511c: mov    rsi,rax
    0x21c511f: mov    r14,QWORD PTR [rsp+0x70]
    0x21c5124: mov    rdx,r14
    0x21c5127: mov    ecx,DWORD PTR [rsp+0x44]
    0x21c512b: mov    r8d,r15d
    0x21c512e: call   1e89990 <GameCore::Rules::Economic::Instance::GetHappinessNonFoodYieldModifier(GameCore::City::Instance const&, GameCore::HappinessTypes, GameCore::YieldTypes)@plt>
    0x21c5133: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c5138: mov    rdi,rbx
    0x21c513b: mov    rsi,rax
    0x21c513e: mov    rdx,r14
    0x21c5141: mov    ecx,DWORD PTR [rsp+0x40]
    0x21c5145: mov    r8d,r15d
    0x21c5148: call   1e89990 <GameCore::Rules::Economic::Instance::GetHappinessNonFoodYieldModifier(GameCore::City::Instance const&, GameCore::HappinessTypes, GameCore::YieldTypes)@plt>
    0x21c514d: mov    esi,0xffffff9c
    0x21c5152: mov    rdi,r12
    0x21c5155: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c515a: mov    rdi,r13
    0x21c515d: mov    r14,rbx
    0x21c5160: mov    rsi,r12
    0x21c5163: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21c5168: test   al,al
    0x21c516a: je     21c520d
    0x21c5170: mov    esi,0x64
    0x21c5175: lea    rbx,[rsp+0x38]
    0x21c517a: mov    rdi,rbx
    0x21c517d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5182: lea    r13,[rsp+0x30]
    0x21c5187: mov    rdi,r13
    0x21c518a: mov    rsi,r14
    0x21c518d: mov    rdx,rbx
    0x21c5190: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c5195: mov    esi,0x64
    0x21c519a: lea    rbx,[rsp+0xb8]
    0x21c51a2: mov    rdi,rbx
    0x21c51a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c51aa: mov    r13,r12
    0x21c51ad: lea    r12,[rsp+0xc0]
    0x21c51b5: mov    rdi,r12
    0x21c51b8: lea    rsi,[rsp+0x10]
    0x21c51bd: mov    rdx,rbx
    0x21c51c0: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c51c5: lea    rbx,[rsp+0x28]
    0x21c51ca: mov    rdi,rbx
    0x21c51cd: lea    rsi,[rsp+0x30]
    0x21c51d2: mov    rdx,r12
    0x21c51d5: mov    r12,r13
    0x21c51d8: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21c51dd: mov    esi,0x1
    0x21c51e2: lea    rbx,[rsp+0xb0]
    0x21c51ea: mov    rdi,rbx
    0x21c51ed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c51f2: mov    rdi,r12
    0x21c51f5: lea    rsi,[rsp+0x28]
    0x21c51fa: mov    rdx,rbx
    0x21c51fd: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c5202: mov    rdi,r14
    0x21c5205: mov    rsi,r12
    0x21c5208: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c520d: lea    r13,[rsp+0x38]
    0x21c5212: mov    rdi,r13
    0x21c5215: mov    rsi,QWORD PTR [rsp+0x78]
    0x21c521a: mov    edx,r15d
    0x21c521d: call   1f6f320 <GameCore::AI::CityBuild::GetCityBaseYield(GameCore::YieldTypes) const@plt>
    0x21c5222: lea    rbx,[rsp+0xa8]
    0x21c522a: mov    rdi,rbx
    0x21c522d: mov    rsi,r14
    0x21c5230: mov    rdx,r13
    0x21c5233: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c5238: mov    rdi,r12
    0x21c523b: mov    rsi,rbx
    0x21c523e: mov    edx,r15d
    0x21c5241: mov    rcx,QWORD PTR [rsp+0x18]
    0x21c5246: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c524b: lea    rdi,[rsp+0x8]
    0x21c5250: mov    rsi,r12
    0x21c5253: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c5258: mov    rbx,QWORD PTR [rsp+0x68]
    0x21c525d: add    rbp,0x8
    0x21c5261: cmp    rbx,rbp
    0x21c5264: jne    21c50f0
    0x21c526a: lea    rbp,[rsp+0x10]
    0x21c526f: mov    rdi,rbp
    0x21c5272: mov    rbx,QWORD PTR [rsp+0x58]
    0x21c5277: mov    esi,ebx
    0x21c5279: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c527e: lea    r14,[rsp+0x8]
    0x21c5283: mov    rdi,r14
    0x21c5286: mov    rsi,rbp
    0x21c5289: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c528e: test   al,al
    0x21c5290: cmove  rbp,r14
    0x21c5294: mov    rdi,r14
    0x21c5297: mov    rsi,rbp
    0x21c529a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c529f: mov    r15d,DWORD PTR [rsp+0x24]
    0x21c52a4: mov    r12,QWORD PTR [rsp+0x50]
    0x21c52a9: mov    r13,QWORD PTR [rsp+0x48]
    0x21c52ae: mov    r14d,DWORD PTR [rsp+0x110]
    0x21c52b6: test   ebx,ebx
    0x21c52b8: mov    rbp,QWORD PTR [rsp+0x60]
    0x21c52bd: jle    21c532b
    0x21c52bf: test   ebp,ebp
    0x21c52c1: jns    21c532b
    0x21c52c3: neg    ebp
    0x21c52c5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21c52ca: mov    rdi,rax
    0x21c52cd: call   1fb2e70 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_MISSING_AMENITY() const@plt>
    0x21c52d2: imul   ebp,eax
    0x21c52d5: mov    rsi,rbp
    0x21c52d8: lea    rbp,[rsp+0x98]
    0x21c52e0: mov    rdi,rbp
    0x21c52e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c52e8: mov    rax,QWORD PTR [rip+0x195b3c9]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c52ef: mov    edx,DWORD PTR [rax]
    0x21c52f1: lea    rbx,[rsp+0x20]
    0x21c52f6: mov    r8d,0xffffffff
    0x21c52fc: mov    rdi,rbx
    0x21c52ff: mov    rsi,rbp
    0x21c5302: mov    rcx,QWORD PTR [rsp+0x18]
    0x21c5307: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c530c: lea    rbp,[rsp+0x10]
    0x21c5311: mov    rdi,rbp
    0x21c5314: mov    rsi,rbx
    0x21c5317: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x21c531c: lea    rdi,[rsp+0x8]
    0x21c5321: mov    rsi,rbp
    0x21c5324: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c5329: jmp    21c5398
    0x21c532b: test   ebx,ebx
    0x21c532d: jns    21c5398
    0x21c532f: test   ebp,ebp
    0x21c5331: jg     21c5398
    0x21c5333: neg    ebp
    0x21c5335: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21c533a: mov    rdi,rax
    0x21c533d: call   1fb2e70 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_MISSING_AMENITY() const@plt>
    0x21c5342: imul   ebp,eax
    0x21c5345: lea    rbx,[rsp+0x90]
    0x21c534d: mov    rdi,rbx
    0x21c5350: mov    esi,ebp
    0x21c5352: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5357: mov    rax,QWORD PTR [rip+0x195b35a]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c535e: mov    edx,DWORD PTR [rax]
    0x21c5360: lea    rbp,[rsp+0x20]
    0x21c5365: mov    r8d,0xffffffff
    0x21c536b: mov    rdi,rbp
    0x21c536e: mov    rsi,rbx
    0x21c5371: mov    rcx,QWORD PTR [rsp+0x18]
    0x21c5376: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c537b: lea    rbx,[rsp+0x10]
    0x21c5380: mov    rdi,rbx
    0x21c5383: mov    rsi,rbp
    0x21c5386: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x21c538b: lea    rdi,[rsp+0x8]
    0x21c5390: mov    rsi,rbx
    0x21c5393: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c5398: lea    rbx,[rsp+0x88]
    0x21c53a0: lea    rsi,[rsp+0x8]
    0x21c53a5: mov    rdi,rbx
    0x21c53a8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c53ad: lea    rbp,[rsp+0x80]
    0x21c53b5: mov    rdi,rbp
    0x21c53b8: mov    rsi,r13
    0x21c53bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c53c0: mov    rdi,r12
    0x21c53c3: mov    rsi,rbx
    0x21c53c6: mov    rdx,rbp
    0x21c53c9: mov    ecx,r15d
    0x21c53cc: mov    r8d,r14d
    0x21c53cf: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c53d4: mov    rax,r12
    0x21c53d7: add    rsp,0xd8
    0x21c53de: pop    rbx
    0x21c53df: pop    r12
    0x21c53e1: pop    r13
    0x21c53e3: pop    r14
    0x21c53e5: pop    r15
    0x21c53e7: pop    rbp
    0x21c53e8: ret
    */
    ::xp2::unimplemented(0x21c4f40);
}

// XP2 pending 0x21c53f0
GameCore::FixedPoint ValueManager::PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    /* XP2 assembly
    0x21c53f0: push   rbp
    0x21c53f1: push   r15
    0x21c53f3: push   r14
    0x21c53f5: push   r13
    0x21c53f7: push   r12
    0x21c53f9: push   rbx
    0x21c53fa: sub    rsp,0xc8
    0x21c5401: mov    DWORD PTR [rsp+0x24],r9d
    0x21c5406: mov    r14,r8
    0x21c5409: mov    ebp,ecx
    0x21c540b: mov    rbx,rdx
    0x21c540e: mov    QWORD PTR [rsp+0x30],rsi
    0x21c5413: mov    r15,rdi
    0x21c5416: mov    r12d,DWORD PTR [rsp+0x100]
    0x21c541e: mov    rdi,rbx
    0x21c5421: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x21c5426: mov    r13,rax
    0x21c5429: test   ebp,ebp
    0x21c542b: js     21c55b0
    0x21c5431: je     21c57ec
    0x21c5437: mov    QWORD PTR [rsp+0x38],rbx
    0x21c543c: mov    DWORD PTR [rsp+0x20],ebp
    0x21c5440: xor    esi,esi
    0x21c5442: mov    rdi,r15
    0x21c5445: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c544a: lea    rbp,[rsp+0x88]
    0x21c5452: mov    rdi,rbp
    0x21c5455: mov    rsi,r13
    0x21c5458: call   1f76220 <GameCore::City::Power::GetFreePower() const@plt>
    0x21c545d: mov    QWORD PTR [rsp+0x28],r15
    0x21c5462: lea    r15,[rsp+0x8]
    0x21c5467: mov    rdi,r15
    0x21c546a: mov    rsi,r13
    0x21c546d: call   1e36230 <GameCore::City::Power::GetRequiredPower() const@plt>
    0x21c5472: mov    rdi,rbp
    0x21c5475: mov    rsi,r15
    0x21c5478: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c547d: test   al,al
    0x21c547f: mov    r13d,DWORD PTR [rsp+0x24]
    0x21c5484: je     21c552e
    0x21c548a: lea    rdi,[rsp+0x8]
    0x21c548f: mov    edx,0x1
    0x21c5494: mov    rsi,QWORD PTR [rsp+0x38]
    0x21c5499: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x21c549e: lea    rbx,[rsp+0x18]
    0x21c54a3: movss  xmm0,DWORD PTR [rip+0xc36ea9]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c54ab: mov    rdi,rbx
    0x21c54ae: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c54b3: mov    rbp,r14
    0x21c54b6: lea    r12,[rsp+0x78]
    0x21c54bb: mov    rdi,r12
    0x21c54be: lea    rsi,[rsp+0x8]
    0x21c54c3: mov    rdx,rbx
    0x21c54c6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c54cb: lea    r14,[rsp+0x80]
    0x21c54d3: mov    edx,0x1
    0x21c54d8: mov    rdi,r14
    0x21c54db: mov    rsi,r12
    0x21c54de: mov    rcx,QWORD PTR [rsp+0x30]
    0x21c54e3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c54e8: lea    rbx,[rsp+0x70]
    0x21c54ed: mov    rdi,rbx
    0x21c54f0: mov    rsi,rbp
    0x21c54f3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c54f8: lea    r12,[rsp+0x10]
    0x21c54fd: mov    rdi,r12
    0x21c5500: mov    rsi,r14
    0x21c5503: mov    rdx,rbx
    0x21c5506: mov    ecx,r13d
    0x21c5509: mov    r8d,DWORD PTR [rsp+0x100]
    0x21c5511: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c5516: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c551b: mov    rsi,r12
    0x21c551e: mov    r14,rbp
    0x21c5521: mov    r12d,DWORD PTR [rsp+0x100]
    0x21c5529: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c552e: lea    rbx,[rsp+0x60]
    0x21c5533: mov    rdi,rbx
    0x21c5536: mov    esi,DWORD PTR [rsp+0x20]
    0x21c553a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c553f: mov    rax,QWORD PTR [rip+0x1949b02]        # 3b0f048 <GameCore::PSEUDOYIELD_GPP_SCIENTIST-0xf16a0>
    0x21c5546: mov    edx,DWORD PTR [rax]
    0x21c5548: lea    rbp,[rsp+0x68]
    0x21c554d: mov    r8d,0xffffffff
    0x21c5553: mov    rdi,rbp
    0x21c5556: mov    rsi,rbx
    0x21c5559: mov    rcx,QWORD PTR [rsp+0x30]
    0x21c555e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c5563: lea    rbx,[rsp+0x58]
    0x21c5568: mov    rdi,rbx
    0x21c556b: mov    rsi,r14
    0x21c556e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c5573: mov    rdi,r15
    0x21c5576: mov    rsi,rbp
    0x21c5579: mov    rdx,rbx
    0x21c557c: mov    ecx,r13d
    0x21c557f: mov    r8d,r12d
    0x21c5582: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c5587: mov    rbx,QWORD PTR [rsp+0x28]
    0x21c558c: mov    rdi,rbx
    0x21c558f: mov    rsi,r15
    0x21c5592: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c5597: test   al,al
    0x21c5599: cmove  r15,rbx
    0x21c559d: mov    rdi,rbx
    0x21c55a0: mov    rsi,r15
    0x21c55a3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c55a8: mov    r15,rbx
    0x21c55ab: jmp    21c57f6
    0x21c55b0: mov    QWORD PTR [rsp+0x38],rbx
    0x21c55b5: mov    QWORD PTR [rsp+0x50],r14
    0x21c55ba: lea    rdi,[rsp+0x8]
    0x21c55bf: xor    esi,esi
    0x21c55c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c55c6: lea    rdi,[rsp+0x40]
    0x21c55cb: mov    rsi,r13
    0x21c55ce: call   1f76220 <GameCore::City::Power::GetFreePower() const@plt>
    0x21c55d3: lea    r14,[rsp+0xc0]
    0x21c55db: mov    rdi,r14
    0x21c55de: mov    rsi,r13
    0x21c55e1: call   1e36230 <GameCore::City::Power::GetRequiredPower() const@plt>
    0x21c55e6: lea    r12,[rsp+0x18]
    0x21c55eb: mov    rdi,r12
    0x21c55ee: mov    esi,ebp
    0x21c55f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c55f5: lea    rbx,[rsp+0x10]
    0x21c55fa: mov    rdi,rbx
    0x21c55fd: mov    rsi,r14
    0x21c5600: mov    rdx,r12
    0x21c5603: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c5608: lea    rdi,[rsp+0x40]
    0x21c560d: mov    rsi,rbx
    0x21c5610: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c5615: test   al,al
    0x21c5617: je     21c57ec
    0x21c561d: mov    DWORD PTR [rsp+0x20],ebp
    0x21c5621: mov    QWORD PTR [rsp+0x28],r15
    0x21c5626: mov    rdi,QWORD PTR [rsp+0x30]
    0x21c562b: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c5630: mov    QWORD PTR [rsp+0x48],rax
    0x21c5635: call   1e34ab0 <GameCore::Definitions::GetResource_ConsumptionDefinitions()@plt>
    0x21c563a: mov    rbx,rax
    0x21c563d: mov    rdi,rbx
    0x21c5640: call   1ec30c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin() const@plt>
    0x21c5645: mov    rbp,rax
    0x21c5648: mov    rdi,rbx
    0x21c564b: call   1f20a00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end() const@plt>
    0x21c5650: mov    r15,rax
    0x21c5653: cmp    rbp,r15
    0x21c5656: je     21c5712
    0x21c565c: lea    rbx,[rsp+0xb8]
    0x21c5664: lea    r12,[rsp+0x10]
    0x21c5669: nop    DWORD PTR [rax+0x0]
    0x21c5670: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c5674: call   1f22d30 <GameCore::Definition::Resource_Consumption::GetResourceReference() const@plt>
    0x21c5679: mov    rdi,rax
    0x21c567c: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c5681: mov    r13d,eax
    0x21c5684: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c5688: call   1e26570 <GameCore::Definition::Resource_Consumption::GetPowerProvided() const@plt>
    0x21c568d: test   eax,eax
    0x21c568f: jle    21c5705
    0x21c5691: mov    rdi,rbx
    0x21c5694: mov    rsi,QWORD PTR [rsp+0x48]
    0x21c5699: mov    edx,r13d
    0x21c569c: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c56a1: xor    esi,esi
    0x21c56a3: mov    rdi,r12
    0x21c56a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c56ab: mov    rdi,rbx
    0x21c56ae: mov    rsi,r12
    0x21c56b1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c56b6: test   al,al
    0x21c56b8: je     21c5705
    0x21c56ba: lea    r14,[rsp+0xb0]
    0x21c56c2: mov    rdi,r14
    0x21c56c5: mov    rsi,QWORD PTR [rsp+0x48]
    0x21c56ca: mov    edx,r13d
    0x21c56cd: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c56d2: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c56d6: call   1e26570 <GameCore::Definition::Resource_Consumption::GetPowerProvided() const@plt>
    0x21c56db: lea    r13,[rsp+0x18]
    0x21c56e0: mov    rdi,r13
    0x21c56e3: mov    esi,eax
    0x21c56e5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c56ea: mov    rdi,r12
    0x21c56ed: mov    rsi,r14
    0x21c56f0: mov    rdx,r13
    0x21c56f3: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c56f8: lea    rdi,[rsp+0x8]
    0x21c56fd: mov    rsi,r12
    0x21c5700: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c5705: add    rbp,0x8
    0x21c5709: cmp    r15,rbp
    0x21c570c: jne    21c5670
    0x21c5712: mov    esi,DWORD PTR [rsp+0x20]
    0x21c5716: neg    esi
    0x21c5718: lea    rbx,[rsp+0x10]
    0x21c571d: mov    rdi,rbx
    0x21c5720: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5725: lea    rdi,[rsp+0x8]
    0x21c572a: mov    rsi,rbx
    0x21c572d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c5732: test   al,al
    0x21c5734: mov    r15,QWORD PTR [rsp+0x28]
    0x21c5739: mov    r12d,DWORD PTR [rsp+0x24]
    0x21c573e: je     21c57ec
    0x21c5744: lea    r14,[rsp+0x10]
    0x21c5749: mov    edx,0x1
    0x21c574e: mov    rdi,r14
    0x21c5751: mov    rsi,QWORD PTR [rsp+0x38]
    0x21c5756: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x21c575b: lea    rbx,[rsp+0x18]
    0x21c5760: movss  xmm0,DWORD PTR [rip+0xc36bec]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c5768: mov    rdi,rbx
    0x21c576b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c5770: mov    rbp,r15
    0x21c5773: lea    r15,[rsp+0xa0]
    0x21c577b: mov    rdi,r15
    0x21c577e: mov    rsi,r14
    0x21c5781: mov    rdx,rbx
    0x21c5784: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c5789: lea    r14,[rsp+0xa8]
    0x21c5791: mov    edx,0x1
    0x21c5796: mov    rdi,r14
    0x21c5799: mov    rsi,r15
    0x21c579c: mov    rcx,QWORD PTR [rsp+0x30]
    0x21c57a1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c57a6: lea    rbx,[rsp+0x98]
    0x21c57ae: mov    rdi,rbx
    0x21c57b1: mov    rsi,QWORD PTR [rsp+0x50]
    0x21c57b6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c57bb: lea    r15,[rsp+0x90]
    0x21c57c3: mov    rdi,r15
    0x21c57c6: mov    rsi,r14
    0x21c57c9: mov    rdx,rbx
    0x21c57cc: mov    ecx,r12d
    0x21c57cf: mov    r8d,DWORD PTR [rsp+0x100]
    0x21c57d7: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c57dc: mov    rdi,rbp
    0x21c57df: mov    rsi,r15
    0x21c57e2: mov    r15,rbp
    0x21c57e5: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21c57ea: jmp    21c57f6
    0x21c57ec: xor    esi,esi
    0x21c57ee: mov    rdi,r15
    0x21c57f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c57f6: mov    rax,r15
    0x21c57f9: add    rsp,0xc8
    0x21c5800: pop    rbx
    0x21c5801: pop    r12
    0x21c5803: pop    r13
    0x21c5805: pop    r14
    0x21c5807: pop    r15
    0x21c5809: pop    rbp
    0x21c580a: ret
    */
    ::xp2::unimplemented(0x21c53f0);
}

// XP2 pending 0x21c5840
GameCore::FixedPoint ValueManager::Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x21c5840: push   rbp
    0x21c5841: push   r15
    0x21c5843: push   r14
    0x21c5845: push   r13
    0x21c5847: push   r12
    0x21c5849: push   rbx
    0x21c584a: sub    rsp,0x208
    0x21c5851: mov    r14,r9
    0x21c5854: mov    r13d,r8d
    0x21c5857: mov    ebp,ecx
    0x21c5859: mov    r15,rdx
    0x21c585c: mov    r12d,esi
    0x21c585f: mov    rbx,rdi
    0x21c5862: cmp    ebp,r13d
    0x21c5865: jge    21c58db
    0x21c5867: mov    rdi,r14
    0x21c586a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c586f: mov    rdi,rax
    0x21c5872: mov    esi,r12d
    0x21c5875: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x21c587a: test   al,al
    0x21c587c: je     21c58db
    0x21c587e: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c5886: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c588b: mov    rdi,rax
    0x21c588e: mov    esi,r12d
    0x21c5891: call   1eae410 <GameCore::City::BuildQueue::IsValidDomainForUnit(GameCore::UnitTypes) const@plt>
    0x21c5896: test   al,al
    0x21c5898: je     21c58db
    0x21c589a: mov    rdi,r14
    0x21c589d: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21c58a2: test   al,al
    0x21c58a4: jne    21c58ff
    0x21c58a6: mov    rdi,r14
    0x21c58a9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21c58ae: test   al,al
    0x21c58b0: jne    21c58ff
    0x21c58b2: mov    rdi,r14
    0x21c58b5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c58ba: mov    rdi,rax
    0x21c58bd: call   1e7c360 <GameCore::Player::Diplomacy::IsAtWarWithAnyMajorCiv() const@plt>
    0x21c58c2: test   al,al
    0x21c58c4: jne    21c58ff
    0x21c58c6: mov    rdi,r14
    0x21c58c9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c58ce: mov    rdi,rax
    0x21c58d1: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x21c58d6: cmp    eax,0x6
    0x21c58d9: jb     21c58ff
    0x21c58db: mov    rsi,QWORD PTR [rip+0x1946aa6]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c58e2: mov    rdi,rbx
    0x21c58e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c58ea: mov    rax,rbx
    0x21c58ed: add    rsp,0x208
    0x21c58f4: pop    rbx
    0x21c58f5: pop    r12
    0x21c58f7: pop    r13
    0x21c58f9: pop    r14
    0x21c58fb: pop    r15
    0x21c58fd: pop    rbp
    0x21c58fe: ret
    0x21c58ff: mov    QWORD PTR [rsp+0x40],rbx
    0x21c5904: mov    DWORD PTR [rsp+0x2c],ebp
    0x21c5908: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21c590d: mov    rdi,rax
    0x21c5910: mov    esi,r12d
    0x21c5913: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21c5918: mov    rbx,r14
    0x21c591b: mov    r14,rax
    0x21c591e: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x21c5923: mov    rbp,rax
    0x21c5926: mov    rdi,r14
    0x21c5929: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21c592e: mov    rdi,rbp
    0x21c5931: mov    rsi,rax
    0x21c5934: call   1e82e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(char const*) const@plt>
    0x21c5939: mov    QWORD PTR [rsp+0x50],rax
    0x21c593e: mov    QWORD PTR [rsp+0x20],r14
    0x21c5943: mov    rdi,r14
    0x21c5946: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x21c594b: test   al,al
    0x21c594d: mov    QWORD PTR [rsp+0x10],rbx
    0x21c5952: je     21c59b0
    0x21c5954: mov    rdi,rbx
    0x21c5957: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21c595c: test   al,al
    0x21c595e: je     21c5af9
    0x21c5964: mov    rdi,rbx
    0x21c5967: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x21c596c: mov    rdi,rax
    0x21c596f: call   1f92890 <GameCore::Player::Espionage::GetSpyCapacity() const@plt>
    0x21c5974: mov    ebx,eax
    0x21c5976: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c597b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21c5980: xor    edx,edx
    0x21c5982: xor    ecx,ecx
    0x21c5984: xor    r8d,r8d
    0x21c5987: mov    rdi,rax
    0x21c598a: mov    esi,r12d
    0x21c598d: call   1e1b570 <GameCore::Player::Stats::GetNumUnitsOfType(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x21c5992: mov    ebp,eax
    0x21c5994: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5999: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x21c599e: mov    rdi,rax
    0x21c59a1: call   1e92210 <GameCore::Player::Espionage::GetNumSpiesOffMap() const@plt>
    0x21c59a6: add    eax,ebp
    0x21c59a8: cmp    ebx,eax
    0x21c59aa: jle    21c5af9
    0x21c59b0: mov    DWORD PTR [rsp+0x30],r13d
    0x21c59b5: mov    QWORD PTR [rsp+0x38],r15
    0x21c59ba: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21c59bf: mov    rdi,rax
    0x21c59c2: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21c59c7: mov    rdi,rax
    0x21c59ca: call   1ef91d0 <GameCore::AI::GlobalAi::GetUnitAbilityModifierAnalyzers() const@plt>
    0x21c59cf: movsxd rsi,r12d
    0x21c59d2: mov    rdi,rax
    0x21c59d5: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21c59da: mov    QWORD PTR [rsp+0x70],rax
    0x21c59df: mov    rbp,QWORD PTR [rip+0x19430e2]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21c59e6: mov    r14d,DWORD PTR [rbp+0x0]
    0x21c59ea: mov    rbx,QWORD PTR [rsp+0x20]
    0x21c59ef: mov    rdi,rbx
    0x21c59f2: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21c59f7: test   rax,rax
    0x21c59fa: je     21c5a0f
    0x21c59fc: mov    rdi,rbx
    0x21c59ff: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21c5a04: mov    rdi,rax
    0x21c5a07: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21c5a0c: mov    r14d,eax
    0x21c5a0f: lea    rdi,[rsp+0x8]
    0x21c5a14: xor    esi,esi
    0x21c5a16: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5a1b: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21c5a20: mov    r15,QWORD PTR [rip+0x195a839]        # 3b20260 <GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT-0xe04b4>
    0x21c5a27: mov    r13,QWORD PTR [rip+0x19412e2]        # 3b06d10 <GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT-0xf9a08>
    0x21c5a2e: cmp    r14d,DWORD PTR [rbp+0x0]
    0x21c5a32: mov    DWORD PTR [rsp+0x1c],r12d
    0x21c5a37: mov    DWORD PTR [rsp+0x34],r14d
    0x21c5a3c: je     21c5b0a
    0x21c5a42: cmp    r14d,DWORD PTR [r15]
    0x21c5a45: je     21c5b0a
    0x21c5a4b: cmp    r14d,DWORD PTR [r13+0x0]
    0x21c5a4f: je     21c5b0a
    0x21c5a55: mov    rbx,QWORD PTR [rip+0x1947354]        # 3b0cdb0 <GameCore::PSEUDOYIELD_UNIT_TRADE-0xf3978>
    0x21c5a5c: cmp    r14d,DWORD PTR [rbx]
    0x21c5a5f: jne    21c5cb5
    0x21c5a65: lea    r13,[rsp+0x118]
    0x21c5a6d: mov    rdi,r13
    0x21c5a70: mov    rsi,QWORD PTR [rsp+0x38]
    0x21c5a75: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c5a7a: lea    r12,[rsp+0x120]
    0x21c5a82: xor    r9d,r9d
    0x21c5a85: mov    rdi,r12
    0x21c5a88: mov    rsi,QWORD PTR [rsp+0x10]
    0x21c5a8d: mov    rdx,r13
    0x21c5a90: mov    ecx,DWORD PTR [rsp+0x2c]
    0x21c5a94: mov    r8d,ecx
    0x21c5a97: call   1e306e0 <GameCore::AI::ValueManager::TradeRouteValue(GameCore::Player::Instance const*, FixedPointT<8u>, int, int, int)@plt>
    0x21c5a9c: lea    rbp,[rsp+0x8]
    0x21c5aa1: mov    rdi,rbp
    0x21c5aa4: mov    rsi,r12
    0x21c5aa7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c5aac: lea    r12,[rsp+0x110]
    0x21c5ab4: mov    rdi,r12
    0x21c5ab7: mov    rsi,rbp
    0x21c5aba: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c5abf: mov    edx,DWORD PTR [rbx]
    0x21c5ac1: lea    r13,[rsp+0x120]
    0x21c5ac9: mov    r8d,0xffffffff
    0x21c5acf: mov    rdi,r13
    0x21c5ad2: mov    rsi,r12
    0x21c5ad5: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c5ada: mov    rcx,QWORD PTR [rsp+0x10]
    0x21c5adf: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c5ae4: mov    rdi,rbp
    0x21c5ae7: mov    rsi,r13
    0x21c5aea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c5aef: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5af4: jmp    21c62eb
    0x21c5af9: mov    rsi,QWORD PTR [rip+0x1946888]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c5b00: mov    rbx,QWORD PTR [rsp+0x40]
    0x21c5b05: jmp    21c58e2
    0x21c5b0a: mov    rbx,QWORD PTR [rsp+0x10]
    0x21c5b0f: mov    rdi,rbx
    0x21c5b12: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c5b17: mov    rdi,rax
    0x21c5b1a: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x21c5b1f: lea    rbp,[rsp+0x120]
    0x21c5b27: mov    rdi,rbp
    0x21c5b2a: mov    rsi,rax
    0x21c5b2d: mov    edx,r12d
    0x21c5b30: call   1e20290 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const@plt>
    0x21c5b35: lea    rdi,[rsp+0x8]
    0x21c5b3a: mov    rsi,rbp
    0x21c5b3d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c5b42: mov    rdi,rbx
    0x21c5b45: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c5b4a: mov    rdi,rax
    0x21c5b4d: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x21c5b52: mov    rdi,rax
    0x21c5b55: mov    esi,r12d
    0x21c5b58: call   1ed1300 <GameCore::AI::UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes) const@plt>
    0x21c5b5d: test   al,al
    0x21c5b5f: je     21c5b83
    0x21c5b61: lea    rbp,[rsp+0x120]
    0x21c5b69: mov    esi,0x3
    0x21c5b6e: mov    rdi,rbp
    0x21c5b71: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5b76: lea    rdi,[rsp+0x8]
    0x21c5b7b: mov    rsi,rbp
    0x21c5b7e: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c5b83: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c5b88: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21c5b8d: mov    ebp,eax
    0x21c5b8f: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5b94: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21c5b99: mov    rdi,rax
    0x21c5b9c: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21c5ba1: cmp    ebp,eax
    0x21c5ba3: jle    21c5be3
    0x21c5ba5: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5baa: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c5baf: mov    rdi,rax
    0x21c5bb2: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x21c5bb7: mov    eax,eax
    0x21c5bb9: cvtsi2ss xmm0,rax
    0x21c5bbe: mulss  xmm0,DWORD PTR [rip+0xc3678e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c5bc6: lea    rbp,[rsp+0x120]
    0x21c5bce: mov    rdi,rbp
    0x21c5bd1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c5bd6: lea    rdi,[rsp+0x8]
    0x21c5bdb: mov    rsi,rbp
    0x21c5bde: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c5be3: mov    eax,DWORD PTR [rsp+0x34]
    0x21c5be7: cmp    eax,DWORD PTR [r13+0x0]
    0x21c5beb: jne    21c5ea1
    0x21c5bf1: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5bf6: mov    rdi,r15
    0x21c5bf9: call   1e11f40 <GameCore::Definition::Unit::GetPrereqDistrictReference() const@plt>
    0x21c5bfe: test   rax,rax
    0x21c5c01: je     21c62eb
    0x21c5c07: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c5c0f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21c5c14: mov    rbp,rax
    0x21c5c17: mov    rdi,r15
    0x21c5c1a: call   1e11f40 <GameCore::Definition::Unit::GetPrereqDistrictReference() const@plt>
    0x21c5c1f: mov    rdi,rax
    0x21c5c22: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x21c5c27: xor    edx,edx
    0x21c5c29: mov    rdi,rbp
    0x21c5c2c: mov    esi,eax
    0x21c5c2e: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x21c5c33: mov    rbp,rax
    0x21c5c36: test   rbp,rbp
    0x21c5c39: je     21c62eb
    0x21c5c3f: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x21c5c44: mov    r13,rax
    0x21c5c47: lea    rbx,[rsp+0x120]
    0x21c5c4f: mov    rdi,rbx
    0x21c5c52: mov    rsi,rbp
    0x21c5c55: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x21c5c5a: mov    rdi,r13
    0x21c5c5d: mov    rsi,rbx
    0x21c5c60: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x21c5c65: mov    rdi,rax
    0x21c5c68: call   1f2cbd0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::size() const@plt>
    0x21c5c6d: mov    ebx,eax
    0x21c5c6f: test   ebx,ebx
    0x21c5c71: je     21c60d6
    0x21c5c77: mov    rdi,rbp
    0x21c5c7a: call   1e16fc0 <GameCore::District::Instance::GetAirSlots() const@plt>
    0x21c5c7f: cmp    ebx,eax
    0x21c5c81: jge    21c62eb
    0x21c5c87: mov    rdi,rbp
    0x21c5c8a: call   1e16fc0 <GameCore::District::Instance::GetAirSlots() const@plt>
    0x21c5c8f: sub    eax,ebx
    0x21c5c91: xorps  xmm0,xmm0
    0x21c5c94: cvtsi2ss xmm0,eax
    0x21c5c98: mulss  xmm0,DWORD PTR [rip+0xc6d4cc]        # 2e3316c <typeinfo name for GameCore::AI::UnitProduction+0xaec>
    0x21c5ca0: lea    rbp,[rsp+0x120]
    0x21c5ca8: mov    rdi,rbp
    0x21c5cab: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c5cb0: jmp    21c62de
    0x21c5cb5: mov    rcx,QWORD PTR [rip+0x1954254]        # 3b19f10 <GameCore::PSEUDOYIELD_UNIT_RELIGIOUS-0xe6814>
    0x21c5cbc: cmp    r14d,DWORD PTR [rcx]
    0x21c5cbf: jne    21c5f36
    0x21c5cc5: mov    rbx,rax
    0x21c5cc8: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5ccd: mov    rdi,r15
    0x21c5cd0: call   1f8a120 <GameCore::Definition::Unit::GetReligiousStrength() const@plt>
    0x21c5cd5: cvtsi2ss xmm0,eax
    0x21c5cd9: mulss  xmm0,DWORD PTR [rip+0xc37ea3]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21c5ce1: lea    rdi,[rsp+0x8]
    0x21c5ce6: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21c5ceb: mov    rdi,r15
    0x21c5cee: call   1f25940 <GameCore::Definition::Unit::GetSpreadCharges() const@plt>
    0x21c5cf3: mov    rdi,r15
    0x21c5cf6: test   eax,eax
    0x21c5cf8: jle    21c6074
    0x21c5cfe: call   1f25940 <GameCore::Definition::Unit::GetSpreadCharges() const@plt>
    0x21c5d03: lea    rbp,[rsp+0x120]
    0x21c5d0b: mov    rdi,rbp
    0x21c5d0e: mov    esi,eax
    0x21c5d10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5d15: lea    rdi,[rsp+0x8]
    0x21c5d1a: mov    rsi,rbp
    0x21c5d1d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c5d22: mov    rdi,r15
    0x21c5d25: call   1eba990 <GameCore::Definition::Unit::IsRequiresInquisition() const@plt>
    0x21c5d2a: test   al,al
    0x21c5d2c: jne    21c5db7
    0x21c5d32: mov    rbp,QWORD PTR [rsp+0x10]
    0x21c5d37: mov    rdi,rbp
    0x21c5d3a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c5d3f: mov    rdi,rbx
    0x21c5d42: mov    esi,eax
    0x21c5d44: call   1e3b9c0 <GameCore::Game::Eras::GetPlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes) const@plt>
    0x21c5d49: lea    r14,[rsp+0x108]
    0x21c5d51: mov    rdi,r14
    0x21c5d54: mov    esi,eax
    0x21c5d56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5d5b: mov    rax,QWORD PTR [rip+0x195a956]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c5d62: mov    edx,DWORD PTR [rax]
    0x21c5d64: lea    r12,[rsp+0x120]
    0x21c5d6c: mov    r8d,0xffffffff
    0x21c5d72: mov    rdi,r12
    0x21c5d75: mov    rsi,r14
    0x21c5d78: mov    rcx,rbp
    0x21c5d7b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c5d80: lea    r13,[rsp+0x18]
    0x21c5d85: mov    esi,0x1
    0x21c5d8a: mov    rdi,r13
    0x21c5d8d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c5d92: lea    rbp,[rsp+0x58]
    0x21c5d97: mov    rdi,rbp
    0x21c5d9a: mov    rsi,r12
    0x21c5d9d: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c5da2: mov    rdx,r13
    0x21c5da5: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c5daa: lea    rdi,[rsp+0x8]
    0x21c5daf: mov    rsi,rbp
    0x21c5db2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c5db7: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5dbc: call   1ec86f0 <GameCore::Player::Instance::GetReligiousAI() const@plt>
    0x21c5dc1: mov    rdi,rax
    0x21c5dc4: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x21c5dc9: mov    ebp,eax
    0x21c5dcb: cmp    ebp,0xffffffff
    0x21c5dce: je     21c5f98
    0x21c5dd4: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c5ddc: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21c5de1: mov    rdi,rax
    0x21c5de4: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21c5de9: cmp    eax,ebp
    0x21c5deb: jne    21c5f98
    0x21c5df1: mov    rdi,r15
    0x21c5df4: call   1f40a60 <GameCore::Definition::Unit::IsEvangelizeBelief() const@plt>
    0x21c5df9: test   al,al
    0x21c5dfb: je     21c5e2d
    0x21c5dfd: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5e02: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21c5e07: mov    rdi,rax
    0x21c5e0a: call   1f273f0 <GameCore::Player::Religion::HasCreatedPantheon() const@plt>
    0x21c5e0f: test   al,al
    0x21c5e11: je     21c5e2d
    0x21c5e13: mov    rdi,QWORD PTR [rsp+0x10]
    0x21c5e18: call   1ec86f0 <GameCore::Player::Instance::GetReligiousAI() const@plt>
    0x21c5e1d: mov    rdi,rax
    0x21c5e20: call   1e996e0 <GameCore::AI::Religious::IsReligionComplete() const@plt>
    0x21c5e25: test   al,al
    0x21c5e27: je     21c610c
    0x21c5e2d: mov    r14,QWORD PTR [rsp+0x240]
    0x21c5e35: mov    rdi,r14
    0x21c5e38: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c5e3d: mov    ebx,eax
    0x21c5e3f: mov    rdi,r14
    0x21c5e42: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21c5e47: mov    rdi,rax
    0x21c5e4a: mov    esi,ebp
    0x21c5e4c: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21c5e51: sub    ebx,eax
    0x21c5e53: mov    rdi,r14
    0x21c5e56: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5e5b: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21c5e60: mov    esi,0xffffffff
    0x21c5e65: mov    rdi,rax
    0x21c5e68: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21c5e6d: cmp    ebx,eax
    0x21c5e6f: jle    21c612e
    0x21c5e75: mov    rdi,r15
    0x21c5e78: call   1edd310 <GameCore::Definition::Unit::GetReligionEvictPercent() const@plt>
    0x21c5e7d: xorps  xmm0,xmm0
    0x21c5e80: cvtsi2ss xmm0,eax
    0x21c5e84: mulss  xmm0,DWORD PTR [rip+0xc37cf8]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21c5e8c: lea    rbp,[rsp+0x120]
    0x21c5e94: mov    rdi,rbp
    0x21c5e97: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c5e9c: jmp    21c6121
    0x21c5ea1: cmp    eax,DWORD PTR [r15]
    0x21c5ea4: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5ea9: jne    21c62eb
    0x21c5eaf: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c5eb7: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x21c5ebc: mov    esi,0xffffffff
    0x21c5ec1: mov    rdi,rax
    0x21c5ec4: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x21c5ec9: test   al,al
    0x21c5ecb: jne    21c62eb
    0x21c5ed1: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c5ed9: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21c5ede: mov    esi,0xcbecc739
    0x21c5ee3: mov    edx,0x1
    0x21c5ee8: mov    rdi,rax
    0x21c5eeb: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x21c5ef0: test   rax,rax
    0x21c5ef3: je     21c5f0d
    0x21c5ef5: mov    rdi,rax
    0x21c5ef8: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x21c5efd: mov    rdi,rax
    0x21c5f00: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x21c5f05: test   al,al
    0x21c5f07: je     21c62eb
    0x21c5f0d: mov    rdi,r15
    0x21c5f10: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21c5f15: test   eax,eax
    0x21c5f17: jne    21c62eb
    0x21c5f1d: mov    rsi,QWORD PTR [rip+0x1946464]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c5f24: mov    r14,QWORD PTR [rsp+0x40]
    0x21c5f29: mov    rdi,r14
    0x21c5f2c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c5f31: jmp    21c69fd
    0x21c5f36: mov    rcx,QWORD PTR [rip+0x194bd43]        # 3b11c80 <GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST-0xeea8c>
    0x21c5f3d: cmp    r14d,DWORD PTR [rcx]
    0x21c5f40: mov    r15,QWORD PTR [rsp+0x20]
    0x21c5f45: jne    21c5fa9
    0x21c5f47: mov    rbp,rax
    0x21c5f4a: call   1f66f30 <GameCore::Game::Archaeology::Get()@plt>
    0x21c5f4f: mov    rdi,rax
    0x21c5f52: call   1e9bf10 <GameCore::Game::Archaeology::GetArchaeologyList() const@plt>
    0x21c5f57: mov    rdi,rax
    0x21c5f5a: call   1f5c000 <eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>::size() const@plt>
    0x21c5f5f: cmp    eax,0xb
    0x21c5f62: mov    esi,0xa
    0x21c5f67: cmovl  esi,eax
    0x21c5f6a: lea    r14,[rsp+0x8]
    0x21c5f6f: mov    rdi,r14
    0x21c5f72: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c5f77: mov    rbx,QWORD PTR [rsp+0x10]
    0x21c5f7c: mov    rdi,rbx
    0x21c5f7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c5f84: mov    rdi,rbp
    0x21c5f87: mov    esi,eax
    0x21c5f89: call   1f38620 <GameCore::Game::Eras::GetPlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes) const@plt>
    0x21c5f8e: lea    rbp,[rsp+0xe8]
    0x21c5f96: jmp    21c600b
    0x21c5f98: lea    rdi,[rsp+0x8]
    0x21c5f9d: xor    esi,esi
    0x21c5f9f: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c5fa4: jmp    21c612e
    0x21c5fa9: mov    rcx,QWORD PTR [rip+0x194c1a0]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x21c5fb0: cmp    r14d,DWORD PTR [rcx]
    0x21c5fb3: je     21c5fd7
    0x21c5fb5: mov    rdx,QWORD PTR [rip+0x195bc94]        # 3b21c50 <GameCore::PSEUDOYIELD_UNIT_SETTLER-0xdead0>
    0x21c5fbc: mov    ecx,DWORD PTR [rsp+0x34]
    0x21c5fc0: cmp    ecx,DWORD PTR [rdx]
    0x21c5fc2: je     21c5fd7
    0x21c5fc4: mov    rdx,QWORD PTR [rip+0x1945b4d]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x21c5fcb: mov    ecx,DWORD PTR [rsp+0x34]
    0x21c5fcf: cmp    ecx,DWORD PTR [rdx]
    0x21c5fd1: jne    21c62eb
    0x21c5fd7: lea    r14,[rsp+0x8]
    0x21c5fdc: mov    esi,0x1
    0x21c5fe1: mov    rdi,r14
    0x21c5fe4: mov    rbp,rax
    0x21c5fe7: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c5fec: mov    rbx,QWORD PTR [rsp+0x10]
    0x21c5ff1: mov    rdi,rbx
    0x21c5ff4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c5ff9: mov    rdi,rbp
    0x21c5ffc: mov    esi,eax
    0x21c5ffe: call   1fadd60 <GameCore::Game::Eras::GetPlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes) const@plt>
    0x21c6003: lea    rbp,[rsp+0xe0]
    0x21c600b: mov    rdi,rbp
    0x21c600e: mov    esi,eax
    0x21c6010: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6015: mov    rax,QWORD PTR [rip+0x195a69c]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c601c: mov    edx,DWORD PTR [rax]
    0x21c601e: lea    r12,[rsp+0x120]
    0x21c6026: mov    r8d,0xffffffff
    0x21c602c: mov    rdi,r12
    0x21c602f: mov    rsi,rbp
    0x21c6032: mov    rcx,rbx
    0x21c6035: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c603a: lea    r13,[rsp+0x18]
    0x21c603f: mov    esi,0x1
    0x21c6044: mov    rdi,r13
    0x21c6047: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c604c: lea    rbp,[rsp+0x58]
    0x21c6051: mov    rdi,rbp
    0x21c6054: mov    rsi,r12
    0x21c6057: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c605c: mov    rdx,r13
    0x21c605f: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c6064: mov    rdi,r14
    0x21c6067: mov    rsi,rbp
    0x21c606a: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c606f: jmp    21c62eb
    0x21c6074: call   1ebafb0 <GameCore::Definition::Unit::GetReligiousHealCharges() const@plt>
    0x21c6079: test   eax,eax
    0x21c607b: jle    21c5d22
    0x21c6081: mov    rbp,QWORD PTR [rsp+0x10]
    0x21c6086: mov    rdi,rbp
    0x21c6089: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21c608e: xor    esi,esi
    0x21c6090: mov    rdi,rax
    0x21c6093: call   1f76ed0 <GameCore::Player::Stats::GetNumReligiousUnits(bool) const@plt>
    0x21c6098: mov    r13d,eax
    0x21c609b: mov    rdi,rbp
    0x21c609e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21c60a3: mov    esi,0x1
    0x21c60a8: mov    rdi,rax
    0x21c60ab: call   1f76ed0 <GameCore::Player::Stats::GetNumReligiousUnits(bool) const@plt>
    0x21c60b0: sub    eax,r13d
    0x21c60b3: lea    ecx,[rax+rax*2]
    0x21c60b6: cmp    ecx,r13d
    0x21c60b9: jge    21c60f0
    0x21c60bb: mov    rdi,r15
    0x21c60be: call   1ebafb0 <GameCore::Definition::Unit::GetReligiousHealCharges() const@plt>
    0x21c60c3: lea    esi,[rax+rax*1]
    0x21c60c6: lea    rbp,[rsp+0x120]
    0x21c60ce: mov    rdi,rbp
    0x21c60d1: jmp    21c5d10
    0x21c60d6: lea    rbp,[rsp+0x120]
    0x21c60de: mov    esi,0x1e
    0x21c60e3: mov    rdi,rbp
    0x21c60e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c60eb: jmp    21c62de
    0x21c60f0: add    eax,eax
    0x21c60f2: cmp    eax,r13d
    0x21c60f5: jl     21c5d22
    0x21c60fb: lea    rdi,[rsp+0x8]
    0x21c6100: xor    esi,esi
    0x21c6102: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c6107: jmp    21c5d22
    0x21c610c: lea    rbp,[rsp+0x120]
    0x21c6114: mov    esi,0xa
    0x21c6119: mov    rdi,rbp
    0x21c611c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6121: lea    rdi,[rsp+0x8]
    0x21c6126: mov    rsi,rbp
    0x21c6129: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c612e: mov    rdi,r15
    0x21c6131: call   1eba990 <GameCore::Definition::Unit::IsRequiresInquisition() const@plt>
    0x21c6136: test   al,al
    0x21c6138: je     21c6193
    0x21c613a: mov    rbp,QWORD PTR [rsp+0x10]
    0x21c613f: mov    rdi,rbp
    0x21c6142: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21c6147: mov    rdi,rax
    0x21c614a: call   1fb8e70 <GameCore::Player::Religion::HasLaunchedInquisition() const@plt>
    0x21c614f: test   al,al
    0x21c6151: je     21c6187
    0x21c6153: mov    rdi,rbp
    0x21c6156: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c615b: mov    rdi,rax
    0x21c615e: mov    esi,r12d
    0x21c6161: call   1fab6e0 <GameCore::AI::GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes) const@plt>
    0x21c6166: lea    rbp,[rsp+0x120]
    0x21c616e: mov    rdi,rbp
    0x21c6171: mov    esi,eax
    0x21c6173: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6178: lea    rdi,[rsp+0x8]
    0x21c617d: mov    rsi,rbp
    0x21c6180: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c6185: jmp    21c6193
    0x21c6187: lea    rdi,[rsp+0x8]
    0x21c618c: xor    esi,esi
    0x21c618e: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c6193: mov    rdi,r15
    0x21c6196: call   1ed3200 <GameCore::Definition::Unit::GetParkCharges() const@plt>
    0x21c619b: mov    ebp,eax
    0x21c619d: mov    rbx,QWORD PTR [rsp+0x10]
    0x21c61a2: mov    rdi,rbx
    0x21c61a5: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c61aa: mov    rdi,rax
    0x21c61ad: call   1ec9dc0 <GameCore::AI::CultureAi::GetBestParkTourism() const@plt>
    0x21c61b2: imul   eax,ebp
    0x21c61b5: lea    r12,[rsp+0x100]
    0x21c61bd: mov    rdi,r12
    0x21c61c0: mov    esi,eax
    0x21c61c2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c61c7: mov    r14,QWORD PTR [rip+0x195759a]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x21c61ce: mov    edx,DWORD PTR [r14]
    0x21c61d1: lea    rbp,[rsp+0x120]
    0x21c61d9: mov    r8d,0xffffffff
    0x21c61df: mov    rdi,rbp
    0x21c61e2: mov    rsi,r12
    0x21c61e5: mov    rcx,rbx
    0x21c61e8: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c61ed: lea    rdi,[rsp+0x8]
    0x21c61f2: mov    rsi,rbp
    0x21c61f5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c61fa: call   1f37510 <GameCore::Definitions::GetUnit_MODEDefinitions()@plt>
    0x21c61ff: mov    rbp,rax
    0x21c6202: mov    rdi,r15
    0x21c6205: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x21c620a: mov    rdi,rbp
    0x21c620d: mov    esi,eax
    0x21c620f: call   1e17660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::Find(unsigned int) const@plt>
    0x21c6214: mov    rbp,rax
    0x21c6217: test   rbp,rbp
    0x21c621a: je     21c6271
    0x21c621c: mov    rdi,rbp
    0x21c621f: call   1f2d200 <GameCore::Definition::Unit_MODE::GetActionCharges() const@plt>
    0x21c6224: test   eax,eax
    0x21c6226: jle    21c6271
    0x21c6228: mov    rdi,rbp
    0x21c622b: call   1f2d200 <GameCore::Definition::Unit_MODE::GetActionCharges() const@plt>
    0x21c6230: imul   esi,eax,0x64
    0x21c6233: lea    r12,[rsp+0xf8]
    0x21c623b: mov    rdi,r12
    0x21c623e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6243: mov    edx,DWORD PTR [r14]
    0x21c6246: lea    rbp,[rsp+0x120]
    0x21c624e: mov    r8d,0xffffffff
    0x21c6254: mov    rdi,rbp
    0x21c6257: mov    rsi,r12
    0x21c625a: mov    rcx,QWORD PTR [rsp+0x10]
    0x21c625f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c6264: lea    rdi,[rsp+0x8]
    0x21c6269: mov    rsi,rbp
    0x21c626c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c6271: cmp    QWORD PTR [rsp+0x50],0x0
    0x21c6277: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c627c: je     21c62eb
    0x21c627e: mov    rbx,QWORD PTR [rsp+0x50]
    0x21c6283: mov    rdi,rbx
    0x21c6286: call   1eae300 <GameCore::Definition::Unit_XP2::GetTourismBomb() const@plt>
    0x21c628b: mov    ebp,eax
    0x21c628d: mov    rdi,rbx
    0x21c6290: mov    r15,QWORD PTR [rsp+0x20]
    0x21c6295: call   1ea91f0 <GameCore::Definition::Unit_XP2::IsTourismBombPossible() const@plt>
    0x21c629a: xor    ecx,ecx
    0x21c629c: test   al,al
    0x21c629e: mov    esi,0xa
    0x21c62a3: cmove  esi,ecx
    0x21c62a6: add    esi,ebp
    0x21c62a8: lea    r12,[rsp+0xf0]
    0x21c62b0: mov    rdi,r12
    0x21c62b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c62b8: mov    edx,DWORD PTR [r14]
    0x21c62bb: lea    rbp,[rsp+0x120]
    0x21c62c3: mov    r8d,0xffffffff
    0x21c62c9: mov    rdi,rbp
    0x21c62cc: mov    rsi,r12
    0x21c62cf: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c62d4: mov    rcx,QWORD PTR [rsp+0x10]
    0x21c62d9: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c62de: lea    rdi,[rsp+0x8]
    0x21c62e3: mov    rsi,rbp
    0x21c62e6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c62eb: mov    rdi,r15
    0x21c62ee: call   1f9ed90 <GameCore::Definition::Unit::IsWMDCapable() const@plt>
    0x21c62f3: test   al,al
    0x21c62f5: je     21c63b2
    0x21c62fb: mov    rbx,QWORD PTR [rip+0x194fc4e]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x21c6302: mov    eax,DWORD PTR [rbx]
    0x21c6304: test   eax,eax
    0x21c6306: js     21c63b2
    0x21c630c: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x21c6311: mov    esi,DWORD PTR [rbx]
    0x21c6313: mov    rdi,rax
    0x21c6316: call   1dff3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::At(unsigned int) const@plt>
    0x21c631b: mov    rdi,rax
    0x21c631e: call   1e366c0 <GameCore::Definition::PseudoYield::GetDefaultValue() const@plt>
    0x21c6323: lea    r12,[rsp+0x120]
    0x21c632b: mov    rdi,r12
    0x21c632e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c6333: lea    rbp,[rsp+0xd8]
    0x21c633b: mov    esi,0x1
    0x21c6340: mov    rdi,rbp
    0x21c6343: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6348: mov    edx,DWORD PTR [rbx]
    0x21c634a: lea    rbx,[rsp+0x58]
    0x21c634f: mov    r8d,0xffffffff
    0x21c6355: mov    rdi,rbx
    0x21c6358: mov    rsi,rbp
    0x21c635b: mov    rcx,QWORD PTR [rsp+0x10]
    0x21c6360: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c6365: lea    r13,[rsp+0xd0]
    0x21c636d: mov    rdi,r13
    0x21c6370: mov    rsi,rbx
    0x21c6373: mov    rdx,r12
    0x21c6376: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c637b: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21c6380: lea    rbx,[rsp+0x48]
    0x21c6385: mov    esi,0x2
    0x21c638a: mov    rdi,rbx
    0x21c638d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6392: lea    rbp,[rsp+0x18]
    0x21c6397: mov    rdi,rbp
    0x21c639a: mov    rsi,r13
    0x21c639d: mov    rdx,rbx
    0x21c63a0: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c63a5: lea    rdi,[rsp+0x8]
    0x21c63aa: mov    rsi,rbp
    0x21c63ad: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c63b2: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c63ba: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c63bf: mov    rdi,rax
    0x21c63c2: mov    esi,r12d
    0x21c63c5: call   1fabca0 <GameCore::City::BuildQueue::GetExtraUnitCopy(GameCore::UnitTypes) const@plt>
    0x21c63ca: lea    esi,[rax+0x1]
    0x21c63cd: lea    rbx,[rsp+0x120]
    0x21c63d5: mov    rdi,rbx
    0x21c63d8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c63dd: lea    rdi,[rsp+0x8]
    0x21c63e2: mov    rsi,rbx
    0x21c63e5: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c63ea: mov    r12,QWORD PTR [rsp+0x20]
    0x21c63ef: mov    rdi,r12
    0x21c63f2: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x21c63f7: test   rax,rax
    0x21c63fa: je     21c6410
    0x21c63fc: mov    rdi,r12
    0x21c63ff: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x21c6404: mov    rdi,rax
    0x21c6407: call   1eb23e0 <GameCore::Definition::UnitPromotionClass::GetCollectionIndex() const@plt>
    0x21c640c: mov    ebp,eax
    0x21c640e: jmp    21c6415
    0x21c6410: mov    ebp,0xffffffff
    0x21c6415: mov    r13,QWORD PTR [rsp+0x10]
    0x21c641a: mov    rdi,r13
    0x21c641d: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x21c6422: lea    rbx,[rsp+0x120]
    0x21c642a: mov    rdi,rbx
    0x21c642d: mov    rsi,rax
    0x21c6430: mov    edx,ebp
    0x21c6432: call   1e4e000 <GameCore::AI::Military::GetUnitPreference(GameCore::UnitPromotionClassTypes) const@plt>
    0x21c6437: lea    rdi,[rsp+0x8]
    0x21c643c: mov    rsi,rbx
    0x21c643f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c6444: mov    rdi,r12
    0x21c6447: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21c644c: test   rax,rax
    0x21c644f: je     21c64b8
    0x21c6451: mov    rdi,r13
    0x21c6454: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c6459: mov    rbx,rax
    0x21c645c: mov    rdi,r12
    0x21c645f: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21c6464: mov    rdi,rax
    0x21c6467: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c646c: xor    edx,edx
    0x21c646e: mov    ecx,0x1
    0x21c6473: mov    rdi,rbx
    0x21c6476: mov    esi,eax
    0x21c6478: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x21c647d: test   eax,eax
    0x21c647f: jne    21c64b8
    0x21c6481: mov    rdi,r13
    0x21c6484: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c6489: mov    rbx,rax
    0x21c648c: mov    rdi,r12
    0x21c648f: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21c6494: mov    rdi,rax
    0x21c6497: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c649c: mov    edx,0x1
    0x21c64a1: mov    ecx,0x1
    0x21c64a6: mov    rdi,rbx
    0x21c64a9: mov    esi,eax
    0x21c64ab: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x21c64b0: test   eax,eax
    0x21c64b2: je     21c6a05
    0x21c64b8: lea    rbx,[rsp+0xc8]
    0x21c64c0: lea    r12,[rsp+0x8]
    0x21c64c5: mov    rdi,rbx
    0x21c64c8: mov    rsi,r12
    0x21c64cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c64d0: lea    rbp,[rsp+0x120]
    0x21c64d8: mov    r8d,0xffffffff
    0x21c64de: mov    rdi,rbp
    0x21c64e1: mov    rsi,rbx
    0x21c64e4: mov    edx,DWORD PTR [rsp+0x34]
    0x21c64e8: mov    rcx,r13
    0x21c64eb: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c64f0: mov    rdi,r12
    0x21c64f3: mov    rsi,rbp
    0x21c64f6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c64fb: mov    rdi,r13
    0x21c64fe: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21c6503: cmp    eax,0x2
    0x21c6506: jg     21c6567
    0x21c6508: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c650d: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x21c6512: mov    ebx,eax
    0x21c6514: mov    rdi,r13
    0x21c6517: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x21c651c: mov    rdi,rax
    0x21c651f: call   1f9a7d0 <GameCore::Player::Treasury::GetMaintDiscountPerUnit() const@plt>
    0x21c6524: xor    esi,esi
    0x21c6526: sub    ebx,eax
    0x21c6528: cmovns esi,ebx
    0x21c652b: lea    rbx,[rsp+0xc0]
    0x21c6533: mov    rdi,rbx
    0x21c6536: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c653b: mov    rax,QWORD PTR [rip+0x19464be]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21c6542: mov    edx,DWORD PTR [rax]
    0x21c6544: lea    r14,[rsp+0x120]
    0x21c654c: mov    rdi,r14
    0x21c654f: mov    rsi,rbx
    0x21c6552: mov    rcx,r13
    0x21c6555: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c655a: lea    rdi,[rsp+0x8]
    0x21c655f: mov    rsi,r14
    0x21c6562: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c6567: lea    rbx,[rsp+0xb8]
    0x21c656f: lea    r12,[rsp+0x8]
    0x21c6574: mov    rdi,rbx
    0x21c6577: mov    rsi,r12
    0x21c657a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c657f: lea    rbp,[rsp+0xb0]
    0x21c6587: mov    rdi,rbp
    0x21c658a: mov    r14,QWORD PTR [rsp+0x38]
    0x21c658f: mov    rsi,r14
    0x21c6592: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6597: lea    r13,[rsp+0xa8]
    0x21c659f: mov    rdi,r13
    0x21c65a2: mov    rsi,rbx
    0x21c65a5: mov    rdx,rbp
    0x21c65a8: mov    ecx,DWORD PTR [rsp+0x30]
    0x21c65ac: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c65b1: lea    r15,[rsp+0xa0]
    0x21c65b9: mov    rdi,r15
    0x21c65bc: mov    rsi,r12
    0x21c65bf: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c65c4: lea    rbp,[rsp+0x98]
    0x21c65cc: mov    rdi,rbp
    0x21c65cf: mov    rsi,r14
    0x21c65d2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c65d7: lea    rbx,[rsp+0x120]
    0x21c65df: mov    rdi,rbx
    0x21c65e2: mov    rsi,r15
    0x21c65e5: mov    rdx,rbp
    0x21c65e8: mov    ebp,DWORD PTR [rsp+0x2c]
    0x21c65ec: mov    ecx,ebp
    0x21c65ee: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c65f3: lea    rdi,[rsp+0x18]
    0x21c65f8: mov    rsi,r13
    0x21c65fb: mov    r13,QWORD PTR [rsp+0x10]
    0x21c6600: mov    rdx,rbx
    0x21c6603: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6608: mov    rbx,QWORD PTR [rsp+0x20]
    0x21c660d: mov    rdi,rbx
    0x21c6610: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x21c6615: test   al,al
    0x21c6617: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c661c: je     21c66b5
    0x21c6622: lea    r15,[rsp+0x120]
    0x21c662a: mov    rdi,r15
    0x21c662d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21c6632: mov    rdi,r13
    0x21c6635: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c663a: mov    rbp,rax
    0x21c663d: lea    rbx,[rsp+0x200]
    0x21c6645: mov    rdi,rbx
    0x21c6648: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21c664d: mov    rdi,rbp
    0x21c6650: mov    rsi,r15
    0x21c6653: mov    rdx,rbx
    0x21c6656: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x21c665b: lea    rbx,[rsp+0x58]
    0x21c6660: mov    rdi,rbx
    0x21c6663: mov    esi,eax
    0x21c6665: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c666a: lea    rbp,[rsp+0x18]
    0x21c666f: mov    rdi,rbp
    0x21c6672: mov    rsi,rbx
    0x21c6675: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c667a: mov    rdi,QWORD PTR [rsp+0x240]
    0x21c6682: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c6687: mov    rdi,rax
    0x21c668a: mov    esi,r12d
    0x21c668d: call   1e98480 <GameCore::City::BuildQueue::GetProgress(GameCore::UnitTypes) const@plt>
    0x21c6692: lea    rbx,[rsp+0x58]
    0x21c6697: mov    rdi,rbx
    0x21c669a: mov    esi,eax
    0x21c669c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c66a1: mov    rdi,rbp
    0x21c66a4: mov    ebp,DWORD PTR [rsp+0x2c]
    0x21c66a8: mov    rsi,rbx
    0x21c66ab: mov    rbx,QWORD PTR [rsp+0x20]
    0x21c66b0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c66b5: mov    rdi,rbx
    0x21c66b8: call   1ed3200 <GameCore::Definition::Unit::GetParkCharges() const@plt>
    0x21c66bd: test   eax,eax
    0x21c66bf: mov    rbx,QWORD PTR [rsp+0x38]
    0x21c66c4: mov    r14,QWORD PTR [rsp+0x40]
    0x21c66c9: mov    r15d,DWORD PTR [rsp+0x30]
    0x21c66ce: jle    21c68b1
    0x21c66d4: mov    rdi,r13
    0x21c66d7: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c66dc: mov    rdi,rax
    0x21c66df: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x21c66e4: mov    ebp,eax
    0x21c66e6: test   ebp,ebp
    0x21c66e8: js     21c688d
    0x21c66ee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c66f3: mov    rcx,QWORD PTR [rax]
    0x21c66f6: mov    rdi,rax
    0x21c66f9: mov    esi,ebp
    0x21c66fb: call   QWORD PTR [rcx+0x48]
    0x21c66fe: mov    rbp,rax
    0x21c6701: test   rbp,rbp
    0x21c6704: je     21c688d
    0x21c670a: mov    rdi,r13
    0x21c670d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c6712: mov    r15,rax
    0x21c6715: mov    rax,QWORD PTR [rbp+0x0]
    0x21c6719: mov    rdi,rbp
    0x21c671c: call   QWORD PTR [rax+0x38]
    0x21c671f: lea    rbx,[rsp+0x120]
    0x21c6727: mov    rdi,rbx
    0x21c672a: mov    rsi,rax
    0x21c672d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x21c6732: mov    rdi,rbx
    0x21c6735: mov    rbx,QWORD PTR [rsp+0x38]
    0x21c673a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x21c673f: mov    rdi,r15
    0x21c6742: mov    r15d,DWORD PTR [rsp+0x30]
    0x21c6747: mov    esi,eax
    0x21c6749: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x21c674e: test   rax,rax
    0x21c6751: je     21c688d
    0x21c6757: mov    r14,rax
    0x21c675a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21c675f: mov    rdi,rax
    0x21c6762: call   1eddcd0 <GameCore::Game::GlobalParameters::NATIONAL_PARK_AMENITIES_OWNING_CITY() const@plt>
    0x21c6767: mov    rsi,rbx
    0x21c676a: mov    r12d,eax
    0x21c676d: mov    ebx,r15d
    0x21c6770: lea    r15,[rsp+0x90]
    0x21c6778: mov    rdi,r15
    0x21c677b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6780: mov    DWORD PTR [rsp],ebx
    0x21c6783: lea    rbx,[rsp+0x120]
    0x21c678b: mov    rdi,rbx
    0x21c678e: mov    rsi,r13
    0x21c6791: mov    QWORD PTR [rsp+0x20],r14
    0x21c6796: mov    rdx,r14
    0x21c6799: mov    ecx,r12d
    0x21c679c: mov    r8,r15
    0x21c679f: mov    r9d,DWORD PTR [rsp+0x2c]
    0x21c67a4: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c67a9: lea    rdi,[rsp+0x18]
    0x21c67ae: mov    rsi,rbx
    0x21c67b1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c67b6: lea    rdi,[rsp+0x120]
    0x21c67be: call   1e3a8d0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21c67c3: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x21c67c8: mov    r12,rax
    0x21c67cb: mov    rdi,r13
    0x21c67ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c67d3: lea    r8,[rsp+0x120]
    0x21c67db: mov    rdi,r12
    0x21c67de: mov    esi,eax
    0x21c67e0: mov    rdx,rbp
    0x21c67e3: mov    rcx,QWORD PTR [rsp+0x20]
    0x21c67e8: call   1f98b70 <GameCore::Game::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21c67ed: lea    rbx,[rsp+0x120]
    0x21c67f5: mov    rdi,rbx
    0x21c67f8: call   1f63a00 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21c67fd: mov    rbp,rax
    0x21c6800: mov    rdi,rbx
    0x21c6803: call   1e2cf80 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21c6808: mov    QWORD PTR [rsp+0x20],rax
    0x21c680d: cmp    rbp,rax
    0x21c6810: mov    rbx,QWORD PTR [rsp+0x38]
    0x21c6815: mov    r15d,DWORD PTR [rsp+0x30]
    0x21c681a: je     21c6871
    0x21c681c: lea    r14,[rsp+0x88]
    0x21c6824: lea    r12,[rsp+0x58]
    0x21c6829: mov    r13,QWORD PTR [rbp+0x0]
    0x21c682d: mov    rdi,r14
    0x21c6830: mov    rsi,rbx
    0x21c6833: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6838: mov    DWORD PTR [rsp],r15d
    0x21c683c: mov    ecx,0x1
    0x21c6841: mov    rdi,r12
    0x21c6844: mov    rsi,QWORD PTR [rsp+0x10]
    0x21c6849: mov    rdx,r13
    0x21c684c: mov    r8,r14
    0x21c684f: mov    r9d,DWORD PTR [rsp+0x2c]
    0x21c6854: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c6859: lea    rdi,[rsp+0x18]
    0x21c685e: mov    rsi,r12
    0x21c6861: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c6866: add    rbp,0x8
    0x21c686a: cmp    QWORD PTR [rsp+0x20],rbp
    0x21c686f: jne    21c6829
    0x21c6871: lea    rdi,[rsp+0x120]
    0x21c6879: call   1e804d0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c687e: mov    r13,QWORD PTR [rsp+0x10]
    0x21c6883: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c6888: mov    r14,QWORD PTR [rsp+0x40]
    0x21c688d: mov    rdi,r13
    0x21c6890: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c6895: mov    rdi,rax
    0x21c6898: call   1f007b0 <GameCore::AI::CultureAi::HasNaturalist() const@plt>
    0x21c689d: test   al,al
    0x21c689f: mov    ebp,DWORD PTR [rsp+0x2c]
    0x21c68a3: je     21c68b1
    0x21c68a5: lea    rdi,[rsp+0x18]
    0x21c68aa: xor    esi,esi
    0x21c68ac: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c68b1: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c68b6: test   rdi,rdi
    0x21c68b9: je     21c6966
    0x21c68bf: call   1ed23b0 <GameCore::Definition::Unit_XP2::GetResourceReference() const@plt>
    0x21c68c4: test   rax,rax
    0x21c68c7: mov    rdi,QWORD PTR [rsp+0x50]
    0x21c68cc: je     21c6966
    0x21c68d2: call   1ed23b0 <GameCore::Definition::Unit_XP2::GetResourceReference() const@plt>
    0x21c68d7: mov    rdi,rax
    0x21c68da: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c68df: mov    ebx,eax
    0x21c68e1: mov    rdi,r13
    0x21c68e4: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c68e9: mov    rbp,rax
    0x21c68ec: lea    r15,[rsp+0x80]
    0x21c68f4: mov    rdi,r15
    0x21c68f7: mov    rsi,rbp
    0x21c68fa: mov    edx,ebx
    0x21c68fc: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c6901: lea    r12,[rsp+0x120]
    0x21c6909: mov    rdi,r12
    0x21c690c: mov    rsi,rbp
    0x21c690f: mov    edx,ebx
    0x21c6911: call   1e9de50 <GameCore::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c6916: lea    rbx,[rsp+0x78]
    0x21c691b: mov    rdi,rbx
    0x21c691e: mov    rsi,r15
    0x21c6921: mov    r15d,DWORD PTR [rsp+0x30]
    0x21c6926: mov    rdx,r12
    0x21c6929: mov    r12d,DWORD PTR [rsp+0x1c]
    0x21c692e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6933: lea    rbp,[rsp+0x58]
    0x21c6938: xor    esi,esi
    0x21c693a: mov    rdi,rbp
    0x21c693d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6942: mov    rdi,rbx
    0x21c6945: mov    rbx,QWORD PTR [rsp+0x38]
    0x21c694a: mov    rsi,rbp
    0x21c694d: mov    ebp,DWORD PTR [rsp+0x2c]
    0x21c6951: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21c6956: test   al,al
    0x21c6958: je     21c6966
    0x21c695a: lea    rdi,[rsp+0x18]
    0x21c695f: xor    esi,esi
    0x21c6961: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c6966: lea    rdi,[rsp+0x120]
    0x21c696e: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21c6973: mov    DWORD PTR [rsp+0x1d4],ebp
    0x21c697a: mov    DWORD PTR [rsp+0x1d8],r15d
    0x21c6982: mov    QWORD PTR [rsp+0x1a0],r13
    0x21c698a: mov    DWORD PTR [rsp+0x17c],r12d
    0x21c6992: mov    rdi,rbx
    0x21c6995: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21c699a: movss  DWORD PTR [rsp+0x1dc],xmm0
    0x21c69a3: lea    rdi,[rsp+0x58]
    0x21c69a8: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21c69ad: lea    rdi,[rsp+0x48]
    0x21c69b2: lea    rsi,[rsp+0x120]
    0x21c69ba: lea    rcx,[rsp+0x58]
    0x21c69bf: mov    rdx,QWORD PTR [rsp+0x70]
    0x21c69c4: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c69c9: lea    rbx,[rsp+0x18]
    0x21c69ce: lea    rsi,[rsp+0x48]
    0x21c69d3: mov    rdi,rbx
    0x21c69d6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c69db: mov    rdi,r14
    0x21c69de: mov    rsi,rbx
    0x21c69e1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c69e6: lea    rdi,[rsp+0x58]
    0x21c69eb: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c69f0: lea    rdi,[rsp+0x120]
    0x21c69f8: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c69fd: mov    rax,r14
    0x21c6a00: jmp    21c58ed
    0x21c6a05: mov    rdi,r12
    0x21c6a08: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x21c6a0d: mov    rdi,rax
    0x21c6a10: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21c6a15: mov    ebx,eax
    0x21c6a17: mov    rdi,r13
    0x21c6a1a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c6a1f: mov    rdi,rax
    0x21c6a22: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21c6a27: mov    rbp,rax
    0x21c6a2a: mov    rdi,rbp
    0x21c6a2d: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21c6a32: mov    QWORD PTR [rsp+0x120],rax
    0x21c6a3a: mov    rdi,rbp
    0x21c6a3d: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21c6a42: mov    QWORD PTR [rsp+0x58],rax
    0x21c6a47: lea    rdi,[rsp+0x120]
    0x21c6a4f: lea    rsi,[rsp+0x58]
    0x21c6a54: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c6a59: test   al,al
    0x21c6a5b: je     21c6a9f
    0x21c6a5d: lea    rbp,[rsp+0x120]
    0x21c6a65: lea    r14,[rsp+0x58]
    0x21c6a6a: mov    rdi,rbp
    0x21c6a6d: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c6a72: mov    rdi,rax
    0x21c6a75: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c6a7a: mov    rdi,rax
    0x21c6a7d: mov    esi,ebx
    0x21c6a7f: call   1e473b0 <GameCore::AI::CityBuild::NumUnimprovedResources(GameCore::ResourceTypes) const@plt>
    0x21c6a84: test   eax,eax
    0x21c6a86: jg     21c6ab3
    0x21c6a88: mov    rdi,rbp
    0x21c6a8b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c6a90: mov    rdi,rbp
    0x21c6a93: mov    rsi,r14
    0x21c6a96: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c6a9b: test   al,al
    0x21c6a9d: jne    21c6a6a
    0x21c6a9f: xor    esi,esi
    0x21c6aa1: mov    r14,QWORD PTR [rsp+0x40]
    0x21c6aa6: mov    rdi,r14
    0x21c6aa9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6aae: jmp    21c69fd
    0x21c6ab3: mov    r13,QWORD PTR [rsp+0x10]
    0x21c6ab8: jmp    21c64b8
    0x21c6abd: jmp    21c6ae8
    0x21c6abf: jmp    21c6ac1
    0x21c6ac1: mov    rbx,rax
    0x21c6ac4: lea    rdi,[rsp+0x58]
    0x21c6ac9: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c6ace: jmp    21c6ad3
    0x21c6ad0: mov    rbx,rax
    0x21c6ad3: lea    rdi,[rsp+0x120]
    0x21c6adb: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c6ae0: mov    rdi,rbx
    0x21c6ae3: call   1f76d40 <_Unwind_Resume@plt>
    0x21c6ae8: mov    rbx,rax
    0x21c6aeb: lea    rdi,[rsp+0x120]
    0x21c6af3: call   1e804d0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c6af8: mov    rdi,rbx
    0x21c6afb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c5840);
}

// XP2 pending 0x21c6b00
GameCore::FixedPoint ValueManager::HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn) {
    /* XP2 assembly
    0x21c6b00: push   rbp
    0x21c6b01: push   r15
    0x21c6b03: push   r14
    0x21c6b05: push   r13
    0x21c6b07: push   r12
    0x21c6b09: push   rbx
    0x21c6b0a: sub    rsp,0x108
    0x21c6b11: mov    QWORD PTR [rsp+0x58],r9
    0x21c6b16: mov    r14d,r8d
    0x21c6b19: mov    QWORD PTR [rsp+0x60],rcx
    0x21c6b1e: mov    rbx,rdx
    0x21c6b21: mov    r13,rsi
    0x21c6b24: mov    ebp,DWORD PTR [rsp+0x148]
    0x21c6b2b: xor    esi,esi
    0x21c6b2d: mov    QWORD PTR [rsp+0x38],rdi
    0x21c6b32: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6b37: mov    DWORD PTR [rsp+0x4],ebp
    0x21c6b3b: lea    rbp,[rsp+0x30]
    0x21c6b40: mov    rdi,rbp
    0x21c6b43: mov    rsi,rbx
    0x21c6b46: call   1fb97c8 <GameCore::City::Growth::GetFoodSurplus() const@plt>
    0x21c6b4b: mov    rdi,rbx
    0x21c6b4e: call   1fb9310 <GameCore::City::Growth::GetHousing() const@plt>
    0x21c6b53: mov    ebx,eax
    0x21c6b55: lea    r15,[rsp+0x100]
    0x21c6b5d: mov    rdi,r15
    0x21c6b60: mov    rsi,rbp
    0x21c6b63: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21c6b68: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c6b6d: mov    QWORD PTR [rsp+0x50],rbx
    0x21c6b72: mov    edx,ebx
    0x21c6b74: sub    edx,r14d
    0x21c6b77: lea    r12,[rsp+0xf8]
    0x21c6b7f: mov    rdi,r12
    0x21c6b82: mov    rsi,rax
    0x21c6b85: call   1f28790 <GameCore::Rules::Economic::Instance::GetHousingSurplusReduction(int)@plt>
    0x21c6b8a: mov    rbx,rsp
    0x21c6b8d: mov    esi,0x1
    0x21c6b92: mov    rdi,rbx
    0x21c6b95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6b9a: lea    rbp,[rsp+0x10]
    0x21c6b9f: mov    rdi,rbp
    0x21c6ba2: mov    rsi,r12
    0x21c6ba5: mov    rdx,rbx
    0x21c6ba8: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6bad: lea    rbx,[rsp+0x20]
    0x21c6bb2: mov    rdi,rbx
    0x21c6bb5: mov    rsi,r15
    0x21c6bb8: mov    rdx,rbp
    0x21c6bbb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c6bc0: lea    rbp,[rsp+0x10]
    0x21c6bc5: mov    rdi,rbp
    0x21c6bc8: mov    rsi,rbx
    0x21c6bcb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6bd0: mov    DWORD PTR [rsp],0x0
    0x21c6bd7: mov    ebx,0xffffffff
    0x21c6bdc: lea    rdx,[rsp+0x4]
    0x21c6be1: mov    rcx,rsp
    0x21c6be4: mov    esi,0xffffffff
    0x21c6be9: mov    QWORD PTR [rsp+0x40],r13
    0x21c6bee: mov    rdi,r13
    0x21c6bf1: mov    r8,rbp
    0x21c6bf4: call   1fb8780 <GameCore::AI::CityBuild::GetNextFoodBoundary(int, int&, int&, FixedPointT<8u>&) const@plt>
    0x21c6bf9: test   al,al
    0x21c6bfb: je     21c6c4b
    0x21c6bfd: mov    ebp,0xffffffff
    0x21c6c02: lea    r12,[rsp+0x10]
    0x21c6c07: lea    r13,[rsp+0x4]
    0x21c6c0c: mov    r15,rsp
    0x21c6c0f: nop
    0x21c6c10: mov    ebx,ebp
    0x21c6c12: mov    ebp,DWORD PTR [rsp+0x4]
    0x21c6c16: cmp    ebp,DWORD PTR [rsp+0x140]
    0x21c6c1d: jge    21c6c4b
    0x21c6c1f: lea    rdi,[rsp+0x20]
    0x21c6c24: mov    rsi,r12
    0x21c6c27: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c6c2c: mov    r14d,DWORD PTR [rsp]
    0x21c6c30: mov    rdi,QWORD PTR [rsp+0x40]
    0x21c6c35: mov    esi,ebp
    0x21c6c37: mov    rdx,r13
    0x21c6c3a: mov    rcx,r15
    0x21c6c3d: mov    r8,r12
    0x21c6c40: call   1fb8780 <GameCore::AI::CityBuild::GetNextFoodBoundary(int, int&, int&, FixedPointT<8u>&) const@plt>
    0x21c6c45: mov    ebx,ebp
    0x21c6c47: test   al,al
    0x21c6c49: jne    21c6c10
    0x21c6c4b: neg    r14d
    0x21c6c4e: lea    rdx,[rsp+0x4]
    0x21c6c53: mov    rcx,rsp
    0x21c6c56: lea    r8,[rsp+0x10]
    0x21c6c5b: mov    rdi,QWORD PTR [rsp+0x40]
    0x21c6c60: mov    esi,ebx
    0x21c6c62: call   1fb8780 <GameCore::AI::CityBuild::GetNextFoodBoundary(int, int&, int&, FixedPointT<8u>&) const@plt>
    0x21c6c67: cmp    ebx,DWORD PTR [rsp+0x148]
    0x21c6c6e: mov    DWORD PTR [rsp+0x24],ebx
    0x21c6c72: jge    21c6e7d
    0x21c6c78: test   al,al
    0x21c6c7a: je     21c6e7d
    0x21c6c80: mov    rax,QWORD PTR [rsp+0x58]
    0x21c6c85: mov    rcx,QWORD PTR [rsp+0x50]
    0x21c6c8a: lea    eax,[rcx+rax*1]
    0x21c6c8d: mov    DWORD PTR [rsp+0x4c],eax
    0x21c6c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21c6ca0: add    r14d,DWORD PTR [rsp+0x4c]
    0x21c6ca5: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c6caa: lea    r15,[rsp+0xf0]
    0x21c6cb2: mov    rdi,r15
    0x21c6cb5: mov    rsi,rax
    0x21c6cb8: mov    edx,r14d
    0x21c6cbb: call   1f28790 <GameCore::Rules::Economic::Instance::GetHousingSurplusReduction(int)@plt>
    0x21c6cc0: mov    esi,0x1
    0x21c6cc5: lea    rbp,[rsp+0x8]
    0x21c6cca: mov    rdi,rbp
    0x21c6ccd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6cd2: lea    rbx,[rsp+0x18]
    0x21c6cd7: mov    rdi,rbx
    0x21c6cda: mov    rsi,r15
    0x21c6cdd: mov    rdx,rbp
    0x21c6ce0: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6ce5: lea    rbp,[rsp+0xe8]
    0x21c6ced: mov    rdi,rbp
    0x21c6cf0: lea    rsi,[rsp+0x30]
    0x21c6cf5: mov    rdx,rbx
    0x21c6cf8: mov    r13,rbx
    0x21c6cfb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c6d00: lea    r14,[rsp+0x28]
    0x21c6d05: mov    rdi,r14
    0x21c6d08: mov    rsi,rbp
    0x21c6d0b: lea    rax,[rsp+0x20]
    0x21c6d10: mov    rdx,rax
    0x21c6d13: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c6d18: lea    r15,[rsp+0xe0]
    0x21c6d20: mov    rdi,r15
    0x21c6d23: mov    rsi,r14
    0x21c6d26: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6d2b: mov    rax,QWORD PTR [rip+0x194fa7e]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21c6d32: mov    edx,DWORD PTR [rax]
    0x21c6d34: xor    ecx,ecx
    0x21c6d36: lea    r12,[rsp+0xd8]
    0x21c6d3e: mov    rdi,r12
    0x21c6d41: mov    rsi,r15
    0x21c6d44: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c6d49: mov    esi,0x2
    0x21c6d4e: lea    rbx,[rsp+0x8]
    0x21c6d53: mov    rdi,rbx
    0x21c6d56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6d5b: mov    rbp,r13
    0x21c6d5e: mov    rdi,rbp
    0x21c6d61: mov    rsi,r12
    0x21c6d64: mov    rdx,rbx
    0x21c6d67: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c6d6c: mov    rdi,r14
    0x21c6d6f: mov    rsi,rbp
    0x21c6d72: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c6d77: lea    r13,[rsp+0xd0]
    0x21c6d7f: mov    rdi,r13
    0x21c6d82: mov    rsi,r14
    0x21c6d85: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6d8a: lea    r12,[rsp+0xc8]
    0x21c6d92: mov    rdi,r12
    0x21c6d95: mov    rbp,QWORD PTR [rsp+0x60]
    0x21c6d9a: mov    rsi,rbp
    0x21c6d9d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6da2: mov    ecx,DWORD PTR [rsp+0x4]
    0x21c6da6: mov    r15d,DWORD PTR [rsp+0x148]
    0x21c6dae: cmp    ecx,r15d
    0x21c6db1: cmovg  ecx,r15d
    0x21c6db5: lea    r15,[rsp+0xc0]
    0x21c6dbd: mov    rdi,r15
    0x21c6dc0: mov    rsi,r13
    0x21c6dc3: mov    rdx,r12
    0x21c6dc6: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c6dcb: lea    r12,[rsp+0xb8]
    0x21c6dd3: mov    rdi,r12
    0x21c6dd6: mov    rsi,r14
    0x21c6dd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6dde: lea    rbx,[rsp+0xb0]
    0x21c6de6: mov    rdi,rbx
    0x21c6de9: mov    rsi,rbp
    0x21c6dec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6df1: mov    eax,DWORD PTR [rsp+0x140]
    0x21c6df8: mov    ecx,DWORD PTR [rsp+0x24]
    0x21c6dfc: cmp    ecx,eax
    0x21c6dfe: cmovl  ecx,eax
    0x21c6e01: lea    rbp,[rsp+0x8]
    0x21c6e06: mov    rdi,rbp
    0x21c6e09: mov    rsi,r12
    0x21c6e0c: mov    rdx,rbx
    0x21c6e0f: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c6e14: lea    rbx,[rsp+0x18]
    0x21c6e19: mov    rdi,rbx
    0x21c6e1c: mov    rsi,r15
    0x21c6e1f: mov    rdx,rbp
    0x21c6e22: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6e27: mov    rdi,QWORD PTR [rsp+0x38]
    0x21c6e2c: mov    rsi,rbx
    0x21c6e2f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c6e34: mov    ebx,DWORD PTR [rsp+0x4]
    0x21c6e38: lea    rdi,[rsp+0x20]
    0x21c6e3d: lea    rbp,[rsp+0x10]
    0x21c6e42: mov    rsi,rbp
    0x21c6e45: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c6e4a: xor    r14d,r14d
    0x21c6e4d: sub    r14d,DWORD PTR [rsp]
    0x21c6e51: mov    rdi,QWORD PTR [rsp+0x40]
    0x21c6e56: mov    esi,ebx
    0x21c6e58: lea    rdx,[rsp+0x4]
    0x21c6e5d: mov    rcx,rsp
    0x21c6e60: mov    r8,rbp
    0x21c6e63: call   1fb8780 <GameCore::AI::CityBuild::GetNextFoodBoundary(int, int&, int&, FixedPointT<8u>&) const@plt>
    0x21c6e68: mov    DWORD PTR [rsp+0x24],ebx
    0x21c6e6c: cmp    ebx,DWORD PTR [rsp+0x148]
    0x21c6e73: jge    21c6e7d
    0x21c6e75: test   al,al
    0x21c6e77: jne    21c6ca0
    0x21c6e7d: lea    rbp,[rsp+0x28]
    0x21c6e82: xor    esi,esi
    0x21c6e84: mov    rdi,rbp
    0x21c6e87: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6e8c: lea    rdi,[rsp+0x10]
    0x21c6e91: mov    rsi,rbp
    0x21c6e94: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c6e99: test   al,al
    0x21c6e9b: je     21c7020
    0x21c6ea1: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c6ea6: mov    rdx,QWORD PTR [rsp+0x50]
    0x21c6eab: add    edx,DWORD PTR [rsp+0x58]
    0x21c6eaf: add    edx,r14d
    0x21c6eb2: lea    r14,[rsp+0xa8]
    0x21c6eba: mov    rdi,r14
    0x21c6ebd: mov    rsi,rax
    0x21c6ec0: call   1f28790 <GameCore::Rules::Economic::Instance::GetHousingSurplusReduction(int)@plt>
    0x21c6ec5: lea    rbp,[rsp+0x8]
    0x21c6eca: mov    esi,0x1
    0x21c6ecf: mov    rdi,rbp
    0x21c6ed2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6ed7: lea    r15,[rsp+0x18]
    0x21c6edc: mov    rdi,r15
    0x21c6edf: mov    rsi,r14
    0x21c6ee2: mov    rdx,rbp
    0x21c6ee5: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c6eea: lea    rbp,[rsp+0xa0]
    0x21c6ef2: lea    rsi,[rsp+0x30]
    0x21c6ef7: mov    rdi,rbp
    0x21c6efa: mov    rdx,r15
    0x21c6efd: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c6f02: lea    r14,[rsp+0x28]
    0x21c6f07: lea    rdx,[rsp+0x20]
    0x21c6f0c: mov    rdi,r14
    0x21c6f0f: mov    rsi,rbp
    0x21c6f12: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c6f17: lea    rbp,[rsp+0x98]
    0x21c6f1f: mov    rdi,rbp
    0x21c6f22: mov    rsi,r14
    0x21c6f25: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6f2a: mov    rax,QWORD PTR [rip+0x194f87f]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21c6f31: mov    edx,DWORD PTR [rax]
    0x21c6f33: lea    r15,[rsp+0x90]
    0x21c6f3b: xor    ecx,ecx
    0x21c6f3d: mov    rdi,r15
    0x21c6f40: mov    rsi,rbp
    0x21c6f43: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c6f48: lea    r12,[rsp+0x8]
    0x21c6f4d: mov    esi,0x2
    0x21c6f52: mov    rdi,r12
    0x21c6f55: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c6f5a: lea    rbp,[rsp+0x18]
    0x21c6f5f: mov    rdi,rbp
    0x21c6f62: mov    rsi,r15
    0x21c6f65: mov    rdx,r12
    0x21c6f68: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c6f6d: mov    rdi,r14
    0x21c6f70: mov    rsi,rbp
    0x21c6f73: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c6f78: lea    r15,[rsp+0x88]
    0x21c6f80: mov    rdi,r15
    0x21c6f83: mov    rsi,r14
    0x21c6f86: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6f8b: lea    r13,[rsp+0x80]
    0x21c6f93: mov    rdi,r13
    0x21c6f96: mov    rbp,QWORD PTR [rsp+0x60]
    0x21c6f9b: mov    rsi,rbp
    0x21c6f9e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6fa3: lea    r12,[rsp+0x78]
    0x21c6fa8: mov    rdi,r12
    0x21c6fab: mov    rsi,r15
    0x21c6fae: mov    rdx,r13
    0x21c6fb1: mov    ecx,DWORD PTR [rsp+0x148]
    0x21c6fb8: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c6fbd: lea    r15,[rsp+0x70]
    0x21c6fc2: mov    rdi,r15
    0x21c6fc5: mov    rsi,r14
    0x21c6fc8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6fcd: lea    r14,[rsp+0x68]
    0x21c6fd2: mov    rdi,r14
    0x21c6fd5: mov    rsi,rbp
    0x21c6fd8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c6fdd: mov    ecx,DWORD PTR [rsp+0x140]
    0x21c6fe4: mov    eax,DWORD PTR [rsp+0x24]
    0x21c6fe8: cmp    eax,ecx
    0x21c6fea: cmovge ecx,eax
    0x21c6fed: lea    rbx,[rsp+0x8]
    0x21c6ff2: mov    rdi,rbx
    0x21c6ff5: mov    rsi,r15
    0x21c6ff8: mov    rdx,r14
    0x21c6ffb: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7000: lea    rbp,[rsp+0x18]
    0x21c7005: mov    rdi,rbp
    0x21c7008: mov    rsi,r12
    0x21c700b: mov    rdx,rbx
    0x21c700e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c7013: mov    rdi,QWORD PTR [rsp+0x38]
    0x21c7018: mov    rsi,rbp
    0x21c701b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c7020: mov    rax,QWORD PTR [rsp+0x38]
    0x21c7025: add    rsp,0x108
    0x21c702c: pop    rbx
    0x21c702d: pop    r12
    0x21c702f: pop    r13
    0x21c7031: pop    r14
    0x21c7033: pop    r15
    0x21c7035: pop    rbp
    0x21c7036: ret
    */
    ::xp2::unimplemented(0x21c6b00);
}

// XP2 pending 0x21c7040
GameCore::FixedPoint ValueManager::CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x21c7040: push   rbp
    0x21c7041: push   r15
    0x21c7043: push   r14
    0x21c7045: push   r13
    0x21c7047: push   r12
    0x21c7049: push   rbx
    0x21c704a: sub    rsp,0xd8
    0x21c7051: mov    rbx,r9
    0x21c7054: mov    QWORD PTR [rsp+0x10],r8
    0x21c7059: mov    DWORD PTR [rsp+0x4],edx
    0x21c705d: mov    QWORD PTR [rsp+0x8],rsi
    0x21c7062: mov    r15,rdi
    0x21c7065: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21c706a: mov    rbp,rax
    0x21c706d: mov    rdi,rbx
    0x21c7070: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c7075: mov    rdi,rbp
    0x21c7078: mov    esi,eax
    0x21c707a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21c707f: mov    r13,rax
    0x21c7082: mov    rdi,r13
    0x21c7085: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c708a: mov    DWORD PTR [rsp],eax
    0x21c708d: mov    rdi,rbx
    0x21c7090: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21c7095: lea    rdi,[rsp+0x38]
    0x21c709a: mov    rsi,rax
    0x21c709d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21c70a2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c70a7: mov    r12,rax
    0x21c70aa: xor    esi,esi
    0x21c70ac: mov    rdi,r15
    0x21c70af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c70b4: lea    rbp,[rsp+0x20]
    0x21c70b9: movss  xmm0,DWORD PTR [rip+0xc35293]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c70c1: mov    rdi,rbp
    0x21c70c4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c70c9: mov    rax,QWORD PTR [rip+0x1945930]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21c70d0: mov    edx,DWORD PTR [rax]
    0x21c70d2: lea    r14,[rsp+0x28]
    0x21c70d7: mov    rdi,r14
    0x21c70da: mov    rsi,rbp
    0x21c70dd: mov    rcx,r13
    0x21c70e0: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c70e5: lea    rbp,[rsp+0x18]
    0x21c70ea: mov    rdi,rbp
    0x21c70ed: mov    rsi,QWORD PTR [rsp+0x8]
    0x21c70f2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c70f7: lea    r13,[rsp+0x30]
    0x21c70fc: mov    rdi,r13
    0x21c70ff: mov    rsi,r14
    0x21c7102: mov    rdx,rbp
    0x21c7105: mov    ecx,DWORD PTR [rsp+0x4]
    0x21c7109: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c710e: mov    QWORD PTR [rsp+0x40],r15
    0x21c7113: mov    QWORD PTR [rsp+0x48],rbx
    0x21c7118: mov    eax,DWORD PTR [rsp]
    0x21c711b: mov    DWORD PTR [rsp+0x50],eax
    0x21c711f: lea    rdi,[rsp+0x54]
    0x21c7124: lea    rsi,[rsp+0x38]
    0x21c7129: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21c712e: mov    QWORD PTR [rsp+0x60],r12
    0x21c7133: lea    rdi,[rsp+0x68]
    0x21c7138: mov    rsi,r13
    0x21c713b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7140: lea    rbx,[rsp+0xa8]
    0x21c7148: lea    rsi,[rsp+0x40]
    0x21c714d: mov    rdi,rbx
    0x21c7150: call   21d3530 <GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)::$_6::$_6($_6 const&)>
    0x21c7155: lea    rbp,[rsp+0x70]
    0x21c715a: mov    rdi,rbp
    0x21c715d: mov    rsi,rbx
    0x21c7160: call   21d3580 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)::$_6, void>(GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)::$_6)>
    0x21c7165: mov    edx,0x1
    0x21c716a: mov    rdi,r12
    0x21c716d: mov    rsi,QWORD PTR [rsp+0x10]
    0x21c7172: mov    rcx,rbp
    0x21c7175: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21c717a: lea    rdi,[rsp+0x70]
    0x21c717f: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c7184: mov    rax,r15
    0x21c7187: add    rsp,0xd8
    0x21c718e: pop    rbx
    0x21c718f: pop    r12
    0x21c7191: pop    r13
    0x21c7193: pop    r14
    0x21c7195: pop    r15
    0x21c7197: pop    rbp
    0x21c7198: ret
    0x21c7199: mov    rbx,rax
    0x21c719c: lea    rdi,[rsp+0x70]
    0x21c71a1: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c71a6: mov    rdi,rbx
    0x21c71a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c7040);
}

// Linux XP2 RVA 0x21c71b0
FixedPointT<8> ValueManager::AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x21c71b0: push   rbp
    0x21c71b1: push   r15
    0x21c71b3: push   r14
    0x21c71b5: push   r13
    0x21c71b7: push   r12
    0x21c71b9: push   rbx
    0x21c71ba: sub    rsp,0x98
    0x21c71c1: mov    r14d,r9d
    0x21c71c4: mov    r15d,r8d
    0x21c71c7: mov    rbp,rcx
    0x21c71ca: mov    rbx,rdx
    0x21c71cd: mov    r13,rsi
    0x21c71d0: mov    r12,rdi
    0x21c71d3: xor    esi,esi
    0x21c71d5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c71da: mov    QWORD PTR [rsp],r12
    0x21c71de: mov    QWORD PTR [rsp+0x8],rbx
    0x21c71e3: lea    rdi,[rsp+0x10]
    0x21c71e8: mov    rsi,rbp
    0x21c71eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c71f0: mov    DWORD PTR [rsp+0x14],r15d
    0x21c71f5: mov    DWORD PTR [rsp+0x18],r14d
    0x21c71fa: movaps xmm0,XMMWORD PTR [rsp+0xd0]
    0x21c7202: movups XMMWORD PTR [rsp+0x20],xmm0
    0x21c7207: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c720c: mov    rbx,rax
    0x21c720f: mov    rax,QWORD PTR [rbx]
    0x21c7212: mov    rdi,rbx
    0x21c7215: mov    rsi,r13
    0x21c7218: call   QWORD PTR [rax+0x78]
    0x21c721b: mov    rbp,rax
    0x21c721e: lea    r14,[rsp+0x68]
    0x21c7223: mov    rsi,rsp
    0x21c7226: mov    rdi,r14
    0x21c7229: call   21d3a00 <GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)::$_9::$_9($_9 const&)>
    0x21c722e: lea    r15,[rsp+0x30]
    0x21c7233: mov    rdi,r15
    0x21c7236: mov    rsi,r14
    0x21c7239: call   21d3a40 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)::$_9, void>(GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)::$_9)>
    0x21c723e: mov    edx,0x1
    0x21c7243: mov    rdi,rbx
    0x21c7246: mov    rsi,rbp
    0x21c7249: mov    rcx,r15
    0x21c724c: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21c7251: lea    rdi,[rsp+0x30]
    0x21c7256: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c725b: mov    rax,r12
    0x21c725e: add    rsp,0x98
    0x21c7265: pop    rbx
    0x21c7266: pop    r12
    0x21c7268: pop    r13
    0x21c726a: pop    r14
    0x21c726c: pop    r15
    0x21c726e: pop    rbp
    0x21c726f: ret
    0x21c7270: mov    rbx,rax
    0x21c7273: lea    rdi,[rsp+0x30]
    0x21c7278: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c727d: mov    rdi,rbx
    0x21c7280: call   1f76d40 <_Unwind_Resume@plt>
    */
    const FixedPointT<8> invalid{Simulation::AICities::invalid_value};
    if (!player.roster) return invalid;
    const auto& world = player.roster->player.world.cities;
    auto* terrain = world.terrain_builder;
    if (!terrain && world.grants.game.map_instance) terrain = &world.grants.game.map_instance->terrain;
    if (!terrain) return invalid;
    const auto& map = terrain->world.build.yields.map;
    FixedPointT<8> total{};
    map.IterateRing(map.GetPlot(location), 1, [&](const Map::IInstance::Plot* site) {
        if (total.raw == invalid.raw) return;
        const Map::Plot::Instance neighbor{*terrain, *site};
        const auto& tile = neighbor.tile();
        if (tile.GetWonderType() != -1) {
            total = invalid; // Neighboring building valuation is still pending.
            return;
        }
        const ImprovementTypes type{tile.GetImprovementType()};
        if (type == ImprovementTypes{-1}) return;
        // The dummy change suppresses recursive ring evaluation on the baseline.
        AiMapChanges baseline;
        baseline.emplace_back();
        const auto after = Value(type, discountRate, startTurn, endTurn, &neighbor, city, changes);
        const auto before = Value(type, discountRate, startTurn, endTurn, &neighbor, city, baseline);
        if (after.raw == invalid.raw || before.raw == invalid.raw) total = invalid;
        else total.raw = add(total.raw, add(after.raw, multiply(before.raw, -1)));
    });
    return total;
}

// XP2 pending 0x21c7290
GameCore::FixedPoint ValueManager::NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot) {
    /* XP2 assembly
    0x21c7290: push   rbp
    0x21c7291: push   r15
    0x21c7293: push   r14
    0x21c7295: push   r13
    0x21c7297: push   r12
    0x21c7299: push   rbx
    0x21c729a: sub    rsp,0x88
    0x21c72a1: mov    r12,r9
    0x21c72a4: mov    r13d,r8d
    0x21c72a7: mov    r14d,ecx
    0x21c72aa: mov    rbp,rdx
    0x21c72ad: mov    r15d,esi
    0x21c72b0: mov    rbx,rdi
    0x21c72b3: lea    rdi,[rsp+0x8]
    0x21c72b8: xor    esi,esi
    0x21c72ba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c72bf: cmp    r14d,r13d
    0x21c72c2: jle    21c72d8
    0x21c72c4: mov    rsi,QWORD PTR [rip+0x19450bd]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c72cb: mov    rdi,rbx
    0x21c72ce: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c72d3: jmp    21c7782
    0x21c72d8: mov    QWORD PTR [rsp+0x70],r12
    0x21c72dd: mov    QWORD PTR [rsp+0x20],rbp
    0x21c72e2: mov    QWORD PTR [rsp+0x30],rbx
    0x21c72e7: mov    rbx,QWORD PTR [rsp+0xc8]
    0x21c72ef: mov    r12,QWORD PTR [rsp+0xc0]
    0x21c72f7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21c72fc: mov    rdi,rax
    0x21c72ff: mov    esi,r15d
    0x21c7302: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x21c7307: mov    rbp,rax
    0x21c730a: mov    rdi,rbx
    0x21c730d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21c7312: test   al,al
    0x21c7314: mov    DWORD PTR [rsp+0x4c],r15d
    0x21c7319: je     21c7404
    0x21c731f: mov    QWORD PTR [rsp+0x68],rbp
    0x21c7324: mov    rdi,r12
    0x21c7327: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c732c: mov    edi,eax
    0x21c732e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21c7333: mov    r15,rax
    0x21c7336: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c733b: mov    rcx,QWORD PTR [rax]
    0x21c733e: mov    rdi,rax
    0x21c7341: mov    rsi,rbx
    0x21c7344: call   QWORD PTR [rcx+0x78]
    0x21c7347: mov    rbx,rax
    0x21c734a: test   rbx,rbx
    0x21c734d: mov    rbp,r12
    0x21c7350: je     21c7448
    0x21c7356: mov    DWORD PTR [rsp+0xc],r14d
    0x21c735b: mov    QWORD PTR [rsp+0x18],r13
    0x21c7360: mov    rdi,rbx
    0x21c7363: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21c7368: mov    r13d,eax
    0x21c736b: cmp    r13d,0xffffffff
    0x21c736f: mov    r12,QWORD PTR [rsp+0xc8]
    0x21c7377: je     21c757f
    0x21c737d: mov    r14,r15
    0x21c7380: mov    rdi,rbp
    0x21c7383: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c7388: mov    rbp,rax
    0x21c738b: mov    QWORD PTR [rsp+0x28],rbx
    0x21c7390: mov    rdi,rbx
    0x21c7393: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21c7398: mov    rdi,rbp
    0x21c739b: mov    esi,eax
    0x21c739d: call   1f92230 <GameCore::City::BuildQueue::GetValidFeatureForWonder(GameCore::FeatureTypes) const@plt>
    0x21c73a2: mov    r12d,eax
    0x21c73a5: xor    r12b,0x1
    0x21c73a9: mov    rdi,QWORD PTR [rsp+0x68]
    0x21c73ae: call   1f77e10 <GameCore::Definition::Building::GetValidFeatures() const@plt>
    0x21c73b3: mov    rbx,rax
    0x21c73b6: mov    rdi,rbx
    0x21c73b9: call   1e3e0f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::begin() const@plt>
    0x21c73be: mov    rbp,rax
    0x21c73c1: mov    rdi,rbx
    0x21c73c4: call   1f817b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::end() const@plt>
    0x21c73c9: mov    r15,rax
    0x21c73cc: cmp    rbp,r15
    0x21c73cf: je     21c74b5
    0x21c73d5: mov    rbx,QWORD PTR [rsp+0x28]
    0x21c73da: nop    WORD PTR [rax+rax*1+0x0]
    0x21c73e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c73e4: test   rdi,rdi
    0x21c73e7: je     21c73f6
    0x21c73e9: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x21c73ee: cmp    eax,r13d
    0x21c73f1: jne    21c73f6
    0x21c73f3: xor    r12d,r12d
    0x21c73f6: add    rbp,0x8
    0x21c73fa: cmp    r15,rbp
    0x21c73fd: jne    21c73e0
    0x21c73ff: jmp    21c74ba
    0x21c7404: mov    rdi,r12
    0x21c7407: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c740c: mov    rdi,rax
    0x21c740f: mov    esi,r15d
    0x21c7412: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x21c7417: test   al,al
    0x21c7419: je     21c743d
    0x21c741b: mov    rdi,r12
    0x21c741e: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21c7423: mov    rdi,rax
    0x21c7426: mov    esi,r15d
    0x21c7429: call   1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x21c742e: test   al,al
    0x21c7430: mov    r12,rbx
    0x21c7433: je     21c7458
    0x21c7435: mov    r15b,0x1
    0x21c7438: jmp    21c76e8
    0x21c743d: xor    r15d,r15d
    0x21c7440: mov    r12,rbx
    0x21c7443: jmp    21c76e8
    0x21c7448: xor    r15d,r15d
    0x21c744b: mov    r12,QWORD PTR [rsp+0xc8]
    0x21c7453: jmp    21c76e8
    0x21c7458: mov    rdi,QWORD PTR [rsp+0xc0]
    0x21c7460: call   1f2f720 <GameCore::City::Instance::GetCombat() const@plt>
    0x21c7465: mov    rdi,rax
    0x21c7468: call   1e86240 <GameCore::City::Combat::GetHighestOuterDefenseDamage() const@plt>
    0x21c746d: test   eax,eax
    0x21c746f: jle    21c74ad
    0x21c7471: mov    rbx,rbp
    0x21c7474: lea    rbp,[rsp+0x50]
    0x21c7479: mov    rdi,rbp
    0x21c747c: mov    rsi,rbx
    0x21c747f: call   1ed84a0 <GameCore::Definition::Building::GetOuterDefenseHitPoints() const@plt>
    0x21c7484: mov    rdi,rbp
    0x21c7487: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21c748c: test   al,al
    0x21c748e: je     21c74ad
    0x21c7490: lea    rbp,[rsp+0x10]
    0x21c7495: mov    rdi,rbp
    0x21c7498: mov    rsi,rbx
    0x21c749b: call   1ed84a0 <GameCore::Definition::Building::GetOuterDefenseHitPoints() const@plt>
    0x21c74a0: mov    rdi,rbp
    0x21c74a3: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x21c74a8: cmp    DWORD PTR [rax],0x0
    0x21c74ab: jg     21c7435
    0x21c74ad: xor    r15d,r15d
    0x21c74b0: jmp    21c76e8
    0x21c74b5: mov    rbx,QWORD PTR [rsp+0x28]
    0x21c74ba: test   r12b,0x1
    0x21c74be: mov    r12,QWORD PTR [rsp+0xc8]
    0x21c74c6: mov    r15,r14
    0x21c74c9: je     21c757f
    0x21c74cf: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21c74d4: mov    rdi,rax
    0x21c74d7: mov    esi,r13d
    0x21c74da: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21c74df: mov    rdi,rax
    0x21c74e2: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x21c74e7: test   al,al
    0x21c74e9: jne    21c752e
    0x21c74eb: call   1fb05a0 <GameCore::Definitions::GetFeature_XP2Definitions()@plt>
    0x21c74f0: mov    rbx,rax
    0x21c74f3: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21c74f8: mov    rdi,rax
    0x21c74fb: mov    esi,r13d
    0x21c74fe: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21c7503: mov    rdi,rax
    0x21c7506: call   1f8c8e0 <GameCore::Definition::Feature::GetFeatureTypeHash() const@plt>
    0x21c750b: mov    rdi,rbx
    0x21c750e: mov    esi,eax
    0x21c7510: call   1f18270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::Find(unsigned int) const@plt>
    0x21c7515: test   rax,rax
    0x21c7518: je     21c7797
    0x21c751e: mov    rdi,rax
    0x21c7521: call   1e15dd0 <GameCore::Definition::Feature_XP2::IsValidWonderPlacement() const@plt>
    0x21c7526: test   al,al
    0x21c7528: je     21c7797
    0x21c752e: lea    rbx,[rsp+0x80]
    0x21c7536: mov    rdi,rbx
    0x21c7539: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c753e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7543: sub    rsp,0x8
    0x21c7547: lea    rbp,[rsp+0x58]
    0x21c754c: mov    rdi,rbp
    0x21c754f: mov    esi,r13d
    0x21c7552: mov    rdx,rbx
    0x21c7555: mov    rbx,QWORD PTR [rsp+0x30]
    0x21c755a: mov    rcx,rbx
    0x21c755d: mov    r8d,DWORD PTR [rsp+0x14]
    0x21c7562: mov    r9,QWORD PTR [rsp+0x20]
    0x21c7567: push   r15
    0x21c7569: call   1e40620 <GameCore::AI::ValueManager::HarvestFeatureValue(GameCore::FeatureTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*, int, int, GameCore::Player::Instance const&)@plt>
    0x21c756e: add    rsp,0x10
    0x21c7572: lea    rdi,[rsp+0x8]
    0x21c7577: mov    rsi,rbp
    0x21c757a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c757f: mov    rdi,rbx
    0x21c7582: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x21c7587: mov    r13d,eax
    0x21c758a: cmp    r13d,0xffffffff
    0x21c758e: je     21c760d
    0x21c7590: mov    rdi,r15
    0x21c7593: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c7598: mov    rdi,rax
    0x21c759b: mov    esi,r13d
    0x21c759e: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x21c75a3: test   al,al
    0x21c75a5: je     21c760d
    0x21c75a7: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21c75ac: mov    rdi,rax
    0x21c75af: mov    esi,r13d
    0x21c75b2: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21c75b7: mov    rdi,rax
    0x21c75ba: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x21c75bf: mov    rdi,rax
    0x21c75c2: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x21c75c7: test   eax,eax
    0x21c75c9: je     21c7799
    0x21c75cf: lea    rbp,[rsp+0x78]
    0x21c75d4: mov    rdi,rbp
    0x21c75d7: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c75dc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c75e1: lea    r14,[rsp+0x50]
    0x21c75e6: mov    rdi,r14
    0x21c75e9: mov    esi,r13d
    0x21c75ec: mov    rdx,rbp
    0x21c75ef: mov    ecx,DWORD PTR [rsp+0xc]
    0x21c75f3: mov    r8,QWORD PTR [rsp+0x18]
    0x21c75f8: mov    r9,r15
    0x21c75fb: call   1eedec0 <GameCore::AI::ValueManager::HarvestResourceValue(GameCore::ResourceTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x21c7600: lea    rdi,[rsp+0x8]
    0x21c7605: mov    rsi,r14
    0x21c7608: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c760d: mov    rdi,rbx
    0x21c7610: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21c7615: mov    ebp,eax
    0x21c7617: cmp    ebp,0xffffffff
    0x21c761a: je     21c76db
    0x21c7620: mov    rdi,rbx
    0x21c7623: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21c7628: test   al,al
    0x21c762a: jne    21c76db
    0x21c7630: mov    r14,r15
    0x21c7633: lea    r15,[rsp+0x50]
    0x21c7638: mov    rdi,r15
    0x21c763b: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21c7640: lea    rdi,[rsp+0x48]
    0x21c7645: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c764a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c764f: lea    rdi,[rsp+0x10]
    0x21c7654: lea    rdx,[rsp+0x48]
    0x21c7659: mov    esi,ebp
    0x21c765b: mov    ecx,DWORD PTR [rsp+0xc]
    0x21c765f: mov    r8,QWORD PTR [rsp+0x18]
    0x21c7664: mov    r9,rbx
    0x21c7667: push   r15
    0x21c7669: push   QWORD PTR [rsp+0xc8]
    0x21c7670: call   1e497b0 <GameCore::AI::ValueManager::Value(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c7675: add    rsp,0x10
    0x21c7679: lea    rdi,[rsp+0x8]
    0x21c767e: lea    rsi,[rsp+0x10]
    0x21c7683: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c7688: lea    rdi,[rsp+0x40]
    0x21c768d: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c7692: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7697: sub    rsp,0x8
    0x21c769b: lea    rdi,[rsp+0x18]
    0x21c76a0: lea    r8,[rsp+0x48]
    0x21c76a5: mov    ecx,0xffffffff
    0x21c76aa: mov    rsi,r14
    0x21c76ad: mov    edx,r13d
    0x21c76b0: mov    r9d,DWORD PTR [rsp+0x14]
    0x21c76b5: push   QWORD PTR [rsp+0x20]
    0x21c76b9: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21c76be: add    rsp,0x10
    0x21c76c2: lea    rdi,[rsp+0x8]
    0x21c76c7: lea    rsi,[rsp+0x10]
    0x21c76cc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c76d1: lea    rdi,[rsp+0x50]
    0x21c76d6: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c76db: xor    r15d,r15d
    0x21c76de: mov    r13,QWORD PTR [rsp+0x18]
    0x21c76e3: mov    r14d,DWORD PTR [rsp+0xc]
    0x21c76e8: lea    rbp,[rsp+0x50]
    0x21c76ed: mov    rdi,rbp
    0x21c76f0: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21c76f5: lea    rdi,[rsp+0x38]
    0x21c76fa: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c76ff: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7704: sub    rsp,0x8
    0x21c7708: lea    rdi,[rsp+0x18]
    0x21c770d: lea    rdx,[rsp+0x40]
    0x21c7712: mov    esi,DWORD PTR [rsp+0x54]
    0x21c7716: mov    ecx,r14d
    0x21c7719: mov    r8d,r13d
    0x21c771c: mov    r9,QWORD PTR [rsp+0x78]
    0x21c7721: push   rbp
    0x21c7722: push   r12
    0x21c7724: push   QWORD PTR [rsp+0xd8]
    0x21c772b: call   1e5cbd0 <GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c7730: add    rsp,0x20
    0x21c7734: lea    rdi,[rsp+0x8]
    0x21c7739: lea    rsi,[rsp+0x10]
    0x21c773e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c7743: test   r15b,r15b
    0x21c7746: mov    rbx,QWORD PTR [rsp+0x30]
    0x21c774b: je     21c776b
    0x21c774d: lea    rdi,[rsp+0x10]
    0x21c7752: mov    esi,0x2
    0x21c7757: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c775c: lea    rdi,[rsp+0x8]
    0x21c7761: lea    rsi,[rsp+0x10]
    0x21c7766: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c776b: lea    rsi,[rsp+0x8]
    0x21c7770: mov    rdi,rbx
    0x21c7773: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7778: lea    rdi,[rsp+0x50]
    0x21c777d: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c7782: mov    rax,rbx
    0x21c7785: add    rsp,0x88
    0x21c778c: pop    rbx
    0x21c778d: pop    r12
    0x21c778f: pop    r13
    0x21c7791: pop    r14
    0x21c7793: pop    r15
    0x21c7795: pop    rbp
    0x21c7796: ret
    0x21c7797: jmp    21c7799
    0x21c7799: xor    esi,esi
    0x21c779b: mov    rbx,QWORD PTR [rsp+0x30]
    0x21c77a0: mov    rdi,rbx
    0x21c77a3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c77a8: jmp    21c7782
    0x21c77aa: jmp    21c77ac
    0x21c77ac: mov    rbx,rax
    0x21c77af: jmp    21c77b8
    0x21c77b1: jmp    21c77b5
    0x21c77b3: jmp    21c77b5
    0x21c77b5: mov    rbx,rax
    0x21c77b8: lea    rdi,[rsp+0x50]
    0x21c77bd: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21c77c2: mov    rdi,rbx
    0x21c77c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c7290);
}

// XP2 pending 0x21c77d0
GameCore::FixedPoint ValueManager::HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x21c77d0: push   rbp
    0x21c77d1: push   r15
    0x21c77d3: push   r14
    0x21c77d5: push   r13
    0x21c77d7: push   r12
    0x21c77d9: push   rbx
    0x21c77da: sub    rsp,0xe8
    0x21c77e1: mov    r14d,r9d
    0x21c77e4: mov    DWORD PTR [rsp+0x1c],r8d
    0x21c77e9: mov    r12,rcx
    0x21c77ec: mov    QWORD PTR [rsp+0x38],rdx
    0x21c77f1: mov    r15d,esi
    0x21c77f4: mov    rbp,rdi
    0x21c77f7: call   1e203b0 <GameCore::AI::ValueManager::GetBuilderType()@plt>
    0x21c77fc: cmp    eax,0xffffffff
    0x21c77ff: je     21c7c11
    0x21c7805: mov    rdi,QWORD PTR [rsp+0x120]
    0x21c780d: mov    ebx,eax
    0x21c780f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c7814: mov    rdi,rax
    0x21c7817: mov    DWORD PTR [rsp+0x34],ebx
    0x21c781b: mov    esi,ebx
    0x21c781d: call   1e55940 <GameCore::Player::Units::GetExtraBuildCharges(GameCore::UnitTypes) const@plt>
    0x21c7822: mov    ebx,eax
    0x21c7824: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21c7829: mov    rdi,rax
    0x21c782c: mov    esi,r15d
    0x21c782f: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21c7834: mov    r15,rax
    0x21c7837: mov    rdi,r15
    0x21c783a: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x21c783f: test   al,al
    0x21c7841: je     21c7c11
    0x21c7847: mov    QWORD PTR [rsp+0x20],r12
    0x21c784c: mov    DWORD PTR [rsp+0x18],ebx
    0x21c7850: mov    DWORD PTR [rsp+0x30],r14d
    0x21c7855: mov    QWORD PTR [rsp+0x40],rbp
    0x21c785a: lea    rdi,[rsp+0x10]
    0x21c785f: xor    esi,esi
    0x21c7861: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7866: mov    rdi,r15
    0x21c7869: call   1e9cb80 <GameCore::Definition::Feature::GetYieldChanges() const@plt>
    0x21c786e: mov    rbx,rax
    0x21c7871: mov    rdi,rbx
    0x21c7874: call   1eed770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::begin() const@plt>
    0x21c7879: mov    rbp,rax
    0x21c787c: mov    rdi,rbx
    0x21c787f: call   1e306d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::end() const@plt>
    0x21c7884: mov    rbx,rax
    0x21c7887: cmp    rbp,rbx
    0x21c788a: je     21c78ec
    0x21c788c: lea    r12,[rsp+0xa8]
    0x21c7894: lea    r13,[rsp+0x8]
    0x21c7899: lea    r14,[rsp+0x10]
    0x21c789e: xchg   ax,ax
    0x21c78a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c78a4: test   rdi,rdi
    0x21c78a7: je     21c78e3
    0x21c78a9: call   1fabdf0 <GameCore::Definition::Feature_YieldChange::GetYieldChange() const@plt>
    0x21c78ae: mov    rdi,r12
    0x21c78b1: mov    esi,eax
    0x21c78b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c78b8: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c78bc: call   1e5d2c0 <GameCore::Definition::Feature_YieldChange::GetYieldReference() const@plt>
    0x21c78c1: mov    rdi,rax
    0x21c78c4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c78c9: xor    ecx,ecx
    0x21c78cb: mov    rdi,r13
    0x21c78ce: mov    rsi,r12
    0x21c78d1: mov    edx,eax
    0x21c78d3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c78d8: mov    rdi,r14
    0x21c78db: mov    rsi,r13
    0x21c78de: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c78e3: add    rbp,0x8
    0x21c78e7: cmp    rbx,rbp
    0x21c78ea: jne    21c78a0
    0x21c78ec: mov    rdi,r15
    0x21c78ef: call   1e24200 <GameCore::Definition::Feature::GetAppeal() const@plt>
    0x21c78f4: test   eax,eax
    0x21c78f6: je     21c798f
    0x21c78fc: mov    BYTE PTR [rsp],0x0
    0x21c7900: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c7905: mov    rbx,rax
    0x21c7908: lea    rbp,[rsp+0xb0]
    0x21c7910: mov    rsi,rsp
    0x21c7913: mov    rdi,rbp
    0x21c7916: call   21d3730 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::ValueManager::HarvestFeatureValue(GameCore::FeatureTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*, int, int, GameCore::Player::Instance const&)::$_7, void>(GameCore::AI::ValueManager::HarvestFeatureValue(GameCore::FeatureTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*, int, int, GameCore::Player::Instance const&)::$_7)>
    0x21c791b: mov    edx,0x1
    0x21c7920: mov    rdi,rbx
    0x21c7923: mov    rsi,QWORD PTR [rsp+0x20]
    0x21c7928: mov    rcx,rbp
    0x21c792b: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21c7930: lea    rdi,[rsp+0xb0]
    0x21c7938: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c793d: cmp    BYTE PTR [rsp],0x0
    0x21c7941: je     21c798f
    0x21c7943: mov    rdi,r15
    0x21c7946: call   1e24200 <GameCore::Definition::Feature::GetAppeal() const@plt>
    0x21c794b: cvtsi2ss xmm0,eax
    0x21c794f: mulss  xmm0,DWORD PTR [rip+0xc349fd]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c7957: lea    rbx,[rsp+0xa0]
    0x21c795f: mov    rdi,rbx
    0x21c7962: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c7967: mov    rax,QWORD PTR [rip+0x194ee42]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21c796e: mov    edx,DWORD PTR [rax]
    0x21c7970: lea    rbp,[rsp+0x8]
    0x21c7975: xor    ecx,ecx
    0x21c7977: mov    rdi,rbp
    0x21c797a: mov    rsi,rbx
    0x21c797d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7982: lea    rdi,[rsp+0x10]
    0x21c7987: mov    rsi,rbp
    0x21c798a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c798f: add    DWORD PTR [rsp+0x18],0x3
    0x21c7994: lea    rdi,[rsp+0x8]
    0x21c7999: xor    esi,esi
    0x21c799b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c79a0: mov    rdi,r15
    0x21c79a3: call   1e97080 <GameCore::Definition::Feature::GetFeatureRemoveCollection() const@plt>
    0x21c79a8: mov    rbp,rax
    0x21c79ab: mov    rdi,rbp
    0x21c79ae: call   1e1ccd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::begin() const@plt>
    0x21c79b3: mov    rbx,rax
    0x21c79b6: mov    rdi,rbp
    0x21c79b9: call   1ec1410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::end() const@plt>
    0x21c79be: mov    QWORD PTR [rsp+0x20],rax
    0x21c79c3: cmp    rbx,rax
    0x21c79c6: je     21c7ae4
    0x21c79cc: nop    DWORD PTR [rax+0x0]
    0x21c79d0: mov    rdi,QWORD PTR [rbx]
    0x21c79d3: call   1f787b0 <GameCore::Definition::Feature_Remove::GetYieldReference() const@plt>
    0x21c79d8: test   rax,rax
    0x21c79db: je     21c7ad5
    0x21c79e1: mov    rdi,QWORD PTR [rbx]
    0x21c79e4: call   1f787b0 <GameCore::Definition::Feature_Remove::GetYieldReference() const@plt>
    0x21c79e9: mov    r15,rax
    0x21c79ec: mov    rdi,QWORD PTR [rbx]
    0x21c79ef: call   1e43a40 <GameCore::Definition::Feature_Remove::GetYield() const@plt>
    0x21c79f4: mov    r13d,eax
    0x21c79f7: mov    rbp,QWORD PTR [rsp+0x120]
    0x21c79ff: mov    rdi,rbp
    0x21c7a02: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21c7a07: mov    rdi,rax
    0x21c7a0a: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x21c7a0f: mov    r14d,eax
    0x21c7a12: mov    rdi,rbp
    0x21c7a15: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21c7a1a: mov    rdi,rax
    0x21c7a1d: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x21c7a22: cmp    r14d,eax
    0x21c7a25: cmovl  r14d,eax
    0x21c7a29: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c7a2e: mov    r12,rax
    0x21c7a31: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21c7a36: mov    rdi,rax
    0x21c7a39: call   1f057e0 <GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const@plt>
    0x21c7a3e: mov    esi,0x1
    0x21c7a43: mov    rdi,r12
    0x21c7a46: mov    edx,r13d
    0x21c7a49: mov    ecx,eax
    0x21c7a4b: mov    r8d,r14d
    0x21c7a4e: mov    r9,rbp
    0x21c7a51: call   1f9ddb0 <GameCore::Rules::Economic::Instance::ComputeCostEscalation(GameCore::CostProgressionModels, int, int, int, GameCore::Player::Instance const*)@plt>
    0x21c7a56: mov    ebp,eax
    0x21c7a58: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c7a5d: mov    rdi,rax
    0x21c7a60: mov    esi,ebp
    0x21c7a62: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x21c7a67: mov    ebp,eax
    0x21c7a69: mov    rdi,r15
    0x21c7a6c: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c7a71: mov    r14d,eax
    0x21c7a74: lea    r15,[rsp+0x90]
    0x21c7a7c: mov    rdi,r15
    0x21c7a7f: mov    esi,ebp
    0x21c7a81: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7a86: xor    ecx,ecx
    0x21c7a88: lea    r12,[rsp+0x98]
    0x21c7a90: mov    rdi,r12
    0x21c7a93: mov    rsi,r15
    0x21c7a96: mov    edx,r14d
    0x21c7a99: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7a9e: lea    rbp,[rsp+0x88]
    0x21c7aa6: mov    rdi,rbp
    0x21c7aa9: mov    rsi,QWORD PTR [rsp+0x38]
    0x21c7aae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7ab3: mov    r14,rsp
    0x21c7ab6: mov    rdi,r14
    0x21c7ab9: mov    rsi,r12
    0x21c7abc: mov    rdx,rbp
    0x21c7abf: mov    ecx,DWORD PTR [rsp+0x1c]
    0x21c7ac3: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7ac8: lea    rdi,[rsp+0x8]
    0x21c7acd: mov    rsi,r14
    0x21c7ad0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c7ad5: add    rbx,0x8
    0x21c7ad9: cmp    QWORD PTR [rsp+0x20],rbx
    0x21c7ade: jne    21c79d0
    0x21c7ae4: mov    rdi,QWORD PTR [rsp+0x120]
    0x21c7aec: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c7af1: mov    rdi,rax
    0x21c7af4: mov    esi,DWORD PTR [rsp+0x34]
    0x21c7af8: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x21c7afd: cdq
    0x21c7afe: idiv   DWORD PTR [rsp+0x18]
    0x21c7b02: lea    rbx,[rsp+0x78]
    0x21c7b07: mov    rdi,rbx
    0x21c7b0a: mov    esi,eax
    0x21c7b0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7b11: mov    rax,QWORD PTR [rip+0x1944d40]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21c7b18: mov    edx,DWORD PTR [rax]
    0x21c7b1a: lea    r14,[rsp+0x80]
    0x21c7b22: xor    ecx,ecx
    0x21c7b24: mov    rdi,r14
    0x21c7b27: mov    rsi,rbx
    0x21c7b2a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7b2f: lea    rbx,[rsp+0x70]
    0x21c7b34: mov    rdi,rbx
    0x21c7b37: mov    r12,QWORD PTR [rsp+0x38]
    0x21c7b3c: mov    rsi,r12
    0x21c7b3f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7b44: mov    rbp,rsp
    0x21c7b47: mov    rdi,rbp
    0x21c7b4a: mov    rsi,r14
    0x21c7b4d: mov    rdx,rbx
    0x21c7b50: mov    r14d,DWORD PTR [rsp+0x1c]
    0x21c7b55: mov    ecx,r14d
    0x21c7b58: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7b5d: lea    rdi,[rsp+0x8]
    0x21c7b62: mov    rsi,rbp
    0x21c7b65: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c7b6a: lea    rbp,[rsp+0x68]
    0x21c7b6f: lea    r15,[rsp+0x10]
    0x21c7b74: mov    rdi,rbp
    0x21c7b77: mov    rsi,r15
    0x21c7b7a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7b7f: lea    rbx,[rsp+0x60]
    0x21c7b84: mov    rdi,rbx
    0x21c7b87: mov    rsi,r12
    0x21c7b8a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7b8f: lea    rdi,[rsp+0x28]
    0x21c7b94: mov    rsi,rbp
    0x21c7b97: mov    rdx,rbx
    0x21c7b9a: mov    ecx,DWORD PTR [rsp+0x30]
    0x21c7b9e: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7ba3: lea    r13,[rsp+0x50]
    0x21c7ba8: mov    rdi,r13
    0x21c7bab: mov    rsi,r15
    0x21c7bae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7bb3: lea    rbp,[rsp+0x48]
    0x21c7bb8: mov    rdi,rbp
    0x21c7bbb: mov    rsi,r12
    0x21c7bbe: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7bc3: lea    r15,[rsp+0x58]
    0x21c7bc8: mov    rdi,r15
    0x21c7bcb: mov    rsi,r13
    0x21c7bce: mov    rdx,rbp
    0x21c7bd1: mov    ecx,r14d
    0x21c7bd4: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7bd9: mov    rbx,rsp
    0x21c7bdc: mov    rdi,rbx
    0x21c7bdf: lea    rsi,[rsp+0x28]
    0x21c7be4: mov    rdx,r15
    0x21c7be7: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c7bec: lea    rbp,[rsp+0x8]
    0x21c7bf1: mov    rdi,rbp
    0x21c7bf4: mov    rsi,rbx
    0x21c7bf7: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c7bfc: mov    rbx,QWORD PTR [rsp+0x40]
    0x21c7c01: mov    rdi,rbx
    0x21c7c04: mov    rsi,rbp
    0x21c7c07: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7c0c: mov    rax,rbx
    0x21c7c0f: jmp    21c7c1e
    0x21c7c11: xor    esi,esi
    0x21c7c13: mov    rdi,rbp
    0x21c7c16: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7c1b: mov    rax,rbp
    0x21c7c1e: add    rsp,0xe8
    0x21c7c25: pop    rbx
    0x21c7c26: pop    r12
    0x21c7c28: pop    r13
    0x21c7c2a: pop    r14
    0x21c7c2c: pop    r15
    0x21c7c2e: pop    rbp
    0x21c7c2f: ret
    0x21c7c30: mov    rbx,rax
    0x21c7c33: lea    rdi,[rsp+0xb0]
    0x21c7c3b: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21c7c40: mov    rdi,rbx
    0x21c7c43: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c77d0);
}

// XP2 pending 0x21c7c50
GameCore::FixedPoint ValueManager::HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x21c7c50: push   rbp
    0x21c7c51: push   r15
    0x21c7c53: push   r14
    0x21c7c55: push   r13
    0x21c7c57: push   r12
    0x21c7c59: push   rbx
    0x21c7c5a: sub    rsp,0xa8
    0x21c7c61: mov    r15,r9
    0x21c7c64: mov    r14d,r8d
    0x21c7c67: mov    DWORD PTR [rsp+0xc],ecx
    0x21c7c6b: mov    QWORD PTR [rsp+0x10],rdx
    0x21c7c70: mov    ebx,esi
    0x21c7c72: mov    r12,rdi
    0x21c7c75: call   1e203b0 <GameCore::AI::ValueManager::GetBuilderType()@plt>
    0x21c7c7a: mov    ebp,eax
    0x21c7c7c: cmp    ebp,0xffffffff
    0x21c7c7f: je     21c7f6a
    0x21c7c85: mov    rdi,r15
    0x21c7c88: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c7c8d: mov    rdi,rax
    0x21c7c90: mov    esi,ebp
    0x21c7c92: call   1e55940 <GameCore::Player::Units::GetExtraBuildCharges(GameCore::UnitTypes) const@plt>
    0x21c7c97: mov    r13d,eax
    0x21c7c9a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21c7c9f: mov    rdi,rax
    0x21c7ca2: mov    esi,ebx
    0x21c7ca4: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21c7ca9: mov    rbx,rax
    0x21c7cac: mov    rdi,rbx
    0x21c7caf: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x21c7cb4: mov    rdi,rax
    0x21c7cb7: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x21c7cbc: test   eax,eax
    0x21c7cbe: je     21c7f6a
    0x21c7cc4: mov    DWORD PTR [rsp+0x20],ebp
    0x21c7cc8: mov    QWORD PTR [rsp+0x28],r15
    0x21c7ccd: mov    DWORD PTR [rsp+0x24],r14d
    0x21c7cd2: mov    QWORD PTR [rsp+0x38],r12
    0x21c7cd7: add    r13d,0x3
    0x21c7cdb: mov    DWORD PTR [rsp+0x1c],r13d
    0x21c7ce0: lea    rdi,[rsp+0x8]
    0x21c7ce5: xor    esi,esi
    0x21c7ce7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7cec: mov    QWORD PTR [rsp+0x30],rbx
    0x21c7cf1: mov    rdi,rbx
    0x21c7cf4: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x21c7cf9: mov    rbx,rax
    0x21c7cfc: mov    rdi,rbx
    0x21c7cff: call   1e01b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::begin() const@plt>
    0x21c7d04: mov    r12,rax
    0x21c7d07: mov    rdi,rbx
    0x21c7d0a: call   1e5c5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::end() const@plt>
    0x21c7d0f: mov    r14,rax
    0x21c7d12: cmp    r12,r14
    0x21c7d15: je     21c7dad
    0x21c7d1b: lea    r13,[rsp+0x98]
    0x21c7d23: lea    r15,[rsp+0xa0]
    0x21c7d2b: lea    rbp,[rsp+0x90]
    0x21c7d33: mov    rbx,rsp
    0x21c7d36: cs nop WORD PTR [rax+rax*1+0x0]
    0x21c7d40: mov    rdi,QWORD PTR [r12]
    0x21c7d44: test   rdi,rdi
    0x21c7d47: je     21c7da4
    0x21c7d49: call   1e22e50 <GameCore::Definition::Resource_Harvest::GetAmount() const@plt>
    0x21c7d4e: mov    rdi,r13
    0x21c7d51: mov    esi,eax
    0x21c7d53: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7d58: mov    rdi,QWORD PTR [r12]
    0x21c7d5c: call   1ee2160 <GameCore::Definition::Resource_Harvest::GetYieldReference() const@plt>
    0x21c7d61: mov    rdi,rax
    0x21c7d64: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c7d69: xor    ecx,ecx
    0x21c7d6b: mov    rdi,r15
    0x21c7d6e: mov    rsi,r13
    0x21c7d71: mov    edx,eax
    0x21c7d73: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7d78: mov    rdi,rbp
    0x21c7d7b: mov    rsi,QWORD PTR [rsp+0x10]
    0x21c7d80: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7d85: mov    rdi,rbx
    0x21c7d88: mov    rsi,r15
    0x21c7d8b: mov    rdx,rbp
    0x21c7d8e: mov    ecx,DWORD PTR [rsp+0xc]
    0x21c7d92: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7d97: lea    rdi,[rsp+0x8]
    0x21c7d9c: mov    rsi,rbx
    0x21c7d9f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c7da4: add    r12,0x8
    0x21c7da8: cmp    r14,r12
    0x21c7dab: jne    21c7d40
    0x21c7dad: mov    rdi,QWORD PTR [rsp+0x28]
    0x21c7db2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c7db7: mov    rdi,rax
    0x21c7dba: mov    esi,DWORD PTR [rsp+0x20]
    0x21c7dbe: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x21c7dc3: cdq
    0x21c7dc4: idiv   DWORD PTR [rsp+0x1c]
    0x21c7dc8: lea    rbx,[rsp+0x80]
    0x21c7dd0: mov    rdi,rbx
    0x21c7dd3: mov    esi,eax
    0x21c7dd5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7dda: mov    rax,QWORD PTR [rip+0x1944a77]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21c7de1: mov    edx,DWORD PTR [rax]
    0x21c7de3: lea    r14,[rsp+0x88]
    0x21c7deb: xor    ecx,ecx
    0x21c7ded: mov    rdi,r14
    0x21c7df0: mov    rsi,rbx
    0x21c7df3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7df8: lea    rbx,[rsp+0x78]
    0x21c7dfd: mov    rdi,rbx
    0x21c7e00: mov    rsi,QWORD PTR [rsp+0x10]
    0x21c7e05: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7e0a: mov    rbp,rsp
    0x21c7e0d: mov    rdi,rbp
    0x21c7e10: mov    rsi,r14
    0x21c7e13: mov    rdx,rbx
    0x21c7e16: mov    ecx,DWORD PTR [rsp+0xc]
    0x21c7e1a: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7e1f: lea    rdi,[rsp+0x8]
    0x21c7e24: mov    rsi,rbp
    0x21c7e27: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c7e2c: mov    rdi,rsp
    0x21c7e2f: xor    esi,esi
    0x21c7e31: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7e36: mov    rdi,QWORD PTR [rsp+0x30]
    0x21c7e3b: call   1f11f30 <GameCore::Definition::Resource::GetYieldChangeCollection() const@plt>
    0x21c7e40: mov    rbx,rax
    0x21c7e43: mov    rdi,rbx
    0x21c7e46: call   1e1f200 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::begin() const@plt>
    0x21c7e4b: mov    rbp,rax
    0x21c7e4e: mov    rdi,rbx
    0x21c7e51: call   1e93980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::end() const@plt>
    0x21c7e56: mov    rbx,rax
    0x21c7e59: cmp    rbp,rbx
    0x21c7e5c: je     21c7ebc
    0x21c7e5e: lea    r14,[rsp+0x70]
    0x21c7e63: lea    r15,[rsp+0x18]
    0x21c7e68: mov    r12,rsp
    0x21c7e6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c7e70: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c7e74: test   rdi,rdi
    0x21c7e77: je     21c7eb3
    0x21c7e79: call   1ea4b00 <GameCore::Definition::Resource_YieldChange::GetYieldChange() const@plt>
    0x21c7e7e: mov    rdi,r14
    0x21c7e81: mov    esi,eax
    0x21c7e83: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7e88: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c7e8c: call   1f8eaa0 <GameCore::Definition::Resource_YieldChange::GetYieldReference() const@plt>
    0x21c7e91: mov    rdi,rax
    0x21c7e94: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c7e99: xor    ecx,ecx
    0x21c7e9b: mov    rdi,r15
    0x21c7e9e: mov    rsi,r14
    0x21c7ea1: mov    edx,eax
    0x21c7ea3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c7ea8: mov    rdi,r12
    0x21c7eab: mov    rsi,r15
    0x21c7eae: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c7eb3: add    rbp,0x8
    0x21c7eb7: cmp    rbx,rbp
    0x21c7eba: jne    21c7e70
    0x21c7ebc: lea    r12,[rsp+0x68]
    0x21c7ec1: mov    r14,rsp
    0x21c7ec4: mov    rdi,r12
    0x21c7ec7: mov    rsi,r14
    0x21c7eca: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7ecf: lea    rbp,[rsp+0x60]
    0x21c7ed4: mov    rdi,rbp
    0x21c7ed7: mov    rbx,QWORD PTR [rsp+0x10]
    0x21c7edc: mov    rsi,rbx
    0x21c7edf: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7ee4: lea    r15,[rsp+0x58]
    0x21c7ee9: mov    rdi,r15
    0x21c7eec: mov    rsi,r12
    0x21c7eef: mov    rdx,rbp
    0x21c7ef2: mov    ecx,DWORD PTR [rsp+0x24]
    0x21c7ef6: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7efb: lea    r12,[rsp+0x48]
    0x21c7f00: mov    rdi,r12
    0x21c7f03: mov    rsi,r14
    0x21c7f06: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7f0b: lea    rbp,[rsp+0x40]
    0x21c7f10: mov    rdi,rbp
    0x21c7f13: mov    rsi,rbx
    0x21c7f16: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7f1b: lea    rbx,[rsp+0x50]
    0x21c7f20: mov    rdi,rbx
    0x21c7f23: mov    rsi,r12
    0x21c7f26: mov    rdx,rbp
    0x21c7f29: mov    ecx,DWORD PTR [rsp+0xc]
    0x21c7f2d: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c7f32: lea    rbp,[rsp+0x18]
    0x21c7f37: mov    rdi,rbp
    0x21c7f3a: mov    rsi,r15
    0x21c7f3d: mov    rdx,rbx
    0x21c7f40: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c7f45: lea    rbx,[rsp+0x8]
    0x21c7f4a: mov    rdi,rbx
    0x21c7f4d: mov    rsi,rbp
    0x21c7f50: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c7f55: mov    rbp,QWORD PTR [rsp+0x38]
    0x21c7f5a: mov    rdi,rbp
    0x21c7f5d: mov    rsi,rbx
    0x21c7f60: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c7f65: mov    rax,rbp
    0x21c7f68: jmp    21c7f77
    0x21c7f6a: xor    esi,esi
    0x21c7f6c: mov    rdi,r12
    0x21c7f6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c7f74: mov    rax,r12
    0x21c7f77: add    rsp,0xa8
    0x21c7f7e: pop    rbx
    0x21c7f7f: pop    r12
    0x21c7f81: pop    r13
    0x21c7f83: pop    r14
    0x21c7f85: pop    r15
    0x21c7f87: pop    rbp
    0x21c7f88: ret
    */
    ::xp2::unimplemented(0x21c7c50);
}

// Linux XP2 RVA 0x21c7f90
FixedPointT<8> ValueManager::Value(GameCore::ImprovementTypes improvement, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    /* XP2 assembly
    0x21c7f90: push   rbp
    0x21c7f91: push   r15
    0x21c7f93: push   r14
    0x21c7f95: push   r13
    0x21c7f97: push   r12
    0x21c7f99: push   rbx
    0x21c7f9a: sub    rsp,0x1d8
    0x21c7fa1: mov    rbp,r9
    0x21c7fa4: mov    r12d,r8d
    0x21c7fa7: mov    r14d,ecx
    0x21c7faa: mov    QWORD PTR [rsp+0x80],rdx
    0x21c7fb2: mov    r13d,esi
    0x21c7fb5: mov    r15,rdi
    0x21c7fb8: cmp    r14d,r12d
    0x21c7fbb: jge    21c800c
    0x21c7fbd: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x21c7fc2: mov    rbx,rax
    0x21c7fc5: mov    rdi,rbx
    0x21c7fc8: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x21c7fcd: mov    rdi,rbp
    0x21c7fd0: mov    rbp,rax
    0x21c7fd3: mov    QWORD PTR [rsp+0x20],rdi
    0x21c7fd8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c7fdd: mov    rdi,rbp
    0x21c7fe0: mov    esi,eax
    0x21c7fe2: call   1f7bcb0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtTypeAtPlot(int) const@plt>
    0x21c7fe7: mov    ebp,eax
    0x21c7fe9: cmp    ebp,0xffffffff
    0x21c7fec: je     21c8020
    0x21c7fee: mov    rdi,rbx
    0x21c7ff1: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x21c7ff6: mov    rdi,rax
    0x21c7ff9: mov    esi,ebp
    0x21c7ffb: mov    edx,r13d
    0x21c7ffe: call   1e4dd80 <GameCore::Game::Climate::DroughtModel::IsDroughtRelatedImprovement(GameCore::RandomEventTypes, GameCore::ImprovementTypes) const@plt>
    0x21c8003: test   al,al
    0x21c8005: je     21c8020
    0x21c8007: jmp    21c8a46
    0x21c800c: mov    rsi,QWORD PTR [rip+0x1944375]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c8013: mov    rdi,r15
    0x21c8016: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c801b: jmp    21c8a50
    0x21c8020: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x21c8025: mov    rdi,rax
    0x21c8028: mov    esi,r13d
    0x21c802b: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x21c8030: mov    QWORD PTR [rsp+0x30],rax
    0x21c8035: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21c803a: mov    rdi,rax
    0x21c803d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21c8042: mov    rdi,rax
    0x21c8045: call   1eb0000 <GameCore::AI::GlobalAi::GetImprovementModifierAnalyzers() const@plt>
    0x21c804a: movsxd rsi,r13d
    0x21c804d: mov    rdi,rax
    0x21c8050: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21c8055: mov    QWORD PTR [rsp+0x78],rax
    0x21c805a: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x21c805f: mov    rbx,rax
    0x21c8062: mov    rbp,QWORD PTR [rsp+0x20]
    0x21c8067: mov    rdi,rbp
    0x21c806a: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c806f: mov    rdi,rbx
    0x21c8072: mov    esi,eax
    0x21c8074: call   1f226b0 <GameCore::Map::River::Manager::IsPlotFloodable(int) const@plt>
    0x21c8079: test   al,al
    0x21c807b: je     21c80d7
    0x21c807d: mov    rdi,rbp
    0x21c8080: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c8085: lea    rbp,[rsp+0xf8]
    0x21c808d: mov    ecx,0x1
    0x21c8092: mov    rdi,rbp
    0x21c8095: mov    rsi,rbx
    0x21c8098: mov    edx,eax
    0x21c809a: call   1e02690 <GameCore::Map::River::Manager::GetFloodPeriod(int, int) const@plt>
    0x21c809f: lea    rbx,[rsp+0x18]
    0x21c80a4: mov    rdi,rbx
    0x21c80a7: mov    esi,r12d
    0x21c80aa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c80af: mov    rdi,rbp
    0x21c80b2: mov    rsi,rbx
    0x21c80b5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c80ba: test   al,al
    0x21c80bc: je     21c80d7
    0x21c80be: lea    rdi,[rsp+0xf8]
    0x21c80c6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21c80cb: mov    r12d,eax
    0x21c80ce: cmp    r12d,r14d
    0x21c80d1: jle    21c8a46
    0x21c80d7: mov    DWORD PTR [rsp+0x2c],r13d
    0x21c80dc: mov    QWORD PTR [rsp+0x50],r14
    0x21c80e1: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x21c80e6: mov    rbx,rax
    0x21c80e9: mov    rax,QWORD PTR [rbx]
    0x21c80ec: mov    rbp,QWORD PTR [rax+0x78]
    0x21c80f0: mov    r13,QWORD PTR [rsp+0x20]
    0x21c80f5: mov    rdi,r13
    0x21c80f8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c80fd: lea    r14,[rsp+0xf8]
    0x21c8105: mov    rdi,r14
    0x21c8108: mov    rsi,rbx
    0x21c810b: mov    edx,eax
    0x21c810d: call   rbp
    0x21c810f: mov    rdi,r14
    0x21c8112: call   1e6c740 <eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>::size() const@plt>
    0x21c8117: mov    ebp,eax
    0x21c8119: mov    rdi,r14
    0x21c811c: call   1eb8dc0 <eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>::~vector()@plt>
    0x21c8121: test   ebp,ebp
    0x21c8123: je     21c8185
    0x21c8125: mov    rax,QWORD PTR [rbx]
    0x21c8128: mov    rbp,QWORD PTR [rax+0xe8]
    0x21c812f: mov    rdi,r13
    0x21c8132: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c8137: lea    r14,[rsp+0xf8]
    0x21c813f: xor    ecx,ecx
    0x21c8141: mov    rdi,r14
    0x21c8144: mov    rsi,rbx
    0x21c8147: mov    edx,eax
    0x21c8149: call   rbp
    0x21c814b: lea    rbx,[rsp+0x18]
    0x21c8150: mov    rdi,rbx
    0x21c8153: mov    esi,r12d
    0x21c8156: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c815b: mov    rdi,r14
    0x21c815e: mov    rsi,rbx
    0x21c8161: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c8166: test   al,al
    0x21c8168: je     21c8185
    0x21c816a: lea    rdi,[rsp+0xf8]
    0x21c8172: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21c8177: mov    r12d,eax
    0x21c817a: cmp    r12d,DWORD PTR [rsp+0x50]
    0x21c817f: jle    21c8a44
    0x21c8185: mov    QWORD PTR [rsp+0x38],r12
    0x21c818a: mov    QWORD PTR [rsp+0x70],r15
    0x21c818f: mov    rbp,QWORD PTR [rsp+0x210]
    0x21c8197: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21c819c: mov    rbx,rax
    0x21c819f: mov    rdi,rbp
    0x21c81a2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c81a7: mov    rdi,rbx
    0x21c81aa: mov    esi,eax
    0x21c81ac: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21c81b1: mov    r13,rax
    0x21c81b4: lea    rbx,[rsp+0xf0]
    0x21c81bc: mov    esi,0x1
    0x21c81c1: mov    rdi,rbx
    0x21c81c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c81c9: mov    rax,QWORD PTR [rip+0x193dfe0]        # 3b061b0 <GameCore::PSEUDOYIELD_IMPROVEMENT-0xfa550>
    0x21c81d0: mov    edx,DWORD PTR [rax]
    0x21c81d2: lea    rdi,[rsp+0x8]
    0x21c81d7: mov    r8d,0xffffffff
    0x21c81dd: mov    rsi,rbx
    0x21c81e0: mov    rcx,r13
    0x21c81e3: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c81e8: mov    rdi,QWORD PTR [rsp+0x30]
    0x21c81ed: call   1e60f40 <GameCore::Definition::Improvement::GetYieldChanges() const@plt>
    0x21c81f2: mov    rbp,rax
    0x21c81f5: mov    rdi,rbp
    0x21c81f8: call   1eac3d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::begin() const@plt>
    0x21c81fd: mov    rbx,rax
    0x21c8200: mov    rdi,rbp
    0x21c8203: call   1e45280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::end() const@plt>
    0x21c8208: mov    rbp,rax
    0x21c820b: cmp    rbx,rbp
    0x21c820e: je     21c827b
    0x21c8210: lea    r14,[rsp+0xe8]
    0x21c8218: lea    r15,[rsp+0xf8]
    0x21c8220: lea    r12,[rsp+0x8]
    0x21c8225: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21c8230: mov    rdi,QWORD PTR [rbx]
    0x21c8233: test   rdi,rdi
    0x21c8236: je     21c8272
    0x21c8238: call   1f38250 <GameCore::Definition::Improvement_YieldChange::GetYieldChange() const@plt>
    0x21c823d: mov    rdi,r14
    0x21c8240: mov    esi,eax
    0x21c8242: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8247: mov    rdi,QWORD PTR [rbx]
    0x21c824a: call   1e37f30 <GameCore::Definition::Improvement_YieldChange::GetYieldReference() const@plt>
    0x21c824f: mov    rdi,rax
    0x21c8252: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c8257: mov    rdi,r15
    0x21c825a: mov    rsi,r14
    0x21c825d: mov    edx,eax
    0x21c825f: mov    rcx,r13
    0x21c8262: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c8267: mov    rdi,r12
    0x21c826a: mov    rsi,r15
    0x21c826d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8272: add    rbx,0x8
    0x21c8276: cmp    rbp,rbx
    0x21c8279: jne    21c8230
    0x21c827b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21c8280: mov    rdi,rax
    0x21c8283: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x21c8288: mov    QWORD PTR [rsp+0x40],rax
    0x21c828d: mov    rdi,QWORD PTR [rsp+0x30]
    0x21c8292: call   1f6eef0 <GameCore::Definition::Improvement::GetAdjacencyYieldChanges() const@plt>
    0x21c8297: mov    rbp,rax
    0x21c829a: mov    rdi,rbp
    0x21c829d: call   1f0e030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::begin() const@plt>
    0x21c82a2: mov    rbx,rax
    0x21c82a5: mov    rdi,rbp
    0x21c82a8: call   1f65810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::end() const@plt>
    0x21c82ad: mov    rbp,rax
    0x21c82b0: cmp    rbx,rbp
    0x21c82b3: mov    QWORD PTR [rsp+0x48],r13
    0x21c82b8: je     21c8370
    0x21c82be: lea    r15,[rsp+0xe0]
    0x21c82c6: lea    r12,[rsp+0xf8]
    0x21c82ce: xchg   ax,ax
    0x21c82d0: mov    rdi,QWORD PTR [rbx]
    0x21c82d3: test   rdi,rdi
    0x21c82d6: je     21c8363
    0x21c82dc: call   1f13b10 <GameCore::Definition::Improvement_Adjacency::GetYieldChangeReference() const@plt>
    0x21c82e1: mov    rdi,rax
    0x21c82e4: call   1f8fe60 <GameCore::Definition::Adjacency_YieldChange::GetYieldTypeReference() const@plt>
    0x21c82e9: mov    rdi,rax
    0x21c82ec: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c82f1: mov    r13d,eax
    0x21c82f4: mov    rdi,QWORD PTR [rsp+0x210]
    0x21c82fc: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21c8301: mov    r14d,eax
    0x21c8304: mov    rdi,QWORD PTR [rbx]
    0x21c8307: call   1f13b10 <GameCore::Definition::Improvement_Adjacency::GetYieldChangeReference() const@plt>
    0x21c830c: sub    rsp,0x8
    0x21c8310: mov    rdi,QWORD PTR [rsp+0x48]
    0x21c8315: mov    esi,r14d
    0x21c8318: mov    rdx,rax
    0x21c831b: mov    ecx,r13d
    0x21c831e: mov    r8,QWORD PTR [rsp+0x28]
    0x21c8323: mov    r9,QWORD PTR [rsp+0x220]
    0x21c832b: push   0x0
    0x21c832d: call   1f70a70 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*, std::__1::vector<int, std::__1::allocator<int> >*) const@plt>
    0x21c8332: add    rsp,0x10
    0x21c8336: mov    rdi,r15
    0x21c8339: mov    esi,eax
    0x21c833b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8340: mov    rdi,r12
    0x21c8343: mov    rsi,r15
    0x21c8346: mov    edx,r13d
    0x21c8349: mov    r13,QWORD PTR [rsp+0x48]
    0x21c834e: mov    rcx,r13
    0x21c8351: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c8356: lea    rdi,[rsp+0x8]
    0x21c835b: mov    rsi,r12
    0x21c835e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8363: add    rbx,0x8
    0x21c8367: cmp    rbp,rbx
    0x21c836a: jne    21c82d0
    0x21c8370: mov    rbx,QWORD PTR [rsp+0x30]
    0x21c8375: mov    rdi,rbx
    0x21c8378: call   1e35840 <GameCore::Definition::Improvement::GetYieldFromAppealReference() const@plt>
    0x21c837d: test   rax,rax
    0x21c8380: je     21c8415
    0x21c8386: mov    rdi,rbx
    0x21c8389: call   1e35840 <GameCore::Definition::Improvement::GetYieldFromAppealReference() const@plt>
    0x21c838e: mov    rdi,rax
    0x21c8391: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21c8396: mov    r14d,eax
    0x21c8399: mov    rdi,rbx
    0x21c839c: call   1f83480 <GameCore::Definition::Improvement::GetYieldFromAppealPercent() const@plt>
    0x21c83a1: cvtsi2ss xmm0,eax
    0x21c83a5: mulss  xmm0,DWORD PTR [rip+0xc357d7]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21c83ad: lea    r15,[rsp+0xf8]
    0x21c83b5: mov    rdi,r15
    0x21c83b8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c83bd: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c83c2: mov    rax,QWORD PTR [rdi]
    0x21c83c5: call   QWORD PTR [rax+0x30]
    0x21c83c8: lea    r12,[rsp+0x10]
    0x21c83cd: mov    rdi,r12
    0x21c83d0: mov    esi,eax
    0x21c83d2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c83d7: lea    rbp,[rsp+0xd8]
    0x21c83df: mov    rdi,rbp
    0x21c83e2: mov    rsi,r15
    0x21c83e5: mov    rbx,QWORD PTR [rsp+0x30]
    0x21c83ea: mov    rdx,r12
    0x21c83ed: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c83f2: lea    r15,[rsp+0x18]
    0x21c83f7: mov    rdi,r15
    0x21c83fa: mov    rsi,rbp
    0x21c83fd: mov    edx,r14d
    0x21c8400: mov    rcx,r13
    0x21c8403: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c8408: lea    rdi,[rsp+0x8]
    0x21c840d: mov    rsi,r15
    0x21c8410: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8415: mov    rdi,rbx
    0x21c8418: call   1e1acf0 <GameCore::Definition::Improvement::GetTourismCollection() const@plt>
    0x21c841d: mov    rbx,rax
    0x21c8420: mov    rdi,rbx
    0x21c8423: call   1f53b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::begin() const@plt>
    0x21c8428: mov    r15,rax
    0x21c842b: mov    rdi,rbx
    0x21c842e: call   1e53bb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::end() const@plt>
    0x21c8433: cmp    r15,rax
    0x21c8436: mov    rbp,QWORD PTR [rsp+0x20]
    0x21c843b: je     21c8544
    0x21c8441: mov    QWORD PTR [rsp+0x88],rax
    0x21c8449: nop    DWORD PTR [rax+0x0]
    0x21c8450: mov    rdi,r13
    0x21c8453: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21c8458: mov    ecx,0x5
    0x21c845d: sub    ecx,eax
    0x21c845f: mov    eax,0x0
    0x21c8464: cmovs  ecx,eax
    0x21c8467: xorps  xmm0,xmm0
    0x21c846a: cvtsi2ss xmm0,ecx
    0x21c846e: mulss  xmm0,DWORD PTR [rip+0xc42956]        # 2e0adcc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x2c>
    0x21c8476: addss  xmm0,DWORD PTR [rip+0xc327ee]        # 2dfac6c <_fini+0xc98>
    0x21c847e: movss  DWORD PTR [rsp+0x40],xmm0
    0x21c8484: mov    rdi,QWORD PTR [r15]
    0x21c8487: call   1e7bb60 <GameCore::Definition::Improvement_Tourism::GetTourismSourceHash() const@plt>
    0x21c848c: mov    edi,eax
    0x21c848e: call   1e42a60 <GameCore::Definition::Utility::NameToTourismSourceType(int)@plt>
    0x21c8493: mov    rbx,rbp
    0x21c8496: mov    ebp,eax
    0x21c8498: mov    rdi,QWORD PTR [rsp+0x210]
    0x21c84a0: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x21c84a5: mov    rdi,QWORD PTR [r15]
    0x21c84a8: call   1f5c120 <GameCore::Definition::Improvement_Tourism::GetScalingFactor() const@plt>
    0x21c84ad: mov    edi,ebp
    0x21c84af: mov    rbp,rbx
    0x21c84b2: mov    rsi,rbp
    0x21c84b5: mov    edx,eax
    0x21c84b7: call   1f37520 <GameCore::City::Culture::GetTourismFromImprovementOnPlot(GameCore::TourismSourceTypes, GameCore::Map::Plot::Instance const*, int)@plt>
    0x21c84bc: lea    rbx,[rsp+0xd0]
    0x21c84c4: mov    rdi,rbx
    0x21c84c7: mov    esi,eax
    0x21c84c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c84ce: mov    rax,QWORD PTR [rip+0x1955293]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x21c84d5: mov    edx,DWORD PTR [rax]
    0x21c84d7: mov    r8d,0xffffffff
    0x21c84dd: lea    r14,[rsp+0xc8]
    0x21c84e5: mov    rdi,r14
    0x21c84e8: mov    rsi,rbx
    0x21c84eb: mov    rcx,r13
    0x21c84ee: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c84f3: lea    rbx,[rsp+0x18]
    0x21c84f8: mov    rdi,rbx
    0x21c84fb: movss  xmm0,DWORD PTR [rsp+0x40]
    0x21c8501: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c8506: mov    r12,r13
    0x21c8509: lea    r13,[rsp+0xf8]
    0x21c8511: mov    rdi,r13
    0x21c8514: mov    rsi,r14
    0x21c8517: mov    rdx,rbx
    0x21c851a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c851f: lea    rdi,[rsp+0x8]
    0x21c8524: mov    rsi,r13
    0x21c8527: mov    r13,r12
    0x21c852a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c852f: mov    rax,QWORD PTR [rsp+0x88]
    0x21c8537: add    r15,0x8
    0x21c853b: cmp    rax,r15
    0x21c853e: jne    21c8450
    0x21c8544: mov    rdi,r13
    0x21c8547: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21c854c: mov    rdi,rax
    0x21c854f: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x21c8554: mov    ebx,eax
    0x21c8556: mov    r15,QWORD PTR [rsp+0x30]
    0x21c855b: mov    rdi,r15
    0x21c855e: call   1e8eb60 <GameCore::Definition::Improvement::GetDefenseModifier() const@plt>
    0x21c8563: test   ebx,ebx
    0x21c8565: mov    esi,0x1
    0x21c856a: cmovg  esi,ebx
    0x21c856d: cmp    esi,eax
    0x21c856f: cmovg  esi,eax
    0x21c8572: lea    rbp,[rsp+0xf8]
    0x21c857a: mov    rdi,rbp
    0x21c857d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8582: lea    r14,[rsp+0x8]
    0x21c8587: mov    rdi,r14
    0x21c858a: mov    rsi,rbp
    0x21c858d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8592: mov    rdi,r15
    0x21c8595: call   1f5b240 <GameCore::Definition::Improvement::GetGrantFortification() const@plt>
    0x21c859a: cmp    ebx,eax
    0x21c859c: cmovle eax,ebx
    0x21c859f: lea    rbx,[rsp+0xf8]
    0x21c85a7: mov    rdi,rbx
    0x21c85aa: mov    esi,eax
    0x21c85ac: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c85b1: mov    rdi,r14
    0x21c85b4: mov    rsi,rbx
    0x21c85b7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c85bc: mov    esi,0x7d27db83
    0x21c85c1: mov    rdi,r15
    0x21c85c4: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x21c85c9: mov    rbx,rax
    0x21c85cc: test   rbx,rbx
    0x21c85cf: mov    r12,QWORD PTR [rsp+0x38]
    0x21c85d4: je     21c86d1
    0x21c85da: mov    rdi,rbx
    0x21c85dd: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x21c85e2: test   eax,eax
    0x21c85e4: jle    21c86d1
    0x21c85ea: mov    rdi,r13
    0x21c85ed: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21c85f2: mov    rdi,rax
    0x21c85f5: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21c85fa: mov    esi,0x3f
    0x21c85ff: mov    rdi,rax
    0x21c8602: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x21c8607: lea    r14,[rsp+0xf8]
    0x21c860f: mov    rdi,r14
    0x21c8612: mov    rsi,rax
    0x21c8615: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x21c861a: lea    rbp,[rsp+0x18]
    0x21c861f: xor    esi,esi
    0x21c8621: mov    rdi,rbp
    0x21c8624: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8629: mov    rdi,r14
    0x21c862c: mov    rsi,rbp
    0x21c862f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c8634: test   al,al
    0x21c8636: je     21c8674
    0x21c8638: mov    rdi,rbx
    0x21c863b: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x21c8640: lea    rbx,[rsp+0x10]
    0x21c8645: mov    rdi,rbx
    0x21c8648: mov    esi,eax
    0x21c864a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c864f: lea    rbp,[rsp+0x18]
    0x21c8654: lea    rsi,[rsp+0xf8]
    0x21c865c: mov    rdi,rbp
    0x21c865f: mov    rdx,rbx
    0x21c8662: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c8667: lea    rdi,[rsp+0x8]
    0x21c866c: mov    rsi,rbp
    0x21c866f: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c8674: mov    esi,0x8634aa0f
    0x21c8679: mov    rdi,r15
    0x21c867c: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x21c8681: mov    rbx,rax
    0x21c8684: test   rbx,rbx
    0x21c8687: je     21c86d1
    0x21c8689: mov    rdi,rbx
    0x21c868c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x21c8691: test   eax,eax
    0x21c8693: jle    21c86d1
    0x21c8695: mov    rdi,rbx
    0x21c8698: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x21c869d: lea    rbx,[rsp+0x10]
    0x21c86a2: mov    rdi,rbx
    0x21c86a5: mov    esi,eax
    0x21c86a7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c86ac: lea    rbp,[rsp+0x18]
    0x21c86b1: lea    rsi,[rsp+0xf8]
    0x21c86b9: mov    rdi,rbp
    0x21c86bc: mov    rdx,rbx
    0x21c86bf: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c86c4: lea    rdi,[rsp+0x8]
    0x21c86c9: mov    rsi,rbp
    0x21c86cc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21c86d1: mov    rdi,r15
    0x21c86d4: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x21c86d9: mov    rbp,rax
    0x21c86dc: mov    rdi,rbp
    0x21c86df: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x21c86e4: mov    rbx,rax
    0x21c86e7: mov    rdi,rbp
    0x21c86ea: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x21c86ef: mov    rbp,rax
    0x21c86f2: cmp    rbx,rbp
    0x21c86f5: je     21c8739
    0x21c86f7: nop    WORD PTR [rax+rax*1+0x0]
    0x21c8700: mov    rdi,QWORD PTR [rbx]
    0x21c8703: call   1ee4b80 <GameCore::Definition::Improvement_ValidBuildUnit::IsConsumesCharge() const@plt>
    0x21c8708: test   al,al
    0x21c870a: je     21c8717
    0x21c870c: add    rbx,0x8
    0x21c8710: cmp    rbp,rbx
    0x21c8713: jne    21c8700
    0x21c8715: jmp    21c8739
    0x21c8717: lea    rbx,[rsp+0xf8]
    0x21c871f: mov    esi,0x3
    0x21c8724: mov    rdi,rbx
    0x21c8727: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c872c: lea    rdi,[rsp+0x8]
    0x21c8731: mov    rsi,rbx
    0x21c8734: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c8739: lea    rbx,[rsp+0xc0]
    0x21c8741: lea    r14,[rsp+0x8]
    0x21c8746: mov    rdi,rbx
    0x21c8749: mov    rsi,r14
    0x21c874c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c8751: lea    rbp,[rsp+0xb8]
    0x21c8759: mov    rdi,rbp
    0x21c875c: mov    r13,QWORD PTR [rsp+0x80]
    0x21c8764: mov    rsi,r13
    0x21c8767: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c876c: lea    r15,[rsp+0xb0]
    0x21c8774: mov    rdi,r15
    0x21c8777: mov    rsi,rbx
    0x21c877a: mov    rdx,rbp
    0x21c877d: mov    ecx,r12d
    0x21c8780: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c8785: mov    QWORD PTR [rsp+0x38],r12
    0x21c878a: lea    r12,[rsp+0xa8]
    0x21c8792: mov    rdi,r12
    0x21c8795: mov    rsi,r14
    0x21c8798: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c879d: lea    rbp,[rsp+0xa0]
    0x21c87a5: mov    rdi,rbp
    0x21c87a8: mov    rsi,r13
    0x21c87ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c87b0: lea    rbx,[rsp+0xf8]
    0x21c87b8: mov    rdi,rbx
    0x21c87bb: mov    rsi,r12
    0x21c87be: mov    rdx,rbp
    0x21c87c1: mov    r14,QWORD PTR [rsp+0x50]
    0x21c87c6: mov    ecx,r14d
    0x21c87c9: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c87ce: lea    rdi,[rsp+0x10]
    0x21c87d3: mov    rsi,r15
    0x21c87d6: mov    rdx,rbx
    0x21c87d9: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c87de: mov    r12,QWORD PTR [rsp+0x30]
    0x21c87e3: mov    rdi,r12
    0x21c87e6: call   1f568c0 <GameCore::Definition::Improvement::GetHousing() const@plt>
    0x21c87eb: test   eax,eax
    0x21c87ed: jle    21c8899
    0x21c87f3: mov    r15,QWORD PTR [rsp+0x210]
    0x21c87fb: mov    rdi,r15
    0x21c87fe: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c8803: mov    QWORD PTR [rsp+0x40],rax
    0x21c8808: mov    rdi,r15
    0x21c880b: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21c8810: mov    rbp,rax
    0x21c8813: lea    rdi,[rsp+0x68]
    0x21c8818: mov    rsi,r13
    0x21c881b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c8820: mov    rdi,r15
    0x21c8823: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c8828: mov    ebx,eax
    0x21c882a: mov    rdi,r12
    0x21c882d: call   1f568c0 <GameCore::Definition::Improvement::GetHousing() const@plt>
    0x21c8832: lea    r15,[rsp+0x98]
    0x21c883a: mov    rdi,r15
    0x21c883d: mov    rsi,QWORD PTR [rsp+0x40]
    0x21c8842: mov    rdx,rbp
    0x21c8845: lea    rcx,[rsp+0x68]
    0x21c884a: mov    r8d,ebx
    0x21c884d: mov    r9d,eax
    0x21c8850: push   QWORD PTR [rsp+0x38]
    0x21c8854: push   r14
    0x21c8856: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x21c885b: add    rsp,0x10
    0x21c885f: mov    rdi,r12
    0x21c8862: call   1efba40 <GameCore::Definition::Improvement::GetTilesRequired() const@plt>
    0x21c8867: lea    rbx,[rsp+0x18]
    0x21c886c: mov    rdi,rbx
    0x21c886f: mov    esi,eax
    0x21c8871: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8876: lea    rbp,[rsp+0xf8]
    0x21c887e: mov    rdi,rbp
    0x21c8881: mov    rsi,r15
    0x21c8884: mov    rdx,rbx
    0x21c8887: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21c888c: lea    rdi,[rsp+0x10]
    0x21c8891: mov    rsi,rbp
    0x21c8894: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8899: mov    rdi,QWORD PTR [rsp+0x48]
    0x21c889e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21c88a3: xor    edx,edx
    0x21c88a5: mov    rdi,rax
    0x21c88a8: mov    esi,DWORD PTR [rsp+0x2c]
    0x21c88ac: call   1e07910 <GameCore::Player::Culture::IsCultureBombTrigger(GameCore::ImprovementTypes, bool*) const@plt>
    0x21c88b1: test   al,al
    0x21c88b3: mov    r12,r13
    0x21c88b6: mov    rbp,QWORD PTR [rsp+0x210]
    0x21c88be: je     21c88fe
    0x21c88c0: lea    rbx,[rsp+0x90]
    0x21c88c8: mov    rdi,rbx
    0x21c88cb: mov    rsi,r12
    0x21c88ce: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c88d3: lea    r15,[rsp+0xf8]
    0x21c88db: mov    rdi,r15
    0x21c88de: mov    rsi,rbx
    0x21c88e1: mov    edx,r14d
    0x21c88e4: mov    r8,QWORD PTR [rsp+0x20]
    0x21c88e9: mov    r9,rbp
    0x21c88ec: call   1f033b0 <GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)@plt>
    0x21c88f1: lea    rdi,[rsp+0x10]
    0x21c88f6: mov    rsi,r15
    0x21c88f9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c88fe: lea    rbx,[rsp+0xf8]
    0x21c8906: mov    rdi,rbx
    0x21c8909: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21c890e: mov    DWORD PTR [rsp+0x1ac],r14d
    0x21c8916: mov    r13,QWORD PTR [rsp+0x38]
    0x21c891b: mov    DWORD PTR [rsp+0x1b0],r13d
    0x21c8923: mov    rax,QWORD PTR [rsp+0x48]
    0x21c8928: mov    QWORD PTR [rsp+0x178],rax
    0x21c8930: mov    QWORD PTR [rsp+0x168],rbp
    0x21c8938: mov    rax,QWORD PTR [rsp+0x20]
    0x21c893d: mov    QWORD PTR [rsp+0x180],rax
    0x21c8945: mov    rdi,r12
    0x21c8948: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21c894d: movss  DWORD PTR [rsp+0x1b4],xmm0
    0x21c8956: lea    rdi,[rsp+0x18]
    0x21c895b: mov    rsi,rbx
    0x21c895e: mov    rdx,QWORD PTR [rsp+0x78]
    0x21c8963: mov    rbx,QWORD PTR [rsp+0x218]
    0x21c896b: mov    rcx,rbx
    0x21c896e: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21c8973: mov    r15,QWORD PTR [rsp+0x70]
    0x21c8978: lea    rdi,[rsp+0x10]
    0x21c897d: lea    rsi,[rsp+0x18]
    0x21c8982: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8987: mov    rdi,rbx
    0x21c898a: call   1f5aec0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21c898f: test   eax,eax
    0x21c8991: jne    21c8a28
    0x21c8997: mov    rdi,rbx
    0x21c899a: call   1e622c0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21c899f: mov    rbx,rax
    0x21c89a2: mov    rbp,QWORD PTR [rsp+0x20]
    0x21c89a7: lea    rdi,[rsp+0x18]
    0x21c89ac: mov    rsi,rbp
    0x21c89af: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21c89b4: mov    rax,QWORD PTR [rsp+0x18]
    0x21c89b9: mov    QWORD PTR [rbx],rax
    0x21c89bc: mov    rdi,rbp
    0x21c89bf: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21c89c4: mov    DWORD PTR [rbx+0x8],eax
    0x21c89c7: mov    eax,DWORD PTR [rsp+0x2c]
    0x21c89cb: mov    DWORD PTR [rbx+0x14],eax
    0x21c89ce: lea    rdi,[rsp+0x18]
    0x21c89d3: mov    rsi,rbp
    0x21c89d6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21c89db: lea    rdi,[rsp+0x58]
    0x21c89e0: mov    rsi,r12
    0x21c89e3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c89e8: lea    rdi,[rsp+0x60]
    0x21c89ed: lea    rsi,[rsp+0x18]
    0x21c89f2: lea    rcx,[rsp+0x58]
    0x21c89f7: mov    rdx,QWORD PTR [rsp+0x218]
    0x21c89ff: mov    r8d,r14d
    0x21c8a02: mov    r9d,r13d
    0x21c8a05: push   QWORD PTR [rsp+0x210]
    0x21c8a0c: push   QWORD PTR [rsp+0x50]
    0x21c8a10: call   1fa1c30 <GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x21c8a15: add    rsp,0x10
    0x21c8a19: lea    rdi,[rsp+0x10]
    0x21c8a1e: lea    rsi,[rsp+0x60]
    0x21c8a23: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c8a28: lea    rsi,[rsp+0x10]
    0x21c8a2d: mov    rdi,r15
    0x21c8a30: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c8a35: lea    rdi,[rsp+0xf8]
    0x21c8a3d: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c8a42: jmp    21c8a50
    0x21c8a44: jmp    21c8a46
    0x21c8a46: xor    esi,esi
    0x21c8a48: mov    rdi,r15
    0x21c8a4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8a50: mov    rax,r15
    0x21c8a53: add    rsp,0x1d8
    0x21c8a5a: pop    rbx
    0x21c8a5b: pop    r12
    0x21c8a5d: pop    r13
    0x21c8a5f: pop    r14
    0x21c8a61: pop    r15
    0x21c8a63: pop    rbp
    0x21c8a64: ret
    0x21c8a65: jmp    21c8a6d
    0x21c8a67: jmp    21c8a6d
    0x21c8a69: jmp    21c8a6d
    0x21c8a6b: jmp    21c8a6d
    0x21c8a6d: mov    rbx,rax
    0x21c8a70: lea    rdi,[rsp+0xf8]
    0x21c8a78: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21c8a7d: mov    rdi,rbx
    0x21c8a80: call   1f76d40 <_Unwind_Resume@plt>
    */
    const FixedPointT<8> invalid{Simulation::AICities::invalid_value};
    if (!plot || startTurn >= endTurn) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    const auto& defs = rules.defs;
    const auto index = static_cast<unsigned>(improvement);
    const auto* row = Definitions::GetImprovementDefinitions().At(index);
    const auto* game = Context::Globals::GetGame();
    if (!row || !game || !game->global_ai || !game->global_ai->m_improvementModifiers) return invalid;
    const auto& lists = game->global_ai->GetImprovementModifierAnalyzers();
    if (index >= lists.size() || lists[index].size()) return invalid;
    if (rules.climate.GetActiveDroughtTypeAtPlot(plot->plot.index) != -1 || plot->tile().floodplain_river ||
        plot->terrain.volcano_by_plot.contains(plot->plot.index)) return invalid;
    const auto& player = builder.game.grants.game.players.at(city.GetOwner());
    const auto* culture = player.GetCulture();
    if (!player.grand_strategic_ai || !culture || culture->IsImprovementCultureBombTrigger(index) ||
        row->m_Housing > 0 || row->GetTourismCollection().GetCount() || row->GetYieldFromAppealReference() ||
        row->GetDefenseModifier() || row->GetGrantFortification() || row->FindProperty(0x7d27db83)) return invalid;

    const auto pseudo = defs.PseudoYieldIndex("PSEUDOYIELD_IMPROVEMENT");
    if (pseudo == -1) return invalid;
    auto income = defs.NormalizePseudoYields({q8(1)}, pseudo, &player, -1);
    for (const auto* change : row->GetYieldChanges()) {
        if (!change || !change->GetYieldReference()) return invalid;
        const auto type = static_cast<YieldTypes>(change->GetYieldReference()->GetCollectionIndex());
        if (!Definitions::GetYieldDefinitions().At(static_cast<unsigned>(type))) return invalid;
        income.raw = add(income.raw, NormalizeYields({q8(change->GetYieldChange())}, type, &player).raw);
    }
    if (row->GetAdjacencyYieldChanges().GetCount()) {
        std::vector<Simulation::PlotYield::MapChange> planned;
        for (const auto& change : changes)
            planned.push_back({change.PlotIndex, static_cast<int>(change.AddedDistrict)});
        for (const auto* link : row->GetAdjacencyYieldChanges()) {
            const auto* ref = link ? link->GetYieldChangeReference() : nullptr;
            if (!ref || !ref->GetYieldTypeReference()) return invalid;
            const auto found = std::ranges::find(defs.adjacency, ref->GetID(), &Simulation::PlotYield::Adjacency::id);
            if (found == defs.adjacency.end()) return invalid;
            const int yield = ref->GetYieldTypeReference()->GetCollectionIndex();
            if (!Definitions::GetYieldDefinitions().At(yield)) return invalid;
            const auto amount = rules.GetPlayerYieldFrom(city.GetOwner(), &*found, yield, &plot->plot, planned, nullptr);
            income.raw = add(income.raw, NormalizeYields({q8(amount)}, YieldTypes{yield}, &player).raw);
        }
    }
    for (const auto* unit : row->GetValidBuildUnits()) {
        if (!unit) return invalid;
        if (!unit->IsConsumesCharge()) {
            income.raw = multiply_q8(income.raw, q8(3));
            break;
        }
    }
    const auto end = DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = DiscountIncomeStream(income, discountRate, startTurn);
    FixedPointT<8> value{add(end.raw, multiply(start.raw, -1))};
    if (!changes.size()) {
        auto& change = changes.emplace_back();
        change.Location = plot->plot.GetLocation();
        change.PlotIndex = plot->plot.index;
        change.AddedImprovement = improvement;
        const auto adjacent = AdjacenciesWithChanges(change.Location, changes, discountRate, startTurn, endTurn, player, city);
        if (adjacent.raw == invalid.raw) return invalid;
        value.raw = add(value.raw, adjacent.raw);
    }
    return value;
}

// Linux XP2 RVA 0x21c8a90
FixedPointT<8> ValueManager::GainResourceValue(const GameCore::Player::Instance& player, Index resource, int addResource, FixedPointT<8> discountRate, int startTurn, int endTurn) const {
    /* XP2 assembly
    0x21c8a90: push   rbp
    0x21c8a91: push   r15
    0x21c8a93: push   r14
    0x21c8a95: push   r13
    0x21c8a97: push   r12
    0x21c8a99: push   rbx
    0x21c8a9a: sub    rsp,0xf8
    0x21c8aa1: mov    r15,r8
    0x21c8aa4: mov    r14d,ecx
    0x21c8aa7: mov    r12d,edx
    0x21c8aaa: mov    r13,rsi
    0x21c8aad: mov    rbp,rdi
    0x21c8ab0: cmp    r12d,0xffffffff
    0x21c8ab4: je     21c8c14
    0x21c8aba: mov    QWORD PTR [rsp+0xa0],rbp
    0x21c8ac2: mov    DWORD PTR [rsp+0x2c],r9d
    0x21c8ac7: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21c8acc: mov    rdi,rax
    0x21c8acf: mov    esi,r12d
    0x21c8ad2: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21c8ad7: mov    QWORD PTR [rsp+0x98],rax
    0x21c8adf: lea    rbp,[rsp+0x8]
    0x21c8ae4: xor    esi,esi
    0x21c8ae6: mov    rdi,rbp
    0x21c8ae9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8aee: mov    rdi,r13
    0x21c8af1: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c8af6: mov    edx,0x1
    0x21c8afb: mov    QWORD PTR [rsp+0x90],rax
    0x21c8b03: mov    rdi,rax
    0x21c8b06: mov    esi,r12d
    0x21c8b09: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x21c8b0e: lea    rdi,[rsp+0x30]
    0x21c8b13: mov    esi,eax
    0x21c8b15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8b1a: mov    edi,r12d
    0x21c8b1d: call   1f419c0 <GameCore::Definition::Utility::IsResourceBonus(GameCore::ResourceTypes)@plt>
    0x21c8b22: test   al,al
    0x21c8b24: jne    21c94c6
    0x21c8b2a: mov    QWORD PTR [rsp+0x38],r13
    0x21c8b2f: mov    ebx,DWORD PTR [rsp+0x130]
    0x21c8b36: mov    edi,r12d
    0x21c8b39: call   1e0df30 <GameCore::Definition::Utility::IsResourceLuxury(GameCore::ResourceTypes)@plt>
    0x21c8b3e: test   al,al
    0x21c8b40: je     21c8c26
    0x21c8b46: mov    r13,rbp
    0x21c8b49: lea    rdi,[rsp+0x10]
    0x21c8b4e: xor    esi,esi
    0x21c8b50: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8b55: mov    rbx,r15
    0x21c8b58: lea    r15,[rsp+0xe8]
    0x21c8b60: mov    esi,0x1
    0x21c8b65: mov    rdi,r15
    0x21c8b68: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8b6d: mov    rax,QWORD PTR [rip+0x194f834]        # 3b183a8 <GameCore::PSEUDOYIELD_RESOURCE_LUXURY-0xe83b8>
    0x21c8b74: mov    edx,DWORD PTR [rax]
    0x21c8b76: mov    DWORD PTR [rsp+0x1c],r14d
    0x21c8b7b: lea    r14,[rsp+0xf0]
    0x21c8b83: mov    r8d,0xffffffff
    0x21c8b89: mov    rdi,r14
    0x21c8b8c: mov    rsi,r15
    0x21c8b8f: mov    rbp,QWORD PTR [rsp+0x38]
    0x21c8b94: mov    rcx,rbp
    0x21c8b97: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c8b9c: lea    r15,[rsp+0xe0]
    0x21c8ba4: mov    rdi,r15
    0x21c8ba7: mov    QWORD PTR [rsp+0x80],rbx
    0x21c8baf: mov    rsi,rbx
    0x21c8bb2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c8bb7: lea    rdi,[rsp+0x40]
    0x21c8bbc: mov    rsi,r14
    0x21c8bbf: mov    ebx,DWORD PTR [rsp+0x1c]
    0x21c8bc3: mov    rdx,r15
    0x21c8bc6: mov    r15,rbp
    0x21c8bc9: mov    ecx,DWORD PTR [rsp+0x2c]
    0x21c8bcd: mov    r8d,DWORD PTR [rsp+0x130]
    0x21c8bd5: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c8bda: mov    rdi,r15
    0x21c8bdd: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c8be2: mov    rdi,rax
    0x21c8be5: mov    r14d,r12d
    0x21c8be8: mov    esi,r12d
    0x21c8beb: call   1f90680 <GameCore::Player::Resources::IsBannedResource(GameCore::ResourceTypes) const@plt>
    0x21c8bf0: test   ebx,ebx
    0x21c8bf2: jle    21c8d3e
    0x21c8bf8: test   eax,eax
    0x21c8bfa: je     21c8d3e
    0x21c8c00: lea    rdi,[rsp+0x10]
    0x21c8c05: xor    esi,esi
    0x21c8c07: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c8c0c: mov    rbp,r13
    0x21c8c0f: jmp    21c948b
    0x21c8c14: xor    esi,esi
    0x21c8c16: mov    rdi,rbp
    0x21c8c19: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8c1e: mov    rax,rbp
    0x21c8c21: jmp    21c94ff
    0x21c8c26: mov    edi,r12d
    0x21c8c29: call   1e2c590 <GameCore::Definition::Utility::IsResourceStrategic(GameCore::ResourceTypes)@plt>
    0x21c8c2e: test   al,al
    0x21c8c30: je     21c8f27
    0x21c8c36: mov    DWORD PTR [rsp+0x44],r12d
    0x21c8c3b: mov    QWORD PTR [rsp+0x80],r15
    0x21c8c43: mov    r15d,DWORD PTR [rsp+0x2c]
    0x21c8c48: cmp    r15d,ebx
    0x21c8c4b: setne  BYTE PTR [rsp+0x1a]
    0x21c8c50: test   ebx,ebx
    0x21c8c52: setne  BYTE PTR [rsp+0x1b]
    0x21c8c57: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x21c8c5c: mov    QWORD PTR [rsp+0x60],rax
    0x21c8c61: mov    r13,QWORD PTR [rsp+0x38]
    0x21c8c66: mov    rdi,r13
    0x21c8c69: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21c8c6e: mov    rdi,rax
    0x21c8c71: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x21c8c76: mov    QWORD PTR [rsp+0x70],rax
    0x21c8c7b: mov    rdi,QWORD PTR [rsp+0x98]
    0x21c8c83: call   1f3a6d0 <GameCore::Definition::Resource::GetStrategicUnitCollection() const@plt>
    0x21c8c88: mov    rbx,rax
    0x21c8c8b: mov    rdi,rbx
    0x21c8c8e: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x21c8c93: mov    r12,rax
    0x21c8c96: mov    rdi,rbx
    0x21c8c99: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x21c8c9e: mov    rbx,rax
    0x21c8ca1: cmp    r12,rbx
    0x21c8ca4: mov    DWORD PTR [rsp+0x1c],r14d
    0x21c8ca9: je     21c8f54
    0x21c8caf: xor    eax,eax
    0x21c8cb1: mov    QWORD PTR [rsp+0x68],rax
    0x21c8cb6: xor    ebp,ebp
    0x21c8cb8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c8cc0: mov    rdi,QWORD PTR [r12]
    0x21c8cc4: test   rdi,rdi
    0x21c8cc7: je     21c8d30
    0x21c8cc9: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21c8cce: mov    edx,0x1
    0x21c8cd3: mov    rdi,QWORD PTR [rsp+0x70]
    0x21c8cd8: mov    esi,eax
    0x21c8cda: call   1efc340 <GameCore::AI::UnitProduction::IsUnitOfConcern(GameCore::UnitTypes, bool) const@plt>
    0x21c8cdf: test   al,al
    0x21c8ce1: je     21c8d30
    0x21c8ce3: mov    rdi,QWORD PTR [r12]
    0x21c8ce7: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x21c8cec: mov    rdi,QWORD PTR [rsp+0x60]
    0x21c8cf1: mov    esi,eax
    0x21c8cf3: call   1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    0x21c8cf8: mov    r14,rax
    0x21c8cfb: mov    al,0x1
    0x21c8cfd: mov    QWORD PTR [rsp+0x68],rax
    0x21c8d02: test   r14,r14
    0x21c8d05: je     21c8d30
    0x21c8d07: mov    rdi,r14
    0x21c8d0a: call   1e205d0 <GameCore::Definition::Unit_XP2::GetResourceCost() const@plt>
    0x21c8d0f: mov    r13d,eax
    0x21c8d12: mov    rdi,r14
    0x21c8d15: call   1e21900 <GameCore::Definition::Unit_XP2::GetResourceMaintenanceAmount() const@plt>
    0x21c8d1a: lea    eax,[rax+rax*4]
    0x21c8d1d: lea    eax,[r13+rax*2+0x0]
    0x21c8d22: cmp    eax,ebp
    0x21c8d24: cmovge ebp,eax
    0x21c8d27: nop    WORD PTR [rax+rax*1+0x0]
    0x21c8d30: add    r12,0x8
    0x21c8d34: cmp    rbx,r12
    0x21c8d37: jne    21c8cc0
    0x21c8d39: jmp    21c8f5d
    0x21c8d3e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21c8d43: mov    rdi,rax
    0x21c8d46: call   1e58d00 <GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() const@plt>
    0x21c8d4b: test   eax,eax
    0x21c8d4d: mov    rbp,r13
    0x21c8d50: je     21c9083
    0x21c8d56: mov    rdi,r15
    0x21c8d59: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21c8d5e: test   al,al
    0x21c8d60: jne    21c8d72
    0x21c8d62: mov    rdi,r15
    0x21c8d65: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x21c8d6a: test   al,al
    0x21c8d6c: je     21c9465
    0x21c8d72: mov    rdi,r15
    0x21c8d75: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21c8d7a: mov    r12d,eax
    0x21c8d7d: lea    ebx,[r12+0x1]
    0x21c8d82: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21c8d87: mov    rdi,rax
    0x21c8d8a: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x21c8d8f: mov    ebp,eax
    0x21c8d91: add    ebp,0xffffffff
    0x21c8d94: cmp    ebp,ebx
    0x21c8d96: cmovg  ebp,ebx
    0x21c8d99: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c8d9e: mov    rdi,rax
    0x21c8da1: mov    ebx,r14d
    0x21c8da4: mov    esi,ebx
    0x21c8da6: mov    edx,r12d
    0x21c8da9: call   1f5bab0 <GameCore::Rules::Economic::Instance::GetHappinessInEra(GameCore::ResourceTypes, GameCore::EraTypes)@plt>
    0x21c8dae: mov    r14d,eax
    0x21c8db1: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c8db6: mov    rdi,rax
    0x21c8db9: mov    esi,ebx
    0x21c8dbb: mov    edx,ebp
    0x21c8dbd: call   1f5bab0 <GameCore::Rules::Economic::Instance::GetHappinessInEra(GameCore::ResourceTypes, GameCore::EraTypes)@plt>
    0x21c8dc2: mov    r13d,eax
    0x21c8dc5: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c8dca: cmp    r14d,r13d
    0x21c8dcd: cmovg  ebp,r12d
    0x21c8dd1: mov    rdi,rax
    0x21c8dd4: mov    esi,ebx
    0x21c8dd6: mov    edx,ebp
    0x21c8dd8: call   1f5bab0 <GameCore::Rules::Economic::Instance::GetHappinessInEra(GameCore::ResourceTypes, GameCore::EraTypes)@plt>
    0x21c8ddd: mov    rbx,r15
    0x21c8de0: xor    r15d,r15d
    0x21c8de3: test   eax,eax
    0x21c8de5: cmovns r15d,eax
    0x21c8de9: lea    rdi,[rsp+0x48]
    0x21c8dee: call   21d3900 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x21c8df3: mov    rdi,rbx
    0x21c8df6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c8dfb: mov    rdi,rax
    0x21c8dfe: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x21c8e03: mov    esi,eax
    0x21c8e05: lea    rdi,[rsp+0x48]
    0x21c8e0a: call   21d3930 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)>
    0x21c8e0f: mov    rdi,QWORD PTR [rsp+0x38]
    0x21c8e14: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c8e19: mov    rdi,rax
    0x21c8e1c: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21c8e21: mov    rbx,rax
    0x21c8e24: mov    rdi,rbx
    0x21c8e27: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21c8e2c: mov    QWORD PTR [rsp+0x20],rax
    0x21c8e31: mov    rdi,rbx
    0x21c8e34: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21c8e39: mov    QWORD PTR [rsp+0x78],rax
    0x21c8e3e: lea    rdi,[rsp+0x20]
    0x21c8e43: lea    rsi,[rsp+0x78]
    0x21c8e48: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c8e4d: test   al,al
    0x21c8e4f: je     21c8ed8
    0x21c8e55: lea    r14,[rsp+0x20]
    0x21c8e5a: lea    r13,[rsp+0x48]
    0x21c8e5f: mov    rdi,r14
    0x21c8e62: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c8e67: mov    rbx,rax
    0x21c8e6a: mov    rdi,r13
    0x21c8e6d: call   21d3950 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::push_back()>
    0x21c8e72: mov    rdi,rbx
    0x21c8e75: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x21c8e7a: mov    ebp,eax
    0x21c8e7c: mov    rdi,r13
    0x21c8e7f: call   21d3970 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::back()>
    0x21c8e84: mov    DWORD PTR [rax],ebp
    0x21c8e86: mov    rdi,rbx
    0x21c8e89: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21c8e8e: mov    rdi,rax
    0x21c8e91: call   1fb87b0 <GameCore::City::Growth::GetAmenities() const@plt>
    0x21c8e96: mov    ebp,eax
    0x21c8e98: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21c8e9d: mov    r12,rax
    0x21c8ea0: mov    rdi,rbx
    0x21c8ea3: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21c8ea8: mov    rdi,r12
    0x21c8eab: mov    esi,eax
    0x21c8ead: call   1ecea80 <GameCore::Rules::Economic::Instance::GetAmenitiesNeeded(int)@plt>
    0x21c8eb2: sub    ebp,eax
    0x21c8eb4: mov    rdi,r13
    0x21c8eb7: call   21d3970 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::back()>
    0x21c8ebc: mov    DWORD PTR [rax+0x4],ebp
    0x21c8ebf: mov    rdi,r14
    0x21c8ec2: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c8ec7: mov    rdi,r14
    0x21c8eca: lea    rsi,[rsp+0x78]
    0x21c8ecf: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c8ed4: test   al,al
    0x21c8ed6: jne    21c8e5f
    0x21c8ed8: lea    rbx,[rsp+0x48]
    0x21c8edd: mov    rdi,rbx
    0x21c8ee0: call   21d39a0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x21c8ee5: mov    rbp,rax
    0x21c8ee8: mov    rdi,rbx
    0x21c8eeb: call   21d39b0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x21c8ef0: mov    rdi,rbp
    0x21c8ef3: mov    rsi,rax
    0x21c8ef6: call   21d3990 <void ASL::StdLib::Sort::sort<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus*, GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::$_8>(GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus*, GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus*, GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::$_8)>
    0x21c8efb: mov    rdi,rbx
    0x21c8efe: call   21d39d0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::size() const>
    0x21c8f03: mov    ebx,eax
    0x21c8f05: cmp    DWORD PTR [rsp+0x1c],0x0
    0x21c8f0a: js     21c93b5
    0x21c8f10: cmp    ebx,r15d
    0x21c8f13: cmovle r15d,ebx
    0x21c8f17: xor    ebx,ebx
    0x21c8f19: cmp    ebx,r15d
    0x21c8f1c: jl     21c93d3
    0x21c8f22: jmp    21c9456
    0x21c8f27: mov    edi,r12d
    0x21c8f2a: call   1f425b0 <GameCore::Definition::Utility::IsResourceArtifact(GameCore::ResourceTypes)@plt>
    0x21c8f2f: test   al,al
    0x21c8f31: jne    21c8f43
    0x21c8f33: mov    edi,r12d
    0x21c8f36: call   1f9b440 <GameCore::Definition::Utility::IsResourceLeyline(GameCore::ResourceTypes)@plt>
    0x21c8f3b: test   al,al
    0x21c8f3d: je     21c90be
    0x21c8f43: lea    rdi,[rsp+0x8]
    0x21c8f48: xor    esi,esi
    0x21c8f4a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21c8f4f: jmp    21c94c6
    0x21c8f54: xor    ebp,ebp
    0x21c8f56: xor    eax,eax
    0x21c8f58: mov    QWORD PTR [rsp+0x68],rax
    0x21c8f5d: mov    QWORD PTR [rsp+0x70],rbp
    0x21c8f62: mov    edx,0x1
    0x21c8f67: mov    rbp,QWORD PTR [rsp+0x90]
    0x21c8f6f: mov    rdi,rbp
    0x21c8f72: mov    ebx,DWORD PTR [rsp+0x44]
    0x21c8f76: mov    esi,ebx
    0x21c8f78: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x21c8f7d: mov    DWORD PTR [rsp+0x60],eax
    0x21c8f81: lea    r14,[rsp+0xd0]
    0x21c8f89: mov    rdi,r14
    0x21c8f8c: mov    rsi,rbp
    0x21c8f8f: mov    edx,ebx
    0x21c8f91: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c8f96: lea    r13,[rsp+0x48]
    0x21c8f9b: mov    rdi,r13
    0x21c8f9e: mov    rsi,rbp
    0x21c8fa1: mov    edx,ebx
    0x21c8fa3: call   1e9de50 <GameCore::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c8fa8: lea    r12,[rsp+0xc8]
    0x21c8fb0: mov    rdi,r12
    0x21c8fb3: mov    rsi,r14
    0x21c8fb6: mov    rdx,r13
    0x21c8fb9: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c8fbe: lea    rbx,[rsp+0x20]
    0x21c8fc3: xor    esi,esi
    0x21c8fc5: mov    rdi,rbx
    0x21c8fc8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c8fcd: mov    rdi,r12
    0x21c8fd0: mov    rsi,rbx
    0x21c8fd3: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c8fd8: test   al,al
    0x21c8fda: je     21c9069
    0x21c8fe0: mov    r14d,DWORD PTR [rsp+0x60]
    0x21c8fe5: cvtsi2ss xmm0,r14d
    0x21c8fea: mov    r13,QWORD PTR [rsp+0x70]
    0x21c8fef: cvtsi2ss xmm1,r13d
    0x21c8ff4: mulss  xmm1,DWORD PTR [rip+0xc33358]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c8ffc: ucomiss xmm1,xmm0
    0x21c8fff: jbe    21c90d5
    0x21c9005: lea    rdi,[rsp+0x88]
    0x21c900d: mov    rbp,QWORD PTR [rsp+0x90]
    0x21c9015: mov    rsi,rbp
    0x21c9018: mov    ebx,DWORD PTR [rsp+0x44]
    0x21c901c: mov    edx,ebx
    0x21c901e: call   1e9de50 <GameCore::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c9023: lea    r15,[rsp+0x20]
    0x21c9028: mov    rdi,r15
    0x21c902b: mov    rsi,rbp
    0x21c902e: mov    edx,ebx
    0x21c9030: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x21c9035: lea    rbx,[rsp+0x48]
    0x21c903a: mov    rdi,rbx
    0x21c903d: lea    rsi,[rsp+0x88]
    0x21c9045: mov    rdx,r15
    0x21c9048: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c904d: mov    rdi,rbx
    0x21c9050: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21c9055: cmp    r13d,eax
    0x21c9058: cmovl  r13d,eax
    0x21c905c: mov    dl,0x1
    0x21c905e: lea    rbp,[rsp+0x8]
    0x21c9063: mov    ebx,DWORD PTR [rsp+0x1c]
    0x21c9067: jmp    21c90e3
    0x21c9069: lea    rbp,[rsp+0x8]
    0x21c906e: mov    ebx,DWORD PTR [rsp+0x1c]
    0x21c9072: mov    r13,QWORD PTR [rsp+0x70]
    0x21c9077: mov    rdx,QWORD PTR [rsp+0x68]
    0x21c907c: mov    r14d,DWORD PTR [rsp+0x60]
    0x21c9081: jmp    21c90e3
    0x21c9083: test   ebx,ebx
    0x21c9085: jle    21c9354
    0x21c908b: lea    rbx,[rsp+0x48]
    0x21c9090: xor    esi,esi
    0x21c9092: mov    rdi,rbx
    0x21c9095: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c909a: lea    rdi,[rsp+0x30]
    0x21c909f: mov    rsi,rbx
    0x21c90a2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c90a7: test   al,al
    0x21c90a9: je     21c8d56
    0x21c90af: lea    rdi,[rsp+0x10]
    0x21c90b4: lea    rsi,[rsp+0x40]
    0x21c90b9: jmp    21c9486
    0x21c90be: xor    esi,esi
    0x21c90c0: mov    rbx,QWORD PTR [rsp+0xa0]
    0x21c90c8: mov    rdi,rbx
    0x21c90cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c90d0: jmp    21c94fc
    0x21c90d5: lea    rbp,[rsp+0x8]
    0x21c90da: mov    ebx,DWORD PTR [rsp+0x1c]
    0x21c90de: mov    rdx,QWORD PTR [rsp+0x68]
    0x21c90e3: lea    eax,[r13+r13*1+0x0]
    0x21c90e8: sub    eax,r14d
    0x21c90eb: jle    21c910f
    0x21c90ed: test   ebx,ebx
    0x21c90ef: jg     21c910f
    0x21c90f1: mov    cl,BYTE PTR [rsp+0x1b]
    0x21c90f5: and    cl,BYTE PTR [rsp+0x1a]
    0x21c90f9: xor    cl,0x1
    0x21c90fc: je     21c910f
    0x21c90fe: mov    rsi,QWORD PTR [rip+0x1943283]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c9105: lea    rdi,[rsp+0x8]
    0x21c910a: jmp    21c94c1
    0x21c910f: test   ebx,ebx
    0x21c9111: jle    21c911f
    0x21c9113: cmp    eax,ebx
    0x21c9115: cmovle ebx,eax
    0x21c9118: xor    eax,eax
    0x21c911a: test   ebx,ebx
    0x21c911c: cmovs  ebx,eax
    0x21c911f: test   dl,0x1
    0x21c9122: je     21c94c6
    0x21c9128: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21c912d: mov    rbp,rax
    0x21c9130: mov    rdi,QWORD PTR [rsp+0x38]
    0x21c9135: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21c913a: mov    rdi,rbp
    0x21c913d: mov    esi,eax
    0x21c913f: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21c9144: mov    rdi,rax
    0x21c9147: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21c914c: lea    eax,[rax+rax*4]
    0x21c914f: lea    esi,[rax+rax*4]
    0x21c9152: lea    rdi,[rsp+0x48]
    0x21c9157: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c915c: test   r13d,r13d
    0x21c915f: jle    21c917e
    0x21c9161: lea    rbp,[rsp+0x20]
    0x21c9166: mov    rdi,rbp
    0x21c9169: mov    esi,r13d
    0x21c916c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9171: lea    rdi,[rsp+0x48]
    0x21c9176: mov    rsi,rbp
    0x21c9179: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21c917e: test   r14d,r14d
    0x21c9181: jne    21c91a2
    0x21c9183: lea    rbp,[rsp+0x20]
    0x21c9188: mov    esi,0x2
    0x21c918d: mov    rdi,rbp
    0x21c9190: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9195: lea    rdi,[rsp+0x48]
    0x21c919a: mov    rsi,rbp
    0x21c919d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c91a2: mov    eax,DWORD PTR [rsp+0x130]
    0x21c91a9: mov    ecx,eax
    0x21c91ab: test   ecx,ecx
    0x21c91ad: setne  al
    0x21c91b0: cmp    DWORD PTR [rsp+0x2c],ecx
    0x21c91b4: setne  cl
    0x21c91b7: test   ebx,ebx
    0x21c91b9: jle    21c91ff
    0x21c91bb: and    al,cl
    0x21c91bd: jne    21c91ff
    0x21c91bf: mov    r15,QWORD PTR [rsp+0x38]
    0x21c91c4: mov    rdi,r15
    0x21c91c7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c91cc: mov    rdi,rax
    0x21c91cf: mov    r14d,DWORD PTR [rsp+0x44]
    0x21c91d4: mov    esi,r14d
    0x21c91d7: call   1f60be0 <GameCore::Player::Resources::GetResourceStockpileCap(GameCore::ResourceTypes) const@plt>
    0x21c91dc: mov    ebp,eax
    0x21c91de: mov    rdi,r15
    0x21c91e1: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21c91e6: xor    edx,edx
    0x21c91e8: mov    ecx,0x1
    0x21c91ed: mov    rdi,rax
    0x21c91f0: mov    esi,r14d
    0x21c91f3: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x21c91f8: sub    ebp,eax
    0x21c91fa: cmp    ebp,ebx
    0x21c91fc: cmovle ebx,ebp
    0x21c91ff: mov    rdi,QWORD PTR [rsp+0x98]
    0x21c9207: call   1f0d4f0 <GameCore::Definition::Resource::GetResourceProjectCollection() const@plt>
    0x21c920c: mov    rdi,rax
    0x21c920f: call   1fa94b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::GetCount() const@plt>
    0x21c9214: test   eax,eax
    0x21c9216: je     21c9237
    0x21c9218: lea    rbp,[rsp+0x20]
    0x21c921d: mov    esi,0x32
    0x21c9222: mov    rdi,rbp
    0x21c9225: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c922a: lea    rdi,[rsp+0x48]
    0x21c922f: mov    rsi,rbp
    0x21c9232: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9237: lea    rbp,[rsp+0x20]
    0x21c923c: mov    rdi,rbp
    0x21c923f: mov    esi,r13d
    0x21c9242: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9247: lea    rdi,[rsp+0x30]
    0x21c924c: mov    rsi,rbp
    0x21c924f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c9254: test   al,al
    0x21c9256: je     21c92cd
    0x21c9258: mov    r12,r13
    0x21c925b: lea    r13,[rsp+0x8]
    0x21c9260: lea    rbp,[rsp+0x78]
    0x21c9265: mov    rdi,rbp
    0x21c9268: mov    r15d,ebx
    0x21c926b: mov    esi,ebx
    0x21c926d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9272: lea    r14,[rsp+0xc0]
    0x21c927a: lea    rsi,[rsp+0x30]
    0x21c927f: mov    rdi,r14
    0x21c9282: mov    rdx,rbp
    0x21c9285: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21c928a: lea    rbx,[rsp+0x10]
    0x21c928f: mov    rdi,rbx
    0x21c9292: mov    esi,r12d
    0x21c9295: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c929a: mov    rdi,r14
    0x21c929d: mov    rsi,rbx
    0x21c92a0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c92a5: test   al,al
    0x21c92a7: je     21c92d5
    0x21c92a9: lea    rbx,[rsp+0x20]
    0x21c92ae: movss  xmm0,DWORD PTR [rip+0xc33092]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21c92b6: mov    rdi,rbx
    0x21c92b9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c92be: lea    rdi,[rsp+0x48]
    0x21c92c3: mov    rsi,rbx
    0x21c92c6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c92cb: jmp    21c92d5
    0x21c92cd: mov    r15d,ebx
    0x21c92d0: lea    r13,[rsp+0x8]
    0x21c92d5: lea    rbx,[rsp+0xb8]
    0x21c92dd: lea    rsi,[rsp+0x48]
    0x21c92e2: mov    rdi,rbx
    0x21c92e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c92ea: lea    rbp,[rsp+0xb0]
    0x21c92f2: mov    rdi,rbp
    0x21c92f5: mov    rsi,QWORD PTR [rsp+0x80]
    0x21c92fd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c9302: lea    r14,[rsp+0xa8]
    0x21c930a: mov    rdi,r14
    0x21c930d: mov    rsi,rbx
    0x21c9310: mov    rdx,rbp
    0x21c9313: mov    ecx,DWORD PTR [rsp+0x2c]
    0x21c9317: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21c931c: lea    rbx,[rsp+0x78]
    0x21c9321: mov    rdi,rbx
    0x21c9324: mov    esi,r15d
    0x21c9327: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c932c: lea    rbp,[rsp+0x20]
    0x21c9331: mov    rdi,rbp
    0x21c9334: mov    rsi,r14
    0x21c9337: mov    rdx,rbx
    0x21c933a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c933f: lea    rdi,[rsp+0x8]
    0x21c9344: mov    rsi,rbp
    0x21c9347: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c934c: mov    rbp,r13
    0x21c934f: jmp    21c94c6
    0x21c9354: jns    21c8d56
    0x21c935a: lea    rbx,[rsp+0x48]
    0x21c935f: mov    esi,0x1
    0x21c9364: mov    rdi,rbx
    0x21c9367: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c936c: lea    rdi,[rsp+0x30]
    0x21c9371: mov    rsi,rbx
    0x21c9374: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c9379: test   al,al
    0x21c937b: je     21c8d56
    0x21c9381: lea    r14,[rsp+0x10]
    0x21c9386: lea    rsi,[rsp+0x40]
    0x21c938b: mov    rdi,r14
    0x21c938e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c9393: lea    rbx,[rsp+0x48]
    0x21c9398: mov    esi,0xffffffff
    0x21c939d: mov    rdi,rbx
    0x21c93a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c93a5: mov    rdi,r14
    0x21c93a8: mov    rsi,rbx
    0x21c93ab: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c93b0: jmp    21c948b
    0x21c93b5: xor    eax,eax
    0x21c93b7: sub    ebx,r15d
    0x21c93ba: cmovl  ebx,eax
    0x21c93bd: lea    rdi,[rsp+0x48]
    0x21c93c2: call   21d39d0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::size() const>
    0x21c93c7: mov    r15d,eax
    0x21c93ca: cmp    ebx,r15d
    0x21c93cd: jge    21c9456
    0x21c93d3: mov    ebx,ebx
    0x21c93d5: lea    r14,[rsp+0xd8]
    0x21c93dd: lea    r12,[rsp+0x20]
    0x21c93e2: mov    rdi,QWORD PTR [rsp+0x38]
    0x21c93e7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c93ec: mov    rbp,rax
    0x21c93ef: lea    rdi,[rsp+0x48]
    0x21c93f4: mov    rsi,rbx
    0x21c93f7: call   21d39e0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x21c93fc: mov    esi,DWORD PTR [rax]
    0x21c93fe: mov    rdi,rbp
    0x21c9401: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x21c9406: mov    r13,rax
    0x21c9409: mov    rdi,r14
    0x21c940c: mov    rsi,QWORD PTR [rsp+0x80]
    0x21c9414: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c9419: mov    eax,DWORD PTR [rsp+0x130]
    0x21c9420: mov    DWORD PTR [rsp],eax
    0x21c9423: mov    ecx,0x1
    0x21c9428: mov    rdi,r12
    0x21c942b: mov    rsi,QWORD PTR [rsp+0x38]
    0x21c9430: mov    rdx,r13
    0x21c9433: mov    r8,r14
    0x21c9436: mov    r9d,DWORD PTR [rsp+0x2c]
    0x21c943b: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x21c9440: lea    rdi,[rsp+0x10]
    0x21c9445: mov    rsi,r12
    0x21c9448: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c944d: add    rbx,0x1
    0x21c9451: cmp    r15d,ebx
    0x21c9454: jg     21c93e2
    0x21c9456: lea    rdi,[rsp+0x48]
    0x21c945b: call   21d39f0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x21c9460: lea    rbp,[rsp+0x8]
    0x21c9465: lea    r14,[rsp+0x10]
    0x21c946a: mov    rdi,r14
    0x21c946d: lea    rbx,[rsp+0x40]
    0x21c9472: mov    rsi,rbx
    0x21c9475: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c947a: test   al,al
    0x21c947c: cmove  rbx,r14
    0x21c9480: mov    rdi,r14
    0x21c9483: mov    rsi,rbx
    0x21c9486: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c948b: lea    rsi,[rsp+0x10]
    0x21c9490: mov    rdi,rbp
    0x21c9493: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9498: lea    rbx,[rsp+0x48]
    0x21c949d: mov    esi,0xc8
    0x21c94a2: mov    rdi,rbx
    0x21c94a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c94aa: mov    rdi,rbx
    0x21c94ad: mov    rsi,rbp
    0x21c94b0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c94b5: test   al,al
    0x21c94b7: cmove  rbx,rbp
    0x21c94bb: mov    rdi,rbp
    0x21c94be: mov    rsi,rbx
    0x21c94c1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c94c6: lea    rbx,[rsp+0x48]
    0x21c94cb: mov    esi,0x320
    0x21c94d0: mov    rdi,rbx
    0x21c94d3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c94d8: mov    rdi,rbx
    0x21c94db: mov    rsi,rbp
    0x21c94de: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c94e3: test   al,al
    0x21c94e5: cmovne rbp,rbx
    0x21c94e9: mov    rbx,QWORD PTR [rsp+0xa0]
    0x21c94f1: mov    rdi,rbx
    0x21c94f4: mov    rsi,rbp
    0x21c94f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c94fc: mov    rax,rbx
    0x21c94ff: add    rsp,0xf8
    0x21c9506: pop    rbx
    0x21c9507: pop    r12
    0x21c9509: pop    r13
    0x21c950b: pop    r14
    0x21c950d: pop    r15
    0x21c950f: pop    rbp
    0x21c9510: ret
    0x21c9511: jmp    21c951b
    0x21c9513: jmp    21c951b
    0x21c9515: jmp    21c951b
    0x21c9517: jmp    21c951b
    0x21c9519: jmp    21c951b
    0x21c951b: mov    rbx,rax
    0x21c951e: lea    rdi,[rsp+0x48]
    0x21c9523: call   21d39f0 <Types::Vector<GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)::CityHappinessSurplus, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x21c9528: mov    rdi,rbx
    0x21c952b: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (resource == -1) return {};
    const auto& definition = resources.at(resource);
    const auto& stock = required(player.GetResources());
    const auto available = q8(stock.GetAvailableResourceAmount(resource, true));
    using GameCore::Context::Globals;
    if (definition.class_name == "RESOURCECLASS_LUXURY") {
        const auto base = NormalizePseudoYields({q8(1)}, PseudoYieldIndex("PSEUDOYIELD_RESOURCE_LUXURY"),
                                                &player, -1);
        const auto stream = DiscountTimedIncomeStream(base, discountRate, startTurn, endTurn).raw;
        if (stock.IsBannedResource(resource) && addResource > 0) return {};
        const auto* parameters = Globals::GetParameters();
        if (!parameters || !parameters->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) {
            if (addResource < 0 && available > q8(1)) return {std::min(q8(200), multiply(stream, -1))};
            if (addResource > 0 && available > 0) return {std::min(q8(200), stream)};
        }
        // The city happiness comparison also has the stream as its lower bound.
        return {std::clamp(stream, 0, q8(200))};
    }
    if (definition.class_name != "RESOURCECLASS_STRATEGIC") return {};

    Index need = 0;
    bool concerned = false;
    const auto* production = player.grand_strategic_ai ? &player.GetGrandStrategicAI().GetUnitProduction() : nullptr;
    for (const auto* unit : definition.GetStrategicUnitCollection()) {
        if (!unit || !production || !production->IsUnitOfConcern(
                static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), true)) continue;
        if (!Globals::GetContext() || !Globals::GetDefinitions())
            throw std::invalid_argument("missing strategic unit definitions");
        concerned = true;
        const auto* xp2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
        if (xp2) need = std::max(need, add(xp2->GetResourceCost(), multiply(10, xp2->GetResourceMaintenanceAmount())));
    }
    const Index amount = stock.GetAvailableResourceAmount(resource, true);
    if (const auto* units = player.active_upkeep()->unit_activation) {
        const auto accumulation = stock.GetResourceAccumulationPerTurn(resource);
        const auto demand = stock.GetUnitResourceDemandPerTurn(resource, *units);
        if (add(accumulation, multiply(demand, -1)) < 0 && need * 0.5f > amount) {
            need = std::max(need, FixedPointT<8>::AsInt(add(demand, multiply(accumulation, -1))));
            concerned = true;
        }
    }
    const auto shortage = add(multiply(2, need), multiply(amount, -1));
    const bool immediate = !endTurn || startTurn == endTurn;
    if (shortage > 0 && addResource <= 0 && immediate) return {q8(-9999)};
    if (addResource > 0) addResource = std::max(0, std::min(addResource, shortage));
    if (!concerned) return {};

    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing strategic era definitions");
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(player.GetEra());
    Index price = q8(multiply(25, required(era).GetChronologyIndex()));
    if (need > 0) price = static_cast<Index>(std::int64_t{price} * 256 / q8(need));
    if (!amount) price = multiply_q8(price, q8(2));
    if (addResource > 0 && immediate) {
        const auto room = add(stock.GetResourceStockpileCap(resource),
            multiply(-1, stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true)));
        addResource = std::min(addResource, room);
    }
    if (definition.GetResourceProjectCollection().GetCount()) price = add(price, q8(50));
    if (available > q8(need) && add(available, q8(addResource)) < q8(need))
        price = multiply_q8(price, FixedPointT<8>::FromFloat(1.5f));
    const auto discounted = DiscountFixedAmount({price}, discountRate, startTurn);
    return {std::min(q8(800), multiply_q8(discounted.raw, q8(addResource)))};
}

// XP2 pending 0x21c9530
GameCore::FixedPoint ValueManager::Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0>> & policies, const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>> & govts, const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & policyMods, const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & govtMods, const ModList * mods) {
    /* XP2 assembly
    0x21c9530: push   rbp
    0x21c9531: push   r15
    0x21c9533: push   r14
    0x21c9535: push   r13
    0x21c9537: push   r12
    0x21c9539: push   rbx
    0x21c953a: sub    rsp,0x208
    0x21c9541: mov    r12,r9
    0x21c9544: mov    r13d,r8d
    0x21c9547: mov    rbp,rdx
    0x21c954a: mov    DWORD PTR [rsp+0x3c],esi
    0x21c954e: mov    rbx,rdi
    0x21c9551: cmp    ecx,r13d
    0x21c9554: jge    21c9630
    0x21c955a: mov    QWORD PTR [rsp+0x78],rbx
    0x21c955f: lea    rbx,[rsp+0x118]
    0x21c9567: mov    esi,0x1
    0x21c956c: mov    rdi,rbx
    0x21c956f: mov    r15d,ecx
    0x21c9572: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9577: mov    rax,QWORD PTR [rip+0x194064a]        # 3b09bc8 <GameCore::PSEUDOYIELD_CIVIC-0xf6b9c>
    0x21c957e: mov    edx,DWORD PTR [rax]
    0x21c9580: lea    r14,[rsp+0x120]
    0x21c9588: mov    r8d,0xffffffff
    0x21c958e: mov    rdi,r14
    0x21c9591: mov    rsi,rbx
    0x21c9594: mov    rcx,r12
    0x21c9597: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c959c: lea    rbx,[rsp+0x110]
    0x21c95a4: mov    rdi,rbx
    0x21c95a7: mov    QWORD PTR [rsp+0x40],rbp
    0x21c95ac: mov    rsi,rbp
    0x21c95af: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c95b4: lea    rdi,[rsp+0x10]
    0x21c95b9: mov    rsi,r14
    0x21c95bc: mov    r14,QWORD PTR [rsp+0x248]
    0x21c95c4: mov    rdx,rbx
    0x21c95c7: mov    DWORD PTR [rsp+0x30],r15d
    0x21c95cc: mov    ecx,r15d
    0x21c95cf: mov    DWORD PTR [rsp+0x34],r13d
    0x21c95d4: mov    r8d,r13d
    0x21c95d7: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c95dc: mov    rdi,r12
    0x21c95df: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21c95e4: mov    rbx,rax
    0x21c95e7: mov    rdi,r12
    0x21c95ea: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c95ef: mov    rbp,rax
    0x21c95f2: mov    rdi,r14
    0x21c95f5: call   1f5e5e0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21c95fa: test   eax,eax
    0x21c95fc: mov    QWORD PTR [rsp+0x20],r12
    0x21c9601: mov    QWORD PTR [rsp+0x50],rbx
    0x21c9606: je     21c971f
    0x21c960c: mov    rdi,rbx
    0x21c960f: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x21c9614: cmp    eax,0xffffffff
    0x21c9617: je     21c9644
    0x21c9619: lea    rdi,[rsp+0x128]
    0x21c9621: mov    r13,rbp
    0x21c9624: mov    rsi,rbp
    0x21c9627: mov    edx,eax
    0x21c9629: call   1f74330 <GameCore::AI::CultureAi::GetValueOfGovt(GameCore::GovernmentTypes) const@plt>
    0x21c962e: jmp    21c9656
    0x21c9630: mov    rsi,QWORD PTR [rip+0x1942d51]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21c9637: mov    rdi,rbx
    0x21c963a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c963f: jmp    21ca06b
    0x21c9644: mov    r13,rbp
    0x21c9647: lea    rdi,[rsp+0x128]
    0x21c964f: xor    esi,esi
    0x21c9651: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9656: mov    rdi,r14
    0x21c9659: call   1f39230 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21c965e: mov    rbx,rax
    0x21c9661: mov    rdi,r14
    0x21c9664: call   1e05eb0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21c9669: cmp    rbx,rax
    0x21c966c: mov    r14,r13
    0x21c966f: je     21c971a
    0x21c9675: mov    QWORD PTR [rsp+0x48],rax
    0x21c967a: nop    WORD PTR [rax+rax*1+0x0]
    0x21c9680: mov    edx,DWORD PTR [rbx]
    0x21c9682: lea    r12,[rsp+0x108]
    0x21c968a: mov    rdi,r12
    0x21c968d: mov    rsi,r14
    0x21c9690: call   1f74330 <GameCore::AI::CultureAi::GetValueOfGovt(GameCore::GovernmentTypes) const@plt>
    0x21c9695: lea    r15,[rsp+0x58]
    0x21c969a: mov    rdi,r15
    0x21c969d: mov    rsi,r12
    0x21c96a0: lea    rdx,[rsp+0x128]
    0x21c96a8: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c96ad: mov    edx,DWORD PTR [rbx]
    0x21c96af: lea    r12,[rsp+0x100]
    0x21c96b7: mov    rdi,r12
    0x21c96ba: mov    rsi,r14
    0x21c96bd: call   1f74330 <GameCore::AI::CultureAi::GetValueOfGovt(GameCore::GovernmentTypes) const@plt>
    0x21c96c2: lea    rbp,[rsp+0x28]
    0x21c96c7: mov    rdi,rbp
    0x21c96ca: movss  xmm0,DWORD PTR [rip+0xc32c82]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c96d2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c96d7: lea    r13,[rsp+0x18]
    0x21c96dc: mov    rdi,r13
    0x21c96df: mov    rsi,r12
    0x21c96e2: mov    rdx,rbp
    0x21c96e5: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c96ea: mov    rdi,r15
    0x21c96ed: mov    rsi,r13
    0x21c96f0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c96f5: test   al,al
    0x21c96f7: cmovne r15,r13
    0x21c96fb: lea    rdi,[rsp+0x10]
    0x21c9700: mov    rsi,r15
    0x21c9703: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9708: mov    rax,QWORD PTR [rsp+0x48]
    0x21c970d: add    rbx,0x4
    0x21c9711: cmp    rax,rbx
    0x21c9714: jne    21c9680
    0x21c971a: mov    r12,QWORD PTR [rsp+0x20]
    0x21c971f: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x21c9724: mov    rdi,rax
    0x21c9727: mov    esi,DWORD PTR [rsp+0x3c]
    0x21c972b: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x21c9730: mov    rbx,rax
    0x21c9733: mov    rdi,rbx
    0x21c9736: call   1f505d0 <GameCore::Definition::Civic::GetEraReference() const@plt>
    0x21c973b: test   rax,rax
    0x21c973e: mov    ebp,0xffffffff
    0x21c9743: je     21c9757
    0x21c9745: mov    rdi,rbx
    0x21c9748: call   1f505d0 <GameCore::Definition::Civic::GetEraReference() const@plt>
    0x21c974d: mov    rdi,rax
    0x21c9750: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x21c9755: mov    ebp,eax
    0x21c9757: mov    rdi,r12
    0x21c975a: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x21c975f: mov    rdi,rax
    0x21c9762: call   1e76e80 <GameCore::Player::Eras::GetGameEra() const@plt>
    0x21c9767: sub    eax,ebp
    0x21c9769: jle    21c978c
    0x21c976b: lea    r14,[rsp+0x128]
    0x21c9773: mov    rdi,r14
    0x21c9776: mov    esi,eax
    0x21c9778: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c977d: lea    rdi,[rsp+0x10]
    0x21c9782: mov    rsi,r14
    0x21c9785: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21c978a: jmp    21c97ea
    0x21c978c: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21c9791: mov    r14,rax
    0x21c9794: mov    rdi,r12
    0x21c9797: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c979c: mov    rdi,r14
    0x21c979f: mov    esi,eax
    0x21c97a1: call   1eef810 <GameCore::Game::Eras::GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes) const@plt>
    0x21c97a6: lea    r14,[rsp+0xf8]
    0x21c97ae: mov    rdi,r14
    0x21c97b1: mov    esi,eax
    0x21c97b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c97b8: mov    rax,QWORD PTR [rip+0x1956ef9]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21c97bf: mov    edx,DWORD PTR [rax]
    0x21c97c1: lea    r15,[rsp+0x128]
    0x21c97c9: mov    r8d,0xffffffff
    0x21c97cf: mov    rdi,r15
    0x21c97d2: mov    rsi,r14
    0x21c97d5: mov    rcx,r12
    0x21c97d8: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c97dd: lea    rdi,[rsp+0x10]
    0x21c97e2: mov    rsi,r15
    0x21c97e5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c97ea: mov    QWORD PTR [rsp+0x70],rbx
    0x21c97ef: mov    rdi,rbx
    0x21c97f2: call   1f64940 <GameCore::Definition::Civic::GetUnitCollection() const@plt>
    0x21c97f7: mov    rbx,rax
    0x21c97fa: mov    rdi,rbx
    0x21c97fd: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x21c9802: mov    r15,rax
    0x21c9805: mov    rdi,rbx
    0x21c9808: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x21c980d: mov    QWORD PTR [rsp+0x80],rax
    0x21c9815: cmp    r15,rax
    0x21c9818: je     21c9ae5
    0x21c981e: lea    r13,[rsp+0x128]
    0x21c9826: cs nop WORD PTR [rax+rax*1+0x0]
    0x21c9830: mov    rdi,QWORD PTR [r15]
    0x21c9833: test   rdi,rdi
    0x21c9836: je     21c9ad3
    0x21c983c: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21c9841: mov    ebp,eax
    0x21c9843: xor    esi,esi
    0x21c9845: lea    rdi,[rsp+0x18]
    0x21c984a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c984f: mov    rdi,r12
    0x21c9852: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c9857: mov    rdi,rax
    0x21c985a: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21c985f: mov    rbx,rax
    0x21c9862: mov    rdi,rbx
    0x21c9865: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21c986a: mov    QWORD PTR [rsp+0x128],rax
    0x21c9872: mov    rdi,rbx
    0x21c9875: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21c987a: mov    QWORD PTR [rsp+0x58],rax
    0x21c987f: mov    rdi,r13
    0x21c9882: lea    rsi,[rsp+0x58]
    0x21c9887: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c988c: test   al,al
    0x21c988e: mov    DWORD PTR [rsp+0x48],ebp
    0x21c9892: je     21c996e
    0x21c9898: xor    r14d,r14d
    0x21c989b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c98a0: mov    rdi,r13
    0x21c98a3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21c98a8: mov    rbx,rax
    0x21c98ab: mov    rdi,r12
    0x21c98ae: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c98b3: mov    rdi,rax
    0x21c98b6: mov    esi,ebp
    0x21c98b8: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x21c98bd: test   al,al
    0x21c98bf: je     21c9924
    0x21c98c1: mov    rdi,rbx
    0x21c98c4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21c98c9: mov    rdi,rax
    0x21c98cc: mov    esi,ebp
    0x21c98ce: call   1eae410 <GameCore::City::BuildQueue::IsValidDomainForUnit(GameCore::UnitTypes) const@plt>
    0x21c98d3: test   al,al
    0x21c98d5: je     21c9924
    0x21c98d7: mov    rdi,rbx
    0x21c98da: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21c98df: lea    rbx,[rsp+0x28]
    0x21c98e4: mov    rdi,rbx
    0x21c98e7: mov    rsi,rax
    0x21c98ea: mov    edx,ebp
    0x21c98ec: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x21c98f1: xor    esi,esi
    0x21c98f3: lea    rbp,[rsp+0x38]
    0x21c98f8: mov    rdi,rbp
    0x21c98fb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9900: mov    rdi,rbx
    0x21c9903: mov    rsi,rbp
    0x21c9906: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21c990b: test   al,al
    0x21c990d: je     21c9920
    0x21c990f: add    r14d,0x1
    0x21c9913: lea    rdi,[rsp+0x18]
    0x21c9918: mov    rsi,rbx
    0x21c991b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9920: mov    ebp,DWORD PTR [rsp+0x48]
    0x21c9924: mov    rdi,r13
    0x21c9927: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21c992c: mov    rdi,r13
    0x21c992f: lea    rsi,[rsp+0x58]
    0x21c9934: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21c9939: test   al,al
    0x21c993b: jne    21c98a0
    0x21c9941: test   r14d,r14d
    0x21c9944: jle    21c996e
    0x21c9946: mov    rdi,r13
    0x21c9949: mov    esi,r14d
    0x21c994c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9951: lea    rbx,[rsp+0x18]
    0x21c9956: mov    rdi,rbx
    0x21c9959: mov    rsi,r13
    0x21c995c: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21c9961: lea    rdi,[rsp+0x10]
    0x21c9966: mov    rsi,rbx
    0x21c9969: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c996e: mov    QWORD PTR [rsp+0x88],r15
    0x21c9976: mov    rdi,QWORD PTR [r15]
    0x21c9979: call   1f508c0 <GameCore::Definition::Unit::GetBaseUnitCollection() const@plt>
    0x21c997e: mov    rbx,rax
    0x21c9981: mov    rdi,rbx
    0x21c9984: call   1e9f190 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::begin() const@plt>
    0x21c9989: mov    r14,rax
    0x21c998c: mov    rdi,rbx
    0x21c998f: call   1e6c9b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::end() const@plt>
    0x21c9994: mov    rbx,rax
    0x21c9997: cmp    r14,rbx
    0x21c999a: mov    QWORD PTR [rsp+0x90],rbx
    0x21c99a2: je     21c9ac6
    0x21c99a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c99b0: mov    rdi,QWORD PTR [r14]
    0x21c99b3: test   rdi,rdi
    0x21c99b6: je     21c9ab9
    0x21c99bc: call   1e636e0 <GameCore::Definition::UnitUpgrade::GetUnitReference() const@plt>
    0x21c99c1: mov    rdi,rax
    0x21c99c4: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21c99c9: mov    ebp,eax
    0x21c99cb: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c99d0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c99d5: mov    rdi,rax
    0x21c99d8: mov    esi,ebp
    0x21c99da: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x21c99df: mov    r12d,eax
    0x21c99e2: test   r12d,r12d
    0x21c99e5: jle    21c9ab9
    0x21c99eb: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21c99f0: mov    QWORD PTR [rsp],0x0
    0x21c99f8: xor    r8d,r8d
    0x21c99fb: mov    r9d,0xffffffff
    0x21c9a01: mov    rdi,rax
    0x21c9a04: mov    esi,ebp
    0x21c9a06: mov    edx,DWORD PTR [rsp+0x48]
    0x21c9a0a: mov    rbp,QWORD PTR [rsp+0x20]
    0x21c9a0f: mov    rcx,rbp
    0x21c9a12: call   1e233c0 <GameCore::Rules::Units::Instance::GetUpgradeCost(GameCore::UnitTypes, GameCore::UnitTypes, GameCore::Player::Instance const*, int, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21c9a17: lea    rbx,[rsp+0xf0]
    0x21c9a1f: mov    rdi,rbx
    0x21c9a22: mov    esi,eax
    0x21c9a24: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9a29: mov    rax,QWORD PTR [rip+0x1942fd0]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21c9a30: mov    edx,DWORD PTR [rax]
    0x21c9a32: mov    r15,r13
    0x21c9a35: lea    r13,[rsp+0x28]
    0x21c9a3a: mov    rdi,r13
    0x21c9a3d: mov    rsi,rbx
    0x21c9a40: mov    rcx,rbp
    0x21c9a43: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21c9a48: lea    rbp,[rsp+0x58]
    0x21c9a4d: mov    rdi,rbp
    0x21c9a50: lea    rsi,[rsp+0x18]
    0x21c9a55: mov    rdx,r13
    0x21c9a58: mov    r13,r15
    0x21c9a5b: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c9a60: mov    esi,0x14
    0x21c9a65: lea    rbx,[rsp+0x38]
    0x21c9a6a: mov    rdi,rbx
    0x21c9a6d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9a72: mov    rdi,rbp
    0x21c9a75: mov    rsi,rbx
    0x21c9a78: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c9a7d: test   al,al
    0x21c9a7f: cmovne rbp,rbx
    0x21c9a83: lea    rbx,[rsp+0xe8]
    0x21c9a8b: mov    rdi,rbx
    0x21c9a8e: mov    esi,r12d
    0x21c9a91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9a96: mov    rdi,r13
    0x21c9a99: mov    rsi,rbp
    0x21c9a9c: mov    rdx,rbx
    0x21c9a9f: mov    rbx,QWORD PTR [rsp+0x90]
    0x21c9aa7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21c9aac: lea    rdi,[rsp+0x10]
    0x21c9ab1: mov    rsi,r13
    0x21c9ab4: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9ab9: add    r14,0x8
    0x21c9abd: cmp    rbx,r14
    0x21c9ac0: jne    21c99b0
    0x21c9ac6: mov    r12,QWORD PTR [rsp+0x20]
    0x21c9acb: mov    r15,QWORD PTR [rsp+0x88]
    0x21c9ad3: add    r15,0x8
    0x21c9ad7: cmp    r15,QWORD PTR [rsp+0x80]
    0x21c9adf: jne    21c9830
    0x21c9ae5: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21c9aea: mov    rbx,rax
    0x21c9aed: mov    rdi,r12
    0x21c9af0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c9af5: mov    edx,0x2
    0x21c9afa: mov    ecx,0x1
    0x21c9aff: xor    r8d,r8d
    0x21c9b02: mov    rdi,rbx
    0x21c9b05: mov    esi,eax
    0x21c9b07: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21c9b0c: test   al,al
    0x21c9b0e: jne    21c9b77
    0x21c9b10: mov    rdi,r12
    0x21c9b13: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c9b18: mov    esi,0x1
    0x21c9b1d: mov    edx,0x1
    0x21c9b22: mov    rdi,rax
    0x21c9b25: call   1e7ce50 <GameCore::Player::Units::GetCorpsArmyUnlockCivic(bool, bool) const@plt>
    0x21c9b2a: cmp    eax,DWORD PTR [rsp+0x3c]
    0x21c9b2e: jne    21c9b77
    0x21c9b30: lea    r14,[rsp+0xe0]
    0x21c9b38: mov    esi,0x64
    0x21c9b3d: mov    rdi,r14
    0x21c9b40: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9b45: mov    rax,QWORD PTR [rip+0x193ef7c]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21c9b4c: mov    edx,DWORD PTR [rax]
    0x21c9b4e: lea    rbx,[rsp+0x128]
    0x21c9b56: mov    r8d,0xffffffff
    0x21c9b5c: mov    rdi,rbx
    0x21c9b5f: mov    rsi,r14
    0x21c9b62: mov    rcx,r12
    0x21c9b65: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c9b6a: lea    rdi,[rsp+0x10]
    0x21c9b6f: mov    rsi,rbx
    0x21c9b72: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9b77: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21c9b7c: mov    rbx,rax
    0x21c9b7f: mov    rdi,r12
    0x21c9b82: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21c9b87: mov    edx,0x2
    0x21c9b8c: mov    ecx,0x2
    0x21c9b91: xor    r8d,r8d
    0x21c9b94: mov    rdi,rbx
    0x21c9b97: mov    esi,eax
    0x21c9b99: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21c9b9e: test   al,al
    0x21c9ba0: mov    rbx,QWORD PTR [rsp+0x70]
    0x21c9ba5: jne    21c9c0b
    0x21c9ba7: mov    rdi,r12
    0x21c9baa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21c9baf: mov    esi,0x1
    0x21c9bb4: xor    edx,edx
    0x21c9bb6: mov    rdi,rax
    0x21c9bb9: call   1e7ce50 <GameCore::Player::Units::GetCorpsArmyUnlockCivic(bool, bool) const@plt>
    0x21c9bbe: cmp    eax,DWORD PTR [rsp+0x3c]
    0x21c9bc2: jne    21c9c0b
    0x21c9bc4: lea    r14,[rsp+0xd8]
    0x21c9bcc: mov    esi,0x64
    0x21c9bd1: mov    rdi,r14
    0x21c9bd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9bd9: mov    rax,QWORD PTR [rip+0x193eee8]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21c9be0: mov    edx,DWORD PTR [rax]
    0x21c9be2: lea    r15,[rsp+0x128]
    0x21c9bea: mov    r8d,0xffffffff
    0x21c9bf0: mov    rdi,r15
    0x21c9bf3: mov    rsi,r14
    0x21c9bf6: mov    rcx,r12
    0x21c9bf9: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c9bfe: lea    rdi,[rsp+0x10]
    0x21c9c03: mov    rsi,r15
    0x21c9c06: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9c0b: mov    rdi,rbx
    0x21c9c0e: call   1f0e9a0 <GameCore::Definition::Civic::GetBuildingCollectionReference() const@plt>
    0x21c9c13: mov    rbx,rax
    0x21c9c16: mov    rdi,rbx
    0x21c9c19: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x21c9c1e: mov    rbp,rax
    0x21c9c21: mov    rdi,rbx
    0x21c9c24: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x21c9c29: mov    r14,rax
    0x21c9c2c: cmp    rbp,r14
    0x21c9c2f: je     21c9d5f
    0x21c9c35: lea    r12,[rsp+0x10]
    0x21c9c3a: nop    WORD PTR [rax+rax*1+0x0]
    0x21c9c40: cmp    QWORD PTR [rbp+0x0],0x0
    0x21c9c45: je     21c9d52
    0x21c9c4b: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c9c50: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21c9c55: mov    r15,rax
    0x21c9c58: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c9c5c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21c9c61: mov    rdi,r15
    0x21c9c64: mov    esi,eax
    0x21c9c66: call   1f87190 <GameCore::Player::Cities::CanEverConstruct(GameCore::BuildingTypes) const@plt>
    0x21c9c6b: test   al,al
    0x21c9c6d: je     21c9d52
    0x21c9c73: mov    rdi,QWORD PTR [rbp+0x0]
    0x21c9c77: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21c9c7c: test   al,al
    0x21c9c7e: je     21c9cfb
    0x21c9c80: lea    r15,[rsp+0xc8]
    0x21c9c88: mov    rdi,r15
    0x21c9c8b: movss  xmm0,DWORD PTR [rip+0xc326c1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c9c93: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c9c98: mov    rax,QWORD PTR [rip+0x194d2e9]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x21c9c9f: mov    edx,DWORD PTR [rax]
    0x21c9ca1: mov    r8d,0xffffffff
    0x21c9ca7: lea    r13,[rsp+0xd0]
    0x21c9caf: mov    rdi,r13
    0x21c9cb2: mov    rsi,r15
    0x21c9cb5: mov    rcx,QWORD PTR [rsp+0x20]
    0x21c9cba: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c9cbf: lea    rbx,[rsp+0xc0]
    0x21c9cc7: mov    rdi,rbx
    0x21c9cca: mov    rsi,QWORD PTR [rsp+0x40]
    0x21c9ccf: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c9cd4: lea    r15,[rsp+0x128]
    0x21c9cdc: mov    rdi,r15
    0x21c9cdf: mov    rsi,r13
    0x21c9ce2: mov    rdx,rbx
    0x21c9ce5: mov    ecx,DWORD PTR [rsp+0x30]
    0x21c9ce9: mov    r8d,DWORD PTR [rsp+0x34]
    0x21c9cee: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c9cf3: mov    rdi,r12
    0x21c9cf6: mov    rsi,r15
    0x21c9cf9: jmp    21c9d4d
    0x21c9cfb: lea    r15,[rsp+0xb8]
    0x21c9d03: mov    rdi,r15
    0x21c9d06: movss  xmm0,DWORD PTR [rip+0xc32646]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c9d0e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c9d13: lea    r13,[rsp+0xb0]
    0x21c9d1b: mov    rdi,r13
    0x21c9d1e: mov    rsi,QWORD PTR [rsp+0x40]
    0x21c9d23: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c9d28: lea    rbx,[rsp+0x128]
    0x21c9d30: mov    rdi,rbx
    0x21c9d33: mov    rsi,r15
    0x21c9d36: mov    rdx,r13
    0x21c9d39: mov    ecx,DWORD PTR [rsp+0x30]
    0x21c9d3d: mov    r8d,DWORD PTR [rsp+0x34]
    0x21c9d42: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c9d47: mov    rdi,r12
    0x21c9d4a: mov    rsi,rbx
    0x21c9d4d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9d52: add    rbp,0x8
    0x21c9d56: cmp    r14,rbp
    0x21c9d59: jne    21c9c40
    0x21c9d5f: mov    rdi,QWORD PTR [rsp+0x70]
    0x21c9d64: call   1fb12b0 <GameCore::Definition::Civic::GetDistrictCollectionReference() const@plt>
    0x21c9d69: mov    rbp,rax
    0x21c9d6c: mov    rdi,rbp
    0x21c9d6f: call   1ef4120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::begin() const@plt>
    0x21c9d74: mov    rbx,rax
    0x21c9d77: mov    rdi,rbp
    0x21c9d7a: call   1f67870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::end() const@plt>
    0x21c9d7f: mov    r15,rax
    0x21c9d82: cmp    rbx,r15
    0x21c9d85: je     21c9e4a
    0x21c9d8b: lea    r12,[rsp+0x98]
    0x21c9d93: lea    r13,[rsp+0x128]
    0x21c9d9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21c9da0: cmp    QWORD PTR [rbx],0x0
    0x21c9da4: je     21c9e3d
    0x21c9daa: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c9daf: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21c9db4: mov    r14,rax
    0x21c9db7: mov    rdi,QWORD PTR [rbx]
    0x21c9dba: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x21c9dbf: mov    rdi,r14
    0x21c9dc2: mov    esi,eax
    0x21c9dc4: call   1f79990 <GameCore::Player::Districts::CanEverZone(GameCore::DistrictTypes) const@plt>
    0x21c9dc9: test   al,al
    0x21c9dcb: je     21c9e3d
    0x21c9dcd: lea    r14,[rsp+0xa0]
    0x21c9dd5: mov    rdi,r14
    0x21c9dd8: movss  xmm0,DWORD PTR [rip+0xc32574]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21c9de0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21c9de5: mov    rax,QWORD PTR [rip+0x19534b4]        # 3b1d2a0 <GameCore::PSEUDOYIELD_DISTRICT-0xe3490>
    0x21c9dec: mov    edx,DWORD PTR [rax]
    0x21c9dee: mov    r8d,0xffffffff
    0x21c9df4: lea    rbp,[rsp+0xa8]
    0x21c9dfc: mov    rdi,rbp
    0x21c9dff: mov    rsi,r14
    0x21c9e02: mov    rcx,QWORD PTR [rsp+0x20]
    0x21c9e07: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21c9e0c: mov    rdi,r12
    0x21c9e0f: mov    rsi,QWORD PTR [rsp+0x40]
    0x21c9e14: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21c9e19: mov    rdi,r13
    0x21c9e1c: mov    rsi,rbp
    0x21c9e1f: mov    rdx,r12
    0x21c9e22: mov    ecx,DWORD PTR [rsp+0x30]
    0x21c9e26: mov    r8d,DWORD PTR [rsp+0x34]
    0x21c9e2b: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21c9e30: lea    rdi,[rsp+0x10]
    0x21c9e35: mov    rsi,r13
    0x21c9e38: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9e3d: add    rbx,0x8
    0x21c9e41: cmp    r15,rbx
    0x21c9e44: jne    21c9da0
    0x21c9e4a: lea    r12,[rsp+0x18]
    0x21c9e4f: xor    ebp,ebp
    0x21c9e51: xor    esi,esi
    0x21c9e53: mov    rdi,r12
    0x21c9e56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9e5b: mov    rbx,QWORD PTR [rsp+0x50]
    0x21c9e60: mov    rdi,rbx
    0x21c9e63: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x21c9e68: test   eax,eax
    0x21c9e6a: jle    21c9edf
    0x21c9e6c: lea    r13,[rsp+0x128]
    0x21c9e74: lea    r14,[rsp+0x18]
    0x21c9e79: xor    r15d,r15d
    0x21c9e7c: nop    DWORD PTR [rax+0x0]
    0x21c9e80: mov    rdi,rbx
    0x21c9e83: mov    esi,ebp
    0x21c9e85: call   1fb8ab0 <GameCore::Player::Culture::GetSlotPolicy(int) const@plt>
    0x21c9e8a: mov    ebx,eax
    0x21c9e8c: cmp    ebx,0xffffffff
    0x21c9e8f: je     21c9ecb
    0x21c9e91: mov    rdi,QWORD PTR [rsp+0x20]
    0x21c9e96: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c9e9b: mov    rdi,r13
    0x21c9e9e: mov    rsi,rax
    0x21c9ea1: mov    edx,ebx
    0x21c9ea3: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x21c9ea8: test   r15b,0x1
    0x21c9eac: je     21c9ebd
    0x21c9eae: mov    rdi,r13
    0x21c9eb1: mov    rsi,r14
    0x21c9eb4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c9eb9: test   al,al
    0x21c9ebb: je     21c9ecb
    0x21c9ebd: mov    rdi,r14
    0x21c9ec0: mov    rsi,r13
    0x21c9ec3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c9ec8: mov    r15b,0x1
    0x21c9ecb: mov    rbx,QWORD PTR [rsp+0x50]
    0x21c9ed0: add    ebp,0x1
    0x21c9ed3: mov    rdi,rbx
    0x21c9ed6: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x21c9edb: cmp    ebp,eax
    0x21c9edd: jl     21c9e80
    0x21c9edf: mov    r14,QWORD PTR [rsp+0x260]
    0x21c9ee7: lea    rbp,[rsp+0x128]
    0x21c9eef: xor    esi,esi
    0x21c9ef1: mov    rdi,rbp
    0x21c9ef4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9ef9: mov    rdi,r12
    0x21c9efc: mov    rsi,rbp
    0x21c9eff: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c9f04: test   al,al
    0x21c9f06: mov    rsi,r12
    0x21c9f09: cmovne rsi,rbp
    0x21c9f0d: mov    rdi,r12
    0x21c9f10: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c9f15: lea    r12,[rsp+0x28]
    0x21c9f1a: xor    esi,esi
    0x21c9f1c: mov    rdi,r12
    0x21c9f1f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9f24: mov    r15,QWORD PTR [rsp+0x240]
    0x21c9f2c: mov    rdi,r15
    0x21c9f2f: call   1e057b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21c9f34: mov    rbx,rax
    0x21c9f37: mov    rdi,r15
    0x21c9f3a: call   1ea2830 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21c9f3f: mov    r15,rax
    0x21c9f42: cmp    rbx,r15
    0x21c9f45: mov    r13,QWORD PTR [rsp+0x20]
    0x21c9f4a: je     21c9f8a
    0x21c9f4c: nop    DWORD PTR [rax+0x0]
    0x21c9f50: mov    rdi,r13
    0x21c9f53: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21c9f58: mov    edx,DWORD PTR [rbx]
    0x21c9f5a: mov    rdi,rbp
    0x21c9f5d: mov    rsi,rax
    0x21c9f60: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x21c9f65: mov    rdi,r12
    0x21c9f68: mov    rsi,rbp
    0x21c9f6b: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c9f70: test   al,al
    0x21c9f72: mov    rsi,r12
    0x21c9f75: cmovne rsi,rbp
    0x21c9f79: mov    rdi,r12
    0x21c9f7c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c9f81: add    rbx,0x4
    0x21c9f85: cmp    r15,rbx
    0x21c9f88: jne    21c9f50
    0x21c9f8a: lea    rsi,[rsp+0x28]
    0x21c9f8f: lea    rdx,[rsp+0x18]
    0x21c9f94: mov    rdi,rbp
    0x21c9f97: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21c9f9c: lea    rbx,[rsp+0x58]
    0x21c9fa1: mov    esi,0x14
    0x21c9fa6: mov    rdi,rbx
    0x21c9fa9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21c9fae: mov    rdi,rbp
    0x21c9fb1: mov    rsi,rbx
    0x21c9fb4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21c9fb9: test   al,al
    0x21c9fbb: cmovne rbp,rbx
    0x21c9fbf: lea    rdi,[rsp+0x10]
    0x21c9fc4: mov    rsi,rbp
    0x21c9fc7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21c9fcc: lea    rdi,[rsp+0x128]
    0x21c9fd4: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21c9fd9: mov    eax,DWORD PTR [rsp+0x30]
    0x21c9fdd: mov    DWORD PTR [rsp+0x1dc],eax
    0x21c9fe4: mov    eax,DWORD PTR [rsp+0x34]
    0x21c9fe8: mov    DWORD PTR [rsp+0x1e0],eax
    0x21c9fef: mov    QWORD PTR [rsp+0x1a8],r13
    0x21c9ff7: mov    rdi,QWORD PTR [rsp+0x40]
    0x21c9ffc: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21ca001: movss  DWORD PTR [rsp+0x1e4],xmm0
    0x21ca00a: test   r14,r14
    0x21ca00d: mov    rbx,QWORD PTR [rsp+0x78]
    0x21ca012: je     21ca051
    0x21ca014: lea    rdi,[rsp+0x58]
    0x21ca019: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21ca01e: lea    rdi,[rsp+0x38]
    0x21ca023: lea    rsi,[rsp+0x128]
    0x21ca02b: lea    rcx,[rsp+0x58]
    0x21ca030: mov    rdx,r14
    0x21ca033: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21ca038: lea    rdi,[rsp+0x10]
    0x21ca03d: lea    rsi,[rsp+0x38]
    0x21ca042: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca047: lea    rdi,[rsp+0x58]
    0x21ca04c: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ca051: lea    rsi,[rsp+0x10]
    0x21ca056: mov    rdi,rbx
    0x21ca059: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ca05e: lea    rdi,[rsp+0x128]
    0x21ca066: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ca06b: mov    rax,rbx
    0x21ca06e: add    rsp,0x208
    0x21ca075: pop    rbx
    0x21ca076: pop    r12
    0x21ca078: pop    r13
    0x21ca07a: pop    r14
    0x21ca07c: pop    r15
    0x21ca07e: pop    rbp
    0x21ca07f: ret
    0x21ca080: mov    rbx,rax
    0x21ca083: lea    rdi,[rsp+0x58]
    0x21ca088: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ca08d: jmp    21ca094
    0x21ca08f: jmp    21ca091
    0x21ca091: mov    rbx,rax
    0x21ca094: lea    rdi,[rsp+0x128]
    0x21ca09c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ca0a1: mov    rdi,rbx
    0x21ca0a4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21c9530);
}

// Linux XP2 RVA 0x21ca0b0
FixedPointT<8> ValueManager::DiscountTimedIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int startTime, int endTime) {
    if (startTime == endTime) return DiscountFixedAmount(initial, discount, startTime);
    const auto end = DiscountIncomeStream(initial, discount, endTime);
    const auto start = DiscountIncomeStream(initial, discount, startTime);
    return {add(end.raw, multiply(start.raw, -1))};
}

// XP2 pending 0x21ca190
GameCore::FixedPoint ValueManager::Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21ca190: push   r15
    0x21ca192: push   r14
    0x21ca194: push   rbx
    0x21ca195: sub    rsp,0x100
    0x21ca19c: mov    r15,rcx
    0x21ca19f: mov    rbx,rdx
    0x21ca1a2: mov    r14,rdi
    0x21ca1a5: xor    esi,esi
    0x21ca1a7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca1ac: lea    rdi,[rsp+0x20]
    0x21ca1b1: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21ca1b6: movabs rax,0x100000000
    0x21ca1c0: mov    QWORD PTR [rsp+0xd4],rax
    0x21ca1c8: mov    QWORD PTR [rsp+0xa0],rbx
    0x21ca1d0: mov    DWORD PTR [rsp+0xdc],0x0
    0x21ca1db: test   r15,r15
    0x21ca1de: je     21ca214
    0x21ca1e0: lea    rdi,[rsp+0x8]
    0x21ca1e5: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21ca1ea: mov    rdi,rsp
    0x21ca1ed: lea    rsi,[rsp+0x20]
    0x21ca1f2: lea    rcx,[rsp+0x8]
    0x21ca1f7: mov    rdx,r15
    0x21ca1fa: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21ca1ff: mov    rsi,rsp
    0x21ca202: mov    rdi,r14
    0x21ca205: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca20a: lea    rdi,[rsp+0x8]
    0x21ca20f: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ca214: lea    rdi,[rsp+0x20]
    0x21ca219: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ca21e: mov    rax,r14
    0x21ca221: add    rsp,0x100
    0x21ca228: pop    rbx
    0x21ca229: pop    r14
    0x21ca22b: pop    r15
    0x21ca22d: ret
    0x21ca22e: mov    rbx,rax
    0x21ca231: lea    rdi,[rsp+0x8]
    0x21ca236: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ca23b: jmp    21ca240
    0x21ca23d: mov    rbx,rax
    0x21ca240: lea    rdi,[rsp+0x20]
    0x21ca245: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ca24a: mov    rdi,rbx
    0x21ca24d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ca190);
}

// XP2 pending 0x21ca260
GameCore::FixedPoint ValueManager::Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    /* XP2 assembly
    0x21ca260: push   rbp
    0x21ca261: push   r15
    0x21ca263: push   r14
    0x21ca265: push   r13
    0x21ca267: push   r12
    0x21ca269: push   rbx
    0x21ca26a: sub    rsp,0x2d8
    0x21ca271: mov    rbx,r9
    0x21ca274: mov    r12d,r8d
    0x21ca277: mov    r15d,esi
    0x21ca27a: mov    rbp,rdi
    0x21ca27d: cmp    ecx,r12d
    0x21ca280: jge    21ca39e
    0x21ca286: mov    QWORD PTR [rsp+0x58],rcx
    0x21ca28b: mov    QWORD PTR [rsp+0x88],rdx
    0x21ca293: mov    QWORD PTR [rsp+0x70],rbp
    0x21ca298: mov    r13,QWORD PTR [rsp+0x310]
    0x21ca2a0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21ca2a5: mov    rdi,rax
    0x21ca2a8: mov    esi,r15d
    0x21ca2ab: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x21ca2b0: mov    r14,rax
    0x21ca2b3: call   1e5e6f0 <GameCore::Definitions::GetDistrict_XP2Definitions()@plt>
    0x21ca2b8: mov    QWORD PTR [rsp+0x30],rbx
    0x21ca2bd: mov    rbx,rax
    0x21ca2c0: mov    rdi,r14
    0x21ca2c3: call   1ee1cf0 <GameCore::Definition::District::GetDistrictTypeHash() const@plt>
    0x21ca2c8: mov    rdi,rbx
    0x21ca2cb: mov    esi,eax
    0x21ca2cd: call   1e61c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::Find(unsigned int) const@plt>
    0x21ca2d2: mov    QWORD PTR [rsp+0x78],rax
    0x21ca2d7: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21ca2dc: mov    rdi,rax
    0x21ca2df: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21ca2e4: mov    DWORD PTR [rsp+0x4c],eax
    0x21ca2e8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21ca2ed: mov    rdi,rax
    0x21ca2f0: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x21ca2f5: mov    QWORD PTR [rsp+0x40],rax
    0x21ca2fa: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21ca2ff: mov    rdi,rax
    0x21ca302: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x21ca307: mov    QWORD PTR [rsp+0x270],rax
    0x21ca30f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21ca314: mov    rbx,rax
    0x21ca317: mov    rdi,r13
    0x21ca31a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21ca31f: mov    rdi,rbx
    0x21ca322: mov    r13,QWORD PTR [rsp+0x30]
    0x21ca327: mov    esi,eax
    0x21ca329: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21ca32e: mov    QWORD PTR [rsp+0x8],rax
    0x21ca333: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21ca338: mov    rdi,rax
    0x21ca33b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21ca340: mov    QWORD PTR [rsp+0x268],rax
    0x21ca348: mov    rdi,rax
    0x21ca34b: call   1f73df0 <GameCore::AI::GlobalAi::GetDistrictModifierAnalyzers() const@plt>
    0x21ca350: movsxd rsi,r15d
    0x21ca353: mov    rdi,rax
    0x21ca356: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21ca35b: mov    rbp,rax
    0x21ca35e: mov    rdi,rsp
    0x21ca361: xor    esi,esi
    0x21ca363: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca368: mov    QWORD PTR [rsp+0x28],r14
    0x21ca36d: mov    rdi,r14
    0x21ca370: call   1f21ec0 <GameCore::Definition::District::IsCoast() const@plt>
    0x21ca375: test   al,al
    0x21ca377: je     21ca3b5
    0x21ca379: mov    rdi,r13
    0x21ca37c: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x21ca381: test   al,al
    0x21ca383: je     21ca3b5
    0x21ca385: mov    rsi,QWORD PTR [rip+0x1941ffc]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21ca38c: mov    rbx,QWORD PTR [rsp+0x70]
    0x21ca391: mov    rdi,rbx
    0x21ca394: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ca399: jmp    21cb237
    0x21ca39e: mov    rsi,QWORD PTR [rip+0x1941fe3]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21ca3a5: mov    rdi,rbp
    0x21ca3a8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ca3ad: mov    rax,rbp
    0x21ca3b0: jmp    21cb23a
    0x21ca3b5: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x21ca3ba: mov    rbx,rax
    0x21ca3bd: mov    rdi,QWORD PTR [rsp+0x78]
    0x21ca3c2: test   rdi,rdi
    0x21ca3c5: mov    DWORD PTR [rsp+0x24],r15d
    0x21ca3ca: mov    QWORD PTR [rsp+0x260],rbp
    0x21ca3d2: mov    QWORD PTR [rsp+0x178],rbx
    0x21ca3da: je     21ca3e5
    0x21ca3dc: call   1e07040 <GameCore::Definition::District_XP2::IsPreventsFloods() const@plt>
    0x21ca3e1: test   al,al
    0x21ca3e3: jne    21ca45a
    0x21ca3e5: mov    rdi,r13
    0x21ca3e8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21ca3ed: mov    rdi,rbx
    0x21ca3f0: mov    esi,eax
    0x21ca3f2: call   1f226b0 <GameCore::Map::River::Manager::IsPlotFloodable(int) const@plt>
    0x21ca3f7: test   al,al
    0x21ca3f9: je     21ca45a
    0x21ca3fb: mov    rdi,r13
    0x21ca3fe: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21ca403: lea    r14,[rsp+0x180]
    0x21ca40b: mov    ecx,0x1
    0x21ca410: mov    rdi,r14
    0x21ca413: mov    rsi,rbx
    0x21ca416: mov    edx,eax
    0x21ca418: call   1e02690 <GameCore::Map::River::Manager::GetFloodPeriod(int, int) const@plt>
    0x21ca41d: lea    rbp,[rsp+0x158]
    0x21ca425: mov    rdi,rbp
    0x21ca428: mov    esi,r12d
    0x21ca42b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca430: mov    rdi,r14
    0x21ca433: mov    rsi,rbp
    0x21ca436: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ca43b: test   al,al
    0x21ca43d: je     21ca45a
    0x21ca43f: lea    rdi,[rsp+0x180]
    0x21ca447: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21ca44c: mov    r12d,eax
    0x21ca44f: cmp    r12d,DWORD PTR [rsp+0x58]
    0x21ca454: jle    21cb228
    0x21ca45a: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x21ca45f: mov    rbx,rax
    0x21ca462: mov    rax,QWORD PTR [rbx]
    0x21ca465: mov    rbp,QWORD PTR [rax+0x78]
    0x21ca469: mov    r13,QWORD PTR [rsp+0x30]
    0x21ca46e: mov    rdi,r13
    0x21ca471: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21ca476: lea    r14,[rsp+0x180]
    0x21ca47e: mov    rdi,r14
    0x21ca481: mov    rsi,rbx
    0x21ca484: mov    edx,eax
    0x21ca486: call   rbp
    0x21ca488: mov    rdi,r14
    0x21ca48b: call   1e6c740 <eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>::size() const@plt>
    0x21ca490: mov    ebp,eax
    0x21ca492: mov    rdi,r14
    0x21ca495: call   1eb8dc0 <eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>::~vector()@plt>
    0x21ca49a: test   ebp,ebp
    0x21ca49c: je     21ca504
    0x21ca49e: mov    rax,QWORD PTR [rbx]
    0x21ca4a1: mov    rbp,QWORD PTR [rax+0xe8]
    0x21ca4a8: mov    rdi,r13
    0x21ca4ab: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21ca4b0: lea    r14,[rsp+0x180]
    0x21ca4b8: xor    ecx,ecx
    0x21ca4ba: mov    rdi,r14
    0x21ca4bd: mov    rsi,rbx
    0x21ca4c0: mov    edx,eax
    0x21ca4c2: call   rbp
    0x21ca4c4: lea    rbx,[rsp+0x158]
    0x21ca4cc: mov    rdi,rbx
    0x21ca4cf: mov    esi,r12d
    0x21ca4d2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca4d7: mov    rdi,r14
    0x21ca4da: mov    rsi,rbx
    0x21ca4dd: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ca4e2: test   al,al
    0x21ca4e4: mov    rbx,QWORD PTR [rsp+0x58]
    0x21ca4e9: je     21ca504
    0x21ca4eb: lea    rdi,[rsp+0x180]
    0x21ca4f3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21ca4f8: mov    r12d,eax
    0x21ca4fb: cmp    r12d,ebx
    0x21ca4fe: jle    21cabf3
    0x21ca504: mov    QWORD PTR [rsp+0x50],r12
    0x21ca509: lea    rbx,[rsp+0x298]
    0x21ca511: mov    esi,0x1
    0x21ca516: mov    rdi,rbx
    0x21ca519: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca51e: mov    rax,QWORD PTR [rip+0x1952d7b]        # 3b1d2a0 <GameCore::PSEUDOYIELD_DISTRICT-0xe3490>
    0x21ca525: mov    edx,DWORD PTR [rax]
    0x21ca527: lea    rbp,[rsp+0x68]
    0x21ca52c: mov    r8d,0xffffffff
    0x21ca532: mov    rdi,rbp
    0x21ca535: mov    rsi,rbx
    0x21ca538: mov    rbx,QWORD PTR [rsp+0x8]
    0x21ca53d: mov    rcx,rbx
    0x21ca540: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21ca545: mov    r14,rsp
    0x21ca548: mov    rdi,r14
    0x21ca54b: mov    rsi,rbp
    0x21ca54e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca553: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21ca558: mov    rbp,rax
    0x21ca55b: mov    rdi,rbx
    0x21ca55e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ca563: mov    rdi,rbp
    0x21ca566: mov    esi,eax
    0x21ca568: call   1e14f20 <GameCore::Game::Eras::GetPlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes) const@plt>
    0x21ca56d: lea    r15,[rsp+0x290]
    0x21ca575: mov    rdi,r15
    0x21ca578: mov    esi,eax
    0x21ca57a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca57f: mov    rax,QWORD PTR [rip+0x1956132]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21ca586: mov    edx,DWORD PTR [rax]
    0x21ca588: lea    rbp,[rsp+0x180]
    0x21ca590: mov    r8d,0xffffffff
    0x21ca596: mov    rdi,rbp
    0x21ca599: mov    rsi,r15
    0x21ca59c: mov    rcx,rbx
    0x21ca59f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21ca5a4: mov    rdi,r14
    0x21ca5a7: mov    rsi,rbp
    0x21ca5aa: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca5af: mov    rdi,rbx
    0x21ca5b2: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21ca5b7: mov    rbx,rax
    0x21ca5ba: mov    rdi,rbx
    0x21ca5bd: call   1e8d250 <GameCore::Player::Districts::begin() const@plt>
    0x21ca5c2: mov    QWORD PTR [rsp+0x180],rax
    0x21ca5ca: mov    rdi,rbx
    0x21ca5cd: call   1eeddf0 <GameCore::Player::Districts::end() const@plt>
    0x21ca5d2: mov    QWORD PTR [rsp+0x158],rax
    0x21ca5da: lea    rdi,[rsp+0x180]
    0x21ca5e2: lea    rsi,[rsp+0x158]
    0x21ca5ea: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21ca5ef: test   al,al
    0x21ca5f1: mov    r13d,DWORD PTR [rsp+0x24]
    0x21ca5f6: je     21ca63f
    0x21ca5f8: lea    rbp,[rsp+0x180]
    0x21ca600: lea    rbx,[rsp+0x158]
    0x21ca608: nop    DWORD PTR [rax+rax*1+0x0]
    0x21ca610: mov    rdi,rbp
    0x21ca613: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21ca618: mov    r12,rax
    0x21ca61b: mov    rdi,r12
    0x21ca61e: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x21ca623: cmp    eax,r13d
    0x21ca626: je     21ca642
    0x21ca628: mov    rdi,rbp
    0x21ca62b: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21ca630: mov    rdi,rbp
    0x21ca633: mov    rsi,rbx
    0x21ca636: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21ca63b: test   al,al
    0x21ca63d: jne    21ca610
    0x21ca63f: xor    r12d,r12d
    0x21ca642: mov    rbp,QWORD PTR [rsp+0x318]
    0x21ca64a: lea    rbx,[rsp+0x180]
    0x21ca652: xor    r14d,r14d
    0x21ca655: xor    esi,esi
    0x21ca657: mov    rdi,rbx
    0x21ca65a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca65f: lea    rdi,[rsp+0x158]
    0x21ca667: mov    rsi,rbx
    0x21ca66a: call   1e17c70 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::IndexList(FixedPointT<8u> const&)@plt>
    0x21ca66f: cmp    DWORD PTR [rsp+0x4c],0x0
    0x21ca674: je     21ca9a0
    0x21ca67a: lea    r15,[rsp+0x60]
    0x21ca67f: lea    rbx,[rsp+0x180]
    0x21ca687: mov    rdi,QWORD PTR [rsp+0x40]
    0x21ca68c: mov    esi,r13d
    0x21ca68f: mov    edx,r14d
    0x21ca692: mov    rcx,QWORD PTR [rsp+0x30]
    0x21ca697: mov    r8,rbp
    0x21ca69a: call   1f9b480 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::DistrictTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x21ca69f: mov    ebp,eax
    0x21ca6a1: mov    rdi,r15
    0x21ca6a4: mov    esi,ebp
    0x21ca6a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca6ab: mov    rdi,rbx
    0x21ca6ae: mov    rsi,r15
    0x21ca6b1: mov    edx,r14d
    0x21ca6b4: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca6b9: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca6be: mov    rdi,rsp
    0x21ca6c1: mov    rsi,rbx
    0x21ca6c4: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca6c9: mov    rdi,QWORD PTR [rsp+0x28]
    0x21ca6ce: call   1ee0230 <GameCore::Definition::District::GetAdjacencyYieldChanges() const@plt>
    0x21ca6d3: mov    rbx,rax
    0x21ca6d6: mov    rdi,rbx
    0x21ca6d9: call   1f20cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::begin() const@plt>
    0x21ca6de: mov    r13,rax
    0x21ca6e1: mov    rdi,rbx
    0x21ca6e4: call   1e67400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::end() const@plt>
    0x21ca6e9: mov    r15,rax
    0x21ca6ec: cmp    r13,r15
    0x21ca6ef: je     21ca7a6
    0x21ca6f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ca700: cmp    QWORD PTR [r13+0x0],0x0
    0x21ca705: je     21ca799
    0x21ca70b: mov    rdi,QWORD PTR [rsp+0x310]
    0x21ca713: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21ca718: mov    ebx,eax
    0x21ca71a: mov    rdi,QWORD PTR [r13+0x0]
    0x21ca71e: call   1f566e0 <GameCore::Definition::District_Adjacency::GetYieldChangeReference() const@plt>
    0x21ca723: sub    rsp,0x8
    0x21ca727: mov    rdi,QWORD PTR [rsp+0x48]
    0x21ca72c: mov    esi,ebx
    0x21ca72e: mov    rdx,rax
    0x21ca731: mov    ecx,r14d
    0x21ca734: mov    r8,QWORD PTR [rsp+0x38]
    0x21ca739: mov    r9,QWORD PTR [rsp+0x320]
    0x21ca741: push   0x0
    0x21ca743: call   1f70a70 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*, std::__1::vector<int, std::__1::allocator<int> >*) const@plt>
    0x21ca748: add    rsp,0x10
    0x21ca74c: lea    rdi,[rsp+0x150]
    0x21ca754: mov    esi,eax
    0x21ca756: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca75b: lea    rdi,[rsp+0x180]
    0x21ca763: lea    rsi,[rsp+0x150]
    0x21ca76b: mov    edx,r14d
    0x21ca76e: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca773: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca778: lea    rdi,[rsp+0x158]
    0x21ca780: mov    esi,DWORD PTR [rsp+0x24]
    0x21ca784: call   1e362d0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x21ca789: mov    rdi,rax
    0x21ca78c: lea    rsi,[rsp+0x180]
    0x21ca794: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca799: add    r13,0x8
    0x21ca79d: cmp    r15,r13
    0x21ca7a0: jne    21ca700
    0x21ca7a6: test   r12,r12
    0x21ca7a9: je     21ca83e
    0x21ca7af: mov    rdi,r12
    0x21ca7b2: mov    esi,r14d
    0x21ca7b5: call   1f2bf50 <GameCore::District::Instance::GetYieldChange(GameCore::YieldTypes) const@plt>
    0x21ca7ba: mov    r13d,DWORD PTR [rsp+0x24]
    0x21ca7bf: lea    r15,[rsp+0x60]
    0x21ca7c4: lea    rbx,[rsp+0x180]
    0x21ca7cc: lea    rbp,[rsp+0x288]
    0x21ca7d4: mov    rdi,rbp
    0x21ca7d7: mov    esi,eax
    0x21ca7d9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca7de: mov    rdi,rbx
    0x21ca7e1: mov    rsi,rbp
    0x21ca7e4: mov    edx,r14d
    0x21ca7e7: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca7ec: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca7f1: mov    rdi,rsp
    0x21ca7f4: mov    rsi,rbx
    0x21ca7f7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca7fc: mov    rdi,r12
    0x21ca7ff: mov    esi,r14d
    0x21ca802: call   1eea0a0 <GameCore::District::Instance::GetBaseYieldChange(GameCore::YieldTypes) const@plt>
    0x21ca807: lea    rdi,[rsp+0x148]
    0x21ca80f: mov    esi,eax
    0x21ca811: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca816: mov    rdi,rbx
    0x21ca819: lea    rsi,[rsp+0x148]
    0x21ca821: mov    edx,r14d
    0x21ca824: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca829: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca82e: mov    rdi,rsp
    0x21ca831: mov    rsi,rbx
    0x21ca834: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca839: jmp    21ca981
    0x21ca83e: test   ebp,ebp
    0x21ca840: mov    r13d,DWORD PTR [rsp+0x24]
    0x21ca845: lea    r15,[rsp+0x60]
    0x21ca84a: jle    21ca981
    0x21ca850: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21ca855: mov    rdi,rax
    0x21ca858: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x21ca85d: mov    rbx,rax
    0x21ca860: mov    rdi,rbx
    0x21ca863: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21ca868: mov    rbp,rax
    0x21ca86b: mov    rdi,rbx
    0x21ca86e: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21ca873: mov    QWORD PTR [rsp+0x80],rax
    0x21ca87b: cmp    rbp,rax
    0x21ca87e: je     21ca981
    0x21ca884: mov    rdi,QWORD PTR [rbp+0x0]
    0x21ca888: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x21ca88d: mov    rdi,rax
    0x21ca890: call   1fb5380 <GameCore::AI::GrandStrategic::GetCityPlanner()@plt>
    0x21ca895: mov    rdi,rax
    0x21ca898: mov    esi,r13d
    0x21ca89b: call   1f8cd50 <GameCore::AI::CityPlanner::GetDistrictPreference(GameCore::DistrictTypes) const@plt>
    0x21ca8a0: cmp    eax,0x1
    0x21ca8a3: jne    21ca96f
    0x21ca8a9: mov    rdi,QWORD PTR [rbp+0x0]
    0x21ca8ad: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21ca8b2: mov    rbx,rax
    0x21ca8b5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21ca8ba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ca8bf: mov    rdi,rbx
    0x21ca8c2: mov    esi,eax
    0x21ca8c4: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x21ca8c9: cmp    eax,0x6
    0x21ca8cc: jl     21ca90e
    0x21ca8ce: mov    esi,0x2
    0x21ca8d3: lea    rax,[rsp+0x140]
    0x21ca8db: mov    rdi,rax
    0x21ca8de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca8e3: lea    rbx,[rsp+0x180]
    0x21ca8eb: mov    rdi,rbx
    0x21ca8ee: lea    rsi,[rsp+0x140]
    0x21ca8f6: mov    edx,r14d
    0x21ca8f9: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca8fe: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca903: mov    rdi,rsp
    0x21ca906: mov    rsi,rbx
    0x21ca909: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca90e: mov    rdi,QWORD PTR [rbp+0x0]
    0x21ca912: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21ca917: mov    rdi,rax
    0x21ca91a: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x21ca91f: mov    ebx,eax
    0x21ca921: mov    rdi,QWORD PTR [rsp+0x8]
    0x21ca926: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ca92b: cmp    ebx,eax
    0x21ca92d: jne    21ca96f
    0x21ca92f: mov    esi,0x4
    0x21ca934: lea    rax,[rsp+0x138]
    0x21ca93c: mov    rdi,rax
    0x21ca93f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ca944: lea    rbx,[rsp+0x180]
    0x21ca94c: mov    rdi,rbx
    0x21ca94f: lea    rsi,[rsp+0x138]
    0x21ca957: mov    edx,r14d
    0x21ca95a: mov    rcx,QWORD PTR [rsp+0x8]
    0x21ca95f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ca964: mov    rdi,rsp
    0x21ca967: mov    rsi,rbx
    0x21ca96a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ca96f: add    rbp,0x8
    0x21ca973: cmp    QWORD PTR [rsp+0x80],rbp
    0x21ca97b: jne    21ca884
    0x21ca981: add    r14d,0x1
    0x21ca985: cmp    r14d,DWORD PTR [rsp+0x4c]
    0x21ca98a: mov    rbp,QWORD PTR [rsp+0x318]
    0x21ca992: lea    rbx,[rsp+0x180]
    0x21ca99a: jb     21ca687
    0x21ca9a0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21ca9a5: mov    rbp,rax
    0x21ca9a8: mov    rdi,rbp
    0x21ca9ab: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x21ca9b0: mov    rbx,rax
    0x21ca9b3: mov    rdi,rbp
    0x21ca9b6: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x21ca9bb: mov    r14,rax
    0x21ca9be: cmp    rbx,r14
    0x21ca9c1: je     21cab82
    0x21ca9c7: nop    WORD PTR [rax+rax*1+0x0]
    0x21ca9d0: mov    rdi,QWORD PTR [rbx]
    0x21ca9d3: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x21ca9d8: mov    r12d,eax
    0x21ca9db: cmp    r12d,r13d
    0x21ca9de: je     21cab70
    0x21ca9e4: mov    rdi,QWORD PTR [rsp+0x8]
    0x21ca9e9: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21ca9ee: mov    rdi,rax
    0x21ca9f1: mov    esi,r12d
    0x21ca9f4: call   1f79990 <GameCore::Player::Districts::CanEverZone(GameCore::DistrictTypes) const@plt>
    0x21ca9f9: test   al,al
    0x21ca9fb: je     21cab70
    0x21caa01: mov    rdi,QWORD PTR [rsp+0x310]
    0x21caa09: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21caa0e: xor    edx,edx
    0x21caa10: mov    ecx,0x1
    0x21caa15: mov    rdi,rax
    0x21caa18: mov    esi,r12d
    0x21caa1b: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x21caa20: test   al,al
    0x21caa22: jne    21cab70
    0x21caa28: mov    rdi,QWORD PTR [rsp+0x310]
    0x21caa30: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21caa35: sub    rsp,0x8
    0x21caa39: mov    r8d,0x1
    0x21caa3f: mov    r9d,0x1
    0x21caa45: mov    rdi,QWORD PTR [rsp+0x278]
    0x21caa4d: mov    rsi,QWORD PTR [rsp+0x38]
    0x21caa52: mov    edx,r12d
    0x21caa55: mov    ecx,eax
    0x21caa57: push   QWORD PTR [rsp+0x318]
    0x21caa5e: push   0x0
    0x21caa60: push   0x1
    0x21caa62: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x21caa67: add    rsp,0x20
    0x21caa6b: test   al,al
    0x21caa6d: je     21cab70
    0x21caa73: mov    rdi,QWORD PTR [rbx]
    0x21caa76: call   1ee0230 <GameCore::Definition::District::GetAdjacencyYieldChanges() const@plt>
    0x21caa7b: mov    rbp,rax
    0x21caa7e: mov    rdi,rbp
    0x21caa81: call   1f20cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::begin() const@plt>
    0x21caa86: mov    r13,rax
    0x21caa89: mov    rdi,rbp
    0x21caa8c: call   1e67400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::end() const@plt>
    0x21caa91: mov    QWORD PTR [rsp+0x80],rax
    0x21caa99: cmp    r13,rax
    0x21caa9c: je     21cab70
    0x21caaa2: cmp    QWORD PTR [r13+0x0],0x0
    0x21caaa7: je     21cab54
    0x21caaad: cmp    DWORD PTR [rsp+0x4c],0x0
    0x21caab2: je     21cab54
    0x21caab8: xor    ebp,ebp
    0x21caaba: mov    rdi,QWORD PTR [rsp+0x310]
    0x21caac2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21caac7: mov    r15d,eax
    0x21caaca: mov    rdi,QWORD PTR [r13+0x0]
    0x21caace: call   1f566e0 <GameCore::Definition::District_Adjacency::GetYieldChangeReference() const@plt>
    0x21caad3: sub    rsp,0x8
    0x21caad7: mov    rdi,QWORD PTR [rsp+0x48]
    0x21caadc: mov    esi,r15d
    0x21caadf: mov    rdx,rax
    0x21caae2: mov    ecx,ebp
    0x21caae4: mov    r8,QWORD PTR [rsp+0x38]
    0x21caae9: mov    r9,QWORD PTR [rsp+0x320]
    0x21caaf1: push   0x0
    0x21caaf3: call   1f70a70 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*, std::__1::vector<int, std::__1::allocator<int> >*) const@plt>
    0x21caaf8: add    rsp,0x10
    0x21caafc: lea    rdi,[rsp+0x130]
    0x21cab04: mov    esi,eax
    0x21cab06: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cab0b: lea    rdi,[rsp+0x180]
    0x21cab13: lea    rsi,[rsp+0x130]
    0x21cab1b: mov    edx,ebp
    0x21cab1d: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cab22: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cab27: lea    rdi,[rsp+0x158]
    0x21cab2f: mov    esi,r12d
    0x21cab32: call   1e362d0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x21cab37: mov    rdi,rax
    0x21cab3a: lea    rsi,[rsp+0x180]
    0x21cab42: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cab47: add    ebp,0x1
    0x21cab4a: cmp    ebp,DWORD PTR [rsp+0x4c]
    0x21cab4e: jb     21caaba
    0x21cab54: add    r13,0x8
    0x21cab58: cmp    r13,QWORD PTR [rsp+0x80]
    0x21cab60: jne    21caaa2
    0x21cab66: cs nop WORD PTR [rax+rax*1+0x0]
    0x21cab70: add    rbx,0x8
    0x21cab74: cmp    rbx,r14
    0x21cab77: mov    r13d,DWORD PTR [rsp+0x24]
    0x21cab7c: jne    21ca9d0
    0x21cab82: lea    rdi,[rsp+0x158]
    0x21cab8a: mov    esi,r13d
    0x21cab8d: call   1e362d0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x21cab92: mov    rdi,rsp
    0x21cab95: mov    rsi,rax
    0x21cab98: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cab9d: lea    rdi,[rsp+0x158]
    0x21caba5: call   1fb2700 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::begin()@plt>
    0x21cabaa: mov    rbp,rax
    0x21cabad: lea    rdi,[rsp+0x158]
    0x21cabb5: call   1eee9b0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::end()@plt>
    0x21cabba: mov    r14,rax
    0x21cabbd: cmp    rbp,r14
    0x21cabc0: je     21cabf8
    0x21cabc2: mov    rbx,rbp
    0x21cabc5: add    rbx,0x4
    0x21cabc9: cmp    rbx,r14
    0x21cabcc: je     21cabf8
    0x21cabce: xchg   ax,ax
    0x21cabd0: mov    rdi,rbp
    0x21cabd3: mov    rsi,rbx
    0x21cabd6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cabdb: mov    r15,rbx
    0x21cabde: test   al,al
    0x21cabe0: jne    21cabe5
    0x21cabe2: mov    r15,rbp
    0x21cabe5: add    rbx,0x4
    0x21cabe9: mov    rbp,r15
    0x21cabec: cmp    r14,rbx
    0x21cabef: jne    21cabd0
    0x21cabf1: jmp    21cabfb
    0x21cabf3: jmp    21cb228
    0x21cabf8: mov    r15,rbp
    0x21cabfb: lea    rdi,[rsp+0x158]
    0x21cac03: call   1eee9b0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::end()@plt>
    0x21cac08: cmp    r15,rax
    0x21cac0b: je     21cac45
    0x21cac0d: lea    rdi,[rsp+0x158]
    0x21cac15: mov    esi,r13d
    0x21cac18: call   1e362d0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x21cac1d: mov    rdi,r15
    0x21cac20: mov    rsi,rax
    0x21cac23: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cac28: test   al,al
    0x21cac2a: je     21cac45
    0x21cac2c: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cac31: call   1ee50e0 <GameCore::Definition::District::IsAqueduct() const@plt>
    0x21cac36: test   al,al
    0x21cac38: jne    21cac45
    0x21cac3a: mov    rdi,rsp
    0x21cac3d: mov    rsi,r15
    0x21cac40: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cac45: lea    rdi,[rsp+0x180]
    0x21cac4d: mov    rsi,QWORD PTR [rsp+0x28]
    0x21cac52: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x21cac57: lea    rdi,[rsp+0x180]
    0x21cac5f: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21cac64: test   al,al
    0x21cac66: je     21cad84
    0x21cac6c: lea    rdi,[rsp+0x180]
    0x21cac74: mov    rsi,QWORD PTR [rsp+0x28]
    0x21cac79: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x21cac7e: lea    rdi,[rsp+0x180]
    0x21cac86: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x21cac8b: cvtsi2ss xmm0,DWORD PTR [rax]
    0x21cac8f: mulss  xmm0,DWORD PTR [rip+0xc32ee1]        # 2dfdb78 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x48>
    0x21cac97: lea    rdi,[rsp+0x10]
    0x21cac9c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21caca1: lea    rdi,[rsp+0x128]
    0x21caca9: mov    esi,0x1
    0x21cacae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cacb3: mov    rbx,QWORD PTR [rip+0x1950b96]        # 3b1b850 <GameCore::PSEUDOYIELD_CITY_DEFENSES-0xe4e60>
    0x21cacba: mov    edx,DWORD PTR [rbx]
    0x21cacbc: lea    rdi,[rsp+0x180]
    0x21cacc4: lea    rsi,[rsp+0x128]
    0x21caccc: xor    ecx,ecx
    0x21cacce: mov    r8d,0xffffffff
    0x21cacd4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cacd9: lea    rdi,[rsp+0x120]
    0x21cace1: mov    esi,0x1
    0x21cace6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21caceb: mov    edx,DWORD PTR [rbx]
    0x21caced: lea    rdi,[rsp+0x38]
    0x21cacf2: lea    rsi,[rsp+0x120]
    0x21cacfa: mov    r8d,0xffffffff
    0x21cad00: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cad05: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cad0a: lea    rdi,[rsp+0x118]
    0x21cad12: lea    rsi,[rsp+0x180]
    0x21cad1a: lea    rdx,[rsp+0x38]
    0x21cad1f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cad24: lea    rdi,[rsp+0x110]
    0x21cad2c: lea    rsi,[rsp+0x118]
    0x21cad34: lea    rdx,[rsp+0x180]
    0x21cad3c: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cad41: lea    rdi,[rsp+0x48]
    0x21cad46: mov    esi,0x1
    0x21cad4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cad50: lea    rdi,[rsp+0x18]
    0x21cad55: lea    rsi,[rsp+0x110]
    0x21cad5d: lea    rdx,[rsp+0x48]
    0x21cad62: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21cad67: lea    rbx,[rsp+0x10]
    0x21cad6c: lea    rsi,[rsp+0x18]
    0x21cad71: mov    rdi,rbx
    0x21cad74: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cad79: mov    rdi,rsp
    0x21cad7c: mov    rsi,rbx
    0x21cad7f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cad84: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cad8c: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21cad91: mov    esi,0x1
    0x21cad96: xor    edx,edx
    0x21cad98: mov    ecx,0x1
    0x21cad9d: xor    r8d,r8d
    0x21cada0: xor    r9d,r9d
    0x21cada3: mov    rdi,rax
    0x21cada6: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x21cadab: mov    ebp,eax
    0x21cadad: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21cadb2: mov    rbx,rax
    0x21cadb5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cadba: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21cadbf: mov    rdi,rbx
    0x21cadc2: mov    esi,eax
    0x21cadc4: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21cadc9: mov    rdi,rax
    0x21cadcc: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21cadd1: mov    ebx,eax
    0x21cadd3: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cadd8: call   1e36cb0 <GameCore::Definition::District::IsRequiresPopulation() const@plt>
    0x21caddd: test   al,al
    0x21caddf: je     21cadfa
    0x21cade1: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cade9: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21cadee: mov    rdi,rax
    0x21cadf1: call   1ece160 <GameCore::City::Districts::GetNumAllowedDistricts() const@plt>
    0x21cadf6: cmp    eax,ebp
    0x21cadf8: jle    21cae59
    0x21cadfa: lea    rdi,[rsp+0x10]
    0x21cadff: mov    esi,ebx
    0x21cae01: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cae06: lea    rdi,[rsp+0x108]
    0x21cae0e: lea    rsi,[rsp+0x68]
    0x21cae13: lea    rdx,[rsp+0x10]
    0x21cae18: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cae1d: lea    rdi,[rsp+0x38]
    0x21cae22: movss  xmm0,DWORD PTR [rip+0xc3152a]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cae2a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cae2f: lea    rdi,[rsp+0x180]
    0x21cae37: lea    rsi,[rsp+0x108]
    0x21cae3f: lea    rdx,[rsp+0x38]
    0x21cae44: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cae49: mov    rdi,rsp
    0x21cae4c: lea    rsi,[rsp+0x180]
    0x21cae54: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cae59: mov    rdi,QWORD PTR [rsp+0x30]
    0x21cae5e: mov    rax,QWORD PTR [rdi]
    0x21cae61: call   QWORD PTR [rax+0x38]
    0x21cae64: mov    rdi,rax
    0x21cae67: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21cae6c: cmp    eax,r13d
    0x21cae6f: jne    21caea4
    0x21cae71: lea    rdi,[rsp+0x10]
    0x21cae76: mov    esi,ebx
    0x21cae78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cae7d: lea    rdi,[rsp+0x180]
    0x21cae85: lea    rsi,[rsp+0x68]
    0x21cae8a: lea    rdx,[rsp+0x10]
    0x21cae8f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cae94: mov    rdi,rsp
    0x21cae97: lea    rsi,[rsp+0x180]
    0x21cae9f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21caea4: mov    rdi,QWORD PTR [rsp+0x28]
    0x21caea9: call   1e21340 <GameCore::Definition::District::GetBuildingCollectionReference() const@plt>
    0x21caeae: mov    rbp,rax
    0x21caeb1: mov    rdi,rbp
    0x21caeb4: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x21caeb9: mov    rbx,rax
    0x21caebc: mov    rdi,rbp
    0x21caebf: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x21caec4: mov    r14,rax
    0x21caec7: cmp    rbx,r14
    0x21caeca: je     21cb0ca
    0x21caed0: xor    r12d,r12d
    0x21caed3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21caee0: cmp    QWORD PTR [rbx],0x0
    0x21caee4: je     21caf22
    0x21caee6: mov    rdi,QWORD PTR [rsp+0x8]
    0x21caeeb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21caef0: mov    rbp,rax
    0x21caef3: mov    rdi,QWORD PTR [rbx]
    0x21caef6: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21caefb: mov    rdi,rbp
    0x21caefe: mov    esi,eax
    0x21caf00: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x21caf05: mov    ebp,eax
    0x21caf07: mov    rdi,QWORD PTR [rbx]
    0x21caf0a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21caf0f: cmp    ebp,eax
    0x21caf11: jne    21caf22
    0x21caf13: mov    rdi,QWORD PTR [rbx]
    0x21caf16: call   1ee18d0 <GameCore::Definition::Building::GetRegionalRange() const@plt>
    0x21caf1b: cmp    r12d,eax
    0x21caf1e: cmovl  r12d,eax
    0x21caf22: add    rbx,0x8
    0x21caf26: cmp    r14,rbx
    0x21caf29: jne    21caee0
    0x21caf2b: test   r12d,r12d
    0x21caf2e: jle    21cb0ca
    0x21caf34: mov    rdi,QWORD PTR [rsp+0x8]
    0x21caf39: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21caf3e: mov    rbx,rax
    0x21caf41: mov    rdi,rbx
    0x21caf44: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21caf49: mov    QWORD PTR [rsp+0x180],rax
    0x21caf51: mov    rdi,rbx
    0x21caf54: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21caf59: mov    QWORD PTR [rsp+0x10],rax
    0x21caf5e: lea    rdi,[rsp+0x180]
    0x21caf66: lea    rsi,[rsp+0x10]
    0x21caf6b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21caf70: xor    r14d,r14d
    0x21caf73: test   al,al
    0x21caf75: je     21cb09c
    0x21caf7b: xor    r14d,r14d
    0x21caf7e: lea    r13,[rsp+0x180]
    0x21caf86: mov    rdi,r13
    0x21caf89: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21caf8e: mov    r15,rax
    0x21caf91: cmp    r15,QWORD PTR [rsp+0x310]
    0x21caf99: je     21cb07f
    0x21caf9f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21cafa4: mov    rbp,rax
    0x21cafa7: mov    rdi,r15
    0x21cafaa: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cafaf: mov    rbx,rax
    0x21cafb2: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cafba: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cafbf: mov    rdi,rbp
    0x21cafc2: mov    rsi,rbx
    0x21cafc5: mov    rdx,rax
    0x21cafc8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21cafcd: cmp    eax,r12d
    0x21cafd0: jg     21cb07f
    0x21cafd6: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cafdb: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21cafe0: mov    rbx,rax
    0x21cafe3: mov    rdi,rbx
    0x21cafe6: call   1e8d250 <GameCore::Player::Districts::begin() const@plt>
    0x21cafeb: mov    QWORD PTR [rsp+0x38],rax
    0x21caff0: mov    rdi,rbx
    0x21caff3: call   1eeddf0 <GameCore::Player::Districts::end() const@plt>
    0x21caff8: mov    DWORD PTR [rsp+0x40],r14d
    0x21caffd: mov    QWORD PTR [rsp+0x18],rax
    0x21cb002: lea    rbx,[rsp+0x38]
    0x21cb007: jmp    21cb016
    0x21cb009: lea    rbx,[rsp+0x38]
    0x21cb00e: mov    rdi,rbx
    0x21cb011: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21cb016: mov    rdi,rbx
    0x21cb019: lea    rsi,[rsp+0x18]
    0x21cb01e: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cb023: test   al,al
    0x21cb025: je     21cb072
    0x21cb027: mov    rdi,rbx
    0x21cb02a: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21cb02f: mov    r14,rax
    0x21cb032: mov    rdi,r14
    0x21cb035: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x21cb03a: cmp    eax,DWORD PTR [rsp+0x24]
    0x21cb03e: jne    21cb009
    0x21cb040: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21cb045: mov    rbp,rax
    0x21cb048: mov    rdi,r14
    0x21cb04b: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x21cb050: mov    rbx,rax
    0x21cb053: mov    rdi,r15
    0x21cb056: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cb05b: mov    rdi,rbp
    0x21cb05e: mov    rsi,rbx
    0x21cb061: mov    rdx,rax
    0x21cb064: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21cb069: cmp    eax,r12d
    0x21cb06c: jg     21cb009
    0x21cb06e: xor    eax,eax
    0x21cb070: jmp    21cb077
    0x21cb072: mov    eax,0x1
    0x21cb077: mov    r14d,DWORD PTR [rsp+0x40]
    0x21cb07c: add    r14d,eax
    0x21cb07f: mov    rdi,r13
    0x21cb082: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21cb087: mov    rdi,r13
    0x21cb08a: lea    rsi,[rsp+0x10]
    0x21cb08f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cb094: test   al,al
    0x21cb096: jne    21caf86
    0x21cb09c: add    r14d,0x1
    0x21cb0a0: cvtsi2ss xmm0,r14d
    0x21cb0a5: mulss  xmm0,DWORD PTR [rip+0xc312a7]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cb0ad: lea    rdi,[rsp+0x180]
    0x21cb0b5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cb0ba: mov    rdi,rsp
    0x21cb0bd: lea    rsi,[rsp+0x180]
    0x21cb0c5: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cb0ca: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb0cf: call   1e79ae0 <GameCore::Definition::District::GetAppeal() const@plt>
    0x21cb0d4: test   eax,eax
    0x21cb0d6: je     21cb180
    0x21cb0dc: mov    BYTE PTR [rsp+0x10],0x0
    0x21cb0e1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21cb0e6: mov    rbx,rax
    0x21cb0e9: lea    rbp,[rsp+0x2a0]
    0x21cb0f1: lea    rsi,[rsp+0x10]
    0x21cb0f6: mov    rdi,rbp
    0x21cb0f9: call   21cbfb0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::ValueManager::Value(GameCore::DistrictTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)::$_1, void>(GameCore::AI::ValueManager::Value(GameCore::DistrictTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)::$_1)>
    0x21cb0fe: mov    edx,0x1
    0x21cb103: mov    rdi,rbx
    0x21cb106: mov    rsi,QWORD PTR [rsp+0x30]
    0x21cb10b: mov    rcx,rbp
    0x21cb10e: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21cb113: lea    rdi,[rsp+0x2a0]
    0x21cb11b: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21cb120: cmp    BYTE PTR [rsp+0x10],0x0
    0x21cb125: je     21cb180
    0x21cb127: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb12c: call   1e79ae0 <GameCore::Definition::District::GetAppeal() const@plt>
    0x21cb131: xorps  xmm0,xmm0
    0x21cb134: cvtsi2ss xmm0,eax
    0x21cb138: mulss  xmm0,DWORD PTR [rip+0xc31214]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cb140: lea    rdi,[rsp+0x100]
    0x21cb148: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cb14d: mov    rax,QWORD PTR [rip+0x194b65c]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21cb154: mov    edx,DWORD PTR [rax]
    0x21cb156: lea    rdi,[rsp+0x180]
    0x21cb15e: lea    rsi,[rsp+0x100]
    0x21cb166: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cb16b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cb170: mov    rdi,rsp
    0x21cb173: lea    rsi,[rsp+0x180]
    0x21cb17b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb180: lea    rdi,[rsp+0x38]
    0x21cb185: xor    esi,esi
    0x21cb187: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb18c: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb191: call   1e20a60 <GameCore::Definition::District::GetMilitaryDomain() const@plt>
    0x21cb196: test   rax,rax
    0x21cb199: je     21cb58a
    0x21cb19f: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb1a4: call   1e97070 <GameCore::Definition::District::GetMilitaryDomainHash() const@plt>
    0x21cb1a9: mov    edi,eax
    0x21cb1ab: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21cb1b0: mov    r14d,eax
    0x21cb1b3: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb1bb: mov    esi,r14d
    0x21cb1be: call   1eb81f0 <GameCore::City::Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes) const@plt>
    0x21cb1c3: mov    bl,0x1
    0x21cb1c5: test   al,al
    0x21cb1c7: jne    21cb34b
    0x21cb1cd: lea    rdi,[rsp+0x18]
    0x21cb1d2: mov    esi,0x5
    0x21cb1d7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb1dc: cmp    r14d,0x1
    0x21cb1e0: je     21cb24c
    0x21cb1e2: test   r14d,r14d
    0x21cb1e5: jne    21cb299
    0x21cb1eb: lea    rdi,[rsp+0xf8]
    0x21cb1f3: lea    rsi,[rsp+0x18]
    0x21cb1f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb1fd: mov    rax,QWORD PTR [rip+0x195505c]        # 3b20260 <GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT-0xe04b4>
    0x21cb204: mov    edx,DWORD PTR [rax]
    0x21cb206: lea    rdi,[rsp+0x180]
    0x21cb20e: lea    rsi,[rsp+0xf8]
    0x21cb216: mov    r8d,0xffffffff
    0x21cb21c: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cb221: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cb226: jmp    21cb287
    0x21cb228: xor    esi,esi
    0x21cb22a: mov    rbx,QWORD PTR [rsp+0x70]
    0x21cb22f: mov    rdi,rbx
    0x21cb232: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb237: mov    rax,rbx
    0x21cb23a: add    rsp,0x2d8
    0x21cb241: pop    rbx
    0x21cb242: pop    r12
    0x21cb244: pop    r13
    0x21cb246: pop    r14
    0x21cb248: pop    r15
    0x21cb24a: pop    rbp
    0x21cb24b: ret
    0x21cb24c: lea    rdi,[rsp+0xf0]
    0x21cb254: lea    rsi,[rsp+0x18]
    0x21cb259: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb25e: mov    rax,QWORD PTR [rip+0x193baab]        # 3b06d10 <GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT-0xf9a08>
    0x21cb265: mov    edx,DWORD PTR [rax]
    0x21cb267: lea    rdi,[rsp+0x180]
    0x21cb26f: lea    rsi,[rsp+0xf0]
    0x21cb277: mov    r8d,0xffffffff
    0x21cb27d: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cb282: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cb287: lea    rdi,[rsp+0x18]
    0x21cb28c: lea    rsi,[rsp+0x180]
    0x21cb294: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cb299: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cb29e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21cb2a3: mov    rbx,rax
    0x21cb2a6: mov    rdi,rbx
    0x21cb2a9: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21cb2ae: mov    QWORD PTR [rsp+0x180],rax
    0x21cb2b6: mov    rdi,rbx
    0x21cb2b9: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21cb2be: mov    QWORD PTR [rsp+0x10],rax
    0x21cb2c3: lea    rdi,[rsp+0x180]
    0x21cb2cb: lea    rsi,[rsp+0x10]
    0x21cb2d0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cb2d5: test   al,al
    0x21cb2d7: je     21cb318
    0x21cb2d9: xor    ebx,ebx
    0x21cb2db: lea    rbp,[rsp+0x180]
    0x21cb2e3: lea    r15,[rsp+0x10]
    0x21cb2e8: mov    rdi,rbp
    0x21cb2eb: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21cb2f0: mov    rdi,rax
    0x21cb2f3: mov    esi,r14d
    0x21cb2f6: call   1eb81f0 <GameCore::City::Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes) const@plt>
    0x21cb2fb: or     bl,al
    0x21cb2fd: mov    rdi,rbp
    0x21cb300: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21cb305: mov    rdi,rbp
    0x21cb308: mov    rsi,r15
    0x21cb30b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cb310: test   al,al
    0x21cb312: jne    21cb2e8
    0x21cb314: test   bl,bl
    0x21cb316: jne    21cb33e
    0x21cb318: lea    rdi,[rsp+0x180]
    0x21cb320: mov    esi,0x2
    0x21cb325: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb32a: lea    rdi,[rsp+0x18]
    0x21cb32f: lea    rsi,[rsp+0x180]
    0x21cb337: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cb33c: xor    ebx,ebx
    0x21cb33e: mov    rdi,rsp
    0x21cb341: lea    rsi,[rsp+0x18]
    0x21cb346: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb34b: cmp    r14d,0xffffffff
    0x21cb34f: je     21cb58a
    0x21cb355: test   bl,0x1
    0x21cb358: jne    21cb431
    0x21cb35e: lea    rdi,[rip+0xc2f9aa]        # 2dfad0f <_fini+0xd3b>
    0x21cb365: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21cb36a: mov    ebx,eax
    0x21cb36c: lea    rdi,[rip+0xc6725e]        # 2e325d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xe1>
    0x21cb373: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21cb378: cmp    r14d,0x1
    0x21cb37c: sbb    r13d,r13d
    0x21cb37f: not    r13d
    0x21cb382: or     r13d,eax
    0x21cb385: cmp    r14d,0x1
    0x21cb389: cmove  r13d,ebx
    0x21cb38d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21cb392: mov    rbp,rax
    0x21cb395: mov    rdi,rbp
    0x21cb398: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21cb39d: mov    rbx,rax
    0x21cb3a0: mov    rdi,rbp
    0x21cb3a3: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21cb3a8: mov    r12,rax
    0x21cb3ab: cmp    rbx,r12
    0x21cb3ae: je     21cb58a
    0x21cb3b4: lea    r14,[rsp+0x10]
    0x21cb3b9: lea    r15,[rsp+0x38]
    0x21cb3be: mov    rdi,QWORD PTR [rbx]
    0x21cb3c1: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21cb3c6: cmp    eax,r13d
    0x21cb3c9: jne    21cb423
    0x21cb3cb: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb3d3: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21cb3d8: mov    rbp,rax
    0x21cb3db: mov    rdi,QWORD PTR [rbx]
    0x21cb3de: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21cb3e3: lea    rdi,[rsp+0x180]
    0x21cb3eb: mov    rsi,rbp
    0x21cb3ee: mov    edx,eax
    0x21cb3f0: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x21cb3f5: xor    esi,esi
    0x21cb3f7: mov    rdi,r14
    0x21cb3fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb3ff: lea    rbp,[rsp+0x180]
    0x21cb407: mov    rdi,rbp
    0x21cb40a: mov    rsi,r14
    0x21cb40d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cb412: test   al,al
    0x21cb414: cmovne rbp,r14
    0x21cb418: mov    rdi,r15
    0x21cb41b: mov    rsi,rbp
    0x21cb41e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb423: add    rbx,0x8
    0x21cb427: cmp    r12,rbx
    0x21cb42a: jne    21cb3be
    0x21cb42c: jmp    21cb58a
    0x21cb431: lea    rdi,[rsp+0x180]
    0x21cb439: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cb43e: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cb443: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21cb448: lea    rsi,[rsp+0x180]
    0x21cb450: mov    rdi,rax
    0x21cb453: call   1f0b540 <GameCore::Player::Resources::GetAvailableResourceAmounts(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21cb458: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21cb45d: mov    rbp,rax
    0x21cb460: mov    rdi,rbp
    0x21cb463: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x21cb468: mov    r15,rax
    0x21cb46b: mov    rdi,rbp
    0x21cb46e: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x21cb473: mov    QWORD PTR [rsp+0x40],rax
    0x21cb478: cmp    r15,rax
    0x21cb47b: je     21cb57d
    0x21cb481: lea    rbx,[rsp+0x180]
    0x21cb489: mov    rdi,QWORD PTR [r15]
    0x21cb48c: call   1f3a6d0 <GameCore::Definition::Resource::GetStrategicUnitCollection() const@plt>
    0x21cb491: mov    rbp,rax
    0x21cb494: mov    rdi,rbp
    0x21cb497: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x21cb49c: mov    r14,rax
    0x21cb49f: mov    rdi,rbp
    0x21cb4a2: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x21cb4a7: mov    r12,rax
    0x21cb4aa: cmp    r14,r12
    0x21cb4ad: je     21cb56e
    0x21cb4b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cb4c0: mov    rdi,QWORD PTR [r15]
    0x21cb4c3: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21cb4c8: mov    esi,eax
    0x21cb4ca: mov    rdi,rbx
    0x21cb4cd: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21cb4d2: cmp    DWORD PTR [rax],0x0
    0x21cb4d5: je     21cb561
    0x21cb4db: mov    rdi,QWORD PTR [r15]
    0x21cb4de: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21cb4e3: mov    esi,eax
    0x21cb4e5: mov    rdi,rbx
    0x21cb4e8: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21cb4ed: mov    ebp,DWORD PTR [rax]
    0x21cb4ef: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21cb4f4: mov    rdi,rax
    0x21cb4f7: call   1fb2e30 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const@plt>
    0x21cb4fc: cmp    ebp,eax
    0x21cb4fe: jge    21cb561
    0x21cb500: mov    rax,QWORD PTR [r14]
    0x21cb503: test   rax,rax
    0x21cb506: je     21cb561
    0x21cb508: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb510: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21cb515: mov    rbp,rax
    0x21cb518: mov    rdi,QWORD PTR [r14]
    0x21cb51b: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21cb520: lea    rdi,[rsp+0x10]
    0x21cb525: mov    rsi,rbp
    0x21cb528: mov    edx,eax
    0x21cb52a: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x21cb52f: xor    esi,esi
    0x21cb531: lea    rbp,[rsp+0x18]
    0x21cb536: mov    rdi,rbp
    0x21cb539: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb53e: lea    r13,[rsp+0x10]
    0x21cb543: mov    rdi,r13
    0x21cb546: mov    rsi,rbp
    0x21cb549: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cb54e: test   al,al
    0x21cb550: cmovne r13,rbp
    0x21cb554: lea    rdi,[rsp+0x38]
    0x21cb559: mov    rsi,r13
    0x21cb55c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb561: add    r14,0x8
    0x21cb565: cmp    r12,r14
    0x21cb568: jne    21cb4c0
    0x21cb56e: add    r15,0x8
    0x21cb572: cmp    r15,QWORD PTR [rsp+0x40]
    0x21cb577: jne    21cb489
    0x21cb57d: lea    rdi,[rsp+0x180]
    0x21cb585: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cb58a: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb58f: call   1f2c580 <GameCore::Definition::District::GetMaintenance() const@plt>
    0x21cb594: lea    rdi,[rsp+0xe8]
    0x21cb59c: mov    esi,eax
    0x21cb59e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb5a3: mov    rax,QWORD PTR [rip+0x1941456]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21cb5aa: mov    edx,DWORD PTR [rax]
    0x21cb5ac: lea    rdi,[rsp+0x180]
    0x21cb5b4: lea    rsi,[rsp+0xe8]
    0x21cb5bc: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cb5c1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cb5c6: mov    rdi,rsp
    0x21cb5c9: lea    rsi,[rsp+0x180]
    0x21cb5d1: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cb5d6: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cb5db: call   1ed67d0 <GameCore::Definition::District::GetGreatPersonPointsReference() const@plt>
    0x21cb5e0: mov    rbp,rax
    0x21cb5e3: mov    rdi,rbp
    0x21cb5e6: call   1e9acf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::begin() const@plt>
    0x21cb5eb: mov    rbx,rax
    0x21cb5ee: mov    rdi,rbp
    0x21cb5f1: call   1ed5ee0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::end() const@plt>
    0x21cb5f6: mov    r13,rax
    0x21cb5f9: cmp    rbx,r13
    0x21cb5fc: je     21cb683
    0x21cb602: lea    r14,[rsp+0x280]
    0x21cb60a: lea    r15,[rsp+0x180]
    0x21cb612: mov    r12,rsp
    0x21cb615: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cb620: mov    rdi,QWORD PTR [rbx]
    0x21cb623: test   rdi,rdi
    0x21cb626: je     21cb67a
    0x21cb628: call   1f55d00 <GameCore::Definition::District_GreatPersonPoint::GetGreatPersonClassReference() const@plt>
    0x21cb62d: mov    rdi,rax
    0x21cb630: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21cb635: mov    rbp,rax
    0x21cb638: test   rbp,rbp
    0x21cb63b: je     21cb67a
    0x21cb63d: mov    rdi,QWORD PTR [rbx]
    0x21cb640: call   1ed58f0 <GameCore::Definition::District_GreatPersonPoint::GetPointsPerTurn() const@plt>
    0x21cb645: mov    rdi,r14
    0x21cb648: mov    esi,eax
    0x21cb64a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb64f: mov    rdi,rbp
    0x21cb652: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21cb657: mov    r8d,0xffffffff
    0x21cb65d: mov    rdi,r15
    0x21cb660: mov    rsi,r14
    0x21cb663: mov    edx,eax
    0x21cb665: mov    rcx,QWORD PTR [rsp+0x8]
    0x21cb66a: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cb66f: mov    rdi,r12
    0x21cb672: mov    rsi,r15
    0x21cb675: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb67a: add    rbx,0x8
    0x21cb67e: cmp    r13,rbx
    0x21cb681: jne    21cb620
    0x21cb683: lea    rdi,[rsp+0xe0]
    0x21cb68b: mov    rsi,rsp
    0x21cb68e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb693: mov    r15,QWORD PTR [rsp+0x88]
    0x21cb69b: lea    rdi,[rsp+0xd8]
    0x21cb6a3: mov    rsi,r15
    0x21cb6a6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb6ab: lea    rdi,[rsp+0xd0]
    0x21cb6b3: lea    rsi,[rsp+0xe0]
    0x21cb6bb: lea    rdx,[rsp+0xd8]
    0x21cb6c3: mov    rcx,QWORD PTR [rsp+0x50]
    0x21cb6c8: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21cb6cd: lea    rdi,[rsp+0xc8]
    0x21cb6d5: mov    rsi,rsp
    0x21cb6d8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb6dd: mov    r12,QWORD PTR [rsp+0x58]
    0x21cb6e2: mov    r13d,DWORD PTR [rsp+0x24]
    0x21cb6e7: mov    r14,QWORD PTR [rsp+0x78]
    0x21cb6ec: lea    rdi,[rsp+0xc0]
    0x21cb6f4: mov    rsi,r15
    0x21cb6f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb6fc: lea    rdi,[rsp+0x180]
    0x21cb704: lea    rsi,[rsp+0xc8]
    0x21cb70c: lea    rdx,[rsp+0xc0]
    0x21cb714: mov    ecx,r12d
    0x21cb717: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21cb71c: lea    rdi,[rsp+0x18]
    0x21cb721: lea    rsi,[rsp+0xd0]
    0x21cb729: lea    rdx,[rsp+0x180]
    0x21cb731: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cb736: lea    rdi,[rsp+0x18]
    0x21cb73b: lea    rsi,[rsp+0x38]
    0x21cb740: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb745: mov    rbp,QWORD PTR [rsp+0x28]
    0x21cb74a: mov    rdi,rbp
    0x21cb74d: call   1f78540 <GameCore::Definition::District::GetHousing() const@plt>
    0x21cb752: mov    ebx,eax
    0x21cb754: mov    rdi,rbp
    0x21cb757: call   1ee50e0 <GameCore::Definition::District::IsAqueduct() const@plt>
    0x21cb75c: test   al,al
    0x21cb75e: je     21cb76f
    0x21cb760: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21cb765: mov    rdi,rax
    0x21cb768: call   1e83950 <GameCore::Game::GlobalParameters::CITY_POPULATION_AQUEDUCT_BOOST() const@plt>
    0x21cb76d: add    ebx,eax
    0x21cb76f: test   ebx,ebx
    0x21cb771: jle    21cb82e
    0x21cb777: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb77f: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21cb784: mov    rbp,rax
    0x21cb787: lea    rdi,[rsp+0x278]
    0x21cb78f: mov    rsi,QWORD PTR [rsp+0x30]
    0x21cb794: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21cb799: lea    rsi,[rsp+0x278]
    0x21cb7a1: mov    rdi,rbp
    0x21cb7a4: mov    edx,r13d
    0x21cb7a7: mov    ecx,ebx
    0x21cb7a9: call   1f99930 <GameCore::City::Growth::AdjustHousingForAppeal(GameCore::PlotCoord, GameCore::DistrictTypes, int) const@plt>
    0x21cb7ae: mov    r14d,eax
    0x21cb7b1: mov    rbx,QWORD PTR [rsp+0x310]
    0x21cb7b9: mov    rdi,rbx
    0x21cb7bc: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21cb7c1: mov    rbp,rax
    0x21cb7c4: mov    rdi,rbx
    0x21cb7c7: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x21cb7cc: mov    rbx,rax
    0x21cb7cf: lea    rdi,[rsp+0xb8]
    0x21cb7d7: mov    rsi,r15
    0x21cb7da: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb7df: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb7e7: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21cb7ec: lea    rdi,[rsp+0x180]
    0x21cb7f4: lea    rcx,[rsp+0xb8]
    0x21cb7fc: mov    rsi,rbp
    0x21cb7ff: mov    rdx,rbx
    0x21cb802: mov    r8d,eax
    0x21cb805: mov    r9d,r14d
    0x21cb808: push   QWORD PTR [rsp+0x50]
    0x21cb80c: push   r12
    0x21cb80e: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x21cb813: add    rsp,0x10
    0x21cb817: lea    rdi,[rsp+0x18]
    0x21cb81c: lea    rsi,[rsp+0x180]
    0x21cb824: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb829: mov    r14,QWORD PTR [rsp+0x78]
    0x21cb82e: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cb833: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21cb838: xor    edx,edx
    0x21cb83a: mov    rdi,rax
    0x21cb83d: mov    esi,r13d
    0x21cb840: call   1e79510 <GameCore::Player::Culture::IsCultureBombTrigger(GameCore::DistrictTypes, bool*) const@plt>
    0x21cb845: test   al,al
    0x21cb847: mov    rbx,QWORD PTR [rsp+0x30]
    0x21cb84c: je     21cb893
    0x21cb84e: lea    rdi,[rsp+0xb0]
    0x21cb856: mov    rsi,r15
    0x21cb859: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cb85e: lea    rdi,[rsp+0x180]
    0x21cb866: lea    rsi,[rsp+0xb0]
    0x21cb86e: mov    edx,r12d
    0x21cb871: mov    r8,rbx
    0x21cb874: mov    r9,QWORD PTR [rsp+0x310]
    0x21cb87c: call   1f033b0 <GameCore::AI::ValueManager::CultureBombValue(FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&)@plt>
    0x21cb881: lea    rdi,[rsp+0x18]
    0x21cb886: lea    rsi,[rsp+0x180]
    0x21cb88e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb893: test   r14,r14
    0x21cb896: je     21cba5b
    0x21cb89c: mov    rdi,r14
    0x21cb89f: call   1e07040 <GameCore::Definition::District_XP2::IsPreventsFloods() const@plt>
    0x21cb8a4: test   al,al
    0x21cb8a6: je     21cba1b
    0x21cb8ac: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21cb8b1: mov    r13,rax
    0x21cb8b4: mov    rdi,rbx
    0x21cb8b7: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21cb8bc: mov    rsi,QWORD PTR [rsp+0x178]
    0x21cb8c4: lea    rdi,[rsp+0x180]
    0x21cb8cc: mov    edx,eax
    0x21cb8ce: call   1f406d0 <GameCore::Map::River::Manager::GetRiverTypes(int) const@plt>
    0x21cb8d3: lea    rbx,[rsp+0x180]
    0x21cb8db: mov    rdi,rbx
    0x21cb8de: call   1f7abf0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::begin()@plt>
    0x21cb8e3: mov    r14,rax
    0x21cb8e6: mov    rdi,rbx
    0x21cb8e9: call   1f6c440 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::end()@plt>
    0x21cb8ee: mov    QWORD PTR [rsp+0x40],rax
    0x21cb8f3: cmp    r14,rax
    0x21cb8f6: je     21cba09
    0x21cb8fc: mov    esi,DWORD PTR [r14]
    0x21cb8ff: mov    rdi,QWORD PTR [rsp+0x178]
    0x21cb907: call   1ea19a0 <GameCore::Map::River::Manager::GetRiver(GameCore::NamedRiverTypes) const@plt>
    0x21cb90c: test   rax,rax
    0x21cb90f: je     21cb9f5
    0x21cb915: mov    rdi,rax
    0x21cb918: call   1e35f70 <GameCore::Map::River::Instance::GetRiverFloodplains() const@plt>
    0x21cb91d: mov    rbx,rax
    0x21cb920: mov    rdi,rbx
    0x21cb923: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x21cb928: mov    r12,rax
    0x21cb92b: mov    rdi,rbx
    0x21cb92e: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x21cb933: mov    r15,rax
    0x21cb936: cmp    r12,r15
    0x21cb939: jne    21cb98b
    0x21cb93b: jmp    21cb9f5
    0x21cb940: mov    rdi,rbx
    0x21cb943: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x21cb948: cmp    eax,0xffffffff
    0x21cb94b: je     21cb9ec
    0x21cb951: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21cb956: mov    rbp,rax
    0x21cb959: mov    rdi,rbx
    0x21cb95c: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x21cb961: mov    rdi,rbp
    0x21cb964: mov    esi,eax
    0x21cb966: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x21cb96b: mov    rdi,rax
    0x21cb96e: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x21cb973: test   al,al
    0x21cb975: jne    21cb9ec
    0x21cb977: mov    esi,0x12c
    0x21cb97c: lea    rbx,[rsp+0x10]
    0x21cb981: mov    rdi,rbx
    0x21cb984: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb989: jmp    21cb9df
    0x21cb98b: mov    rax,QWORD PTR [r13+0x0]
    0x21cb98f: mov    esi,DWORD PTR [r12]
    0x21cb993: mov    rdi,r13
    0x21cb996: call   QWORD PTR [rax+0x48]
    0x21cb999: mov    rbx,rax
    0x21cb99c: test   rbx,rbx
    0x21cb99f: je     21cb9ec
    0x21cb9a1: mov    rdi,rbx
    0x21cb9a4: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21cb9a9: mov    ebp,eax
    0x21cb9ab: mov    rdi,QWORD PTR [rsp+0x310]
    0x21cb9b3: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21cb9b8: cmp    ebp,eax
    0x21cb9ba: jne    21cb9ec
    0x21cb9bc: mov    rdi,rbx
    0x21cb9bf: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21cb9c4: cmp    eax,0xffffffff
    0x21cb9c7: je     21cb940
    0x21cb9cd: mov    esi,0x64
    0x21cb9d2: lea    rbx,[rsp+0x10]
    0x21cb9d7: mov    rdi,rbx
    0x21cb9da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cb9df: lea    rdi,[rsp+0x18]
    0x21cb9e4: mov    rsi,rbx
    0x21cb9e7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cb9ec: add    r12,0x4
    0x21cb9f0: cmp    r15,r12
    0x21cb9f3: jne    21cb98b
    0x21cb9f5: add    r14,0x4
    0x21cb9f9: cmp    r14,QWORD PTR [rsp+0x40]
    0x21cb9fe: mov    r12,QWORD PTR [rsp+0x58]
    0x21cba03: jne    21cb8fc
    0x21cba09: lea    rdi,[rsp+0x180]
    0x21cba11: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x21cba16: mov    r14,QWORD PTR [rsp+0x78]
    0x21cba1b: mov    rdi,r14
    0x21cba1e: call   1f73870 <GameCore::Definition::District_XP2::IsCanal() const@plt>
    0x21cba23: test   al,al
    0x21cba25: je     21cba5b
    0x21cba27: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cba2c: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21cba31: mov    rdi,rax
    0x21cba34: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21cba39: imul   esi,eax,0x64
    0x21cba3c: lea    rdi,[rsp+0x180]
    0x21cba44: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cba49: lea    rdi,[rsp+0x18]
    0x21cba4e: lea    rsi,[rsp+0x180]
    0x21cba56: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cba5b: lea    rdi,[rsp+0x48]
    0x21cba60: xor    esi,esi
    0x21cba62: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cba67: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cba6c: call   1e53170 <GameCore::Definition::District::GetProjectCollection() const@plt>
    0x21cba71: mov    rbp,rax
    0x21cba74: mov    rdi,rbp
    0x21cba77: call   1f59e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::begin() const@plt>
    0x21cba7c: mov    rbx,rax
    0x21cba7f: mov    rdi,rbp
    0x21cba82: call   1e27b50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::end() const@plt>
    0x21cba87: mov    r13,rax
    0x21cba8a: mov    r15d,0xffffffff
    0x21cba90: cmp    rbx,r13
    0x21cba93: je     21cbbfc
    0x21cba99: lea    r14,[rsp+0x10]
    0x21cba9e: mov    rdi,QWORD PTR [rbx]
    0x21cbaa1: test   rdi,rdi
    0x21cbaa4: je     21cbbef
    0x21cbaaa: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21cbaaf: mov    ebp,eax
    0x21cbab1: lea    rdi,[rsp+0xa8]
    0x21cbab9: mov    rsi,QWORD PTR [rsp+0x88]
    0x21cbac1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cbac6: mov    rdi,QWORD PTR [rsp+0x268]
    0x21cbace: call   1f7d620 <GameCore::AI::GlobalAi::GetProjectModifierAnalyzers() const@plt>
    0x21cbad3: mov    r12,rax
    0x21cbad6: mov    rdi,QWORD PTR [rbx]
    0x21cbad9: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21cbade: mov    esi,eax
    0x21cbae0: mov    rdi,r12
    0x21cbae3: mov    r12,QWORD PTR [rsp+0x58]
    0x21cbae8: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21cbaed: lea    rdi,[rsp+0xa0]
    0x21cbaf5: mov    esi,ebp
    0x21cbaf7: lea    rdx,[rsp+0xa8]
    0x21cbaff: mov    ecx,r12d
    0x21cbb02: mov    r8,QWORD PTR [rsp+0x50]
    0x21cbb07: mov    r9,QWORD PTR [rsp+0x8]
    0x21cbb0c: push   rax
    0x21cbb0d: push   QWORD PTR [rsp+0x318]
    0x21cbb14: call   1e58480 <GameCore::AI::ValueManager::Value(GameCore::ProjectTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21cbb19: add    rsp,0x10
    0x21cbb1d: mov    rdi,r14
    0x21cbb20: movss  xmm0,DWORD PTR [rip+0xc3f2a8]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x21cbb28: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cbb2d: lea    rdi,[rsp+0x180]
    0x21cbb35: lea    rsi,[rsp+0xa0]
    0x21cbb3d: mov    rdx,r14
    0x21cbb40: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cbb45: mov    rdi,QWORD PTR [rbx]
    0x21cbb48: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21cbb4d: test   al,al
    0x21cbb4f: je     21cbb7f
    0x21cbb51: xor    esi,esi
    0x21cbb53: mov    rdi,r14
    0x21cbb56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cbb5b: lea    rdi,[rsp+0x180]
    0x21cbb63: mov    rsi,r14
    0x21cbb66: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cbb6b: test   al,al
    0x21cbb6d: je     21cbb7f
    0x21cbb6f: add    r15d,0x1
    0x21cbb73: test   r15d,r15d
    0x21cbb76: mov    eax,0x1
    0x21cbb7b: cmovle r15d,eax
    0x21cbb7f: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cbb84: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21cbb89: mov    rbp,rax
    0x21cbb8c: mov    rdi,QWORD PTR [rbx]
    0x21cbb8f: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21cbb94: mov    rdi,rbp
    0x21cbb97: mov    esi,eax
    0x21cbb99: call   1f8a790 <GameCore::AI::GrandStrategic::IsProjectFavored(GameCore::ProjectTypes) const@plt>
    0x21cbb9e: test   al,al
    0x21cbba0: je     21cbbbf
    0x21cbba2: mov    esi,0x3
    0x21cbba7: mov    rdi,r14
    0x21cbbaa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cbbaf: lea    rdi,[rsp+0x180]
    0x21cbbb7: mov    rsi,r14
    0x21cbbba: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cbbbf: xor    esi,esi
    0x21cbbc1: mov    rdi,r14
    0x21cbbc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cbbc9: lea    rbp,[rsp+0x180]
    0x21cbbd1: mov    rdi,rbp
    0x21cbbd4: mov    rsi,r14
    0x21cbbd7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cbbdc: test   al,al
    0x21cbbde: cmovne rbp,r14
    0x21cbbe2: lea    rdi,[rsp+0x48]
    0x21cbbe7: mov    rsi,rbp
    0x21cbbea: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cbbef: add    rbx,0x8
    0x21cbbf3: cmp    r13,rbx
    0x21cbbf6: jne    21cba9e
    0x21cbbfc: xorps  xmm0,xmm0
    0x21cbbff: cvtsi2ss xmm0,r15d
    0x21cbc04: mulss  xmm0,DWORD PTR [rip+0xc30748]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cbc0c: call   1e1c460 <ceilf@plt>
    0x21cbc11: cvttss2si ebx,xmm0
    0x21cbc15: test   ebx,ebx
    0x21cbc17: mov    r14,QWORD PTR [rsp+0x70]
    0x21cbc1c: mov    r15,QWORD PTR [rsp+0x88]
    0x21cbc24: mov    r13d,DWORD PTR [rsp+0x24]
    0x21cbc29: jle    21cbccd
    0x21cbc2f: mov    rdi,QWORD PTR [rsp+0x30]
    0x21cbc34: mov    rax,QWORD PTR [rdi]
    0x21cbc37: call   QWORD PTR [rax+0x38]
    0x21cbc3a: mov    rdi,rax
    0x21cbc3d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21cbc42: cmp    eax,r13d
    0x21cbc45: je     21cbccd
    0x21cbc4b: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cbc50: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21cbc55: mov    edx,0x1
    0x21cbc5a: mov    ecx,0x1
    0x21cbc5f: mov    rdi,rax
    0x21cbc62: mov    esi,r13d
    0x21cbc65: call   1e72460 <GameCore::Player::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x21cbc6a: cmp    eax,ebx
    0x21cbc6c: jle    21cbc7c
    0x21cbc6e: lea    rdi,[rsp+0x18]
    0x21cbc73: xor    esi,esi
    0x21cbc75: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21cbc7a: jmp    21cbccd
    0x21cbc7c: mov    rdi,QWORD PTR [rsp+0x8]
    0x21cbc81: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21cbc86: xor    edx,edx
    0x21cbc88: xor    ecx,ecx
    0x21cbc8a: mov    rdi,rax
    0x21cbc8d: mov    esi,r13d
    0x21cbc90: call   1e72460 <GameCore::Player::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x21cbc95: add    eax,0x1
    0x21cbc98: lea    rdi,[rsp+0x10]
    0x21cbc9d: mov    esi,eax
    0x21cbc9f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cbca4: lea    rdi,[rsp+0x180]
    0x21cbcac: lea    rsi,[rsp+0x48]
    0x21cbcb1: lea    rdx,[rsp+0x10]
    0x21cbcb6: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cbcbb: lea    rdi,[rsp+0x18]
    0x21cbcc0: lea    rsi,[rsp+0x180]
    0x21cbcc8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cbccd: lea    rdi,[rsp+0x180]
    0x21cbcd5: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21cbcda: mov    DWORD PTR [rsp+0x234],r12d
    0x21cbce2: mov    rax,QWORD PTR [rsp+0x50]
    0x21cbce7: mov    DWORD PTR [rsp+0x238],eax
    0x21cbcee: mov    rax,QWORD PTR [rsp+0x310]
    0x21cbcf6: mov    QWORD PTR [rsp+0x1f0],rax
    0x21cbcfe: mov    DWORD PTR [rsp+0x19c],r13d
    0x21cbd06: mov    rax,QWORD PTR [rsp+0x8]
    0x21cbd0b: mov    QWORD PTR [rsp+0x200],rax
    0x21cbd13: mov    rdi,r15
    0x21cbd16: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21cbd1b: movss  DWORD PTR [rsp+0x23c],xmm0
    0x21cbd24: lea    rdi,[rsp+0x10]
    0x21cbd29: lea    rsi,[rsp+0x180]
    0x21cbd31: mov    rdx,QWORD PTR [rsp+0x260]
    0x21cbd39: mov    rbx,QWORD PTR [rsp+0x318]
    0x21cbd41: mov    rcx,rbx
    0x21cbd44: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cbd49: lea    rdi,[rsp+0x18]
    0x21cbd4e: lea    rsi,[rsp+0x10]
    0x21cbd53: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cbd58: mov    rdi,rbx
    0x21cbd5b: call   1f5aec0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21cbd60: test   eax,eax
    0x21cbd62: jne    21cbe04
    0x21cbd68: mov    rdi,rbx
    0x21cbd6b: call   1e622c0 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21cbd70: mov    rbx,rax
    0x21cbd73: mov    rbp,QWORD PTR [rsp+0x30]
    0x21cbd78: lea    rdi,[rsp+0x10]
    0x21cbd7d: mov    rsi,rbp
    0x21cbd80: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21cbd85: mov    rax,QWORD PTR [rsp+0x10]
    0x21cbd8a: mov    QWORD PTR [rbx],rax
    0x21cbd8d: mov    rdi,rbp
    0x21cbd90: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21cbd95: mov    DWORD PTR [rbx+0x8],eax
    0x21cbd98: mov    DWORD PTR [rbx+0x10],r13d
    0x21cbd9c: lea    rdi,[rsp+0x10]
    0x21cbda1: mov    rsi,rbp
    0x21cbda4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21cbda9: lea    rdi,[rsp+0x90]
    0x21cbdb1: mov    rsi,r15
    0x21cbdb4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cbdb9: lea    rdi,[rsp+0x98]
    0x21cbdc1: lea    rsi,[rsp+0x10]
    0x21cbdc6: lea    rcx,[rsp+0x90]
    0x21cbdce: mov    rdx,QWORD PTR [rsp+0x318]
    0x21cbdd6: mov    r8d,r12d
    0x21cbdd9: mov    r9,QWORD PTR [rsp+0x50]
    0x21cbdde: push   QWORD PTR [rsp+0x310]
    0x21cbde5: push   QWORD PTR [rsp+0x10]
    0x21cbde9: call   1fa1c30 <GameCore::AI::ValueManager::AdjacenciesWithChanges(GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x21cbdee: add    rsp,0x10
    0x21cbdf2: lea    rdi,[rsp+0x18]
    0x21cbdf7: lea    rsi,[rsp+0x98]
    0x21cbdff: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cbe04: lea    rsi,[rsp+0x18]
    0x21cbe09: mov    rbx,r14
    0x21cbe0c: mov    rdi,rbx
    0x21cbe0f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cbe14: lea    rdi,[rsp+0x180]
    0x21cbe1c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21cbe21: lea    rdi,[rsp+0x158]
    0x21cbe29: call   1f93d70 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x21cbe2e: jmp    21cb237
    0x21cbe33: jmp    21cbe86
    0x21cbe35: jmp    21cbf8a
    0x21cbe3a: jmp    21cbf8a
    0x21cbe3f: jmp    21cbf8a
    0x21cbe44: jmp    21cbe86
    0x21cbe46: jmp    21cbf8a
    0x21cbe4b: jmp    21cbf4a
    0x21cbe50: jmp    21cbf4a
    0x21cbe55: jmp    21cbf8a
    0x21cbe5a: jmp    21cbf8a
    0x21cbe5f: jmp    21cbf8a
    0x21cbe64: jmp    21cbf8a
    0x21cbe69: jmp    21cbf8a
    0x21cbe6e: jmp    21cbf8a
    0x21cbe73: jmp    21cbf8a
    0x21cbe78: jmp    21cbf8a
    0x21cbe7d: jmp    21cbe86
    0x21cbe7f: jmp    21cbe86
    0x21cbe81: jmp    21cbf8a
    0x21cbe86: mov    rbx,rax
    0x21cbe89: lea    rdi,[rsp+0x180]
    0x21cbe91: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21cbe96: jmp    21cbf8d
    0x21cbe9b: jmp    21cbf8a
    0x21cbea0: jmp    21cbf8a
    0x21cbea5: jmp    21cbf8a
    0x21cbeaa: jmp    21cbf8a
    0x21cbeaf: jmp    21cbf8a
    0x21cbeb4: jmp    21cbf8a
    0x21cbeb9: jmp    21cbf8a
    0x21cbebe: jmp    21cbf8a
    0x21cbec3: jmp    21cbf8a
    0x21cbec8: jmp    21cbf8a
    0x21cbecd: jmp    21cbf8a
    0x21cbed2: jmp    21cbf8a
    0x21cbed7: jmp    21cbf8a
    0x21cbedc: mov    rbx,rax
    0x21cbedf: lea    rdi,[rsp+0x2a0]
    0x21cbee7: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21cbeec: jmp    21cbf8d
    0x21cbef1: jmp    21cbf8a
    0x21cbef6: jmp    21cbf8a
    0x21cbefb: jmp    21cbf8a
    0x21cbf00: jmp    21cbf8a
    0x21cbf05: jmp    21cbf8a
    0x21cbf0a: jmp    21cbf8a
    0x21cbf0c: jmp    21cbf8a
    0x21cbf0e: jmp    21cbf8a
    0x21cbf10: jmp    21cbf8a
    0x21cbf12: jmp    21cbf8a
    0x21cbf14: jmp    21cbf8a
    0x21cbf16: jmp    21cbf8a
    0x21cbf18: jmp    21cbf8a
    0x21cbf1a: jmp    21cbf8a
    0x21cbf1c: jmp    21cbf8a
    0x21cbf1e: jmp    21cbf8a
    0x21cbf20: jmp    21cbf8a
    0x21cbf22: jmp    21cbf8a
    0x21cbf24: jmp    21cbf8a
    0x21cbf26: jmp    21cbf8a
    0x21cbf28: jmp    21cbf8a
    0x21cbf2a: jmp    21cbf8a
    0x21cbf2c: jmp    21cbf8a
    0x21cbf2e: jmp    21cbf64
    0x21cbf30: jmp    21cbf64
    0x21cbf32: jmp    21cbf8a
    0x21cbf34: jmp    21cbf8a
    0x21cbf36: jmp    21cbf64
    0x21cbf38: jmp    21cbf8a
    0x21cbf3a: jmp    21cbf8a
    0x21cbf3c: jmp    21cbf8a
    0x21cbf3e: jmp    21cbf8a
    0x21cbf40: jmp    21cbf8a
    0x21cbf42: jmp    21cbf8a
    0x21cbf44: jmp    21cbf8a
    0x21cbf46: jmp    21cbf8a
    0x21cbf48: jmp    21cbf4a
    0x21cbf4a: mov    rbx,rax
    0x21cbf4d: lea    rdi,[rsp+0x180]
    0x21cbf55: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cbf5a: jmp    21cbf8d
    0x21cbf5c: jmp    21cbf8a
    0x21cbf5e: jmp    21cbf8a
    0x21cbf60: jmp    21cbf8a
    0x21cbf62: jmp    21cbf8a
    0x21cbf64: mov    rbx,rax
    0x21cbf67: lea    rdi,[rsp+0x180]
    0x21cbf6f: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x21cbf74: jmp    21cbf8d
    0x21cbf76: jmp    21cbf8a
    0x21cbf78: jmp    21cbf8a
    0x21cbf7a: jmp    21cbf8a
    0x21cbf7c: jmp    21cbf8a
    0x21cbf7e: jmp    21cbf8a
    0x21cbf80: jmp    21cbf8a
    0x21cbf82: jmp    21cbf8a
    0x21cbf84: jmp    21cbf8a
    0x21cbf86: jmp    21cbf8a
    0x21cbf88: jmp    21cbf8a
    0x21cbf8a: mov    rbx,rax
    0x21cbf8d: lea    rdi,[rsp+0x158]
    0x21cbf95: call   1f93d70 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x21cbf9a: mov    rdi,rbx
    0x21cbf9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ca260);
}

// Linux XP2 RVA 0x21cbfd0
FixedPointT<8> ValueManager::Value(GameCore::ProjectTypes project, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const ModList * mods) {
    /* XP2 assembly
    0x21cbfd0: push   rbp
    0x21cbfd1: push   r15
    0x21cbfd3: push   r14
    0x21cbfd5: push   r13
    0x21cbfd7: push   r12
    0x21cbfd9: push   rbx
    0x21cbfda: sub    rsp,0x218
    0x21cbfe1: mov    QWORD PTR [rsp+0x10],r9
    0x21cbfe6: mov    QWORD PTR [rsp+0x40],rdx
    0x21cbfeb: mov    r14d,esi
    0x21cbfee: mov    r13,rdi
    0x21cbff1: mov    DWORD PTR [rsp+0x24],r8d
    0x21cbff6: mov    rax,rcx
    0x21cbff9: mov    QWORD PTR [rsp+0x38],rax
    0x21cbffe: cmp    ecx,r8d
    0x21cc001: jge    21cc682
    0x21cc007: lea    rdi,[rsp+0x8]
    0x21cc00c: xor    esi,esi
    0x21cc00e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc013: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x21cc018: mov    rdi,rax
    0x21cc01b: mov    esi,r14d
    0x21cc01e: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x21cc023: mov    QWORD PTR [rsp+0x18],rax
    0x21cc028: call   1f15dc0 <GameCore::Definitions::GetProject_XP2Definitions()@plt>
    0x21cc02d: mov    rbx,rax
    0x21cc030: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc035: call   1fb6650 <GameCore::Definition::Project::GetProjectTypeHash() const@plt>
    0x21cc03a: mov    rdi,rbx
    0x21cc03d: mov    esi,eax
    0x21cc03f: call   1f7f9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::Find(unsigned int) const@plt>
    0x21cc044: mov    QWORD PTR [rsp+0x30],rax
    0x21cc049: mov    rsi,QWORD PTR [rsp+0x18]
    0x21cc04e: lea    rbx,[rsp+0x130]
    0x21cc056: mov    rdi,rbx
    0x21cc059: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x21cc05e: mov    rdi,rbx
    0x21cc061: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21cc066: test   al,al
    0x21cc068: mov    DWORD PTR [rsp+0x4c],r14d
    0x21cc06d: je     21cc0a8
    0x21cc06f: mov    rsi,QWORD PTR [rsp+0x18]
    0x21cc074: lea    rbx,[rsp+0x58]
    0x21cc079: mov    rdi,rbx
    0x21cc07c: call   1e73150 <GameCore::Definition::Project::GetMaxPlayerInstances() const@plt>
    0x21cc081: mov    rdi,rbx
    0x21cc084: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x21cc089: mov    ebx,DWORD PTR [rax]
    0x21cc08b: mov    rdi,QWORD PTR [rsp+0x10]
    0x21cc090: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21cc095: mov    rdi,rax
    0x21cc098: mov    esi,r14d
    0x21cc09b: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x21cc0a0: cmp    ebx,eax
    0x21cc0a2: jle    21cc696
    0x21cc0a8: mov    QWORD PTR [rsp+0x90],r13
    0x21cc0b0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc0b5: call   1e6fb20 <GameCore::Definition::Project::GetAntecedantProjectCollectionReference() const@plt>
    0x21cc0ba: mov    rbx,rax
    0x21cc0bd: mov    rdi,rbx
    0x21cc0c0: call   1efbd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::begin() const@plt>
    0x21cc0c5: mov    r13,rax
    0x21cc0c8: mov    rdi,rbx
    0x21cc0cb: call   1eb7e40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::end() const@plt>
    0x21cc0d0: mov    QWORD PTR [rsp+0x28],rax
    0x21cc0d5: cmp    r13,rax
    0x21cc0d8: je     21cc2a9
    0x21cc0de: xchg   ax,ax
    0x21cc0e0: mov    rdi,QWORD PTR [r13+0x0]
    0x21cc0e4: test   rdi,rdi
    0x21cc0e7: je     21cc29a
    0x21cc0ed: call   1f08640 <GameCore::Definition::ProjectPrereq::GetProjectReference() const@plt>
    0x21cc0f2: mov    r14,rax
    0x21cc0f5: mov    rdi,r14
    0x21cc0f8: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21cc0fd: mov    r12d,eax
    0x21cc100: mov    rbx,QWORD PTR [rsp+0x250]
    0x21cc108: mov    rdi,rbx
    0x21cc10b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21cc110: mov    r15,rax
    0x21cc113: xor    esi,esi
    0x21cc115: lea    rbp,[rsp+0x128]
    0x21cc11d: mov    rdi,rbp
    0x21cc120: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc125: mov    rdi,r15
    0x21cc128: mov    esi,r12d
    0x21cc12b: mov    rdx,rbp
    0x21cc12e: call   1f8fad0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::ProjectTypes, FixedPointT<8u>) const@plt>
    0x21cc133: mov    ebp,eax
    0x21cc135: lea    r15,[rsp+0x120]
    0x21cc13d: mov    rdi,r15
    0x21cc140: mov    rsi,QWORD PTR [rsp+0x40]
    0x21cc145: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc14a: mov    rax,QWORD PTR [rsp+0x38]
    0x21cc14f: lea    ecx,[rax+rbp*1]
    0x21cc152: mov    rax,QWORD PTR [rsp+0x10]
    0x21cc157: lea    rbp,[rsp+0x130]
    0x21cc15f: mov    rdi,rbp
    0x21cc162: mov    esi,r12d
    0x21cc165: mov    rdx,r15
    0x21cc168: mov    r9,rax
    0x21cc16b: mov    r8d,DWORD PTR [rsp+0x24]
    0x21cc170: push   0x0
    0x21cc172: push   rbx
    0x21cc173: call   1e58480 <GameCore::AI::ValueManager::Value(GameCore::ProjectTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21cc178: add    rsp,0x10
    0x21cc17c: mov    esi,0xc8
    0x21cc181: lea    rbx,[rsp+0x58]
    0x21cc186: mov    rdi,rbx
    0x21cc189: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc18e: mov    rdi,rbp
    0x21cc191: mov    rsi,rbx
    0x21cc194: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cc199: test   al,al
    0x21cc19b: cmovne rbp,rbx
    0x21cc19f: lea    rdi,[rsp+0x8]
    0x21cc1a4: mov    rsi,rbp
    0x21cc1a7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc1ac: mov    rdi,r14
    0x21cc1af: call   1f35c00 <GameCore::Definition::Project::GetPrereqResourceReference() const@plt>
    0x21cc1b4: test   rax,rax
    0x21cc1b7: je     21cc29a
    0x21cc1bd: lea    rbp,[rsp+0x118]
    0x21cc1c5: mov    rdi,rbp
    0x21cc1c8: movss  xmm0,DWORD PTR [rip+0xc66fa0]        # 2e33170 <typeinfo name for GameCore::AI::UnitProduction+0xaf0>
    0x21cc1d0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cc1d5: mov    rax,QWORD PTR [rip+0x1949d74]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x21cc1dc: mov    edx,DWORD PTR [rax]
    0x21cc1de: mov    r8d,0xffffffff
    0x21cc1e4: lea    r12,[rsp+0x130]
    0x21cc1ec: mov    rdi,r12
    0x21cc1ef: mov    rsi,rbp
    0x21cc1f2: mov    r15,QWORD PTR [rsp+0x10]
    0x21cc1f7: mov    rcx,r15
    0x21cc1fa: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc1ff: lea    r14,[rsp+0x8]
    0x21cc204: mov    rdi,r14
    0x21cc207: mov    rsi,r12
    0x21cc20a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc20f: mov    esi,0x1f4
    0x21cc214: lea    rbp,[rsp+0x110]
    0x21cc21c: mov    rdi,rbp
    0x21cc21f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc224: mov    rax,QWORD PTR [rip+0x1949d25]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x21cc22b: mov    edx,DWORD PTR [rax]
    0x21cc22d: mov    r8d,0xffffffff
    0x21cc233: lea    r14,[rsp+0x108]
    0x21cc23b: mov    rdi,r14
    0x21cc23e: mov    rsi,rbp
    0x21cc241: mov    rcx,r15
    0x21cc244: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc249: mov    esi,0x1f4
    0x21cc24e: lea    rbx,[rsp+0x100]
    0x21cc256: mov    rdi,rbx
    0x21cc259: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc25e: mov    rax,QWORD PTR [rip+0x1949ceb]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x21cc265: mov    edx,DWORD PTR [rax]
    0x21cc267: xor    ecx,ecx
    0x21cc269: mov    r8d,0xffffffff
    0x21cc26f: lea    rbp,[rsp+0x58]
    0x21cc274: mov    rdi,rbp
    0x21cc277: mov    rsi,rbx
    0x21cc27a: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc27f: mov    rdi,r12
    0x21cc282: mov    rsi,r14
    0x21cc285: mov    rdx,rbp
    0x21cc288: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cc28d: lea    rdi,[rsp+0x8]
    0x21cc292: mov    rsi,r12
    0x21cc295: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc29a: add    r13,0x8
    0x21cc29e: cmp    QWORD PTR [rsp+0x28],r13
    0x21cc2a3: jne    21cc0e0
    0x21cc2a9: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc2ae: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21cc2b3: test   al,al
    0x21cc2b5: je     21cc3e1
    0x21cc2bb: lea    rbx,[rsp+0x130]
    0x21cc2c3: mov    rdi,rbx
    0x21cc2c6: mov    rsi,rbx
    0x21cc2c9: call   21d0ce0 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::function<GameCore::AI::ValueManager::Value(GameCore::ProjectTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)::$_4, void>(GameCore::AI::ValueManager::Value(GameCore::ProjectTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)::$_4)>
    0x21cc2ce: lea    rdx,[rsp+0x18]
    0x21cc2d3: xor    esi,esi
    0x21cc2d5: mov    rdi,rbx
    0x21cc2d8: call   1fb6d60 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::operator()(int, GameCore::Definition::Project const* const&) const@plt>
    0x21cc2dd: imul   eax,eax
    0x21cc2e0: lea    rdi,[rsp+0x88]
    0x21cc2e8: mov    esi,eax
    0x21cc2ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc2ef: mov    rax,QWORD PTR [rip+0x194acea]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x21cc2f6: mov    edx,DWORD PTR [rax]
    0x21cc2f8: lea    rdi,[rsp+0x58]
    0x21cc2fd: lea    rsi,[rsp+0x88]
    0x21cc305: mov    r8d,0xffffffff
    0x21cc30b: mov    rcx,QWORD PTR [rsp+0x10]
    0x21cc310: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc315: lea    rdi,[rsp+0x8]
    0x21cc31a: lea    rsi,[rsp+0x58]
    0x21cc31f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc324: mov    rdi,QWORD PTR [rsp+0x10]
    0x21cc329: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21cc32e: mov    r14,rax
    0x21cc331: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x21cc336: mov    rbx,rax
    0x21cc339: mov    rdi,rbx
    0x21cc33c: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x21cc341: mov    rbp,rax
    0x21cc344: mov    rdi,rbx
    0x21cc347: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x21cc34c: mov    rbx,rax
    0x21cc34f: cmp    rbp,rbx
    0x21cc352: je     21cc3d4
    0x21cc358: lea    r15,[rsp+0xf8]
    0x21cc360: lea    r12,[rsp+0x58]
    0x21cc365: lea    r13,[rsp+0x8]
    0x21cc36a: nop    WORD PTR [rax+rax*1+0x0]
    0x21cc370: mov    rdi,QWORD PTR [rbp+0x0]
    0x21cc374: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21cc379: test   al,al
    0x21cc37b: je     21cc3cb
    0x21cc37d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21cc381: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21cc386: mov    rdi,r14
    0x21cc389: mov    esi,eax
    0x21cc38b: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x21cc390: test   eax,eax
    0x21cc392: jle    21cc3cb
    0x21cc394: mov    esi,0x1
    0x21cc399: mov    rdi,r15
    0x21cc39c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc3a1: mov    rax,QWORD PTR [rip+0x194ac38]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x21cc3a8: mov    edx,DWORD PTR [rax]
    0x21cc3aa: mov    r8d,0xffffffff
    0x21cc3b0: mov    rdi,r12
    0x21cc3b3: mov    rsi,r15
    0x21cc3b6: mov    rcx,QWORD PTR [rsp+0x10]
    0x21cc3bb: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc3c0: mov    rdi,r13
    0x21cc3c3: mov    rsi,r12
    0x21cc3c6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc3cb: add    rbp,0x8
    0x21cc3cf: cmp    rbx,rbp
    0x21cc3d2: jne    21cc370
    0x21cc3d4: lea    rdi,[rsp+0x130]
    0x21cc3dc: call   1e28660 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::~function()@plt>
    0x21cc3e1: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc3e6: call   1fa3a70 <GameCore::Definition::Project::GetGreatPersonPointsReference() const@plt>
    0x21cc3eb: mov    rbp,rax
    0x21cc3ee: mov    rdi,rbp
    0x21cc3f1: call   1f360d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::begin() const@plt>
    0x21cc3f6: mov    rbx,rax
    0x21cc3f9: mov    rdi,rbp
    0x21cc3fc: mov    r14,QWORD PTR [rsp+0x10]
    0x21cc401: call   1f76d00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::end() const@plt>
    0x21cc406: mov    QWORD PTR [rsp+0xb0],rax
    0x21cc40e: cmp    rbx,rax
    0x21cc411: je     21cc54a
    0x21cc417: nop    WORD PTR [rax+rax*1+0x0]
    0x21cc420: mov    rdi,QWORD PTR [rbx]
    0x21cc423: test   rdi,rdi
    0x21cc426: je     21cc538
    0x21cc42c: call   1f8c180 <GameCore::Definition::Project_GreatPersonPoint::GetGreatPersonClassReference() const@plt>
    0x21cc431: mov    rdi,rax
    0x21cc434: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21cc439: mov    rdi,rax
    0x21cc43c: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21cc441: mov    DWORD PTR [rsp+0x28],eax
    0x21cc445: mov    rdi,QWORD PTR [rbx]
    0x21cc448: call   1f5dc50 <GameCore::Definition::Project_GreatPersonPoint::GetPoints() const@plt>
    0x21cc44d: mov    r15d,eax
    0x21cc450: mov    rdi,QWORD PTR [rbx]
    0x21cc453: call   1f94190 <GameCore::Definition::Project_GreatPersonPoint::GetPointProgressionParam1() const@plt>
    0x21cc458: mov    r12d,eax
    0x21cc45b: mov    rdi,r14
    0x21cc45e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21cc463: mov    rdi,rax
    0x21cc466: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x21cc46b: mov    ebp,eax
    0x21cc46d: mov    rdi,r14
    0x21cc470: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21cc475: mov    rdi,rax
    0x21cc478: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x21cc47d: cmp    ebp,eax
    0x21cc47f: jle    21cc4a0
    0x21cc481: mov    rdi,r14
    0x21cc484: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21cc489: mov    rdi,rax
    0x21cc48c: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x21cc491: jmp    21cc4b0
    0x21cc493: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cc4a0: mov    rdi,r14
    0x21cc4a3: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21cc4a8: mov    rdi,rax
    0x21cc4ab: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x21cc4b0: mov    r13d,eax
    0x21cc4b3: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21cc4b8: mov    esi,0x1
    0x21cc4bd: mov    rdi,rax
    0x21cc4c0: mov    edx,r15d
    0x21cc4c3: mov    ecx,r12d
    0x21cc4c6: mov    r8d,r13d
    0x21cc4c9: mov    r9,r14
    0x21cc4cc: call   1f9ddb0 <GameCore::Rules::Economic::Instance::ComputeCostEscalation(GameCore::CostProgressionModels, int, int, int, GameCore::Player::Instance const*)@plt>
    0x21cc4d1: lea    r15,[rsp+0xf0]
    0x21cc4d9: mov    rdi,r15
    0x21cc4dc: mov    esi,eax
    0x21cc4de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc4e3: mov    r8d,0xffffffff
    0x21cc4e9: lea    r12,[rsp+0xe8]
    0x21cc4f1: mov    rdi,r12
    0x21cc4f4: mov    rsi,r15
    0x21cc4f7: mov    edx,DWORD PTR [rsp+0x28]
    0x21cc4fb: mov    rcx,r14
    0x21cc4fe: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc503: mov    esi,0x4
    0x21cc508: lea    rbp,[rsp+0x58]
    0x21cc50d: mov    rdi,rbp
    0x21cc510: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc515: lea    r15,[rsp+0x130]
    0x21cc51d: mov    rdi,r15
    0x21cc520: mov    rsi,r12
    0x21cc523: mov    rdx,rbp
    0x21cc526: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cc52b: lea    rdi,[rsp+0x8]
    0x21cc530: mov    rsi,r15
    0x21cc533: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc538: add    rbx,0x8
    0x21cc53c: cmp    QWORD PTR [rsp+0xb0],rbx
    0x21cc544: jne    21cc420
    0x21cc54a: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc54f: call   1f62a00 <GameCore::Definition::Project::IsOuterDefenseRepair() const@plt>
    0x21cc554: test   al,al
    0x21cc556: je     21cc5e5
    0x21cc55c: mov    rdi,QWORD PTR [rsp+0x250]
    0x21cc564: call   1f2f720 <GameCore::City::Instance::GetCombat() const@plt>
    0x21cc569: mov    rdi,rax
    0x21cc56c: call   1e86240 <GameCore::City::Combat::GetHighestOuterDefenseDamage() const@plt>
    0x21cc571: test   eax,eax
    0x21cc573: jle    21cc5e5
    0x21cc575: mov    r14,QWORD PTR [rsp+0x250]
    0x21cc57d: mov    rdi,r14
    0x21cc580: call   1f2f720 <GameCore::City::Instance::GetCombat() const@plt>
    0x21cc585: mov    rdi,rax
    0x21cc588: call   1e86240 <GameCore::City::Combat::GetHighestOuterDefenseDamage() const@plt>
    0x21cc58d: mov    ebx,eax
    0x21cc58f: mov    rdi,r14
    0x21cc592: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21cc597: mov    ebp,eax
    0x21cc599: imul   ebp,ebx
    0x21cc59c: mov    rdi,r14
    0x21cc59f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21cc5a4: xor    esi,esi
    0x21cc5a6: mov    edx,0x1
    0x21cc5ab: xor    ecx,ecx
    0x21cc5ad: xor    r8d,r8d
    0x21cc5b0: xor    r9d,r9d
    0x21cc5b3: mov    rdi,rax
    0x21cc5b6: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x21cc5bb: imul   eax,ebp
    0x21cc5be: mov    r14,QWORD PTR [rsp+0x10]
    0x21cc5c3: add    eax,eax
    0x21cc5c5: lea    esi,[rax+rax*4]
    0x21cc5c8: lea    rbx,[rsp+0x130]
    0x21cc5d0: mov    rdi,rbx
    0x21cc5d3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc5d8: lea    rdi,[rsp+0x8]
    0x21cc5dd: mov    rsi,rbx
    0x21cc5e0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc5e5: lea    rdi,[rsp+0x80]
    0x21cc5ed: movss  xmm0,DWORD PTR [rip+0xc2fd5f]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cc5f5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cc5fa: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x21cc5ff: mov    r15,rax
    0x21cc602: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc607: call   1dff780 <GameCore::Definition::Project::IsUnlocksFromEffect() const@plt>
    0x21cc60c: test   al,al
    0x21cc60e: jne    21cc62e
    0x21cc610: cmp    QWORD PTR [rsp+0x30],0x0
    0x21cc616: je     21cc7c9
    0x21cc61c: mov    rdi,QWORD PTR [rsp+0x30]
    0x21cc621: call   1e360c0 <GameCore::Definition::Project_XP2::IsUnlocksFromEffect() const@plt>
    0x21cc626: test   al,al
    0x21cc628: je     21cc7c9
    0x21cc62e: mov    rdi,r14
    0x21cc631: mov    esi,DWORD PTR [rsp+0x4c]
    0x21cc635: call   1f3a450 <GameCore::Player::Instance::GetSpecialAllowedProject(GameCore::ProjectTypes) const@plt>
    0x21cc63a: test   al,al
    0x21cc63c: je     21cc7c9
    0x21cc642: mov    rdi,r14
    0x21cc645: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21cc64a: cmp    eax,0xffffffff
    0x21cc64d: je     21cc698
    0x21cc64f: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21cc654: mov    rbx,rax
    0x21cc657: mov    rdi,r14
    0x21cc65a: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21cc65f: mov    rdi,rbx
    0x21cc662: mov    esi,eax
    0x21cc664: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21cc669: mov    rdi,rax
    0x21cc66c: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21cc671: mov    DWORD PTR [rsp+0x28],eax
    0x21cc675: cmp    QWORD PTR [rsp+0x30],0x0
    0x21cc67b: jne    21cc6ac
    0x21cc67d: jmp    21cc7c9
    0x21cc682: mov    rsi,QWORD PTR [rip+0x193fcff]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cc689: mov    rdi,r13
    0x21cc68c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc691: jmp    21ccbe7
    0x21cc696: jmp    21cc682
    0x21cc698: mov    DWORD PTR [rsp+0x28],0x1
    0x21cc6a0: cmp    QWORD PTR [rsp+0x30],0x0
    0x21cc6a6: je     21cc7c9
    0x21cc6ac: mov    rdi,QWORD PTR [rsp+0x30]
    0x21cc6b1: call   1f41b50 <GameCore::Definition::Project_XP2::GetEmergencyScoreCollectionReference() const@plt>
    0x21cc6b6: mov    rbp,rax
    0x21cc6b9: mov    rdi,rbp
    0x21cc6bc: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x21cc6c1: mov    rbx,rax
    0x21cc6c4: mov    rdi,rbp
    0x21cc6c7: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x21cc6cc: mov    r14,rax
    0x21cc6cf: cmp    rbx,r14
    0x21cc6d2: je     21cc7c9
    0x21cc6d8: lea    r12,[rsp+0x130]
    0x21cc6e0: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x21cc6e5: mov    rbp,rax
    0x21cc6e8: mov    rdi,QWORD PTR [rbx]
    0x21cc6eb: call   1e9fd70 <GameCore::Definition::EmergencyScoreSource::GetEmergencyTypeHash() const@plt>
    0x21cc6f0: mov    rdi,rbp
    0x21cc6f3: mov    rbp,QWORD PTR [rsp+0x10]
    0x21cc6f8: mov    esi,eax
    0x21cc6fa: call   1ec78b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(unsigned int) const@plt>
    0x21cc6ff: mov    r13,rax
    0x21cc702: test   r13,r13
    0x21cc705: je     21cc7bc
    0x21cc70b: mov    rdi,rbp
    0x21cc70e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cc713: mov    ebp,eax
    0x21cc715: mov    rdi,r13
    0x21cc718: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x21cc71d: mov    rdi,r12
    0x21cc720: mov    rsi,r15
    0x21cc723: mov    edx,ebp
    0x21cc725: mov    rbp,QWORD PTR [rsp+0x10]
    0x21cc72a: mov    ecx,eax
    0x21cc72c: call   1e73490 <GameCore::Emergency::Manager::GetPlayersEmergencies(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x21cc731: lea    r13,[rsp+0x98]
    0x21cc739: mov    rdi,r13
    0x21cc73c: mov    esi,DWORD PTR [rsp+0x28]
    0x21cc740: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc745: lea    rdi,[rsp+0x78]
    0x21cc74a: lea    rsi,[rsp+0x80]
    0x21cc752: mov    rdx,r13
    0x21cc755: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cc75a: mov    rax,QWORD PTR [rip+0x1941387]        # 3b0dae8 <GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT-0xf2be0>
    0x21cc761: mov    edx,DWORD PTR [rax]
    0x21cc763: mov    r8d,0xffffffff
    0x21cc769: lea    rdi,[rsp+0x70]
    0x21cc76e: lea    rsi,[rsp+0x78]
    0x21cc773: mov    rcx,rbp
    0x21cc776: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cc77b: mov    rdi,r12
    0x21cc77e: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21cc783: lea    rbp,[rsp+0x48]
    0x21cc788: mov    rdi,rbp
    0x21cc78b: mov    esi,eax
    0x21cc78d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc792: lea    r13,[rsp+0x58]
    0x21cc797: mov    rdi,r13
    0x21cc79a: lea    rsi,[rsp+0x70]
    0x21cc79f: mov    rdx,rbp
    0x21cc7a2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cc7a7: lea    rdi,[rsp+0x8]
    0x21cc7ac: mov    rsi,r13
    0x21cc7af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc7b4: mov    rdi,r12
    0x21cc7b7: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cc7bc: add    rbx,0x8
    0x21cc7c0: cmp    r14,rbx
    0x21cc7c3: jne    21cc6e0
    0x21cc7c9: lea    r14,[rsp+0xe0]
    0x21cc7d1: lea    r15,[rsp+0x8]
    0x21cc7d6: mov    rdi,r14
    0x21cc7d9: mov    rsi,r15
    0x21cc7dc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc7e1: lea    rbp,[rsp+0xd8]
    0x21cc7e9: mov    rdi,rbp
    0x21cc7ec: mov    rsi,QWORD PTR [rsp+0x40]
    0x21cc7f1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc7f6: lea    rbx,[rsp+0x130]
    0x21cc7fe: mov    rdi,rbx
    0x21cc801: mov    rsi,r14
    0x21cc804: mov    rdx,rbp
    0x21cc807: mov    rcx,QWORD PTR [rsp+0x38]
    0x21cc80c: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21cc811: mov    rdi,r15
    0x21cc814: mov    rsi,rbx
    0x21cc817: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cc81c: call   1e241e0 <GameCore::Definitions::GetProject_XP1Definitions()@plt>
    0x21cc821: mov    rbx,rax
    0x21cc824: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cc829: call   1fb6650 <GameCore::Definition::Project::GetProjectTypeHash() const@plt>
    0x21cc82e: mov    rdi,rbx
    0x21cc831: mov    esi,eax
    0x21cc833: call   1e8dbd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::Find(unsigned int) const@plt>
    0x21cc838: mov    rbx,rax
    0x21cc83b: test   rbx,rbx
    0x21cc83e: je     21cc90f
    0x21cc844: mov    rdi,rbx
    0x21cc847: call   1ea39c0 <GameCore::Definition::Project_XP1::GetIdentityPerCitizenChange() const@plt>
    0x21cc84c: xorps  xmm1,xmm1
    0x21cc84f: ucomiss xmm0,xmm1
    0x21cc852: jne    21cc85a
    0x21cc854: jnp    21cc90f
    0x21cc85a: mov    rdi,QWORD PTR [rsp+0x250]
    0x21cc862: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x21cc867: lea    r15,[rsp+0xd0]
    0x21cc86f: mov    rdi,r15
    0x21cc872: mov    rsi,rax
    0x21cc875: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x21cc87a: lea    rbp,[rsp+0x130]
    0x21cc882: xor    esi,esi
    0x21cc884: mov    rdi,rbp
    0x21cc887: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cc88c: mov    rdi,r15
    0x21cc88f: mov    rsi,rbp
    0x21cc892: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cc897: test   al,al
    0x21cc899: je     21cc90f
    0x21cc89b: mov    rdi,QWORD PTR [rsp+0x250]
    0x21cc8a3: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21cc8a8: cvtsi2ss xmm0,eax
    0x21cc8ac: movss  DWORD PTR [rsp+0x28],xmm0
    0x21cc8b2: mov    rdi,rbx
    0x21cc8b5: call   1ea39c0 <GameCore::Definition::Project_XP1::GetIdentityPerCitizenChange() const@plt>
    0x21cc8ba: mulss  xmm0,DWORD PTR [rsp+0x28]
    0x21cc8c0: lea    r15,[rsp+0xc8]
    0x21cc8c8: mov    rdi,r15
    0x21cc8cb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cc8d0: lea    rbp,[rsp+0xc0]
    0x21cc8d8: mov    rdi,rbp
    0x21cc8db: mov    rsi,QWORD PTR [rsp+0x40]
    0x21cc8e0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc8e5: lea    rbx,[rsp+0x130]
    0x21cc8ed: xor    ecx,ecx
    0x21cc8ef: mov    rdi,rbx
    0x21cc8f2: mov    rsi,r15
    0x21cc8f5: mov    rdx,rbp
    0x21cc8f8: mov    r8,QWORD PTR [rsp+0x38]
    0x21cc8fd: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21cc902: lea    rdi,[rsp+0x8]
    0x21cc907: mov    rsi,rbx
    0x21cc90a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc90f: lea    r15,[rsp+0x58]
    0x21cc914: mov    rdi,r15
    0x21cc917: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cc91c: mov    rbx,QWORD PTR [rsp+0x30]
    0x21cc921: test   rbx,rbx
    0x21cc924: mov    r13,QWORD PTR [rsp+0x90]
    0x21cc92c: mov    rbp,QWORD PTR [rsp+0x10]
    0x21cc931: je     21ccaf0
    0x21cc937: mov    rdi,rbx
    0x21cc93a: call   1f5c610 <GameCore::Definition::Project_XP2::GetCreateBuilding() const@plt>
    0x21cc93f: test   rax,rax
    0x21cc942: je     21ccaf0
    0x21cc948: mov    rdi,rbx
    0x21cc94b: call   1f0a410 <GameCore::Definition::Project_XP2::GetCreateBuildingReference() const@plt>
    0x21cc950: mov    rdi,rax
    0x21cc953: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21cc958: mov    ebx,eax
    0x21cc95a: lea    rdi,[rsp+0x50]
    0x21cc95f: mov    rsi,QWORD PTR [rsp+0x40]
    0x21cc964: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cc969: lea    r14,[rsp+0x130]
    0x21cc971: mov    rdi,r14
    0x21cc974: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21cc979: sub    rsp,0x8
    0x21cc97d: lea    rdi,[rsp+0xa0]
    0x21cc985: lea    rdx,[rsp+0x58]
    0x21cc98a: mov    esi,ebx
    0x21cc98c: mov    rcx,QWORD PTR [rsp+0x40]
    0x21cc991: mov    r8d,DWORD PTR [rsp+0x2c]
    0x21cc996: mov    r9,rbp
    0x21cc999: push   r15
    0x21cc99b: push   r14
    0x21cc99d: push   QWORD PTR [rsp+0x268]
    0x21cc9a4: call   1e5cbd0 <GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cc9a9: add    rsp,0x20
    0x21cc9ad: lea    rdi,[rsp+0x8]
    0x21cc9b2: lea    rsi,[rsp+0x98]
    0x21cc9ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cc9bf: mov    rdi,QWORD PTR [rsp+0x30]
    0x21cc9c4: call   1e0b2c0 <GameCore::Definition::Project_XP2::GetBuildingCostCollectionReference() const@plt>
    0x21cc9c9: mov    rbp,rax
    0x21cc9cc: mov    rdi,rbp
    0x21cc9cf: call   1ec1360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::begin() const@plt>
    0x21cc9d4: mov    rbx,rax
    0x21cc9d7: mov    rdi,rbp
    0x21cc9da: call   1edebb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::end() const@plt>
    0x21cc9df: mov    r12,rax
    0x21cc9e2: cmp    rbx,r12
    0x21cc9e5: mov    rbp,QWORD PTR [rsp+0x10]
    0x21cc9ea: je     21ccaf0
    0x21cc9f0: xor    ebp,ebp
    0x21cc9f2: lea    r15,[rsp+0xb8]
    0x21cc9fa: lea    r13,[rsp+0x98]
    0x21cca02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cca10: mov    r14,r15
    0x21cca13: mov    r15,r13
    0x21cca16: mov    rdi,QWORD PTR [rsp+0x250]
    0x21cca1e: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21cca23: mov    r13,rax
    0x21cca26: mov    rdi,QWORD PTR [rbx]
    0x21cca29: call   1f27450 <GameCore::Definition::Project_BuildingCost::GetConsumedBuildingReference() const@plt>
    0x21cca2e: mov    rdi,rax
    0x21cca31: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21cca36: mov    rdi,r13
    0x21cca39: mov    esi,eax
    0x21cca3b: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x21cca40: test   al,al
    0x21cca42: mov    r13,r15
    0x21cca45: mov    r15,r14
    0x21cca48: je     21ccabc
    0x21cca4a: mov    rdi,QWORD PTR [rbx]
    0x21cca4d: call   1f27450 <GameCore::Definition::Project_BuildingCost::GetConsumedBuildingReference() const@plt>
    0x21cca52: mov    rdi,rax
    0x21cca55: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21cca5a: mov    ebp,eax
    0x21cca5c: mov    rdi,r15
    0x21cca5f: mov    rsi,QWORD PTR [rsp+0x40]
    0x21cca64: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cca69: lea    r14,[rsp+0x130]
    0x21cca71: mov    rdi,r14
    0x21cca74: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21cca79: sub    rsp,0x8
    0x21cca7d: mov    rdi,r13
    0x21cca80: mov    esi,ebp
    0x21cca82: mov    rdx,r15
    0x21cca85: mov    rcx,QWORD PTR [rsp+0x40]
    0x21cca8a: mov    r8d,DWORD PTR [rsp+0x2c]
    0x21cca8f: mov    r9,QWORD PTR [rsp+0x18]
    0x21cca94: lea    rax,[rsp+0x60]
    0x21cca99: push   rax
    0x21cca9a: push   r14
    0x21cca9c: push   QWORD PTR [rsp+0x268]
    0x21ccaa3: call   1e5cbd0 <GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21ccaa8: add    rsp,0x20
    0x21ccaac: lea    rdi,[rsp+0x8]
    0x21ccab1: mov    rsi,r13
    0x21ccab4: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21ccab9: mov    bpl,0x1
    0x21ccabc: add    rbx,0x8
    0x21ccac0: cmp    r12,rbx
    0x21ccac3: jne    21cca10
    0x21ccac9: test   bpl,0x1
    0x21ccacd: mov    r13,QWORD PTR [rsp+0x90]
    0x21ccad5: mov    rbp,QWORD PTR [rsp+0x10]
    0x21ccada: jne    21ccaf0
    0x21ccadc: mov    rsi,QWORD PTR [rip+0x193f8a5]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21ccae3: mov    rdi,r13
    0x21ccae6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ccaeb: jmp    21ccbdd
    0x21ccaf0: mov    rbx,QWORD PTR [rsp+0x258]
    0x21ccaf8: test   rbx,rbx
    0x21ccafb: jne    21ccb22
    0x21ccafd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21ccb02: mov    rdi,rax
    0x21ccb05: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21ccb0a: mov    rdi,rax
    0x21ccb0d: call   1f7d620 <GameCore::AI::GlobalAi::GetProjectModifierAnalyzers() const@plt>
    0x21ccb12: movsxd rsi,DWORD PTR [rsp+0x4c]
    0x21ccb17: mov    rdi,rax
    0x21ccb1a: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21ccb1f: mov    rbx,rax
    0x21ccb22: lea    rdi,[rsp+0x130]
    0x21ccb2a: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21ccb2f: mov    QWORD PTR [rsp+0x1b0],rbp
    0x21ccb37: mov    rax,QWORD PTR [rsp+0x250]
    0x21ccb3f: mov    QWORD PTR [rsp+0x1a0],rax
    0x21ccb47: mov    rax,QWORD PTR [rsp+0x38]
    0x21ccb4c: mov    DWORD PTR [rsp+0x1e4],eax
    0x21ccb53: mov    eax,DWORD PTR [rsp+0x24]
    0x21ccb57: mov    DWORD PTR [rsp+0x1e8],eax
    0x21ccb5e: mov    rdi,QWORD PTR [rsp+0x40]
    0x21ccb63: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21ccb68: movss  DWORD PTR [rsp+0x1ec],xmm0
    0x21ccb71: mov    rdi,rbx
    0x21ccb74: call   1e9db50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ccb79: test   eax,eax
    0x21ccb7b: je     21ccbc3
    0x21ccb7d: lea    rdi,[rsp+0x98]
    0x21ccb85: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21ccb8a: lea    rdi,[rsp+0x48]
    0x21ccb8f: lea    rsi,[rsp+0x130]
    0x21ccb97: lea    rcx,[rsp+0x98]
    0x21ccb9f: mov    rdx,rbx
    0x21ccba2: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21ccba7: lea    rdi,[rsp+0x8]
    0x21ccbac: lea    rsi,[rsp+0x48]
    0x21ccbb1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ccbb6: lea    rdi,[rsp+0x98]
    0x21ccbbe: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ccbc3: lea    rsi,[rsp+0x8]
    0x21ccbc8: mov    rdi,r13
    0x21ccbcb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ccbd0: lea    rdi,[rsp+0x130]
    0x21ccbd8: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ccbdd: lea    rdi,[rsp+0x58]
    0x21ccbe2: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ccbe7: mov    rax,r13
    0x21ccbea: add    rsp,0x218
    0x21ccbf1: pop    rbx
    0x21ccbf2: pop    r12
    0x21ccbf4: pop    r13
    0x21ccbf6: pop    r14
    0x21ccbf8: pop    r15
    0x21ccbfa: pop    rbp
    0x21ccbfb: ret
    0x21ccbfc: jmp    21ccc60
    0x21ccbfe: jmp    21ccc60
    0x21ccc00: jmp    21ccc60
    0x21ccc02: jmp    21ccc60
    0x21ccc04: mov    rbx,rax
    0x21ccc07: lea    rdi,[rsp+0x98]
    0x21ccc0f: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ccc14: jmp    21ccc21
    0x21ccc16: jmp    21ccc1e
    0x21ccc18: jmp    21ccc60
    0x21ccc1a: jmp    21ccc4e
    0x21ccc1c: jmp    21ccc4e
    0x21ccc1e: mov    rbx,rax
    0x21ccc21: lea    rdi,[rsp+0x130]
    0x21ccc29: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21ccc2e: jmp    21ccc63
    0x21ccc30: jmp    21ccc60
    0x21ccc32: jmp    21ccc4e
    0x21ccc34: jmp    21ccc60
    0x21ccc36: jmp    21ccc60
    0x21ccc38: jmp    21ccc3a
    0x21ccc3a: mov    rbx,rax
    0x21ccc3d: lea    rdi,[rsp+0x130]
    0x21ccc45: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ccc4a: jmp    21ccc6d
    0x21ccc4c: jmp    21ccc4e
    0x21ccc4e: mov    rbx,rax
    0x21ccc51: lea    rdi,[rsp+0x130]
    0x21ccc59: call   1e28660 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::~function()@plt>
    0x21ccc5e: jmp    21ccc6d
    0x21ccc60: mov    rbx,rax
    0x21ccc63: lea    rdi,[rsp+0x58]
    0x21ccc68: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ccc6d: mov    rdi,rbx
    0x21ccc70: call   1f76d40 <_Unwind_Resume@plt>
    */
    const FixedPointT<8> invalid{Simulation::AICities::invalid_value};
    if (startTurn >= endTurn) return invalid;
    const auto index = static_cast<unsigned>(project);
    const auto& row = *Definitions::GetProjectDefinitions().At(index);
    const auto* work = city.queue.effects.projects;
    if (const auto limit = row.GetMaxPlayerInstances()) {
        const auto* stats = player.GetStats();
        if (!stats && !work) return invalid;
        if ((stats ? stats->projects : work->stats).GetNumProjectsAdvanced(index) >= *limit) return invalid;
    }

    // Restrict this partial to repair projects whose complete value is the
    // discounted wall repair. Other contributions must not be silently lost.
    if (!row.IsOuterDefenseRepair() || !work || !work->repair || !city.queue.effects.districts ||
        !row.GetAntecedantProjectCollectionReference().m_Items.empty() || row.IsSpaceRace() ||
        !row.GetGreatPersonPointsReference().m_Items.empty() || row.IsUnlocksFromEffect() ||
        row.xp2_unlocks_from_effect || row.create_building != -1 || !row.consumed_buildings.empty())
        return invalid;
    const auto hash = row.GetProjectTypeHash();
    if (const auto* xp2 = Definitions::GetProject_XP2Definitions().Find(hash);
        xp2 && (xp2->IsUnlocksFromEffect() || xp2->GetCreateBuilding() ||
                !xp2->GetBuildingCostCollectionReference().m_Items.empty())) return invalid;
    if (const auto* xp1 = Definitions::GetProject_XP1Definitions().Find(hash);
        xp1 && xp1->GetIdentityPerCitizenChange() != 0.0f) return invalid;
    if (!mods) {
        auto* game = Context::Globals::GetGame();
        if (!game || !game->global_ai || !game->global_ai->m_projectModifiers) return invalid;
        const auto& lists = game->GetGlobalAi().GetProjectModifierAnalyzers();
        if (index >= lists.size()) return invalid;
        mods = &lists[index];
    }
    if (mods->size()) return invalid;
    FixedPointT<8> amount{};
    const auto damage = work->repair->GetHighestOuterDefenseDamage();
    if (damage > 0) {
        const auto districts = city.queue.effects.districts->GetNumDistricts(false, true, false, false, false);
        amount = multiply(multiply(damage, city.city.GetPopulation()), multiply(districts, 10));
    }
    return DiscountFixedAmount(amount, discountRate, startTurn);
}

// XP2 pending 0x21ccc80
GameCore::FixedPoint ValueManager::NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x21ccc80: push   rbp
    0x21ccc81: push   r15
    0x21ccc83: push   r14
    0x21ccc85: push   r13
    0x21ccc87: push   r12
    0x21ccc89: push   rbx
    0x21ccc8a: sub    rsp,0xb8
    0x21ccc91: mov    r12,r9
    0x21ccc94: mov    r13d,r8d
    0x21ccc97: mov    ebp,ecx
    0x21ccc99: mov    rbx,rdx
    0x21ccc9c: mov    r14d,esi
    0x21ccc9f: mov    r15,rdi
    0x21ccca2: lea    rdi,[rsp+0x8]
    0x21ccca7: xor    esi,esi
    0x21ccca9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cccae: cmp    ebp,r13d
    0x21cccb1: jle    21cccc7
    0x21cccb3: mov    rsi,QWORD PTR [rip+0x193f6ce]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cccba: mov    rdi,r15
    0x21cccbd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cccc2: jmp    21cd20a
    0x21cccc7: mov    QWORD PTR [rsp+0x18],rbx
    0x21ccccc: mov    DWORD PTR [rsp+0x10],ebp
    0x21cccd0: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21cccd8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21cccdd: mov    edi,eax
    0x21cccdf: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21ccce4: mov    QWORD PTR [rsp+0x28],rax
    0x21ccce9: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21cccee: mov    rdi,rax
    0x21cccf1: mov    DWORD PTR [rsp+0x14],r14d
    0x21cccf6: mov    esi,r14d
    0x21cccf9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x21cccfe: mov    rbx,rax
    0x21ccd01: test   r12,r12
    0x21ccd04: je     21cd175
    0x21ccd0a: mov    QWORD PTR [rsp+0x80],r13
    0x21ccd12: mov    QWORD PTR [rsp+0x20],r15
    0x21ccd17: mov    rdi,r12
    0x21ccd1a: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21ccd1f: cmp    eax,0xffffffff
    0x21ccd22: jne    21ccdc1
    0x21ccd28: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21ccd30: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x21ccd35: mov    rbp,rax
    0x21ccd38: lea    r14,[rsp+0xb0]
    0x21ccd40: mov    rdi,r14
    0x21ccd43: mov    rsi,r12
    0x21ccd46: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21ccd4b: xor    edx,edx
    0x21ccd4d: mov    rdi,rbp
    0x21ccd50: mov    rsi,r14
    0x21ccd53: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x21ccd58: lea    rbp,[rsp+0xa0]
    0x21ccd60: mov    rdi,rbp
    0x21ccd63: mov    esi,eax
    0x21ccd65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ccd6a: mov    rax,QWORD PTR [rip+0x193fc8f]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21ccd71: mov    edx,DWORD PTR [rax]
    0x21ccd73: lea    r14,[rsp+0xa8]
    0x21ccd7b: xor    ecx,ecx
    0x21ccd7d: mov    rdi,r14
    0x21ccd80: mov    rsi,rbp
    0x21ccd83: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21ccd88: lea    rbp,[rsp+0x98]
    0x21ccd90: mov    rdi,rbp
    0x21ccd93: mov    rsi,QWORD PTR [rsp+0x18]
    0x21ccd98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ccd9d: lea    r13,[rsp+0x68]
    0x21ccda2: mov    rdi,r13
    0x21ccda5: mov    rsi,r14
    0x21ccda8: mov    rdx,rbp
    0x21ccdab: mov    ecx,DWORD PTR [rsp+0x10]
    0x21ccdaf: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21ccdb4: lea    rdi,[rsp+0x8]
    0x21ccdb9: mov    rsi,r13
    0x21ccdbc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21ccdc1: mov    rdi,r12
    0x21ccdc4: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21ccdc9: mov    r13d,eax
    0x21ccdcc: cmp    r13d,0xffffffff
    0x21ccdd0: mov    rbp,QWORD PTR [rsp+0x28]
    0x21ccdd5: je     21ccf0b
    0x21ccddb: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21ccde3: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21ccde8: mov    rbp,rax
    0x21ccdeb: mov    rdi,r12
    0x21ccdee: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21ccdf3: mov    rdi,rbp
    0x21ccdf6: mov    esi,DWORD PTR [rsp+0x14]
    0x21ccdfa: mov    edx,eax
    0x21ccdfc: call   1ef9680 <GameCore::City::BuildQueue::GetValidFeatureForDistrict(GameCore::DistrictTypes, GameCore::FeatureTypes) const@plt>
    0x21cce01: mov    r14d,eax
    0x21cce04: xor    r14b,0x1
    0x21cce08: mov    rdi,rbx
    0x21cce0b: call   1ef2b80 <GameCore::Definition::District::GetRequiredFeatures() const@plt>
    0x21cce10: mov    rbx,rax
    0x21cce13: mov    rdi,rbx
    0x21cce16: call   1e3e0f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::begin() const@plt>
    0x21cce1b: mov    rbp,rax
    0x21cce1e: mov    rdi,rbx
    0x21cce21: call   1f817b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::end() const@plt>
    0x21cce26: mov    r15,rax
    0x21cce29: cmp    rbp,r15
    0x21cce2c: je     21cce4f
    0x21cce2e: xchg   ax,ax
    0x21cce30: mov    rdi,QWORD PTR [rbp+0x0]
    0x21cce34: test   rdi,rdi
    0x21cce37: je     21cce46
    0x21cce39: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x21cce3e: cmp    eax,r13d
    0x21cce41: jne    21cce46
    0x21cce43: xor    r14d,r14d
    0x21cce46: add    rbp,0x8
    0x21cce4a: cmp    r15,rbp
    0x21cce4d: jne    21cce30
    0x21cce4f: test   r14b,0x1
    0x21cce53: mov    rbp,QWORD PTR [rsp+0x28]
    0x21cce58: je     21ccf0b
    0x21cce5e: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21cce63: mov    rdi,rax
    0x21cce66: mov    esi,r13d
    0x21cce69: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21cce6e: mov    rdi,rax
    0x21cce71: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x21cce76: test   al,al
    0x21cce78: jne    21ccebd
    0x21cce7a: call   1fb05a0 <GameCore::Definitions::GetFeature_XP2Definitions()@plt>
    0x21cce7f: mov    rbx,rax
    0x21cce82: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21cce87: mov    rdi,rax
    0x21cce8a: mov    esi,r13d
    0x21cce8d: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21cce92: mov    rdi,rax
    0x21cce95: call   1f8c8e0 <GameCore::Definition::Feature::GetFeatureTypeHash() const@plt>
    0x21cce9a: mov    rdi,rbx
    0x21cce9d: mov    esi,eax
    0x21cce9f: call   1f18270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::Find(unsigned int) const@plt>
    0x21ccea4: test   rax,rax
    0x21ccea7: je     21cd221
    0x21ccead: mov    rdi,rax
    0x21cceb0: call   1fb6e40 <GameCore::Definition::Feature_XP2::IsValidDistrictPlacement() const@plt>
    0x21cceb5: test   al,al
    0x21cceb7: je     21cd221
    0x21ccebd: lea    rbx,[rsp+0x90]
    0x21ccec5: mov    rdi,rbx
    0x21ccec8: mov    rsi,QWORD PTR [rsp+0x18]
    0x21ccecd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cced2: sub    rsp,0x8
    0x21cced6: lea    r14,[rsp+0x70]
    0x21ccedb: mov    rdi,r14
    0x21ccede: mov    esi,r13d
    0x21ccee1: mov    rdx,rbx
    0x21ccee4: mov    rcx,r12
    0x21ccee7: mov    r8d,DWORD PTR [rsp+0x18]
    0x21cceec: mov    r9,QWORD PTR [rsp+0x88]
    0x21ccef4: push   rbp
    0x21ccef5: call   1e40620 <GameCore::AI::ValueManager::HarvestFeatureValue(GameCore::FeatureTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*, int, int, GameCore::Player::Instance const&)@plt>
    0x21ccefa: add    rsp,0x10
    0x21ccefe: lea    rdi,[rsp+0x8]
    0x21ccf03: mov    rsi,r14
    0x21ccf06: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ccf0b: mov    rdi,rbp
    0x21ccf0e: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21ccf13: mov    rbx,rax
    0x21ccf16: mov    rdi,r12
    0x21ccf19: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x21ccf1e: mov    rdi,rbx
    0x21ccf21: mov    esi,eax
    0x21ccf23: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x21ccf28: mov    r14d,eax
    0x21ccf2b: cmp    r14d,0xffffffff
    0x21ccf2f: mov    r13,QWORD PTR [rsp+0x80]
    0x21ccf37: mov    ebx,DWORD PTR [rsp+0x10]
    0x21ccf3b: je     21ccfa1
    0x21ccf3d: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21ccf42: mov    rdi,rax
    0x21ccf45: mov    esi,r14d
    0x21ccf48: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21ccf4d: mov    rdi,rax
    0x21ccf50: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x21ccf55: mov    rdi,rax
    0x21ccf58: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x21ccf5d: test   eax,eax
    0x21ccf5f: je     21cd21f
    0x21ccf65: lea    r15,[rsp+0x88]
    0x21ccf6d: mov    rdi,r15
    0x21ccf70: mov    rsi,QWORD PTR [rsp+0x18]
    0x21ccf75: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ccf7a: lea    rdi,[rsp+0x68]
    0x21ccf7f: mov    esi,r14d
    0x21ccf82: mov    rdx,r15
    0x21ccf85: mov    ecx,ebx
    0x21ccf87: mov    r8d,r13d
    0x21ccf8a: mov    r9,rbp
    0x21ccf8d: call   1eedec0 <GameCore::AI::ValueManager::HarvestResourceValue(GameCore::ResourceTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x21ccf92: lea    rdi,[rsp+0x8]
    0x21ccf97: lea    rsi,[rsp+0x68]
    0x21ccf9c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ccfa1: mov    rdi,r12
    0x21ccfa4: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21ccfa9: mov    ebp,eax
    0x21ccfab: cmp    ebp,0xffffffff
    0x21ccfae: je     21cd0ed
    0x21ccfb4: mov    rdi,r12
    0x21ccfb7: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21ccfbc: test   al,al
    0x21ccfbe: jne    21cd0ed
    0x21ccfc4: lea    r15,[rsp+0x68]
    0x21ccfc9: mov    rdi,r15
    0x21ccfcc: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21ccfd1: lea    rdi,[rsp+0x60]
    0x21ccfd6: mov    rsi,QWORD PTR [rsp+0x18]
    0x21ccfdb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ccfe0: mov    rdi,rsp
    0x21ccfe3: lea    rdx,[rsp+0x60]
    0x21ccfe8: mov    esi,ebp
    0x21ccfea: mov    ecx,DWORD PTR [rsp+0x10]
    0x21ccfee: mov    r8d,r13d
    0x21ccff1: mov    r9,r12
    0x21ccff4: push   r15
    0x21ccff6: push   QWORD PTR [rsp+0xf8]
    0x21ccffd: call   1e497b0 <GameCore::AI::ValueManager::Value(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cd002: add    rsp,0x10
    0x21cd006: lea    rdi,[rsp+0x8]
    0x21cd00b: mov    rsi,rsp
    0x21cd00e: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cd013: lea    rdi,[rsp+0x58]
    0x21cd018: mov    rsi,QWORD PTR [rsp+0x18]
    0x21cd01d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd022: mov    ebp,DWORD PTR [rsp+0x10]
    0x21cd026: mov    rbx,QWORD PTR [rsp+0x28]
    0x21cd02b: sub    rsp,0x8
    0x21cd02f: lea    rdi,[rsp+0x8]
    0x21cd034: lea    r8,[rsp+0x60]
    0x21cd039: mov    ecx,0xffffffff
    0x21cd03e: mov    rsi,rbx
    0x21cd041: mov    edx,r14d
    0x21cd044: mov    r9d,ebp
    0x21cd047: push   r13
    0x21cd049: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21cd04e: add    rsp,0x10
    0x21cd052: lea    rdi,[rsp+0x8]
    0x21cd057: mov    rsi,rsp
    0x21cd05a: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cd05f: mov    DWORD PTR [rsp],0xffffffff
    0x21cd066: mov    rdi,rbx
    0x21cd069: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21cd06e: mov    rsi,rsp
    0x21cd071: mov    rdi,rax
    0x21cd074: mov    edx,DWORD PTR [rsp+0x14]
    0x21cd078: mov    rcx,r12
    0x21cd07b: call   1e55b30 <GameCore::Player::Districts::GetDistrictCreationYield(GameCore::YieldTypes&, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x21cd080: test   eax,eax
    0x21cd082: jle    21cd0e1
    0x21cd084: cmp    DWORD PTR [rsp],0xffffffff
    0x21cd088: je     21cd0e1
    0x21cd08a: lea    rdi,[rsp+0x40]
    0x21cd08f: mov    esi,eax
    0x21cd091: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd096: mov    rbx,QWORD PTR [rsp+0x18]
    0x21cd09b: mov    edx,DWORD PTR [rsp]
    0x21cd09e: lea    rdi,[rsp+0x48]
    0x21cd0a3: lea    rsi,[rsp+0x40]
    0x21cd0a8: xor    ecx,ecx
    0x21cd0aa: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cd0af: lea    rdi,[rsp+0x38]
    0x21cd0b4: mov    rsi,rbx
    0x21cd0b7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd0bc: lea    rdi,[rsp+0x50]
    0x21cd0c1: lea    rsi,[rsp+0x48]
    0x21cd0c6: lea    rdx,[rsp+0x38]
    0x21cd0cb: mov    ecx,ebp
    0x21cd0cd: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21cd0d2: lea    rdi,[rsp+0x8]
    0x21cd0d7: lea    rsi,[rsp+0x50]
    0x21cd0dc: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cd0e1: lea    rdi,[rsp+0x68]
    0x21cd0e6: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cd0eb: mov    ebx,ebp
    0x21cd0ed: mov    rax,QWORD PTR [r12]
    0x21cd0f1: mov    rdi,r12
    0x21cd0f4: call   QWORD PTR [rax+0x38]
    0x21cd0f7: mov    rdi,rax
    0x21cd0fa: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21cd0ff: cmp    eax,DWORD PTR [rsp+0x14]
    0x21cd103: jne    21cd17e
    0x21cd105: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21cd10d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x21cd112: mov    rbx,rax
    0x21cd115: lea    rbp,[rsp+0x68]
    0x21cd11a: mov    rdi,rbp
    0x21cd11d: mov    rsi,r12
    0x21cd120: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21cd125: mov    rdi,rbx
    0x21cd128: mov    rsi,rbp
    0x21cd12b: call   1f870f0 <GameCore::City::Districts::GetDistrictAt(GameCore::PlotCoord const&) const@plt>
    0x21cd130: mov    rdi,rax
    0x21cd133: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x21cd138: test   al,al
    0x21cd13a: mov    r15,QWORD PTR [rsp+0x20]
    0x21cd13f: je     21cd175
    0x21cd141: mov    rdi,r12
    0x21cd144: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x21cd149: mov    r14b,0x1
    0x21cd14c: test   al,al
    0x21cd14e: mov    ebx,DWORD PTR [rsp+0x10]
    0x21cd152: je     21cd186
    0x21cd154: lea    rbp,[rsp+0x68]
    0x21cd159: mov    esi,0xc350
    0x21cd15e: mov    rdi,rbp
    0x21cd161: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd166: lea    rdi,[rsp+0x8]
    0x21cd16b: mov    rsi,rbp
    0x21cd16e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cd173: jmp    21cd186
    0x21cd175: xor    r14d,r14d
    0x21cd178: mov    ebx,DWORD PTR [rsp+0x10]
    0x21cd17c: jmp    21cd186
    0x21cd17e: xor    r14d,r14d
    0x21cd181: mov    r15,QWORD PTR [rsp+0x20]
    0x21cd186: lea    rbp,[rsp+0x68]
    0x21cd18b: mov    rdi,rbp
    0x21cd18e: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cd193: lea    rdi,[rsp+0x30]
    0x21cd198: mov    rsi,QWORD PTR [rsp+0x18]
    0x21cd19d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd1a2: mov    rdi,rsp
    0x21cd1a5: lea    rdx,[rsp+0x30]
    0x21cd1aa: mov    esi,DWORD PTR [rsp+0x14]
    0x21cd1ae: mov    ecx,ebx
    0x21cd1b0: mov    r8d,r13d
    0x21cd1b3: mov    r9,r12
    0x21cd1b6: push   rbp
    0x21cd1b7: push   QWORD PTR [rsp+0xf8]
    0x21cd1be: call   1f49900 <GameCore::AI::ValueManager::Value(GameCore::DistrictTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cd1c3: add    rsp,0x10
    0x21cd1c7: lea    rdi,[rsp+0x8]
    0x21cd1cc: mov    rsi,rsp
    0x21cd1cf: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cd1d4: test   r14b,r14b
    0x21cd1d7: je     21cd1f3
    0x21cd1d9: mov    rdi,rsp
    0x21cd1dc: mov    esi,0x2
    0x21cd1e1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd1e6: lea    rdi,[rsp+0x8]
    0x21cd1eb: mov    rsi,rsp
    0x21cd1ee: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cd1f3: lea    rsi,[rsp+0x8]
    0x21cd1f8: mov    rdi,r15
    0x21cd1fb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd200: lea    rdi,[rsp+0x68]
    0x21cd205: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cd20a: mov    rax,r15
    0x21cd20d: add    rsp,0xb8
    0x21cd214: pop    rbx
    0x21cd215: pop    r12
    0x21cd217: pop    r13
    0x21cd219: pop    r14
    0x21cd21b: pop    r15
    0x21cd21d: pop    rbp
    0x21cd21e: ret
    0x21cd21f: jmp    21cd221
    0x21cd221: xor    esi,esi
    0x21cd223: mov    r15,QWORD PTR [rsp+0x20]
    0x21cd228: mov    rdi,r15
    0x21cd22b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd230: jmp    21cd20a
    0x21cd232: jmp    21cd238
    0x21cd234: jmp    21cd238
    0x21cd236: jmp    21cd238
    0x21cd238: mov    rbx,rax
    0x21cd23b: jmp    21cd244
    0x21cd23d: jmp    21cd241
    0x21cd23f: jmp    21cd241
    0x21cd241: mov    rbx,rax
    0x21cd244: lea    rdi,[rsp+0x68]
    0x21cd249: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cd24e: mov    rdi,rbx
    0x21cd251: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ccc80);
}

// Linux XP2 RVA 0x21cd260
FixedPointT<8> ValueManager::DiscountFixedAmount(FixedPointT<8> initial, FixedPointT<8> discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return {};
    const auto term = [discount](Index previous, int turns) {
        return multiply_q8(multiply_q8(multiply_q8(previous, discount.raw), q8(turns)),
                           FixedPointT<8>::FromFloat(0.01f));
    };
    const auto first = term(q8(1), time);
    const auto second = term(first, time - 1);
    const auto third = term(second, time - 2);
    const auto correction = add(multiply_q8(third, FixedPointT<8>::FromFloat(-0.16667f)),
                                multiply_q8(second, 128));
    const auto factor = std::max(0, add(add(correction, multiply(first, -1)), q8(1)));
    return {factor <= q8(1) ? multiply_q8(initial.raw, factor) : 0};
}

// XP2 pending 0x21cd4b0
GameCore::FixedPoint ValueManager::Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored) {
    /* XP2 assembly
    0x21cd4b0: push   rbp
    0x21cd4b1: push   r15
    0x21cd4b3: push   r14
    0x21cd4b5: push   r13
    0x21cd4b7: push   r12
    0x21cd4b9: push   rbx
    0x21cd4ba: sub    rsp,0x168
    0x21cd4c1: mov    r15,r9
    0x21cd4c4: mov    DWORD PTR [rsp+0xdc],r8d
    0x21cd4cc: mov    DWORD PTR [rsp+0x80],ecx
    0x21cd4d3: mov    QWORD PTR [rsp+0xc8],rdx
    0x21cd4db: mov    ebx,esi
    0x21cd4dd: mov    r12,rdi
    0x21cd4e0: mov    r14,QWORD PTR [rsp+0x1a8]
    0x21cd4e8: mov    r13d,DWORD PTR [rsp+0x1a0]
    0x21cd4f0: mov    rsi,QWORD PTR [rip+0x193ee91]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cd4f7: lea    rdi,[rsp+0x158]
    0x21cd4ff: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd504: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x21cd509: mov    rdi,rax
    0x21cd50c: mov    esi,ebx
    0x21cd50e: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x21cd513: mov    QWORD PTR [rsp+0xe0],rax
    0x21cd51b: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x21cd520: mov    rbp,rax
    0x21cd523: mov    rdi,QWORD PTR [rsp+0xe0]
    0x21cd52b: call   1f8f5d0 <GameCore::Definition::EmergencyAlliance::GetTypeHash() const@plt>
    0x21cd530: mov    rdi,rbp
    0x21cd533: mov    esi,eax
    0x21cd535: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x21cd53a: mov    rbp,rax
    0x21cd53d: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x21cd542: mov    rdi,rax
    0x21cd545: mov    esi,r13d
    0x21cd548: mov    edx,ebx
    0x21cd54a: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x21cd54f: mov    rbx,rax
    0x21cd552: lea    rax,[rsp+0xe0]
    0x21cd55a: mov    QWORD PTR [rsp+0xb8],rax
    0x21cd562: mov    BYTE PTR [r14],0x0
    0x21cd566: test   rbx,rbx
    0x21cd569: mov    QWORD PTR [rsp+0x18],r12
    0x21cd56e: je     21cd6ba
    0x21cd574: mov    rdi,r15
    0x21cd577: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd57c: mov    rdi,rbx
    0x21cd57f: mov    esi,eax
    0x21cd581: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x21cd586: test   al,al
    0x21cd588: je     21cd6ba
    0x21cd58e: mov    QWORD PTR [rsp+0xa8],rbp
    0x21cd596: mov    rdi,rbx
    0x21cd599: call   1ef9450 <GameCore::Emergency::Instance::IsActive() const@plt>
    0x21cd59e: mov    BYTE PTR [rsp+0xf],al
    0x21cd5a2: lea    rdi,[rsp+0xb8]
    0x21cd5aa: mov    QWORD PTR [rsp+0xa0],r15
    0x21cd5b2: mov    rsi,r15
    0x21cd5b5: call   21ce770 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)::$_2::operator()(GameCore::Player::Instance const&) const>
    0x21cd5ba: mov    rdi,rbx
    0x21cd5bd: call   1f2b730 <GameCore::Emergency::Instance::begin() const@plt>
    0x21cd5c2: mov    rdi,rbx
    0x21cd5c5: mov    rbx,rax
    0x21cd5c8: mov    QWORD PTR [rsp+0x50],rdi
    0x21cd5cd: call   1e127f0 <GameCore::Emergency::Instance::end() const@plt>
    0x21cd5d2: mov    r12,rax
    0x21cd5d5: xor    r15d,r15d
    0x21cd5d8: cmp    rbx,r12
    0x21cd5db: je     21cd629
    0x21cd5dd: lea    r14,[rsp+0xb8]
    0x21cd5e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cd5f0: mov    ebp,DWORD PTR [rbx]
    0x21cd5f2: mov    rdi,QWORD PTR [rsp+0xa0]
    0x21cd5fa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd5ff: cmp    ebp,eax
    0x21cd601: je     21cd620
    0x21cd603: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21cd608: mov    esi,DWORD PTR [rbx]
    0x21cd60a: mov    rdi,rax
    0x21cd60d: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21cd612: mov    rdi,r14
    0x21cd615: mov    rsi,rax
    0x21cd618: call   21ce770 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)::$_2::operator()(GameCore::Player::Instance const&) const>
    0x21cd61d: add    r15d,eax
    0x21cd620: add    rbx,0x4
    0x21cd624: cmp    r12,rbx
    0x21cd627: jne    21cd5f0
    0x21cd629: mov    rbp,QWORD PTR [rsp+0x50]
    0x21cd62e: mov    rdi,rbp
    0x21cd631: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd636: mov    ebx,eax
    0x21cd638: mov    r12,QWORD PTR [rsp+0xa0]
    0x21cd640: mov    rdi,r12
    0x21cd643: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd648: cmp    ebx,eax
    0x21cd64a: mov    rbx,rbp
    0x21cd64d: jne    21cd6de
    0x21cd653: mov    rdi,rbx
    0x21cd656: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd65b: cmp    eax,0xffffffff
    0x21cd65e: je     21cd6de
    0x21cd660: mov    rdi,rbx
    0x21cd663: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd668: mov    edi,eax
    0x21cd66a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21cd66f: lea    rdi,[rsp+0xb8]
    0x21cd677: mov    rsi,rax
    0x21cd67a: call   21ce770 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)::$_2::operator()(GameCore::Player::Instance const&) const>
    0x21cd67f: mov    ebx,eax
    0x21cd681: mov    rax,QWORD PTR [rsp+0x1a8]
    0x21cd689: mov    BYTE PTR [rax],0x1
    0x21cd68c: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21cd694: test   rdi,rdi
    0x21cd697: je     21cdba9
    0x21cd69d: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cd6a2: test   al,al
    0x21cd6a4: je     21cdba9
    0x21cd6aa: cmp    BYTE PTR [rsp+0xf],0x0
    0x21cd6af: je     21cdc87
    0x21cd6b5: jmp    21cdb9d
    0x21cd6ba: mov    esi,0xfffffc18
    0x21cd6bf: mov    rdi,r12
    0x21cd6c2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd6c7: mov    rax,QWORD PTR [rsp+0x18]
    0x21cd6cc: add    rsp,0x168
    0x21cd6d3: pop    rbx
    0x21cd6d4: pop    r12
    0x21cd6d6: pop    r13
    0x21cd6d8: pop    r14
    0x21cd6da: pop    r15
    0x21cd6dc: pop    rbp
    0x21cd6dd: ret
    0x21cd6de: mov    rdi,rbx
    0x21cd6e1: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd6e6: cmp    eax,0xffffffff
    0x21cd6e9: je     21cdb92
    0x21cd6ef: mov    rdi,rbx
    0x21cd6f2: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd6f7: mov    edi,eax
    0x21cd6f9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21cd6fe: mov    r14,rax
    0x21cd701: lea    rdi,[rsp+0x28]
    0x21cd706: xor    esi,esi
    0x21cd708: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd70d: lea    rdi,[rsp+0x48]
    0x21cd712: xor    esi,esi
    0x21cd714: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd719: lea    rdi,[rsp+0x60]
    0x21cd71e: xor    esi,esi
    0x21cd720: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd725: lea    rdi,[rsp+0x78]
    0x21cd72a: xor    esi,esi
    0x21cd72c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd731: mov    rsi,r14
    0x21cd734: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21cd73c: test   rdi,rdi
    0x21cd73f: je     21cd74f
    0x21cd741: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cd746: test   al,al
    0x21cd748: mov    rsi,r14
    0x21cd74b: cmove  rsi,r12
    0x21cd74f: lea    rdi,[rsp+0xb8]
    0x21cd757: call   21ce770 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)::$_2::operator()(GameCore::Player::Instance const&) const>
    0x21cd75c: mov    DWORD PTR [rsp+0x84],eax
    0x21cd763: test   eax,eax
    0x21cd765: je     21cdbb8
    0x21cd76b: mov    rdi,rbx
    0x21cd76e: call   1f2b730 <GameCore::Emergency::Instance::begin() const@plt>
    0x21cd773: mov    rbp,rax
    0x21cd776: mov    rdi,rbx
    0x21cd779: call   1e127f0 <GameCore::Emergency::Instance::end() const@plt>
    0x21cd77e: mov    QWORD PTR [rsp+0xc0],rax
    0x21cd786: cmp    rbp,rax
    0x21cd789: jne    21cd7e0
    0x21cd78b: jmp    21cdb32
    0x21cd790: test   r12b,r12b
    0x21cd793: je     21cd8ff
    0x21cd799: mov    rdi,rbx
    0x21cd79c: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cd7a1: test   al,al
    0x21cd7a3: jne    21cd8ff
    0x21cd7a9: mov    rdi,r15
    0x21cd7ac: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21cd7b1: mov    rbp,rax
    0x21cd7b4: mov    rdi,QWORD PTR [rsp+0x50]
    0x21cd7b9: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd7be: mov    rdi,rbp
    0x21cd7c1: lea    rbp,[rsp+0x38]
    0x21cd7c6: mov    esi,eax
    0x21cd7c8: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x21cd7cd: test   al,al
    0x21cd7cf: jne    21cd8df
    0x21cd7d5: jmp    21cd8ff
    0x21cd7da: nop    WORD PTR [rax+rax*1+0x0]
    0x21cd7e0: mov    QWORD PTR [rsp+0x68],rbp
    0x21cd7e5: mov    edi,DWORD PTR [rbp+0x0]
    0x21cd7e8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21cd7ed: mov    r15,rax
    0x21cd7f0: lea    rdi,[rsp+0xb8]
    0x21cd7f8: mov    rsi,r15
    0x21cd7fb: call   21ce770 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)::$_2::operator()(GameCore::Player::Instance const&) const>
    0x21cd800: lea    rdi,[rsp+0x88]
    0x21cd808: mov    esi,eax
    0x21cd80a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd80f: lea    rdi,[rsp+0x38]
    0x21cd814: movss  xmm0,DWORD PTR [rip+0xc2eb38]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cd81c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cd821: mov    rbx,QWORD PTR [rsp+0xa8]
    0x21cd829: test   rbx,rbx
    0x21cd82c: je     21cd83a
    0x21cd82e: mov    rdi,rbx
    0x21cd831: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cd836: test   al,al
    0x21cd838: je     21cd862
    0x21cd83a: mov    rdi,r15
    0x21cd83d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21cd842: mov    rbp,rax
    0x21cd845: mov    rdi,QWORD PTR [rsp+0x50]
    0x21cd84a: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd84f: mov    rdi,rbp
    0x21cd852: mov    esi,eax
    0x21cd854: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21cd859: test   al,al
    0x21cd85b: jne    21cd894
    0x21cd85d: test   rbx,rbx
    0x21cd860: je     21cd8b0
    0x21cd862: mov    rdi,rbx
    0x21cd865: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cd86a: mov    r12b,0x1
    0x21cd86d: test   al,al
    0x21cd86f: jne    21cd8b3
    0x21cd871: mov    rdi,r15
    0x21cd874: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21cd879: mov    rbp,rax
    0x21cd87c: mov    rdi,QWORD PTR [rsp+0x50]
    0x21cd881: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd886: mov    rdi,rbp
    0x21cd889: mov    esi,eax
    0x21cd88b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21cd890: test   al,al
    0x21cd892: je     21cd8b3
    0x21cd894: lea    rbx,[rsp+0x58]
    0x21cd899: mov    rdi,rbx
    0x21cd89c: movss  xmm0,DWORD PTR [rip+0xc658d8]        # 2e3317c <typeinfo name for GameCore::AI::UnitProduction+0xafc>
    0x21cd8a4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cd8a9: lea    rbp,[rsp+0x38]
    0x21cd8ae: jmp    21cd8f4
    0x21cd8b0: xor    r12d,r12d
    0x21cd8b3: mov    rdi,r15
    0x21cd8b6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21cd8bb: mov    rbp,rax
    0x21cd8be: mov    rdi,QWORD PTR [rsp+0x50]
    0x21cd8c3: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cd8c8: mov    rdi,rbp
    0x21cd8cb: mov    esi,eax
    0x21cd8cd: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21cd8d2: test   al,al
    0x21cd8d4: lea    rbp,[rsp+0x38]
    0x21cd8d9: je     21cd790
    0x21cd8df: lea    rbx,[rsp+0x58]
    0x21cd8e4: mov    rdi,rbx
    0x21cd8e7: movss  xmm0,DWORD PTR [rip+0xc65889]        # 2e33178 <typeinfo name for GameCore::AI::UnitProduction+0xaf8>
    0x21cd8ef: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cd8f4: mov    rdi,rbp
    0x21cd8f7: mov    rsi,rbx
    0x21cd8fa: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cd8ff: cmp    BYTE PTR [rsp+0xf],0x0
    0x21cd904: je     21cd920
    0x21cd906: mov    esi,0x1
    0x21cd90b: lea    rbx,[rsp+0x58]
    0x21cd910: mov    rdi,rbx
    0x21cd913: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cd918: jmp    21cd930
    0x21cd91a: nop    WORD PTR [rax+rax*1+0x0]
    0x21cd920: lea    rbx,[rsp+0x58]
    0x21cd925: mov    rdi,rbx
    0x21cd928: mov    rsi,rbp
    0x21cd92b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cd930: mov    rdi,rbp
    0x21cd933: mov    rsi,rbx
    0x21cd936: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cd93b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21cd940: mov    rdi,rax
    0x21cd943: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x21cd948: mov    rbx,rax
    0x21cd94b: mov    rdi,rbx
    0x21cd94e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21cd953: mov    rbp,rax
    0x21cd956: mov    rdi,rbx
    0x21cd959: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21cd95e: mov    r12,rax
    0x21cd961: movss  xmm0,DWORD PTR [rip+0xc2d303]        # 2dfac6c <_fini+0xc98>
    0x21cd969: movss  DWORD PTR [rsp+0x70],xmm0
    0x21cd96f: cmp    rbp,r12
    0x21cd972: je     21cda1d
    0x21cd978: movss  xmm0,DWORD PTR [rip+0xc2d2ec]        # 2dfac6c <_fini+0xc98>
    0x21cd980: movss  DWORD PTR [rsp+0x70],xmm0
    0x21cd986: cs nop WORD PTR [rax+rax*1+0x0]
    0x21cd990: mov    r13,QWORD PTR [rbp+0x0]
    0x21cd994: mov    rdi,r13
    0x21cd997: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd99c: mov    ebx,eax
    0x21cd99e: mov    rdi,r15
    0x21cd9a1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd9a6: cmp    ebx,eax
    0x21cd9a8: je     21cda10
    0x21cd9aa: mov    rdi,r13
    0x21cd9ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd9b2: mov    ebx,eax
    0x21cd9b4: mov    rdi,r14
    0x21cd9b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd9bc: cmp    ebx,eax
    0x21cd9be: je     21cda10
    0x21cd9c0: mov    rdi,r15
    0x21cd9c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21cd9c8: mov    rbx,rax
    0x21cd9cb: mov    rdi,r13
    0x21cd9ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cd9d3: mov    rdi,rbx
    0x21cd9d6: mov    esi,eax
    0x21cd9d8: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21cd9dd: test   al,al
    0x21cd9df: je     21cda10
    0x21cd9e1: mov    rdi,r13
    0x21cd9e4: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21cd9e9: movss  xmm0,DWORD PTR [rip+0xc2d27b]        # 2dfac6c <_fini+0xc98>
    0x21cd9f1: test   al,al
    0x21cd9f3: jne    21cd9fd
    0x21cd9f5: movss  xmm0,DWORD PTR [rip+0xc2d267]        # 2dfac64 <_fini+0xc90>
    0x21cd9fd: movss  xmm1,DWORD PTR [rsp+0x70]
    0x21cda03: addss  xmm1,xmm0
    0x21cda07: movss  DWORD PTR [rsp+0x70],xmm1
    0x21cda0d: nop    DWORD PTR [rax]
    0x21cda10: add    rbp,0x8
    0x21cda14: cmp    r12,rbp
    0x21cda17: jne    21cd990
    0x21cda1d: lea    r13,[rsp+0x40]
    0x21cda22: mov    rdi,r13
    0x21cda25: mov    esi,DWORD PTR [rsp+0x84]
    0x21cda2c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cda31: lea    r12,[rsp+0x150]
    0x21cda39: mov    rdi,r12
    0x21cda3c: lea    rsi,[rsp+0x88]
    0x21cda44: mov    rdx,r13
    0x21cda47: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cda4c: lea    rbp,[rsp+0x10]
    0x21cda51: mov    rdi,rbp
    0x21cda54: movss  xmm0,DWORD PTR [rip+0xc2e8f8]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cda5c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cda61: lea    rbx,[rsp+0x58]
    0x21cda66: mov    rdi,rbx
    0x21cda69: mov    rsi,r12
    0x21cda6c: mov    rdx,rbp
    0x21cda6f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cda74: lea    r12,[rsp+0x148]
    0x21cda7c: mov    rdi,r12
    0x21cda7f: mov    rsi,rbx
    0x21cda82: lea    rdx,[rsp+0x38]
    0x21cda87: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cda8c: mov    rdi,rbp
    0x21cda8f: movss  xmm0,DWORD PTR [rsp+0x70]
    0x21cda95: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cda9a: mov    rdi,r13
    0x21cda9d: mov    rsi,r12
    0x21cdaa0: mov    rdx,rbp
    0x21cdaa3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cdaa8: mov    rdi,r15
    0x21cdaab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdab0: mov    ebx,eax
    0x21cdab2: mov    r12,QWORD PTR [rsp+0xa0]
    0x21cdaba: mov    rdi,r12
    0x21cdabd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdac2: cmp    ebx,eax
    0x21cdac4: jne    21cdae0
    0x21cdac6: lea    rdi,[rsp+0x48]
    0x21cdacb: mov    rsi,r13
    0x21cdace: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cdad3: mov    rbp,QWORD PTR [rsp+0x68]
    0x21cdad8: jmp    21cdb20
    0x21cdada: nop    WORD PTR [rax+rax*1+0x0]
    0x21cdae0: mov    rdi,r13
    0x21cdae3: lea    rsi,[rsp+0x60]
    0x21cdae8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdaed: test   al,al
    0x21cdaef: mov    rbp,QWORD PTR [rsp+0x68]
    0x21cdaf4: je     21cdb13
    0x21cdaf6: lea    rdi,[rsp+0x78]
    0x21cdafb: lea    r15,[rsp+0x60]
    0x21cdb00: mov    rsi,r15
    0x21cdb03: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cdb08: mov    rdi,r15
    0x21cdb0b: mov    rsi,r13
    0x21cdb0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cdb13: lea    rdi,[rsp+0x28]
    0x21cdb18: mov    rsi,r13
    0x21cdb1b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cdb20: add    rbp,0x4
    0x21cdb24: cmp    rbp,QWORD PTR [rsp+0xc0]
    0x21cdb2c: jne    21cd7e0
    0x21cdb32: lea    r15,[rsp+0x48]
    0x21cdb37: lea    rsi,[rsp+0x78]
    0x21cdb3c: mov    rdi,r15
    0x21cdb3f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdb44: test   al,al
    0x21cdb46: je     21cdbba
    0x21cdb48: lea    rbx,[rsp+0x140]
    0x21cdb50: lea    rsi,[rsp+0x28]
    0x21cdb55: lea    rdx,[rsp+0x60]
    0x21cdb5a: mov    rdi,rbx
    0x21cdb5d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cdb62: lea    rbp,[rsp+0x88]
    0x21cdb6a: movss  xmm0,DWORD PTR [rip+0xc2e7d6]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21cdb72: mov    rdi,rbp
    0x21cdb75: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cdb7a: mov    rdi,rbx
    0x21cdb7d: mov    rsi,rbp
    0x21cdb80: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdb85: test   al,al
    0x21cdb87: je     21cdc3a
    0x21cdb8d: jmp    21cdc2b
    0x21cdb92: cmp    BYTE PTR [rsp+0xf],0x0
    0x21cdb97: je     21cdc78
    0x21cdb9d: xor    esi,esi
    0x21cdb9f: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cdba4: jmp    21cd6c2
    0x21cdba9: mov    esi,0x64
    0x21cdbae: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cdbb3: jmp    21cd6c2
    0x21cdbb8: jmp    21cdc2b
    0x21cdbba: lea    rbx,[rsp+0x138]
    0x21cdbc2: lea    rsi,[rsp+0x28]
    0x21cdbc7: lea    rdx,[rsp+0x48]
    0x21cdbcc: mov    rdi,rbx
    0x21cdbcf: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21cdbd4: lea    rbp,[rsp+0x130]
    0x21cdbdc: lea    rdx,[rsp+0x78]
    0x21cdbe1: mov    rdi,rbp
    0x21cdbe4: mov    rsi,rbx
    0x21cdbe7: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cdbec: lea    rbx,[rsp+0x128]
    0x21cdbf4: lea    rdx,[rsp+0x60]
    0x21cdbf9: mov    rdi,rbx
    0x21cdbfc: mov    rsi,rbp
    0x21cdbff: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cdc04: lea    rbp,[rsp+0x88]
    0x21cdc0c: movss  xmm0,DWORD PTR [rip+0xc2e734]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21cdc14: mov    rdi,rbp
    0x21cdc17: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cdc1c: mov    rdi,rbx
    0x21cdc1f: mov    rsi,rbp
    0x21cdc22: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdc27: test   al,al
    0x21cdc29: je     21cdc3a
    0x21cdc2b: mov    esi,0x3e8
    0x21cdc30: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cdc35: jmp    21cd6c2
    0x21cdc3a: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21cdc42: test   rdi,rdi
    0x21cdc45: je     21cdc50
    0x21cdc47: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21cdc4c: test   al,al
    0x21cdc4e: je     21cdca2
    0x21cdc50: xor    esi,esi
    0x21cdc52: mov    rbp,QWORD PTR [rsp+0x50]
    0x21cdc57: mov    rdi,rbp
    0x21cdc5a: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x21cdc5f: mov    rbx,rax
    0x21cdc62: mov    rdi,rbp
    0x21cdc65: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x21cdc6a: cmp    rbx,rax
    0x21cdc6d: je     21cdca6
    0x21cdc6f: mov    edi,DWORD PTR [rbx]
    0x21cdc71: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x21cdc76: jmp    21cdcc5
    0x21cdc78: mov    esi,0x32
    0x21cdc7d: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cdc82: jmp    21cd6c2
    0x21cdc87: lea    eax,[r15+r15*1]
    0x21cdc8b: cmp    ebx,eax
    0x21cdc8d: jle    21ce70e
    0x21cdc93: mov    esi,0xffffffff
    0x21cdc98: mov    rdi,QWORD PTR [rsp+0x18]
    0x21cdc9d: jmp    21cd6c2
    0x21cdca2: xor    ebp,ebp
    0x21cdca4: jmp    21cdcc8
    0x21cdca6: mov    rdi,rbp
    0x21cdca9: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cdcae: mov    edi,eax
    0x21cdcb0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21cdcb5: mov    rdi,rax
    0x21cdcb8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21cdcbd: mov    rdi,rax
    0x21cdcc0: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x21cdcc5: mov    rbp,rax
    0x21cdcc8: lea    rdi,[rsp+0x40]
    0x21cdccd: xor    esi,esi
    0x21cdccf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cdcd4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21cdcd9: test   rbp,rbp
    0x21cdcdc: mov    QWORD PTR [rsp+0xc0],rbp
    0x21cdce4: je     21cde33
    0x21cdcea: mov    rdi,rbp
    0x21cdced: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21cdcf2: mov    ebx,eax
    0x21cdcf4: mov    rdi,r12
    0x21cdcf7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdcfc: cmp    ebx,eax
    0x21cdcfe: je     21cdd30
    0x21cdd00: mov    rdi,rbp
    0x21cdd03: call   1f13960 <GameCore::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x21cdd08: mov    ebx,eax
    0x21cdd0a: mov    rdi,r12
    0x21cdd0d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdd12: cmp    ebx,eax
    0x21cdd14: je     21cdd30
    0x21cdd16: mov    rdi,rbp
    0x21cdd19: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x21cdd1e: mov    ebx,eax
    0x21cdd20: mov    rdi,r12
    0x21cdd23: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdd28: cmp    ebx,eax
    0x21cdd2a: jne    21ce731
    0x21cdd30: mov    rax,QWORD PTR [rsp+0x1a8]
    0x21cdd38: mov    BYTE PTR [rax],0x1
    0x21cdd3b: mov    al,0x1
    0x21cdd3d: mov    DWORD PTR [rsp+0x68],eax
    0x21cdd41: mov    rdi,r12
    0x21cdd44: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21cdd49: mov    rbx,rax
    0x21cdd4c: mov    rdi,rbp
    0x21cdd4f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cdd54: mov    rdi,rbx
    0x21cdd57: mov    rsi,rax
    0x21cdd5a: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x21cdd5f: mov    ebx,eax
    0x21cdd61: mov    rdi,r12
    0x21cdd64: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21cdd69: mov    rdi,rax
    0x21cdd6c: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21cdd71: mov    r14,rax
    0x21cdd74: test   bl,bl
    0x21cdd76: je     21cde47
    0x21cdd7c: lea    rdi,[rsp+0x88]
    0x21cdd84: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cdd89: mov    rdi,r12
    0x21cdd8c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cdd91: mov    ebx,eax
    0x21cdd93: mov    rdi,rbp
    0x21cdd96: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cdd9b: mov    edx,DWORD PTR [rsp+0xdc]
    0x21cdda2: sub    edx,DWORD PTR [rsp+0x80]
    0x21cdda9: mov    ecx,edx
    0x21cddab: shr    ecx,0x1f
    0x21cddae: add    ecx,edx
    0x21cddb0: sar    ecx,1
    0x21cddb2: lea    r8,[rsp+0x88]
    0x21cddba: mov    r9d,0x0
    0x21cddc0: mov    rdi,r14
    0x21cddc3: mov    esi,ebx
    0x21cddc5: mov    rdx,rax
    0x21cddc8: push   0x0
    0x21cddca: push   0x2
    0x21cddcc: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21cddd1: add    rsp,0x10
    0x21cddd5: lea    rdi,[rsp+0x38]
    0x21cddda: mov    esi,eax
    0x21cdddc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cdde1: lea    rdi,[rsp+0x10]
    0x21cdde6: mov    esi,DWORD PTR [rsp+0x84]
    0x21cdded: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cddf2: lea    r15,[rsp+0x48]
    0x21cddf7: lea    rdi,[rsp+0x58]
    0x21cddfc: lea    rsi,[rsp+0x38]
    0x21cde01: lea    rdx,[rsp+0x10]
    0x21cde06: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cde0b: lea    rdi,[rsp+0x40]
    0x21cde10: lea    rsi,[rsp+0x58]
    0x21cde15: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cde1a: lea    rdi,[rsp+0x88]
    0x21cde22: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cde27: mov    ebx,DWORD PTR [rsp+0x1a0]
    0x21cde2e: jmp    21ce066
    0x21cde33: mov    DWORD PTR [rsp+0x68],0x0
    0x21cde3b: mov    ebx,DWORD PTR [rsp+0x1a0]
    0x21cde42: jmp    21ce066
    0x21cde47: lea    rdi,[rsp+0x10]
    0x21cde4c: xor    esi,esi
    0x21cde4e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cde53: lea    rdi,[rsp+0x38]
    0x21cde58: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21cde5d: mov    QWORD PTR [rsp+0x70],r14
    0x21cde62: mov    rdi,r14
    0x21cde65: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21cde6a: mov    rbx,rax
    0x21cde6d: mov    rdi,rbx
    0x21cde70: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21cde75: mov    rbp,rax
    0x21cde78: mov    rdi,rbx
    0x21cde7b: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21cde80: mov    r12,rax
    0x21cde83: cmp    rbp,r12
    0x21cde86: mov    rbx,QWORD PTR [rsp+0x50]
    0x21cde8b: je     21cdfd6
    0x21cde91: lea    r13,[rsp+0x58]
    0x21cde96: lea    r14,[rsp+0x30]
    0x21cde9b: mov    rdi,rbp
    0x21cde9e: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21cdea3: mov    r15,r14
    0x21cdea6: mov    r14,r13
    0x21cdea9: mov    r13d,eax
    0x21cdeac: mov    rdi,rbx
    0x21cdeaf: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cdeb4: cmp    r13d,eax
    0x21cdeb7: mov    r13,r14
    0x21cdeba: mov    r14,r15
    0x21cdebd: jne    21cdfc6
    0x21cdec3: lea    r15,[rsp+0x88]
    0x21cdecb: mov    rdi,r15
    0x21cdece: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cded3: mov    rdi,rbx
    0x21cded6: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21cdedb: mov    ebx,eax
    0x21cdedd: mov    rdi,rbp
    0x21cdee0: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cdee5: mov    ecx,0x3
    0x21cdeea: mov    r9d,0x0
    0x21cdef0: mov    rdi,QWORD PTR [rsp+0x70]
    0x21cdef5: mov    esi,ebx
    0x21cdef7: mov    rdx,rax
    0x21cdefa: mov    r8,r15
    0x21cdefd: push   0x0
    0x21cdeff: push   0x2
    0x21cdf01: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21cdf06: add    rsp,0x10
    0x21cdf0a: lea    rbx,[rsp+0x20]
    0x21cdf0f: mov    rdi,rbx
    0x21cdf12: mov    esi,eax
    0x21cdf14: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cdf19: mov    rdi,rbx
    0x21cdf1c: lea    rsi,[rsp+0x10]
    0x21cdf21: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdf26: test   al,al
    0x21cdf28: mov    rbx,QWORD PTR [rsp+0x50]
    0x21cdf2d: je     21cdfb9
    0x21cdf33: mov    rdi,r13
    0x21cdf36: mov    rsi,rbp
    0x21cdf39: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21cdf3e: lea    rdi,[rsp+0x120]
    0x21cdf46: mov    rsi,QWORD PTR [rsp+0xc8]
    0x21cdf4e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cdf53: xor    r8d,r8d
    0x21cdf56: mov    r9d,0x1
    0x21cdf5c: lea    rdi,[rsp+0xd8]
    0x21cdf64: mov    rsi,r13
    0x21cdf67: mov    rcx,QWORD PTR [rsp+0xa0]
    0x21cdf6f: call   1ed7950 <GameCore::AI::ValueManager::CityCaptureValue(GameCore::Player::CityID const&, FixedPointT<8u>, GameCore::Player::Instance const&, bool, bool)@plt>
    0x21cdf74: xor    esi,esi
    0x21cdf76: mov    rdi,r14
    0x21cdf79: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cdf7e: lea    rdi,[rsp+0xd8]
    0x21cdf86: mov    rsi,r14
    0x21cdf89: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cdf8e: test   al,al
    0x21cdf90: je     21cdfb9
    0x21cdf92: lea    rdi,[rsp+0x10]
    0x21cdf97: lea    rsi,[rsp+0x20]
    0x21cdf9c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cdfa1: mov    rdi,r13
    0x21cdfa4: mov    rsi,rbp
    0x21cdfa7: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21cdfac: lea    rdi,[rsp+0x38]
    0x21cdfb1: mov    rsi,r13
    0x21cdfb4: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21cdfb9: lea    rdi,[rsp+0x88]
    0x21cdfc1: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cdfc6: add    rbp,0xe0
    0x21cdfcd: cmp    r12,rbp
    0x21cdfd0: jne    21cde9b
    0x21cdfd6: lea    rbx,[rsp+0x58]
    0x21cdfdb: movss  xmm0,DWORD PTR [rip+0xc2e371]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cdfe3: mov    rdi,rbx
    0x21cdfe6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cdfeb: lea    rbp,[rsp+0x118]
    0x21cdff3: lea    rsi,[rsp+0x28]
    0x21cdff8: mov    rdi,rbp
    0x21cdffb: mov    rdx,rbx
    0x21cdffe: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce003: lea    r14,[rsp+0x110]
    0x21ce00b: lea    rdx,[rsp+0x10]
    0x21ce010: mov    rdi,r14
    0x21ce013: mov    rsi,rbp
    0x21ce016: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce01b: lea    rbp,[rsp+0x20]
    0x21ce020: mov    rdi,rbp
    0x21ce023: mov    esi,DWORD PTR [rsp+0x84]
    0x21ce02a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce02f: lea    rbx,[rsp+0x88]
    0x21ce037: mov    rdi,rbx
    0x21ce03a: mov    rsi,r14
    0x21ce03d: mov    rdx,rbp
    0x21ce040: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21ce045: lea    rdi,[rsp+0x40]
    0x21ce04a: mov    rsi,rbx
    0x21ce04d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21ce052: mov    r12,QWORD PTR [rsp+0xa0]
    0x21ce05a: mov    ebx,DWORD PTR [rsp+0x1a0]
    0x21ce061: lea    r15,[rsp+0x48]
    0x21ce066: mov    rdi,r12
    0x21ce069: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21ce06e: mov    rdi,rax
    0x21ce071: mov    esi,ebx
    0x21ce073: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x21ce078: test   eax,eax
    0x21ce07a: jle    21ce080
    0x21ce07c: xor    ebp,ebp
    0x21ce07e: jmp    21ce098
    0x21ce080: mov    rdi,r12
    0x21ce083: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21ce088: mov    rdi,rax
    0x21ce08b: mov    esi,ebx
    0x21ce08d: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x21ce092: test   eax,eax
    0x21ce094: setle  bpl
    0x21ce098: mov    rdi,r12
    0x21ce09b: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x21ce0a0: mov    rdi,rax
    0x21ce0a3: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x21ce0a8: mov    ebx,eax
    0x21ce0aa: mov    rdi,r15
    0x21ce0ad: lea    r13,[rsp+0x40]
    0x21ce0b2: mov    rsi,r13
    0x21ce0b5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ce0ba: test   al,al
    0x21ce0bc: cmovne r15,r13
    0x21ce0c0: mov    rdi,r13
    0x21ce0c3: mov    rsi,r15
    0x21ce0c6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21ce0cb: test   bpl,bpl
    0x21ce0ce: jne    21ce121
    0x21ce0d0: test   ebx,ebx
    0x21ce0d2: jg     21ce121
    0x21ce0d4: lea    rbx,[rsp+0x108]
    0x21ce0dc: lea    rsi,[rsp+0x40]
    0x21ce0e1: lea    rdx,[rsp+0x28]
    0x21ce0e6: mov    rdi,rbx
    0x21ce0e9: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21ce0ee: lea    rbp,[rsp+0x88]
    0x21ce0f6: movss  xmm0,DWORD PTR [rip+0xc357da]        # 2e038d8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x48>
    0x21ce0fe: mov    rdi,rbp
    0x21ce101: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce106: mov    rdi,rbx
    0x21ce109: mov    rsi,rbp
    0x21ce10c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ce111: test   al,al
    0x21ce113: je     21ce121
    0x21ce115: cmp    BYTE PTR [rsp+0x68],0x0
    0x21ce11a: jne    21ce121
    0x21ce11c: jmp    21ce722
    0x21ce121: lea    rdi,[rsp+0x38]
    0x21ce126: xor    esi,esi
    0x21ce128: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce12d: lea    rdi,[rsp+0x58]
    0x21ce132: xor    esi,esi
    0x21ce134: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce139: mov    rdi,r12
    0x21ce13c: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x21ce141: mov    rbx,rax
    0x21ce144: mov    rbp,QWORD PTR [rsp+0x50]
    0x21ce149: mov    rdi,rbp
    0x21ce14c: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce151: lea    rdi,[rsp+0x10]
    0x21ce156: mov    rsi,rbx
    0x21ce159: mov    edx,eax
    0x21ce15b: call   1f3a8c0 <GameCore::AI::Diplomatic::GetThreatValue(GameCore::PlayerTypes) const@plt>
    0x21ce160: lea    rbx,[rsp+0x100]
    0x21ce168: mov    rdi,rbx
    0x21ce16b: mov    rsi,QWORD PTR [rsp+0xc8]
    0x21ce173: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ce178: mov    rdi,rbp
    0x21ce17b: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce180: sub    rsp,0x8
    0x21ce184: lea    r15,[rsp+0x28]
    0x21ce189: mov    esi,0xffffffff
    0x21ce18e: mov    rdi,r15
    0x21ce191: mov    rdx,rbx
    0x21ce194: mov    ecx,DWORD PTR [rsp+0x88]
    0x21ce19b: mov    r8,r12
    0x21ce19e: mov    r9d,eax
    0x21ce1a1: push   0x0
    0x21ce1a3: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x21ce1a8: add    rsp,0x10
    0x21ce1ac: lea    rbp,[rsp+0x30]
    0x21ce1b1: xor    esi,esi
    0x21ce1b3: mov    rdi,rbp
    0x21ce1b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce1bb: mov    rdi,r15
    0x21ce1be: mov    rsi,rbp
    0x21ce1c1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21ce1c6: test   al,al
    0x21ce1c8: jne    21ce1d4
    0x21ce1ca: movss  xmm0,DWORD PTR [rip+0xc2e182]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21ce1d2: jmp    21ce1dc
    0x21ce1d4: movss  xmm0,DWORD PTR [rip+0xc2e16c]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21ce1dc: lea    rbp,[rsp+0x88]
    0x21ce1e4: mov    rdi,rbp
    0x21ce1e7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce1ec: mov    rdi,r15
    0x21ce1ef: mov    rsi,rbp
    0x21ce1f2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce1f7: mov    rdi,r12
    0x21ce1fa: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21ce1ff: mov    rbx,rax
    0x21ce202: mov    rbp,QWORD PTR [rsp+0x50]
    0x21ce207: mov    rdi,rbp
    0x21ce20a: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce20f: mov    rdi,rbx
    0x21ce212: mov    esi,eax
    0x21ce214: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21ce219: test   al,al
    0x21ce21b: je     21ce25e
    0x21ce21d: lea    rbx,[rsp+0x20]
    0x21ce222: mov    rdi,rbx
    0x21ce225: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21ce22a: mulss  xmm0,DWORD PTR [rip+0xc64f4a]        # 2e3317c <typeinfo name for GameCore::AI::UnitProduction+0xafc>
    0x21ce232: xorps  xmm1,xmm1
    0x21ce235: maxss  xmm0,xmm1
    0x21ce239: mov    rdi,rbx
    0x21ce23c: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21ce241: lea    rbx,[rsp+0x88]
    0x21ce249: mov    rdi,rbx
    0x21ce24c: movss  xmm0,DWORD PTR [rip+0xc64f28]        # 2e3317c <typeinfo name for GameCore::AI::UnitProduction+0xafc>
    0x21ce254: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce259: jmp    21ce2df
    0x21ce25e: mov    rdi,r12
    0x21ce261: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21ce266: mov    rbx,rax
    0x21ce269: mov    rdi,rbp
    0x21ce26c: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce271: mov    rdi,rbx
    0x21ce274: mov    esi,eax
    0x21ce276: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21ce27b: test   al,al
    0x21ce27d: je     21ce2ec
    0x21ce27f: lea    rbx,[rsp+0x88]
    0x21ce287: xor    esi,esi
    0x21ce289: mov    rdi,rbx
    0x21ce28c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce291: lea    rdi,[rsp+0x20]
    0x21ce296: mov    rsi,rbx
    0x21ce299: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21ce29e: test   al,al
    0x21ce2a0: je     21ce2c7
    0x21ce2a2: lea    rbx,[rsp+0x88]
    0x21ce2aa: movss  xmm0,DWORD PTR [rip+0xc64ec6]        # 2e33178 <typeinfo name for GameCore::AI::UnitProduction+0xaf8>
    0x21ce2b2: mov    rdi,rbx
    0x21ce2b5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce2ba: lea    rdi,[rsp+0x20]
    0x21ce2bf: mov    rsi,rbx
    0x21ce2c2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce2c7: lea    rbx,[rsp+0x88]
    0x21ce2cf: movss  xmm0,DWORD PTR [rip+0xc64ea1]        # 2e33178 <typeinfo name for GameCore::AI::UnitProduction+0xaf8>
    0x21ce2d7: mov    rdi,rbx
    0x21ce2da: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce2df: lea    rdi,[rsp+0x10]
    0x21ce2e4: mov    rsi,rbx
    0x21ce2e7: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce2ec: lea    rdi,[rsp+0x38]
    0x21ce2f1: lea    rsi,[rsp+0x20]
    0x21ce2f6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ce2fb: mov    rbp,QWORD PTR [rsp+0x50]
    0x21ce300: mov    rdi,rbp
    0x21ce303: call   1f2b730 <GameCore::Emergency::Instance::begin() const@plt>
    0x21ce308: mov    r13,rax
    0x21ce30b: mov    rdi,rbp
    0x21ce30e: call   1e127f0 <GameCore::Emergency::Instance::end() const@plt>
    0x21ce313: mov    QWORD PTR [rsp+0x70],rax
    0x21ce318: cmp    r13,rax
    0x21ce31b: je     21ce540
    0x21ce321: lea    r15,[rsp+0x88]
    0x21ce329: lea    rbx,[rsp+0x30]
    0x21ce32e: xchg   ax,ax
    0x21ce330: mov    edi,DWORD PTR [r13+0x0]
    0x21ce334: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21ce339: mov    rbp,rax
    0x21ce33c: mov    rdi,r15
    0x21ce33f: movss  xmm0,DWORD PTR [rip+0xc2e00d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21ce347: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce34c: mov    rdi,rbp
    0x21ce34f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21ce354: mov    r14,rax
    0x21ce357: mov    r12,r15
    0x21ce35a: mov    r15,QWORD PTR [rsp+0x50]
    0x21ce35f: mov    rdi,r15
    0x21ce362: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce367: mov    rdi,r14
    0x21ce36a: mov    esi,eax
    0x21ce36c: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21ce371: test   al,al
    0x21ce373: je     21ce3a0
    0x21ce375: mov    rdi,rbx
    0x21ce378: movss  xmm0,DWORD PTR [rip+0xc64dfc]        # 2e3317c <typeinfo name for GameCore::AI::UnitProduction+0xafc>
    0x21ce380: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce385: mov    rdi,r12
    0x21ce388: mov    rsi,rbx
    0x21ce38b: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce390: mov    r15,r12
    0x21ce393: mov    r14,rbp
    0x21ce396: jmp    21ce3e2
    0x21ce398: nop    DWORD PTR [rax+rax*1+0x0]
    0x21ce3a0: mov    rdi,rbp
    0x21ce3a3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21ce3a8: mov    r14,rax
    0x21ce3ab: mov    rdi,r15
    0x21ce3ae: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x21ce3b3: mov    rdi,r14
    0x21ce3b6: mov    esi,eax
    0x21ce3b8: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21ce3bd: test   al,al
    0x21ce3bf: mov    r15,r12
    0x21ce3c2: mov    r14,rbp
    0x21ce3c5: je     21ce3e2
    0x21ce3c7: mov    rdi,rbx
    0x21ce3ca: movss  xmm0,DWORD PTR [rip+0xc64da6]        # 2e33178 <typeinfo name for GameCore::AI::UnitProduction+0xaf8>
    0x21ce3d2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21ce3d7: mov    rdi,r15
    0x21ce3da: mov    rsi,rbx
    0x21ce3dd: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce3e2: mov    rdi,rbx
    0x21ce3e5: lea    rsi,[rsp+0x28]
    0x21ce3ea: lea    rdx,[rsp+0x48]
    0x21ce3ef: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21ce3f4: mov    rdi,r15
    0x21ce3f7: mov    rsi,rbx
    0x21ce3fa: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce3ff: cmp    BYTE PTR [rsp+0xf],0x0
    0x21ce404: je     21ce420
    0x21ce406: mov    rdi,r15
    0x21ce409: movss  xmm0,DWORD PTR [rip+0xc2c85b]        # 2dfac6c <_fini+0xc98>
    0x21ce411: jmp    21ce433
    0x21ce413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ce420: mov    rdi,r15
    0x21ce423: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21ce428: minss  xmm0,DWORD PTR [rip+0xc2c83c]        # 2dfac6c <_fini+0xc98>
    0x21ce430: mov    rdi,r15
    0x21ce433: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21ce438: mov    rbp,QWORD PTR [rsp+0xa0]
    0x21ce440: mov    rdi,rbp
    0x21ce443: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x21ce448: mov    edx,DWORD PTR [r13+0x0]
    0x21ce44c: lea    r12,[rsp+0xf8]
    0x21ce454: mov    rdi,r12
    0x21ce457: mov    rsi,rax
    0x21ce45a: call   1f3a8c0 <GameCore::AI::Diplomatic::GetThreatValue(GameCore::PlayerTypes) const@plt>
    0x21ce45f: mov    rdi,rbx
    0x21ce462: mov    rsi,r12
    0x21ce465: mov    rdx,r15
    0x21ce468: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce46d: lea    rdi,[rsp+0x58]
    0x21ce472: mov    rsi,rbx
    0x21ce475: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ce47a: xor    esi,esi
    0x21ce47c: mov    rdi,rbx
    0x21ce47f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce484: mov    rdi,rbp
    0x21ce487: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ce48c: mov    rdi,r14
    0x21ce48f: mov    r12,rbp
    0x21ce492: mov    esi,eax
    0x21ce494: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21ce499: test   al,al
    0x21ce49b: je     21ce50e
    0x21ce49d: lea    rbp,[rsp+0xd0]
    0x21ce4a5: mov    rdi,rbp
    0x21ce4a8: mov    rsi,QWORD PTR [rsp+0xc8]
    0x21ce4b0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ce4b5: mov    r9d,DWORD PTR [r13+0x0]
    0x21ce4b9: sub    rsp,0x8
    0x21ce4bd: mov    esi,0xffffffff
    0x21ce4c2: mov    rbp,r12
    0x21ce4c5: lea    r12,[rsp+0xf8]
    0x21ce4cd: mov    rdi,r12
    0x21ce4d0: lea    rdx,[rsp+0xd8]
    0x21ce4d8: mov    ecx,DWORD PTR [rsp+0x88]
    0x21ce4df: mov    r8,rbp
    0x21ce4e2: push   0x0
    0x21ce4e4: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x21ce4e9: add    rsp,0x10
    0x21ce4ed: lea    r14,[rsp+0xb0]
    0x21ce4f5: mov    rdi,r14
    0x21ce4f8: mov    rsi,r12
    0x21ce4fb: mov    r12,rbp
    0x21ce4fe: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21ce503: mov    rdi,rbx
    0x21ce506: mov    rsi,r14
    0x21ce509: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ce50e: lea    rbp,[rsp+0xb0]
    0x21ce516: mov    rdi,rbp
    0x21ce519: mov    rsi,rbx
    0x21ce51c: mov    rdx,r15
    0x21ce51f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce524: lea    rdi,[rsp+0x38]
    0x21ce529: mov    rsi,rbp
    0x21ce52c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ce531: add    r13,0x4
    0x21ce535: cmp    QWORD PTR [rsp+0x70],r13
    0x21ce53a: jne    21ce330
    0x21ce540: lea    rbp,[rsp+0xe8]
    0x21ce548: lea    rsi,[rsp+0x40]
    0x21ce54d: lea    rdx,[rsp+0x28]
    0x21ce552: mov    rdi,rbp
    0x21ce555: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21ce55a: lea    rbx,[rsp+0x88]
    0x21ce562: lea    rsi,[rsp+0x10]
    0x21ce567: lea    rdx,[rsp+0x58]
    0x21ce56c: mov    rdi,rbx
    0x21ce56f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21ce574: lea    rdi,[rsp+0x30]
    0x21ce579: mov    rsi,rbp
    0x21ce57c: mov    rdx,rbx
    0x21ce57f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce584: mov    rdi,QWORD PTR [rsp+0xa8]
    0x21ce58c: test   rdi,rdi
    0x21ce58f: je     21ce59e
    0x21ce591: call   1e36290 <GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const@plt>
    0x21ce596: test   al,al
    0x21ce598: je     21ce6e2
    0x21ce59e: cmp    BYTE PTR [rsp+0x68],0x0
    0x21ce5a3: je     21ce5ec
    0x21ce5a5: lea    rsi,[rsp+0x30]
    0x21ce5aa: lea    rdx,[rsp+0x38]
    0x21ce5af: mov    rdi,rbx
    0x21ce5b2: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21ce5b7: lea    rbp,[rsp+0xb0]
    0x21ce5bf: mov    esi,0xa
    0x21ce5c4: mov    rdi,rbp
    0x21ce5c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce5cc: mov    rdi,rbx
    0x21ce5cf: mov    rsi,rbp
    0x21ce5d2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ce5d7: test   al,al
    0x21ce5d9: cmovne rbx,rbp
    0x21ce5dd: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce5e2: mov    rsi,rbx
    0x21ce5e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ce5ea: jmp    21ce600
    0x21ce5ec: lea    rsi,[rsp+0x30]
    0x21ce5f1: lea    rdx,[rsp+0x38]
    0x21ce5f6: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce5fb: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21ce600: mov    r13,QWORD PTR [rsp+0xc0]
    0x21ce608: test   r13,r13
    0x21ce60b: setne  al
    0x21ce60e: mov    cl,BYTE PTR [rsp+0xf]
    0x21ce612: and    cl,al
    0x21ce614: cmp    cl,0x1
    0x21ce617: jne    21cd6c7
    0x21ce61d: mov    rdi,r12
    0x21ce620: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21ce625: mov    rdi,rax
    0x21ce628: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21ce62d: mov    rdi,rax
    0x21ce630: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21ce635: mov    rbp,rax
    0x21ce638: mov    rdi,rbp
    0x21ce63b: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21ce640: mov    rbx,rax
    0x21ce643: mov    rdi,rbp
    0x21ce646: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21ce64b: mov    r15,rax
    0x21ce64e: cmp    rbx,r15
    0x21ce651: je     21cd6c7
    0x21ce657: lea    r14,[rsp+0x160]
    0x21ce65f: lea    rbp,[rsp+0x88]
    0x21ce667: nop    WORD PTR [rax+rax*1+0x0]
    0x21ce670: mov    rdi,r14
    0x21ce673: mov    rsi,rbx
    0x21ce676: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21ce67b: mov    rdi,rbp
    0x21ce67e: mov    rsi,r13
    0x21ce681: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21ce686: mov    rdi,r14
    0x21ce689: mov    rsi,rbp
    0x21ce68c: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21ce691: test   al,al
    0x21ce693: je     21ce6d1
    0x21ce695: mov    rdi,rbp
    0x21ce698: mov    rsi,rbx
    0x21ce69b: mov    rdx,r12
    0x21ce69e: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x21ce6a3: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce6a8: mov    rsi,rbp
    0x21ce6ab: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21ce6b0: cmp    BYTE PTR [rsp+0x68],0x0
    0x21ce6b5: je     21ce6d1
    0x21ce6b7: mov    esi,0x2
    0x21ce6bc: mov    rdi,rbp
    0x21ce6bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce6c4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce6c9: mov    rsi,rbp
    0x21ce6cc: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21ce6d1: add    rbx,0xe0
    0x21ce6d8: cmp    r15,rbx
    0x21ce6db: jne    21ce670
    0x21ce6dd: jmp    21cd6c7
    0x21ce6e2: lea    rbx,[rsp+0x88]
    0x21ce6ea: mov    esi,0xffffffff
    0x21ce6ef: mov    rdi,rbx
    0x21ce6f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ce6f7: lea    rsi,[rsp+0x30]
    0x21ce6fc: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce701: mov    rdx,rbx
    0x21ce704: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ce709: jmp    21cd6c7
    0x21ce70e: cmp    ebx,r15d
    0x21ce711: jle    21ce722
    0x21ce713: mov    esi,0xffffffce
    0x21ce718: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce71d: jmp    21cd6c2
    0x21ce722: mov    esi,0xfffffc18
    0x21ce727: mov    rdi,QWORD PTR [rsp+0x18]
    0x21ce72c: jmp    21cd6c2
    0x21ce731: mov    DWORD PTR [rsp+0x68],0x0
    0x21ce739: jmp    21cdd41
    0x21ce73e: jmp    21ce740
    0x21ce740: mov    rbx,rax
    0x21ce743: jmp    21ce74e
    0x21ce745: jmp    21ce74b
    0x21ce747: jmp    21ce74b
    0x21ce749: jmp    21ce74b
    0x21ce74b: mov    rbx,rax
    0x21ce74e: lea    rdi,[rsp+0x88]
    0x21ce756: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21ce75b: mov    rdi,rbx
    0x21ce75e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21cd4b0);
}

// XP2 pending 0x21ce800
GameCore::FixedPoint ValueManager::CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint) {
    /* XP2 assembly
    0x21ce800: push   rbp
    0x21ce801: push   r15
    0x21ce803: push   r14
    0x21ce805: push   r13
    0x21ce807: push   r12
    0x21ce809: push   rbx
    0x21ce80a: sub    rsp,0x128
    0x21ce811: mov    DWORD PTR [rsp+0xe4],r9d
    0x21ce819: mov    r14d,r8d
    0x21ce81c: mov    r13,rcx
    0x21ce81f: mov    rbp,rsi
    0x21ce822: mov    r12,rdi
    0x21ce825: mov    rsi,QWORD PTR [rip+0x193db5c]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21ce82c: lea    rdi,[rsp+0x8]
    0x21ce831: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21ce836: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21ce83b: mov    rbx,rax
    0x21ce83e: mov    QWORD PTR [rsp+0x80],rbp
    0x21ce846: mov    rdi,rbp
    0x21ce849: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21ce84e: mov    rdi,rbx
    0x21ce851: mov    esi,eax
    0x21ce853: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21ce858: mov    r15,rax
    0x21ce85b: mov    QWORD PTR [rsp+0x48],r13
    0x21ce860: mov    rdi,r13
    0x21ce863: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21ce868: mov    rdi,rax
    0x21ce86b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21ce870: mov    QWORD PTR [rsp+0x90],rax
    0x21ce878: mov    rdi,rax
    0x21ce87b: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21ce880: mov    rbx,rax
    0x21ce883: mov    rdi,rbx
    0x21ce886: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21ce88b: mov    r13,rax
    0x21ce88e: mov    rdi,rbx
    0x21ce891: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21ce896: mov    rbp,rax
    0x21ce899: cmp    r13,rbp
    0x21ce89c: je     21cf104
    0x21ce8a2: lea    rbx,[rsp+0x120]
    0x21ce8aa: nop    WORD PTR [rax+rax*1+0x0]
    0x21ce8b0: mov    rdi,rbx
    0x21ce8b3: mov    rsi,r13
    0x21ce8b6: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21ce8bb: mov    rdi,rbx
    0x21ce8be: mov    rsi,QWORD PTR [rsp+0x80]
    0x21ce8c6: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21ce8cb: test   al,al
    0x21ce8cd: jne    21ce8e0
    0x21ce8cf: add    r13,0xe0
    0x21ce8d6: cmp    rbp,r13
    0x21ce8d9: jne    21ce8b0
    0x21ce8db: jmp    21cf104
    0x21ce8e0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21ce8e5: mov    rbp,rax
    0x21ce8e8: lea    rbx,[rsp+0xf8]
    0x21ce8f0: mov    rdi,rbx
    0x21ce8f3: mov    rsi,r13
    0x21ce8f6: mov    rdx,QWORD PTR [rsp+0x48]
    0x21ce8fb: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x21ce900: lea    rdi,[rsp+0x8]
    0x21ce905: mov    rsi,rbx
    0x21ce908: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21ce90d: test   r14b,r14b
    0x21ce910: jne    21cf104
    0x21ce916: mov    QWORD PTR [rsp+0xf0],rbp
    0x21ce91e: mov    QWORD PTR [rsp+0xe8],r12
    0x21ce926: mov    rdi,r15
    0x21ce929: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21ce92e: mov    rdi,QWORD PTR [rsp+0x90]
    0x21ce936: mov    esi,eax
    0x21ce938: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x21ce93d: lea    rdi,[rsp+0xe0]
    0x21ce945: mov    rsi,rax
    0x21ce948: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x21ce94d: mov    rbx,QWORD PTR [rsp+0x48]
    0x21ce952: mov    rdi,rbx
    0x21ce955: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21ce95a: mov    esi,0x2
    0x21ce95f: mov    edx,0x1
    0x21ce964: mov    rdi,rax
    0x21ce967: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21ce96c: mov    QWORD PTR [rsp+0x110],rax
    0x21ce974: mov    rdi,r15
    0x21ce977: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21ce97c: mov    esi,0x2
    0x21ce981: mov    edx,0x1
    0x21ce986: mov    rdi,rax
    0x21ce989: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21ce98e: mov    DWORD PTR [rsp+0x44],eax
    0x21ce992: mov    rdi,rbx
    0x21ce995: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21ce99a: mov    rdi,rax
    0x21ce99d: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21ce9a2: mov    QWORD PTR [rsp+0x60],rax
    0x21ce9a7: mov    rdi,r15
    0x21ce9aa: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21ce9af: mov    rdi,rax
    0x21ce9b2: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21ce9b7: mov    QWORD PTR [rsp+0x88],rax
    0x21ce9bf: mov    rdi,rbx
    0x21ce9c2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21ce9c7: mov    rbx,rax
    0x21ce9ca: mov    rdi,rbx
    0x21ce9cd: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21ce9d2: mov    QWORD PTR [rsp+0xf8],rax
    0x21ce9da: mov    rdi,rbx
    0x21ce9dd: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21ce9e2: mov    QWORD PTR [rsp+0x10],rax
    0x21ce9e7: lea    rdi,[rsp+0xf8]
    0x21ce9ef: lea    rsi,[rsp+0x10]
    0x21ce9f4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21ce9f9: test   al,al
    0x21ce9fb: je     21cea6f
    0x21ce9fd: xor    ebp,ebp
    0x21ce9ff: lea    r14,[rsp+0xf8]
    0x21cea07: xor    r15d,r15d
    0x21cea0a: nop    WORD PTR [rax+rax*1+0x0]
    0x21cea10: mov    rdi,r14
    0x21cea13: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21cea18: mov    rbx,rax
    0x21cea1b: mov    rdi,rbx
    0x21cea1e: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cea23: mov    r12,rax
    0x21cea26: mov    rdi,r13
    0x21cea29: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cea2e: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21cea36: mov    rsi,r12
    0x21cea39: mov    rdx,rax
    0x21cea3c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21cea41: test   ebp,ebp
    0x21cea43: sete   cl
    0x21cea46: cmp    eax,ebp
    0x21cea48: setl   dl
    0x21cea4b: or     dl,cl
    0x21cea4d: cmovne r15,rbx
    0x21cea51: cmovne ebp,eax
    0x21cea54: mov    rdi,r14
    0x21cea57: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21cea5c: mov    rdi,r14
    0x21cea5f: lea    rsi,[rsp+0x10]
    0x21cea64: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cea69: test   al,al
    0x21cea6b: jne    21cea10
    0x21cea6d: jmp    21cea74
    0x21cea6f: xor    r15d,r15d
    0x21cea72: xor    ebp,ebp
    0x21cea74: lea    rdi,[rsp+0xf8]
    0x21cea7c: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cea81: mov    esi,0x1
    0x21cea86: mov    rdi,r13
    0x21cea89: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x21cea8e: lea    rdi,[rsp+0x78]
    0x21cea93: mov    esi,eax
    0x21cea95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cea9a: mov    rdi,QWORD PTR [rsp+0x80]
    0x21ceaa2: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21ceaa7: mov    ebx,eax
    0x21ceaa9: mov    rdi,r13
    0x21ceaac: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21ceab1: mov    r14,QWORD PTR [rsp+0x60]
    0x21ceab6: lea    r9d,[r14-0x1e]
    0x21ceaba: lea    r8,[rsp+0xf8]
    0x21ceac2: mov    ecx,0x3
    0x21ceac7: mov    rdi,QWORD PTR [rsp+0x90]
    0x21ceacf: mov    esi,ebx
    0x21cead1: mov    rdx,rax
    0x21cead4: push   0x1
    0x21cead6: push   0x2
    0x21cead8: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21ceadd: add    rsp,0x10
    0x21ceae1: add    eax,DWORD PTR [rsp+0x88]
    0x21ceae8: lea    rdi,[rsp+0x40]
    0x21ceaed: mov    esi,eax
    0x21ceaef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceaf4: lea    rdi,[rsp+0x30]
    0x21ceaf9: mov    esi,0x2
    0x21ceafe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceb03: mov    r12,QWORD PTR [rsp+0xe8]
    0x21ceb0b: lea    rdi,[rsp+0x10]
    0x21ceb10: lea    rsi,[rsp+0x40]
    0x21ceb15: lea    rdx,[rsp+0x30]
    0x21ceb1a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ceb1f: lea    rdi,[rsp+0x10]
    0x21ceb24: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21ceb29: cmp    DWORD PTR [rsp+0x44],eax
    0x21ceb2d: jle    21cebdb
    0x21ceb33: lea    rdi,[rsp+0x30]
    0x21ceb38: mov    esi,0x1
    0x21ceb3d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceb42: add    ebp,ebp
    0x21ceb44: lea    rdi,[rsp+0xd8]
    0x21ceb4c: mov    esi,ebp
    0x21ceb4e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceb53: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21ceb58: mov    esi,0x19
    0x21ceb5d: mov    rdi,rax
    0x21ceb60: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x21ceb65: lea    rdi,[rsp+0x68]
    0x21ceb6a: mov    esi,eax
    0x21ceb6c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceb71: lea    rdi,[rsp+0x20]
    0x21ceb76: lea    rsi,[rsp+0xd8]
    0x21ceb7e: lea    rdx,[rsp+0x68]
    0x21ceb83: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21ceb88: lea    rbp,[rsp+0x20]
    0x21ceb8d: lea    rbx,[rsp+0x30]
    0x21ceb92: mov    rdi,rbp
    0x21ceb95: mov    rsi,rbx
    0x21ceb98: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21ceb9d: mov    r14d,eax
    0x21ceba0: lea    rdi,[rsp+0x50]
    0x21ceba5: mov    esi,DWORD PTR [rsp+0x44]
    0x21ceba9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cebae: test   r14b,r14b
    0x21cebb1: cmovne rbx,rbp
    0x21cebb5: lea    rdi,[rsp+0x10]
    0x21cebba: lea    rdx,[rsp+0x50]
    0x21cebbf: mov    rsi,rbx
    0x21cebc2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cebc7: lea    rdi,[rsp+0x40]
    0x21cebcc: lea    rsi,[rsp+0x10]
    0x21cebd1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cebd6: mov    r14,QWORD PTR [rsp+0x60]
    0x21cebdb: test   r14d,r14d
    0x21cebde: jle    21cf0e5
    0x21cebe4: lea    rdi,[rsp+0x10]
    0x21cebe9: mov    esi,r14d
    0x21cebec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cebf1: lea    rdi,[rsp+0x78]
    0x21cebf6: lea    rsi,[rsp+0x10]
    0x21cebfb: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x21cec00: test   al,al
    0x21cec02: je     21cec5d
    0x21cec04: lea    rdi,[rsp+0x30]
    0x21cec09: mov    esi,r14d
    0x21cec0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cec11: lea    rdi,[rsp+0xd0]
    0x21cec19: lea    rsi,[rsp+0x78]
    0x21cec1e: lea    rdx,[rsp+0x30]
    0x21cec23: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cec28: mov    rax,QWORD PTR [rip+0x194cc21]        # 3b1b850 <GameCore::PSEUDOYIELD_CITY_DEFENSES-0xe4e60>
    0x21cec2f: mov    edx,DWORD PTR [rax]
    0x21cec31: lea    rdi,[rsp+0x10]
    0x21cec36: lea    rsi,[rsp+0xd0]
    0x21cec3e: mov    r8d,0xffffffff
    0x21cec44: mov    rcx,QWORD PTR [rsp+0x48]
    0x21cec49: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cec4e: lea    rdi,[rsp+0x8]
    0x21cec53: lea    rsi,[rsp+0x10]
    0x21cec58: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cec5d: test   r14d,r14d
    0x21cec60: jle    21cf02d
    0x21cec66: test   r15,r15
    0x21cec69: je     21cf02d
    0x21cec6f: cmp    BYTE PTR [rsp+0xe4],0x0
    0x21cec77: je     21cf02d
    0x21cec7d: mov    rdi,r15
    0x21cec80: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cec85: mov    ebx,DWORD PTR [rax]
    0x21cec87: mov    rdi,r15
    0x21cec8a: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21cec8f: mov    edx,DWORD PTR [rax+0x4]
    0x21cec92: lea    rdi,[rsp+0x30]
    0x21cec97: mov    esi,ebx
    0x21cec99: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x21cec9e: mov    rdi,r13
    0x21ceca1: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21ceca6: mov    ebx,DWORD PTR [rax]
    0x21ceca8: mov    rdi,r13
    0x21cecab: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cecb0: mov    edx,DWORD PTR [rax+0x4]
    0x21cecb3: lea    rdi,[rsp+0x20]
    0x21cecb8: mov    esi,ebx
    0x21cecba: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x21cecbf: mov    esi,DWORD PTR [rsp+0x30]
    0x21cecc3: mov    edx,DWORD PTR [rsp+0x34]
    0x21cecc7: sub    esi,DWORD PTR [rsp+0x20]
    0x21ceccb: sub    edx,DWORD PTR [rsp+0x24]
    0x21ceccf: mov    ecx,DWORD PTR [rsp+0x38]
    0x21cecd3: sub    ecx,DWORD PTR [rsp+0x28]
    0x21cecd7: lea    rdi,[rsp+0x10]
    0x21cecdc: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x21cece1: mov    eax,DWORD PTR [rsp+0x10]
    0x21cece5: mov    ecx,DWORD PTR [rsp+0x14]
    0x21cece9: mov    edx,eax
    0x21ceceb: neg    edx
    0x21ceced: cmovl  edx,eax
    0x21cecf0: mov    eax,ecx
    0x21cecf2: neg    eax
    0x21cecf4: cmovl  eax,ecx
    0x21cecf7: mov    ecx,DWORD PTR [rsp+0x18]
    0x21cecfb: mov    r12d,ecx
    0x21cecfe: neg    r12d
    0x21ced01: cmovl  r12d,ecx
    0x21ced05: lea    ecx,[rax+rdx*1]
    0x21ced08: add    edx,r12d
    0x21ced0b: add    r12d,eax
    0x21ced0e: cmp    edx,r12d
    0x21ced11: cmovle r12d,edx
    0x21ced15: cmp    ecx,r12d
    0x21ced18: cmovle r12d,ecx
    0x21ced1c: mov    rdi,QWORD PTR [rsp+0x90]
    0x21ced24: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21ced29: mov    rbx,rax
    0x21ced2c: mov    rdi,rbx
    0x21ced2f: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21ced34: mov    rbp,rax
    0x21ced37: mov    rdi,rbx
    0x21ced3a: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21ced3f: mov    r14,rax
    0x21ced42: cmp    rbp,r14
    0x21ced45: je     21cf020
    0x21ced4b: lea    rbx,[rsp+0x118]
    0x21ced53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ced60: mov    r15,rbx
    0x21ced63: mov    rdi,rbp
    0x21ced66: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21ced6b: mov    ebx,eax
    0x21ced6d: mov    rdi,QWORD PTR [rsp+0x80]
    0x21ced75: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21ced7a: cmp    ebx,eax
    0x21ced7c: mov    rbx,r15
    0x21ced7f: jne    21cf010
    0x21ced85: lea    rbx,[rsp+0x10]
    0x21ced8a: mov    rdi,rbx
    0x21ced8d: mov    rsi,rbp
    0x21ced90: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21ced95: mov    rdi,rbx
    0x21ced98: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x21ced9d: mov    ebx,eax
    0x21ced9f: mov    rdi,QWORD PTR [rsp+0x80]
    0x21ceda7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x21cedac: cmp    ebx,eax
    0x21cedae: jne    21cedb8
    0x21cedb0: mov    rbx,r15
    0x21cedb3: jmp    21cf010
    0x21cedb8: mov    rdi,rbp
    0x21cedbb: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cedc0: mov    rbx,rax
    0x21cedc3: mov    rdi,r13
    0x21cedc6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cedcb: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21cedd3: mov    rsi,rbx
    0x21cedd6: mov    rdx,rax
    0x21cedd9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21cedde: mov    rbx,r15
    0x21cede1: cmp    eax,r12d
    0x21cede4: jg     21cf010
    0x21cedea: mov    rdi,rbp
    0x21ceded: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cedf2: mov    ebx,DWORD PTR [rax]
    0x21cedf4: mov    rdi,rbp
    0x21cedf7: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cedfc: mov    edx,DWORD PTR [rax+0x4]
    0x21cedff: lea    rdi,[rsp+0x68]
    0x21cee04: mov    esi,ebx
    0x21cee06: mov    rbx,r15
    0x21cee09: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x21cee0e: mov    esi,DWORD PTR [rsp+0x20]
    0x21cee12: mov    edx,DWORD PTR [rsp+0x24]
    0x21cee16: sub    esi,DWORD PTR [rsp+0x30]
    0x21cee1a: sub    edx,DWORD PTR [rsp+0x34]
    0x21cee1e: mov    ecx,DWORD PTR [rsp+0x28]
    0x21cee22: sub    ecx,DWORD PTR [rsp+0x38]
    0x21cee26: lea    r15,[rsp+0x10]
    0x21cee2b: mov    rdi,r15
    0x21cee2e: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x21cee33: mov    esi,DWORD PTR [rsp+0x20]
    0x21cee37: mov    edx,DWORD PTR [rsp+0x24]
    0x21cee3b: sub    esi,DWORD PTR [rsp+0x68]
    0x21cee3f: sub    edx,DWORD PTR [rsp+0x6c]
    0x21cee43: mov    ecx,DWORD PTR [rsp+0x28]
    0x21cee47: sub    ecx,DWORD PTR [rsp+0x70]
    0x21cee4b: lea    rdi,[rsp+0x50]
    0x21cee50: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x21cee55: mov    eax,DWORD PTR [rsp+0x50]
    0x21cee59: mov    ecx,DWORD PTR [rsp+0x54]
    0x21cee5d: imul   eax,DWORD PTR [rsp+0x10]
    0x21cee62: imul   ecx,DWORD PTR [rsp+0x14]
    0x21cee67: add    ecx,eax
    0x21cee69: mov    eax,DWORD PTR [rsp+0x58]
    0x21cee6d: imul   eax,DWORD PTR [rsp+0x18]
    0x21cee72: add    eax,ecx
    0x21cee74: jle    21cf010
    0x21cee7a: xor    esi,esi
    0x21cee7c: mov    rdi,rbp
    0x21cee7f: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x21cee84: lea    rdi,[rsp+0xc0]
    0x21cee8c: mov    esi,eax
    0x21cee8e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cee93: lea    rdi,[rsp+0x50]
    0x21cee98: mov    rsi,QWORD PTR [rsp+0x60]
    0x21cee9d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceea2: lea    rdi,[rsp+0xc8]
    0x21ceeaa: lea    rsi,[rsp+0xc0]
    0x21ceeb2: lea    rdx,[rsp+0x50]
    0x21ceeb7: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21ceebc: mov    rax,QWORD PTR [rip+0x194c98d]        # 3b1b850 <GameCore::PSEUDOYIELD_CITY_DEFENSES-0xe4e60>
    0x21ceec3: mov    edx,DWORD PTR [rax]
    0x21ceec5: mov    r8d,0xffffffff
    0x21ceecb: lea    rdi,[rsp+0xb8]
    0x21ceed3: lea    rsi,[rsp+0xc8]
    0x21ceedb: mov    rcx,QWORD PTR [rsp+0x48]
    0x21ceee0: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21ceee5: mov    esi,0x2
    0x21ceeea: mov    rdi,rbx
    0x21ceeed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21ceef2: mov    rdi,r15
    0x21ceef5: lea    rsi,[rsp+0xb8]
    0x21ceefd: mov    rdx,rbx
    0x21cef00: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21cef05: lea    rdi,[rsp+0x8]
    0x21cef0a: mov    rsi,r15
    0x21cef0d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cef12: mov    esi,DWORD PTR [rsp+0x68]
    0x21cef16: mov    edx,DWORD PTR [rsp+0x6c]
    0x21cef1a: sub    esi,DWORD PTR [rsp+0x20]
    0x21cef1e: sub    edx,DWORD PTR [rsp+0x24]
    0x21cef22: mov    ecx,DWORD PTR [rsp+0x70]
    0x21cef26: sub    ecx,DWORD PTR [rsp+0x28]
    0x21cef2a: mov    rdi,r15
    0x21cef2d: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x21cef32: mov    eax,DWORD PTR [rsp+0x10]
    0x21cef36: mov    ecx,DWORD PTR [rsp+0x14]
    0x21cef3a: mov    edx,eax
    0x21cef3c: neg    edx
    0x21cef3e: cmovl  edx,eax
    0x21cef41: mov    eax,ecx
    0x21cef43: neg    eax
    0x21cef45: cmovl  eax,ecx
    0x21cef48: mov    ecx,DWORD PTR [rsp+0x18]
    0x21cef4c: mov    esi,ecx
    0x21cef4e: neg    esi
    0x21cef50: cmovl  esi,ecx
    0x21cef53: lea    ecx,[rax+rdx*1]
    0x21cef56: add    edx,esi
    0x21cef58: add    esi,eax
    0x21cef5a: cmp    edx,esi
    0x21cef5c: cmovle esi,edx
    0x21cef5f: cmp    ecx,esi
    0x21cef61: cmovle esi,ecx
    0x21cef64: cmp    esi,0x5
    0x21cef67: jg     21cf010
    0x21cef6d: xor    esi,esi
    0x21cef6f: mov    rdi,rbp
    0x21cef72: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x21cef77: lea    rdi,[rsp+0xa8]
    0x21cef7f: mov    esi,eax
    0x21cef81: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cef86: lea    rdi,[rsp+0x50]
    0x21cef8b: mov    rsi,QWORD PTR [rsp+0x60]
    0x21cef90: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cef95: lea    rdi,[rsp+0xb0]
    0x21cef9d: lea    rsi,[rsp+0xa8]
    0x21cefa5: lea    rdx,[rsp+0x50]
    0x21cefaa: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cefaf: mov    rax,QWORD PTR [rip+0x194c89a]        # 3b1b850 <GameCore::PSEUDOYIELD_CITY_DEFENSES-0xe4e60>
    0x21cefb6: mov    edx,DWORD PTR [rax]
    0x21cefb8: mov    r8d,0xffffffff
    0x21cefbe: lea    rdi,[rsp+0xa0]
    0x21cefc6: lea    rsi,[rsp+0xb0]
    0x21cefce: mov    rcx,QWORD PTR [rsp+0x48]
    0x21cefd3: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cefd8: mov    esi,0x2
    0x21cefdd: mov    rdi,rbx
    0x21cefe0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cefe5: mov    rdi,r15
    0x21cefe8: lea    rsi,[rsp+0xa0]
    0x21ceff0: mov    rdx,rbx
    0x21ceff3: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21ceff8: lea    rdi,[rsp+0x8]
    0x21ceffd: mov    rsi,r15
    0x21cf000: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cf005: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cf010: add    rbp,0xe0
    0x21cf017: cmp    r14,rbp
    0x21cf01a: jne    21ced60
    0x21cf020: mov    r12,QWORD PTR [rsp+0xe8]
    0x21cf028: mov    r14,QWORD PTR [rsp+0x60]
    0x21cf02d: test   r14d,r14d
    0x21cf030: jle    21cf0e5
    0x21cf036: mov    rax,QWORD PTR [rsp+0x88]
    0x21cf03e: lea    eax,[rax+0x1e]
    0x21cf041: cmp    r14d,eax
    0x21cf044: jge    21cf0e5
    0x21cf04a: mov    rax,QWORD PTR [rsp+0x110]
    0x21cf052: lea    eax,[rax+rax*2]
    0x21cf055: cmp    DWORD PTR [rsp+0x44],eax
    0x21cf059: jg     21cf06b
    0x21cf05b: mov    rax,QWORD PTR [rsp+0x88]
    0x21cf063: add    eax,0xfffffff1
    0x21cf066: cmp    r14d,eax
    0x21cf069: jge    21cf08c
    0x21cf06b: lea    rdi,[rsp+0x10]
    0x21cf070: movss  xmm0,DWORD PTR [rip+0xc2bbec]        # 2dfac64 <_fini+0xc90>
    0x21cf078: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cf07d: lea    rdi,[rsp+0x8]
    0x21cf082: lea    rsi,[rsp+0x10]
    0x21cf087: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21cf08c: lea    rdi,[rsp+0x30]
    0x21cf091: mov    esi,r14d
    0x21cf094: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf099: lea    rdi,[rsp+0x98]
    0x21cf0a1: lea    rsi,[rsp+0x40]
    0x21cf0a6: lea    rdx,[rsp+0x30]
    0x21cf0ab: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cf0b0: mov    rax,QWORD PTR [rip+0x193f669]        # 3b0e720 <GameCore::PSEUDOYIELD_CITY_DEFENDING_UNITS-0xf1f94>
    0x21cf0b7: mov    edx,DWORD PTR [rax]
    0x21cf0b9: lea    rdi,[rsp+0x10]
    0x21cf0be: lea    rsi,[rsp+0x98]
    0x21cf0c6: mov    r8d,0xffffffff
    0x21cf0cc: mov    rcx,QWORD PTR [rsp+0x48]
    0x21cf0d1: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf0d6: lea    rdi,[rsp+0x8]
    0x21cf0db: lea    rsi,[rsp+0x10]
    0x21cf0e0: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cf0e5: lea    rdi,[rsp+0x8]
    0x21cf0ea: lea    rsi,[rsp+0xe0]
    0x21cf0f2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf0f7: lea    rdi,[rsp+0xf8]
    0x21cf0ff: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cf104: lea    rbx,[rsp+0xf8]
    0x21cf10c: xor    esi,esi
    0x21cf10e: mov    rdi,rbx
    0x21cf111: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf116: lea    rbp,[rsp+0x8]
    0x21cf11b: mov    rdi,rbp
    0x21cf11e: mov    rsi,rbx
    0x21cf121: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cf126: test   al,al
    0x21cf128: cmovne rbp,rbx
    0x21cf12c: mov    rdi,r12
    0x21cf12f: mov    rsi,rbp
    0x21cf132: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf137: mov    rax,r12
    0x21cf13a: add    rsp,0x128
    0x21cf141: pop    rbx
    0x21cf142: pop    r12
    0x21cf144: pop    r13
    0x21cf146: pop    r14
    0x21cf148: pop    r15
    0x21cf14a: pop    rbp
    0x21cf14b: ret
    0x21cf14c: jmp    21cf174
    0x21cf14e: jmp    21cf174
    0x21cf150: jmp    21cf174
    0x21cf152: jmp    21cf174
    0x21cf154: jmp    21cf174
    0x21cf156: jmp    21cf174
    0x21cf158: jmp    21cf174
    0x21cf15a: jmp    21cf174
    0x21cf15c: jmp    21cf174
    0x21cf15e: jmp    21cf174
    0x21cf160: jmp    21cf174
    0x21cf162: jmp    21cf174
    0x21cf164: jmp    21cf174
    0x21cf166: jmp    21cf174
    0x21cf168: jmp    21cf174
    0x21cf16a: jmp    21cf174
    0x21cf16c: jmp    21cf174
    0x21cf16e: jmp    21cf174
    0x21cf170: jmp    21cf174
    0x21cf172: jmp    21cf174
    0x21cf174: mov    rbx,rax
    0x21cf177: lea    rdi,[rsp+0xf8]
    0x21cf17f: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cf184: mov    rdi,rbx
    0x21cf187: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ce800);
}

// XP2 pending 0x21cf190
GameCore::FixedPoint ValueManager::Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts) {
    /* XP2 assembly
    0x21cf190: push   rbp
    0x21cf191: push   r15
    0x21cf193: push   r14
    0x21cf195: push   r13
    0x21cf197: push   r12
    0x21cf199: push   rbx
    0x21cf19a: sub    rsp,0x28
    0x21cf19e: mov    r14d,r9d
    0x21cf1a1: mov    r15,r8
    0x21cf1a4: mov    r13,rdx
    0x21cf1a7: mov    r12d,esi
    0x21cf1aa: mov    rbx,rdi
    0x21cf1ad: lea    rbp,[rsp+0x20]
    0x21cf1b2: mov    rdi,rbp
    0x21cf1b5: mov    rsi,r13
    0x21cf1b8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf1bd: mov    rdi,rbx
    0x21cf1c0: mov    rsi,rbp
    0x21cf1c3: mov    rcx,r15
    0x21cf1c6: mov    r8d,r14d
    0x21cf1c9: call   1e7f670 <GameCore::AI::ValueManager::WarValue(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x21cf1ce: mov    rsi,QWORD PTR [rip+0x193d1b3]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cf1d5: mov    rdi,rbx
    0x21cf1d8: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x21cf1dd: test   al,al
    0x21cf1df: je     21cf245
    0x21cf1e1: mov    al,BYTE PTR [rsp+0x60]
    0x21cf1e5: test   al,al
    0x21cf1e7: jne    21cf245
    0x21cf1e9: lea    rdi,[rsp+0x18]
    0x21cf1ee: mov    rsi,r13
    0x21cf1f1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf1f6: lea    rbp,[rsp+0x8]
    0x21cf1fb: mov    rdi,rbp
    0x21cf1fe: mov    rcx,r15
    0x21cf201: mov    r8d,r14d
    0x21cf204: call   1fa0ef0 <GameCore::AI::ValueManager::WarCost(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x21cf209: mov    rdi,rbx
    0x21cf20c: mov    rsi,rbp
    0x21cf20f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf214: cmp    r12d,0xffffffff
    0x21cf218: je     21cf245
    0x21cf21a: lea    rdi,[rsp+0x10]
    0x21cf21f: mov    rsi,r13
    0x21cf222: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf227: lea    rbp,[rsp+0x8]
    0x21cf22c: mov    rdi,rbp
    0x21cf22f: mov    r8,r15
    0x21cf232: mov    r9d,r14d
    0x21cf235: call   1f221d0 <GameCore::AI::ValueManager::WarmongerCost(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x21cf23a: mov    rdi,rbx
    0x21cf23d: mov    rsi,rbp
    0x21cf240: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf245: mov    rax,rbx
    0x21cf248: add    rsp,0x28
    0x21cf24c: pop    rbx
    0x21cf24d: pop    r12
    0x21cf24f: pop    r13
    0x21cf251: pop    r14
    0x21cf253: pop    r15
    0x21cf255: pop    rbp
    0x21cf256: ret
    */
    ::xp2::unimplemented(0x21cf190);
}

// Linux XP2 RVA 0x21cf260
FixedPointT<8> ValueManager::CityValue(const GameCore::AI::CityKnowledge& city, const GameCore::Player::Instance* player, std::span<const Simulation::BuildingDefinition> buildings, const Simulation::Identity::Context& identities) const {
    /* XP2 assembly
    0x21cf260: push   rbp
    0x21cf261: push   r15
    0x21cf263: push   r14
    0x21cf265: push   r13
    0x21cf267: push   r12
    0x21cf269: push   rbx
    0x21cf26a: sub    rsp,0x68
    0x21cf26e: mov    r12,rdx
    0x21cf271: mov    r15,rsi
    0x21cf274: mov    r14,rdi
    0x21cf277: mov    rdi,r15
    0x21cf27a: call   1f887e0 <GameCore::AI::CityKnowledge::GetPopulation() const@plt>
    0x21cf27f: cdqe
    0x21cf281: imul   rsi,rax,0x66666667
    0x21cf288: mov    rax,rsi
    0x21cf28b: shr    rax,0x3f
    0x21cf28f: sar    rsi,0x21
    0x21cf293: add    esi,eax
    0x21cf295: lea    rbx,[rsp+0x58]
    0x21cf29a: mov    rdi,rbx
    0x21cf29d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf2a2: mov    rax,QWORD PTR [rip+0x194a807]        # 3b19ab0 <GameCore::PSEUDOYIELD_CITY_POPULATION-0xe6c0c>
    0x21cf2a9: mov    edx,DWORD PTR [rax]
    0x21cf2ab: mov    r8d,0xffffffff
    0x21cf2b1: mov    rdi,r14
    0x21cf2b4: mov    rsi,rbx
    0x21cf2b7: mov    rcx,r12
    0x21cf2ba: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf2bf: lea    rbx,[rsp+0x50]
    0x21cf2c4: mov    esi,0x1
    0x21cf2c9: mov    rdi,rbx
    0x21cf2cc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf2d1: mov    rax,QWORD PTR [rip+0x193bde8]        # 3b0b0c0 <GameCore::PSEUDOYIELD_CITY_BASE-0xf55ec>
    0x21cf2d8: mov    edx,DWORD PTR [rax]
    0x21cf2da: lea    rbp,[rsp+0x8]
    0x21cf2df: mov    r8d,0xffffffff
    0x21cf2e5: mov    rdi,rbp
    0x21cf2e8: mov    rsi,rbx
    0x21cf2eb: mov    rcx,r12
    0x21cf2ee: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf2f3: mov    rdi,r14
    0x21cf2f6: mov    rsi,rbp
    0x21cf2f9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf2fe: mov    rdi,r15
    0x21cf301: call   1e55450 <GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const@plt>
    0x21cf306: test   al,al
    0x21cf308: je     21cf31e
    0x21cf30a: lea    rbx,[rsp+0x48]
    0x21cf30f: mov    esi,0x1
    0x21cf314: mov    rdi,rbx
    0x21cf317: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf31c: jmp    21cf33f
    0x21cf31e: mov    rdi,r15
    0x21cf321: call   1fa4640 <GameCore::AI::CityKnowledge::IsCapitalCity() const@plt>
    0x21cf326: test   al,al
    0x21cf328: je     21cf36c
    0x21cf32a: lea    rbx,[rsp+0x40]
    0x21cf32f: movss  xmm0,DWORD PTR [rip+0xc2d01d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21cf337: mov    rdi,rbx
    0x21cf33a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21cf33f: mov    rax,QWORD PTR [rip+0x193c852]        # 3b0bb98 <GameCore::PSEUDOYIELD_CITY_ORIGINAL_CAPITAL-0xf4b20>
    0x21cf346: mov    edx,DWORD PTR [rax]
    0x21cf348: lea    rbp,[rsp+0x8]
    0x21cf34d: mov    r8d,0xffffffff
    0x21cf353: mov    rdi,rbp
    0x21cf356: mov    rsi,rbx
    0x21cf359: mov    rcx,r12
    0x21cf35c: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf361: mov    rdi,r14
    0x21cf364: mov    rsi,rbp
    0x21cf367: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf36c: mov    rdi,r15
    0x21cf36f: call   1e0feb0 <GameCore::AI::CityKnowledge::GetNumWonders() const@plt>
    0x21cf374: shl    eax,0x3
    0x21cf377: lea    esi,[rax+rax*4]
    0x21cf37a: lea    rbx,[rsp+0x38]
    0x21cf37f: mov    rdi,rbx
    0x21cf382: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf387: mov    rax,QWORD PTR [rip+0x1947bfa]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x21cf38e: mov    edx,DWORD PTR [rax]
    0x21cf390: lea    rbp,[rsp+0x8]
    0x21cf395: mov    r8d,0xffffffff
    0x21cf39b: mov    rdi,rbp
    0x21cf39e: mov    rsi,rbx
    0x21cf3a1: mov    rcx,r12
    0x21cf3a4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf3a9: mov    rdi,r14
    0x21cf3ac: mov    rsi,rbp
    0x21cf3af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf3b4: mov    rbp,QWORD PTR [rip+0x193d49d]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21cf3bb: mov    esi,DWORD PTR [rbp+0x0]
    0x21cf3be: mov    rdi,r15
    0x21cf3c1: call   1e6f4a0 <GameCore::AI::CityKnowledge::GetExpectedYield(GameCore::YieldTypes) const@plt>
    0x21cf3c6: lea    esi,[rax*8+0x0]
    0x21cf3cd: sub    esi,eax
    0x21cf3cf: lea    rbx,[rsp+0x30]
    0x21cf3d4: mov    rdi,rbx
    0x21cf3d7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf3dc: mov    edx,DWORD PTR [rbp+0x0]
    0x21cf3df: lea    rbp,[rsp+0x8]
    0x21cf3e4: mov    rdi,rbp
    0x21cf3e7: mov    rsi,rbx
    0x21cf3ea: mov    rcx,r12
    0x21cf3ed: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cf3f2: mov    rdi,r14
    0x21cf3f5: mov    rsi,rbp
    0x21cf3f8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf3fd: mov    rbp,QWORD PTR [rip+0x1944644]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x21cf404: mov    esi,DWORD PTR [rbp+0x0]
    0x21cf407: mov    rdi,r15
    0x21cf40a: call   1e6f4a0 <GameCore::AI::CityKnowledge::GetExpectedYield(GameCore::YieldTypes) const@plt>
    0x21cf40f: lea    esi,[rax*8+0x0]
    0x21cf416: sub    esi,eax
    0x21cf418: lea    rbx,[rsp+0x28]
    0x21cf41d: mov    rdi,rbx
    0x21cf420: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf425: mov    edx,DWORD PTR [rbp+0x0]
    0x21cf428: lea    rbp,[rsp+0x8]
    0x21cf42d: mov    rdi,rbp
    0x21cf430: mov    rsi,rbx
    0x21cf433: mov    rcx,r12
    0x21cf436: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cf43b: mov    rdi,r14
    0x21cf43e: mov    rsi,rbp
    0x21cf441: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf446: mov    rbp,QWORD PTR [rip+0x194daa3]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x21cf44d: mov    esi,DWORD PTR [rbp+0x0]
    0x21cf450: mov    rdi,r15
    0x21cf453: call   1e6f4a0 <GameCore::AI::CityKnowledge::GetExpectedYield(GameCore::YieldTypes) const@plt>
    0x21cf458: lea    esi,[rax*8+0x0]
    0x21cf45f: sub    esi,eax
    0x21cf461: lea    rbx,[rsp+0x20]
    0x21cf466: mov    rdi,rbx
    0x21cf469: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf46e: mov    edx,DWORD PTR [rbp+0x0]
    0x21cf471: lea    rbp,[rsp+0x8]
    0x21cf476: mov    rdi,rbp
    0x21cf479: mov    rsi,rbx
    0x21cf47c: mov    rcx,r12
    0x21cf47f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21cf484: mov    rdi,r14
    0x21cf487: mov    rsi,rbp
    0x21cf48a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf48f: test   r12,r12
    0x21cf492: je     21cf68a
    0x21cf498: mov    rdi,r12
    0x21cf49b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cf4a0: mov    ebx,eax
    0x21cf4a2: mov    rdi,r15
    0x21cf4a5: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21cf4aa: lea    r13,[rsp+0x60]
    0x21cf4af: mov    rdi,r13
    0x21cf4b2: mov    rsi,rax
    0x21cf4b5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21cf4ba: lea    rbp,[rsp+0x8]
    0x21cf4bf: mov    ecx,0x1
    0x21cf4c4: mov    rdi,rbp
    0x21cf4c7: mov    esi,ebx
    0x21cf4c9: mov    rdx,r13
    0x21cf4cc: call   1f516a0 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(GameCore::PlayerTypes, GameCore::PlotCoord, bool)@plt>
    0x21cf4d1: mov    rdi,rbp
    0x21cf4d4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21cf4d9: mov    ebx,eax
    0x21cf4db: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21cf4e0: mov    rdi,rax
    0x21cf4e3: call   1f54100 <GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY() const@plt>
    0x21cf4e8: neg    eax
    0x21cf4ea: cmp    ebx,eax
    0x21cf4ec: jle    21cf552
    0x21cf4ee: cmp    ebx,0x6
    0x21cf4f1: mov    eax,0x5
    0x21cf4f6: cmovl  eax,ebx
    0x21cf4f9: add    eax,eax
    0x21cf4fb: lea    esi,[rax+rax*4]
    0x21cf4fe: lea    rbp,[rsp+0x8]
    0x21cf503: mov    rdi,rbp
    0x21cf506: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf50b: mov    rdi,r14
    0x21cf50e: mov    rsi,rbp
    0x21cf511: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf516: cmp    ebx,0xfffffffa
    0x21cf519: mov    r13,r14
    0x21cf51c: jg     21cf55f
    0x21cf51e: lea    ebp,[rbx-0x5]
    0x21cf521: add    ebx,ebx
    0x21cf523: lea    ebx,[rbx+rbx*4]
    0x21cf526: lea    r14,[rsp+0x8]
    0x21cf52b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21cf530: mov    rdi,r14
    0x21cf533: mov    esi,ebx
    0x21cf535: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf53a: mov    rdi,r13
    0x21cf53d: mov    rsi,r14
    0x21cf540: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf545: add    ebp,0x5
    0x21cf548: add    ebx,0x32
    0x21cf54b: cmp    ebp,0xfffffff6
    0x21cf54e: jl     21cf530
    0x21cf550: jmp    21cf55f
    0x21cf552: xor    esi,esi
    0x21cf554: mov    rdi,r14
    0x21cf557: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21cf55c: mov    r13,r14
    0x21cf55f: mov    rdi,r15
    0x21cf562: call   1f21890 <GameCore::AI::CityKnowledge::GetCityGreatWorks() const@plt>
    0x21cf567: mov    rbp,rax
    0x21cf56a: mov    rdi,rbp
    0x21cf56d: call   1f6f610 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21cf572: mov    rbx,rax
    0x21cf575: mov    rdi,rbp
    0x21cf578: call   1e53fd0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21cf57d: cmp    rbx,rax
    0x21cf580: mov    rbp,r15
    0x21cf583: je     21cf5fb
    0x21cf585: mov    QWORD PTR [rsp+0x10],rax
    0x21cf58a: nop    WORD PTR [rax+rax*1+0x0]
    0x21cf590: mov    rdi,r12
    0x21cf593: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21cf598: mov    r15,rax
    0x21cf59b: mov    eax,DWORD PTR [rbx]
    0x21cf59d: mov    DWORD PTR [rsp+0xc],eax
    0x21cf5a1: mov    rdi,rbp
    0x21cf5a4: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21cf5a9: mov    r14,rbp
    0x21cf5ac: mov    rbp,r13
    0x21cf5af: mov    r13,r12
    0x21cf5b2: mov    r12d,eax
    0x21cf5b5: mov    rdi,r13
    0x21cf5b8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cf5bd: xor    ecx,ecx
    0x21cf5bf: cmp    r12d,eax
    0x21cf5c2: mov    r12,r13
    0x21cf5c5: mov    r13,rbp
    0x21cf5c8: mov    rbp,r14
    0x21cf5cb: sete   cl
    0x21cf5ce: lea    r14,[rsp+0x8]
    0x21cf5d3: mov    rdi,r14
    0x21cf5d6: mov    rsi,r15
    0x21cf5d9: mov    edx,DWORD PTR [rsp+0xc]
    0x21cf5dd: call   1e153e0 <GameCore::AI::CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex, bool) const@plt>
    0x21cf5e2: mov    rdi,r13
    0x21cf5e5: mov    rsi,r14
    0x21cf5e8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf5ed: mov    rax,QWORD PTR [rsp+0x10]
    0x21cf5f2: add    rbx,0x4
    0x21cf5f6: cmp    rax,rbx
    0x21cf5f9: jne    21cf590
    0x21cf5fb: mov    rdi,rbp
    0x21cf5fe: call   1e51360 <GameCore::AI::CityKnowledge::GetOwnedResources() const@plt>
    0x21cf603: mov    rbx,rax
    0x21cf606: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21cf60b: mov    rdi,rax
    0x21cf60e: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21cf613: test   eax,eax
    0x21cf615: mov    r14,r13
    0x21cf618: je     21cf68a
    0x21cf61a: xor    ebp,ebp
    0x21cf61c: lea    r15,[rsp+0x18]
    0x21cf621: lea    r13,[rsp+0x8]
    0x21cf626: cs nop WORD PTR [rax+rax*1+0x0]
    0x21cf630: mov    rdi,rbx
    0x21cf633: mov    esi,ebp
    0x21cf635: call   1f5aac0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::operator[](int) const@plt>
    0x21cf63a: cmp    DWORD PTR [rax],0x0
    0x21cf63d: jle    21cf676
    0x21cf63f: mov    esi,0x2
    0x21cf644: mov    rdi,r15
    0x21cf647: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf64c: mov    DWORD PTR [rsp],0x64
    0x21cf653: mov    ecx,0x1
    0x21cf658: xor    r9d,r9d
    0x21cf65b: mov    rdi,r13
    0x21cf65e: mov    rsi,r12
    0x21cf661: mov    edx,ebp
    0x21cf663: mov    r8,r15
    0x21cf666: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21cf66b: mov    rdi,r14
    0x21cf66e: mov    rsi,r13
    0x21cf671: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf676: add    ebp,0x1
    0x21cf679: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21cf67e: mov    rdi,rax
    0x21cf681: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21cf686: cmp    ebp,eax
    0x21cf688: jb     21cf630
    0x21cf68a: mov    rax,r14
    0x21cf68d: add    rsp,0x68
    0x21cf691: pop    rbx
    0x21cf692: pop    r12
    0x21cf694: pop    r13
    0x21cf696: pop    r14
    0x21cf698: pop    r15
    0x21cf69a: pop    rbp
    0x21cf69b: ret
    */
    using Simulation::PlotYield::Index;
    using Simulation::PlotYield::add;
    using Simulation::PlotYield::q8;
    const auto pseudo = [&](const char* name, Index raw) {
        return NormalizePseudoYields({raw}, PseudoYieldIndex(name), player, -1).raw;
    };
    Index total = pseudo("PSEUDOYIELD_CITY_POPULATION", q8(city.GetPopulation() / 5));
    total = add(total, pseudo("PSEUDOYIELD_CITY_BASE", q8(1)));
    const bool original = city.IsOriginalCapitalCity();
    if (original || city.IsCapitalCity())
        total = add(total, pseudo("PSEUDOYIELD_CITY_ORIGINAL_CAPITAL", original ? 256 : 128));
    total = add(total, pseudo("PSEUDOYIELD_WONDER", q8(Index(40u * city.GetNumWonders(buildings)))));
    for (Index type : {types.production, types.science, types.culture}) {
        const auto yield = GameCore::YieldTypes(type);
        const auto amount = q8(Index(7u * city.GetExpectedYield(yield)));
        std::optional<Index> bonus;
        if (player && player->grand_strategic_ai) bonus = player->GetGrandStrategicAI().YieldBonus(yield).raw;
        total = add(total, NormalizeYields(amount, type, bonus));
    }
    if (!player) return {total};

    const auto loyalty = FixedPointT<8>::AsInt(GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
        identities, player->GetID(), city.GetLocation(), true));
    if (loyalty <= -identities.rules.max_loyalty) {
        total = 0;
    } else {
        total = add(total, q8(Index(unsigned(std::min(loyalty, 5)) * 10)));
        for (int penalty = loyalty; penalty < -5; penalty += 5)
            total = add(total, q8(Index(unsigned(penalty) * 10)));
    }
    for (auto work : city.GetCityGreatWorks()) {
        const auto& culture = player->GetCultureAI();
        total = add(total, culture.GetGreatWorkValue(work, int(city.GetOwner()) == player->GetID()).raw);
    }
    const auto& counts = city.GetOwnedResources();
    for (unsigned i = 0; i < resources.size(); ++i)
        if (counts[i] > 0)
            total = add(total, GainResourceValue(*player, i, 1, {q8(2)}, 0, 100).raw);
    return {total};
}

// XP2 pending 0x21cf6a0
GameCore::FixedPoint ValueManager::Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21cf6a0: push   rbp
    0x21cf6a1: push   r15
    0x21cf6a3: push   r14
    0x21cf6a5: push   r13
    0x21cf6a7: push   r12
    0x21cf6a9: push   rbx
    0x21cf6aa: sub    rsp,0x188
    0x21cf6b1: mov    r12,r9
    0x21cf6b4: mov    ebp,r8d
    0x21cf6b7: mov    ebx,ecx
    0x21cf6b9: mov    r14,rdx
    0x21cf6bc: mov    r13d,esi
    0x21cf6bf: mov    r15,rdi
    0x21cf6c2: cmp    ebx,ebp
    0x21cf6c4: jge    21cfa53
    0x21cf6ca: mov    rdi,r12
    0x21cf6cd: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21cf6d2: mov    rdi,rax
    0x21cf6d5: mov    esi,r13d
    0x21cf6d8: call   1ec4610 <GameCore::Player::Culture::GetGovernmentUsageCount(GameCore::GovernmentTypes) const@plt>
    0x21cf6dd: test   al,al
    0x21cf6df: je     21cf6fa
    0x21cf6e1: mov    rdi,r12
    0x21cf6e4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21cf6e9: mov    rdi,rax
    0x21cf6ec: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x21cf6f1: cmp    eax,r13d
    0x21cf6f4: jne    21cfa53
    0x21cf6fa: mov    QWORD PTR [rsp+0x20],r12
    0x21cf6ff: mov    DWORD PTR [rsp+0x1c],ebx
    0x21cf703: mov    DWORD PTR [rsp+0x14],ebp
    0x21cf707: mov    QWORD PTR [rsp+0x30],r14
    0x21cf70c: mov    QWORD PTR [rsp+0x38],r15
    0x21cf711: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x21cf716: mov    rdi,rax
    0x21cf719: mov    esi,r13d
    0x21cf71c: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x21cf721: mov    rbx,rax
    0x21cf724: call   1ea54e0 <GameCore::Definitions::GetGovernment_XP2Definitions()@plt>
    0x21cf729: mov    rdi,rax
    0x21cf72c: mov    DWORD PTR [rsp+0x18],r13d
    0x21cf731: mov    esi,r13d
    0x21cf734: call   1fa0260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::Find(unsigned int) const@plt>
    0x21cf739: mov    QWORD PTR [rsp+0x28],rax
    0x21cf73e: lea    rdi,[rsp+0x8]
    0x21cf743: xor    esi,esi
    0x21cf745: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf74a: lea    rdi,[rsp+0x88]
    0x21cf752: xor    esi,esi
    0x21cf754: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf759: mov    rdi,rbx
    0x21cf75c: call   1eeaa10 <GameCore::Definition::Government::GetGovernmentSlotsReference() const@plt>
    0x21cf761: mov    rbp,rax
    0x21cf764: mov    rdi,rbp
    0x21cf767: call   1fa6d60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::begin() const@plt>
    0x21cf76c: mov    rbx,rax
    0x21cf76f: mov    rdi,rbp
    0x21cf772: call   1f36e10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::end() const@plt>
    0x21cf777: mov    QWORD PTR [rsp+0x40],rax
    0x21cf77c: cmp    rbx,rax
    0x21cf77f: je     21cf895
    0x21cf785: lea    r13,[rsp+0x90]
    0x21cf78d: lea    rbp,[rsp+0x10]
    0x21cf792: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cf7a0: mov    rdi,QWORD PTR [rbx]
    0x21cf7a3: call   1e973e0 <GameCore::Definition::Government_SlotCount::GetNumSlots() const@plt>
    0x21cf7a8: mov    r15d,eax
    0x21cf7ab: mov    rdi,QWORD PTR [rbx]
    0x21cf7ae: call   1f98590 <GameCore::Definition::Government_SlotCount::GetSlotReference() const@plt>
    0x21cf7b3: mov    rdi,rax
    0x21cf7b6: call   1e059e0 <GameCore::Definition::GovernmentSlot::IsAllowsAnyPolicy() const@plt>
    0x21cf7bb: mov    r14d,eax
    0x21cf7be: mov    QWORD PTR [rsp+0x48],rbx
    0x21cf7c3: mov    rdi,QWORD PTR [rbx]
    0x21cf7c6: call   1f98590 <GameCore::Definition::Government_SlotCount::GetSlotReference() const@plt>
    0x21cf7cb: mov    rdi,rax
    0x21cf7ce: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x21cf7d3: mov    r12d,eax
    0x21cf7d6: mov    rdi,QWORD PTR [rsp+0x20]
    0x21cf7db: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21cf7e0: lea    rbx,[rsp+0x80]
    0x21cf7e8: mov    rdi,rbx
    0x21cf7eb: mov    rsi,rax
    0x21cf7ee: mov    edx,r12d
    0x21cf7f1: call   1f96430 <GameCore::AI::CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes) const@plt>
    0x21cf7f6: mov    esi,0xa
    0x21cf7fb: mov    rdi,r13
    0x21cf7fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf803: lea    rdi,[rsp+0xa8]
    0x21cf80b: mov    rsi,rbx
    0x21cf80e: mov    rbx,rdi
    0x21cf811: mov    rdx,r13
    0x21cf814: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cf819: test   r15d,r15d
    0x21cf81c: jle    21cf881
    0x21cf81e: xor    r12d,r12d
    0x21cf821: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21cf830: test   r14b,r14b
    0x21cf833: je     21cf850
    0x21cf835: test   r12d,r12d
    0x21cf838: mov    esi,r12d
    0x21cf83b: mov    eax,0x1
    0x21cf840: cmove  esi,eax
    0x21cf843: cmp    esi,0x3
    0x21cf846: mov    eax,0x3
    0x21cf84b: cmovae esi,eax
    0x21cf84e: jmp    21cf855
    0x21cf850: lea    esi,[r12+0x1]
    0x21cf855: mov    rdi,rbp
    0x21cf858: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf85d: mov    rdi,r13
    0x21cf860: mov    rsi,rbx
    0x21cf863: mov    rdx,rbp
    0x21cf866: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21cf86b: lea    rdi,[rsp+0x8]
    0x21cf870: mov    rsi,r13
    0x21cf873: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf878: add    r12d,0x1
    0x21cf87c: cmp    r15d,r12d
    0x21cf87f: jne    21cf830
    0x21cf881: mov    rbx,QWORD PTR [rsp+0x48]
    0x21cf886: add    rbx,0x8
    0x21cf88a: cmp    rbx,QWORD PTR [rsp+0x40]
    0x21cf88f: jne    21cf7a0
    0x21cf895: mov    rdi,QWORD PTR [rsp+0x28]
    0x21cf89a: test   rdi,rdi
    0x21cf89d: mov    r15,QWORD PTR [rsp+0x30]
    0x21cf8a2: mov    r13d,DWORD PTR [rsp+0x1c]
    0x21cf8a7: mov    r12,QWORD PTR [rsp+0x20]
    0x21cf8ac: je     21cf91f
    0x21cf8ae: call   1e2e740 <GameCore::Definition::Government_XP2::GetFavor() const@plt>
    0x21cf8b3: lea    rbx,[rsp+0x70]
    0x21cf8b8: mov    rdi,rbx
    0x21cf8bb: mov    esi,eax
    0x21cf8bd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf8c2: mov    rax,QWORD PTR [rip+0x1943867]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x21cf8c9: mov    edx,DWORD PTR [rax]
    0x21cf8cb: lea    r14,[rsp+0x78]
    0x21cf8d0: mov    r8d,0xffffffff
    0x21cf8d6: mov    rdi,r14
    0x21cf8d9: mov    rsi,rbx
    0x21cf8dc: mov    rcx,r12
    0x21cf8df: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf8e4: lea    rbx,[rsp+0x68]
    0x21cf8e9: mov    rdi,rbx
    0x21cf8ec: mov    rsi,r15
    0x21cf8ef: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf8f4: lea    rbp,[rsp+0xa8]
    0x21cf8fc: mov    rdi,rbp
    0x21cf8ff: mov    rsi,r14
    0x21cf902: mov    rdx,rbx
    0x21cf905: mov    ecx,r13d
    0x21cf908: mov    r8d,DWORD PTR [rsp+0x14]
    0x21cf90d: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21cf912: lea    rdi,[rsp+0x8]
    0x21cf917: mov    rsi,rbp
    0x21cf91a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf91f: mov    edi,DWORD PTR [rsp+0x18]
    0x21cf923: call   1f74580 <GameCore::Game::Eras::GetThresholdShiftFromGovernment(GameCore::GovernmentTypes)@plt>
    0x21cf928: lea    rbx,[rsp+0x58]
    0x21cf92d: mov    rdi,rbx
    0x21cf930: mov    esi,eax
    0x21cf932: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cf937: mov    rax,QWORD PTR [rip+0x1950d7a]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21cf93e: mov    edx,DWORD PTR [rax]
    0x21cf940: lea    r14,[rsp+0x60]
    0x21cf945: mov    r8d,0xffffffff
    0x21cf94b: mov    rdi,r14
    0x21cf94e: mov    rsi,rbx
    0x21cf951: mov    rcx,r12
    0x21cf954: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21cf959: lea    rbx,[rsp+0x50]
    0x21cf95e: mov    rdi,rbx
    0x21cf961: mov    rsi,r15
    0x21cf964: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cf969: lea    rbp,[rsp+0xa8]
    0x21cf971: mov    rdi,rbp
    0x21cf974: mov    rsi,r14
    0x21cf977: mov    rdx,rbx
    0x21cf97a: mov    ecx,r13d
    0x21cf97d: mov    ebx,DWORD PTR [rsp+0x14]
    0x21cf981: mov    r8d,ebx
    0x21cf984: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21cf989: lea    rdi,[rsp+0x8]
    0x21cf98e: mov    rsi,rbp
    0x21cf991: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cf996: lea    rdi,[rsp+0xa8]
    0x21cf99e: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21cf9a3: mov    QWORD PTR [rsp+0x128],r12
    0x21cf9ab: mov    rdi,r15
    0x21cf9ae: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21cf9b3: movss  DWORD PTR [rsp+0x164],xmm0
    0x21cf9bc: mov    DWORD PTR [rsp+0x15c],r13d
    0x21cf9c4: mov    DWORD PTR [rsp+0x160],ebx
    0x21cf9cb: mov    rdi,r15
    0x21cf9ce: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21cf9d3: movss  DWORD PTR [rsp+0x164],xmm0
    0x21cf9dc: mov    rbp,QWORD PTR [rsp+0x1c0]
    0x21cf9e4: test   rbp,rbp
    0x21cf9e7: mov    rbx,QWORD PTR [rsp+0x38]
    0x21cf9ec: je     21cfa34
    0x21cf9ee: lea    rdi,[rsp+0x90]
    0x21cf9f6: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cf9fb: lea    rdi,[rsp+0x10]
    0x21cfa00: lea    rsi,[rsp+0xa8]
    0x21cfa08: lea    rcx,[rsp+0x90]
    0x21cfa10: mov    rdx,rbp
    0x21cfa13: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cfa18: lea    rdi,[rsp+0x8]
    0x21cfa1d: lea    rsi,[rsp+0x10]
    0x21cfa22: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cfa27: lea    rdi,[rsp+0x90]
    0x21cfa2f: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cfa34: lea    rsi,[rsp+0x8]
    0x21cfa39: mov    rdi,rbx
    0x21cfa3c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cfa41: lea    rdi,[rsp+0xa8]
    0x21cfa49: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21cfa4e: mov    rax,rbx
    0x21cfa51: jmp    21cfa65
    0x21cfa53: mov    rsi,QWORD PTR [rip+0x193c92e]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cfa5a: mov    rdi,r15
    0x21cfa5d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cfa62: mov    rax,r15
    0x21cfa65: add    rsp,0x188
    0x21cfa6c: pop    rbx
    0x21cfa6d: pop    r12
    0x21cfa6f: pop    r13
    0x21cfa71: pop    r14
    0x21cfa73: pop    r15
    0x21cfa75: pop    rbp
    0x21cfa76: ret
    0x21cfa77: mov    rbx,rax
    0x21cfa7a: lea    rdi,[rsp+0x90]
    0x21cfa82: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cfa87: jmp    21cfa8e
    0x21cfa89: jmp    21cfa8b
    0x21cfa8b: mov    rbx,rax
    0x21cfa8e: lea    rdi,[rsp+0xa8]
    0x21cfa96: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21cfa9b: mov    rdi,rbx
    0x21cfa9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21cf6a0);
}

// XP2 pending 0x21cfab0
GameCore::FixedPoint ValueManager::Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const ModList * mods) {
    /* XP2 assembly
    0x21cfab0: push   rbp
    0x21cfab1: push   r15
    0x21cfab3: push   r14
    0x21cfab5: push   r13
    0x21cfab7: push   r12
    0x21cfab9: push   rbx
    0x21cfaba: sub    rsp,0x178
    0x21cfac1: mov    QWORD PTR [rsp+0x48],r9
    0x21cfac6: mov    DWORD PTR [rsp+0x44],r8d
    0x21cfacb: mov    DWORD PTR [rsp+0x40],ecx
    0x21cfacf: mov    QWORD PTR [rsp+0x50],rdx
    0x21cfad4: mov    r13d,esi
    0x21cfad7: mov    r14,rdi
    0x21cfada: mov    r12,QWORD PTR [rsp+0x1b0]
    0x21cfae2: lea    rdi,[rsp+0x58]
    0x21cfae7: xor    r15d,r15d
    0x21cfaea: xor    esi,esi
    0x21cfaec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfaf1: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21cfaf6: mov    rdi,rax
    0x21cfaf9: mov    esi,r13d
    0x21cfafc: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x21cfb01: mov    rbx,rax
    0x21cfb04: call   1f99590 <GameCore::Definitions::GetGovernorCannotAssignDefinitions()@plt>
    0x21cfb09: mov    rbp,rax
    0x21cfb0c: mov    rdi,rbx
    0x21cfb0f: call   1ed1da0 <GameCore::Definition::Governor::GetGovernorTypeHash() const@plt>
    0x21cfb14: mov    rdi,rbp
    0x21cfb17: mov    rbp,r12
    0x21cfb1a: mov    esi,eax
    0x21cfb1c: call   1f185f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(unsigned int) const@plt>
    0x21cfb21: mov    r12,rax
    0x21cfb24: test   rbp,rbp
    0x21cfb27: jne    21cfb46
    0x21cfb29: test   r12,r12
    0x21cfb2c: je     21cfb40
    0x21cfb2e: mov    rdi,r12
    0x21cfb31: call   1e74910 <GameCore::Definition::GovernorCannotAssign::IsCannotAssign() const@plt>
    0x21cfb36: mov    r15d,0x14
    0x21cfb3c: test   al,al
    0x21cfb3e: jne    21cfb46
    0x21cfb40: mov    r15d,0xa
    0x21cfb46: lea    rdi,[rsp+0x10]
    0x21cfb4b: mov    esi,r15d
    0x21cfb4e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfb53: test   rbx,rbx
    0x21cfb56: je     21cffc3
    0x21cfb5c: mov    rdi,rbx
    0x21cfb5f: call   1e9bba0 <GameCore::Definition::Governor::GetIdentityPressure() const@plt>
    0x21cfb64: lea    rdi,[rsp+0x20]
    0x21cfb69: mov    esi,eax
    0x21cfb6b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfb70: lea    rdi,[rsp+0x18]
    0x21cfb75: xor    esi,esi
    0x21cfb77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfb7c: test   rbp,rbp
    0x21cfb7f: je     21cfb9e
    0x21cfb81: test   r12,r12
    0x21cfb84: je     21cfb9e
    0x21cfb86: mov    rdi,r12
    0x21cfb89: call   1e74910 <GameCore::Definition::GovernorCannotAssign::IsCannotAssign() const@plt>
    0x21cfb8e: test   al,al
    0x21cfb90: je     21cfb9e
    0x21cfb92: mov    rsi,QWORD PTR [rip+0x193c7ef]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21cfb99: jmp    21cffc8
    0x21cfb9e: mov    r15,QWORD PTR [rsp+0x1b8]
    0x21cfba6: test   rbp,rbp
    0x21cfba9: je     21cff0d
    0x21cfbaf: test   r12,r12
    0x21cfbb2: je     21cfbc4
    0x21cfbb4: mov    rdi,r12
    0x21cfbb7: call   1e74910 <GameCore::Definition::GovernorCannotAssign::IsCannotAssign() const@plt>
    0x21cfbbc: test   al,al
    0x21cfbbe: jne    21cff0d
    0x21cfbc4: lea    r15,[rsp+0x60]
    0x21cfbc9: mov    rdi,r15
    0x21cfbcc: mov    rsi,rbp
    0x21cfbcf: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21cfbd4: mov    rdi,QWORD PTR [rsp+0x48]
    0x21cfbd9: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x21cfbde: mov    r12,rax
    0x21cfbe1: mov    rdi,r12
    0x21cfbe4: call   1e32540 <GameCore::Player::Governors::begin() const@plt>
    0x21cfbe9: mov    rbp,rax
    0x21cfbec: mov    rdi,r12
    0x21cfbef: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x21cfbf4: mov    rbx,rax
    0x21cfbf7: lea    rdi,[rsp+0x90]
    0x21cfbff: mov    rsi,r15
    0x21cfc02: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21cfc07: mov    QWORD PTR [rsp+0x98],rbp
    0x21cfc0f: mov    QWORD PTR [rsp+0x28],rbx
    0x21cfc14: lea    rdi,[rsp+0x98]
    0x21cfc1c: lea    rsi,[rsp+0x28]
    0x21cfc21: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cfc26: test   al,al
    0x21cfc28: je     21cfc6e
    0x21cfc2a: lea    rbx,[rsp+0x98]
    0x21cfc32: lea    rbp,[rsp+0x90]
    0x21cfc3a: lea    r15,[rsp+0x28]
    0x21cfc3f: nop
    0x21cfc40: mov    rdi,rbx
    0x21cfc43: call   1f3bb00 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21cfc48: mov    rdi,rbp
    0x21cfc4b: mov    rsi,rax
    0x21cfc4e: call   21d3d40 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)::$_3::operator()(GameCore::Governor::Instance const&) const>
    0x21cfc53: test   al,al
    0x21cfc55: jne    21cfc6e
    0x21cfc57: mov    rdi,rbx
    0x21cfc5a: call   1e92570 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21cfc5f: mov    rdi,rbx
    0x21cfc62: mov    rsi,r15
    0x21cfc65: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cfc6a: test   al,al
    0x21cfc6c: jne    21cfc40
    0x21cfc6e: mov    rdi,r12
    0x21cfc71: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x21cfc76: mov    QWORD PTR [rsp+0x28],rax
    0x21cfc7b: lea    rdi,[rsp+0x98]
    0x21cfc83: lea    rsi,[rsp+0x28]
    0x21cfc88: call   1f8d4c0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator==(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cfc8d: test   al,al
    0x21cfc8f: je     21cfca3
    0x21cfc91: mov    rbp,QWORD PTR [rsp+0x1b0]
    0x21cfc99: mov    r15,QWORD PTR [rsp+0x1b8]
    0x21cfca1: jmp    21cfcd1
    0x21cfca3: lea    rdi,[rsp+0x98]
    0x21cfcab: call   1e29400 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x21cfcb0: mov    rdi,rax
    0x21cfcb3: call   1e70920 <GameCore::Governor::Instance::GetType() const@plt>
    0x21cfcb8: cmp    eax,r13d
    0x21cfcbb: mov    rbp,QWORD PTR [rsp+0x1b0]
    0x21cfcc3: mov    r15,QWORD PTR [rsp+0x1b8]
    0x21cfccb: jne    21cff0d
    0x21cfcd1: mov    rdi,rbp
    0x21cfcd4: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21cfcd9: mov    ebx,eax
    0x21cfcdb: mov    rdi,QWORD PTR [rsp+0x48]
    0x21cfce0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21cfce5: cmp    ebx,eax
    0x21cfce7: jne    21cff0d
    0x21cfced: mov    rdi,rbp
    0x21cfcf0: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x21cfcf5: lea    rdi,[rsp+0x8]
    0x21cfcfa: mov    rsi,rax
    0x21cfcfd: call   1f21e30 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurn() const@plt>
    0x21cfd02: mov    rdi,r12
    0x21cfd05: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x21cfd0a: mov    QWORD PTR [rsp+0x28],rax
    0x21cfd0f: lea    rdi,[rsp+0x98]
    0x21cfd17: lea    rsi,[rsp+0x28]
    0x21cfd1c: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cfd21: test   al,al
    0x21cfd23: je     21cfd34
    0x21cfd25: lea    rdi,[rsp+0x8]
    0x21cfd2a: lea    rsi,[rsp+0x20]
    0x21cfd2f: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21cfd34: mov    rbx,rsp
    0x21cfd37: xor    esi,esi
    0x21cfd39: mov    rdi,rbx
    0x21cfd3c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfd41: lea    rdi,[rsp+0x8]
    0x21cfd46: mov    rsi,rbx
    0x21cfd49: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21cfd4e: lea    rdi,[rsp+0x28]
    0x21cfd53: test   al,al
    0x21cfd55: je     21cfd68
    0x21cfd57: lea    rsi,[rsp+0x20]
    0x21cfd5c: lea    rdx,[rsp+0x8]
    0x21cfd61: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21cfd66: jmp    21cfd6f
    0x21cfd68: xor    esi,esi
    0x21cfd6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfd6f: lea    rdi,[rsp+0x18]
    0x21cfd74: lea    rsi,[rsp+0x28]
    0x21cfd79: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cfd7e: mov    rdi,r12
    0x21cfd81: call   1fb2090 <GameCore::Player::Governors::end() const@plt>
    0x21cfd86: mov    QWORD PTR [rsp+0x28],rax
    0x21cfd8b: lea    rdi,[rsp+0x98]
    0x21cfd93: lea    r12,[rsp+0x28]
    0x21cfd98: mov    rsi,r12
    0x21cfd9b: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21cfda0: xor    al,0x1
    0x21cfda2: movzx  eax,al
    0x21cfda5: lea    ebp,[rax+rax*4]
    0x21cfda8: add    ebp,DWORD PTR [rsp+0x40]
    0x21cfdac: lea    rbx,[rsp+0x80]
    0x21cfdb4: xor    esi,esi
    0x21cfdb6: mov    rdi,rbx
    0x21cfdb9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfdbe: lea    rdi,[rsp+0x8]
    0x21cfdc3: mov    rsi,rbx
    0x21cfdc6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cfdcb: mov    rdi,rsp
    0x21cfdce: test   al,al
    0x21cfdd0: je     21cfde3
    0x21cfdd2: lea    rsi,[rsp+0x20]
    0x21cfdd7: lea    rdx,[rsp+0x18]
    0x21cfddc: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21cfde1: jmp    21cfdea
    0x21cfde3: xor    esi,esi
    0x21cfde5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfdea: lea    r15,[rsp+0x88]
    0x21cfdf2: lea    rsi,[rsp+0x58]
    0x21cfdf7: mov    rdx,rsp
    0x21cfdfa: mov    rdi,r15
    0x21cfdfd: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21cfe02: lea    rbx,[rsp+0x78]
    0x21cfe07: mov    rdi,rbx
    0x21cfe0a: mov    rsi,QWORD PTR [rsp+0x50]
    0x21cfe0f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cfe14: mov    rdi,r12
    0x21cfe17: mov    rsi,r15
    0x21cfe1a: mov    rdx,rbx
    0x21cfe1d: mov    ecx,ebp
    0x21cfe1f: mov    r8d,DWORD PTR [rsp+0x44]
    0x21cfe24: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21cfe29: lea    rbx,[rsp+0x70]
    0x21cfe2e: mov    esi,0x14
    0x21cfe33: mov    rdi,rbx
    0x21cfe36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfe3b: mov    rdi,r12
    0x21cfe3e: mov    rsi,rbx
    0x21cfe41: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cfe46: test   al,al
    0x21cfe48: cmovne r12,rbx
    0x21cfe4c: lea    rdi,[rsp+0x10]
    0x21cfe51: mov    rsi,r12
    0x21cfe54: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21cfe59: lea    rbx,[rsp+0x28]
    0x21cfe5e: xor    esi,esi
    0x21cfe60: mov    rdi,rbx
    0x21cfe63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfe68: lea    rdi,[rsp+0x8]
    0x21cfe6d: mov    rsi,rbx
    0x21cfe70: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21cfe75: test   al,al
    0x21cfe77: je     21cfefd
    0x21cfe7d: mov    rbx,rsp
    0x21cfe80: xor    esi,esi
    0x21cfe82: mov    rdi,rbx
    0x21cfe85: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21cfe8a: lea    rdi,[rsp+0x18]
    0x21cfe8f: mov    rsi,rbx
    0x21cfe92: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21cfe97: test   al,al
    0x21cfe99: mov    rbp,QWORD PTR [rsp+0x1b0]
    0x21cfea1: mov    r15,QWORD PTR [rsp+0x1b8]
    0x21cfea9: je     21cff0d
    0x21cfeab: lea    rbx,[rsp+0x28]
    0x21cfeb0: mov    rdi,rbx
    0x21cfeb3: mov    rsi,rbp
    0x21cfeb6: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21cfebb: lea    rdi,[rsp+0x68]
    0x21cfec0: mov    rsi,QWORD PTR [rsp+0x50]
    0x21cfec5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cfeca: mov    rbp,rsp
    0x21cfecd: mov    r8d,0x1
    0x21cfed3: xor    r9d,r9d
    0x21cfed6: mov    rdi,rbp
    0x21cfed9: mov    rsi,rbx
    0x21cfedc: mov    rcx,QWORD PTR [rsp+0x48]
    0x21cfee1: call   1ed7950 <GameCore::AI::ValueManager::CityCaptureValue(GameCore::Player::CityID const&, FixedPointT<8u>, GameCore::Player::Instance const&, bool, bool)@plt>
    0x21cfee6: lea    rdi,[rsp+0x10]
    0x21cfeeb: mov    rsi,rbp
    0x21cfeee: mov    rbp,QWORD PTR [rsp+0x1b0]
    0x21cfef6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cfefb: jmp    21cff0d
    0x21cfefd: mov    rbp,QWORD PTR [rsp+0x1b0]
    0x21cff05: mov    r15,QWORD PTR [rsp+0x1b8]
    0x21cff0d: lea    rdi,[rsp+0x98]
    0x21cff15: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21cff1a: mov    rax,QWORD PTR [rsp+0x48]
    0x21cff1f: mov    QWORD PTR [rsp+0x118],rax
    0x21cff27: mov    QWORD PTR [rsp+0x108],rbp
    0x21cff2f: mov    rbx,QWORD PTR [rsp+0x50]
    0x21cff34: mov    rdi,rbx
    0x21cff37: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21cff3c: movss  DWORD PTR [rsp+0x154],xmm0
    0x21cff45: mov    DWORD PTR [rsp+0xbc],r13d
    0x21cff4d: mov    eax,DWORD PTR [rsp+0x40]
    0x21cff51: mov    DWORD PTR [rsp+0x14c],eax
    0x21cff58: mov    eax,DWORD PTR [rsp+0x44]
    0x21cff5c: mov    DWORD PTR [rsp+0x150],eax
    0x21cff63: mov    rdi,rbx
    0x21cff66: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21cff6b: movss  DWORD PTR [rsp+0x154],xmm0
    0x21cff74: test   r15,r15
    0x21cff77: je     21cffb6
    0x21cff79: lea    rdi,[rsp+0x28]
    0x21cff7e: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21cff83: lea    rdi,[rsp+0x60]
    0x21cff88: lea    rsi,[rsp+0x98]
    0x21cff90: lea    rcx,[rsp+0x28]
    0x21cff95: mov    rdx,r15
    0x21cff98: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21cff9d: lea    rdi,[rsp+0x10]
    0x21cffa2: lea    rsi,[rsp+0x60]
    0x21cffa7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21cffac: lea    rdi,[rsp+0x28]
    0x21cffb1: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cffb6: lea    rdi,[rsp+0x98]
    0x21cffbe: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21cffc3: lea    rsi,[rsp+0x10]
    0x21cffc8: mov    rdi,r14
    0x21cffcb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21cffd0: mov    rax,r14
    0x21cffd3: add    rsp,0x178
    0x21cffda: pop    rbx
    0x21cffdb: pop    r12
    0x21cffdd: pop    r13
    0x21cffdf: pop    r14
    0x21cffe1: pop    r15
    0x21cffe3: pop    rbp
    0x21cffe4: ret
    0x21cffe5: mov    rbx,rax
    0x21cffe8: lea    rdi,[rsp+0x28]
    0x21cffed: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21cfff2: jmp    21cfff7
    0x21cfff4: mov    rbx,rax
    0x21cfff7: lea    rdi,[rsp+0x98]
    0x21cffff: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0004: mov    rdi,rbx
    0x21d0007: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21cfab0);
}

// XP2 pending 0x21d0010
GameCore::FixedPoint ValueManager::Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21d0010: push   rbp
    0x21d0011: push   r15
    0x21d0013: push   r14
    0x21d0015: push   r13
    0x21d0017: push   r12
    0x21d0019: push   rbx
    0x21d001a: sub    rsp,0x138
    0x21d0021: mov    DWORD PTR [rsp+0xc],r8d
    0x21d0026: mov    QWORD PTR [rsp+0x30],rdx
    0x21d002b: mov    ebp,esi
    0x21d002d: mov    rbx,rdi
    0x21d0030: cmp    ebp,0xffffffff
    0x21d0033: je     21d021f
    0x21d0039: mov    QWORD PTR [rsp+0x10],rbx
    0x21d003e: mov    QWORD PTR [rsp+0x28],r9
    0x21d0043: mov    rdi,r9
    0x21d0046: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x21d004b: mov    r15,rax
    0x21d004e: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x21d0053: mov    rdi,rax
    0x21d0056: mov    esi,ebp
    0x21d0058: call   1f1e470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::At(unsigned int) const@plt>
    0x21d005d: mov    rbp,rax
    0x21d0060: lea    rdi,[rsp+0x8]
    0x21d0065: mov    esi,0x5
    0x21d006a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d006f: mov    QWORD PTR [rsp+0x18],rbp
    0x21d0074: mov    rdi,rbp
    0x21d0077: call   1f499b0 <GameCore::Definition::GovernorPromotion::GetGovernorCollection() const@plt>
    0x21d007c: mov    rbp,rax
    0x21d007f: mov    rdi,rbp
    0x21d0082: call   1ed9aa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::begin() const@plt>
    0x21d0087: mov    r13,rax
    0x21d008a: mov    rdi,rbp
    0x21d008d: call   1f641e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::end() const@plt>
    0x21d0092: mov    QWORD PTR [rsp+0x20],rax
    0x21d0097: cmp    r13,rax
    0x21d009a: je     21d020b
    0x21d00a0: lea    rbp,[rsp+0x58]
    0x21d00a5: lea    r14,[rsp+0x40]
    0x21d00aa: nop    WORD PTR [rax+rax*1+0x0]
    0x21d00b0: mov    r12,r14
    0x21d00b3: mov    rdi,QWORD PTR [r13+0x0]
    0x21d00b7: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x21d00bc: mov    r14d,eax
    0x21d00bf: cmp    r14d,0xffffffff
    0x21d00c3: je     21d0223
    0x21d00c9: mov    rdi,r15
    0x21d00cc: mov    esi,r14d
    0x21d00cf: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x21d00d4: test   al,al
    0x21d00d6: je     21d0223
    0x21d00dc: xor    esi,esi
    0x21d00de: mov    rbx,rsp
    0x21d00e1: mov    rdi,rbx
    0x21d00e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d00e9: mov    rdi,QWORD PTR [r13+0x0]
    0x21d00ed: call   1e550e0 <GameCore::Definition::Governor::GetSecretSocietyCollection() const@plt>
    0x21d00f2: mov    rdi,rax
    0x21d00f5: call   1f6a6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::GetCount() const@plt>
    0x21d00fa: test   eax,eax
    0x21d00fc: je     21d0116
    0x21d00fe: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d0103: call   1e91af0 <GameCore::Definition::GovernorPromotion::GetLevel() const@plt>
    0x21d0108: imul   esi,eax,0xfa
    0x21d010e: mov    rdi,rbx
    0x21d0111: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21d0116: mov    rdi,rbp
    0x21d0119: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d011e: mov    rax,QWORD PTR [rsp+0x28]
    0x21d0123: mov    QWORD PTR [rsp+0xd8],rax
    0x21d012b: mov    rdi,r15
    0x21d012e: mov    esi,r14d
    0x21d0131: call   1f0fde0 <GameCore::Player::Governors::GetGovernor(GameCore::GovernorTypes) const@plt>
    0x21d0136: mov    rdi,r15
    0x21d0139: mov    rsi,rax
    0x21d013c: call   1e68f40 <GameCore::Player::Governors::GetAssignedCity(GameCore::Governor::Instance const*) const@plt>
    0x21d0141: mov    QWORD PTR [rsp+0xc8],rax
    0x21d0149: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d014e: mov    rdi,rbx
    0x21d0151: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d0156: movss  DWORD PTR [rsp+0x114],xmm0
    0x21d015f: mov    DWORD PTR [rsp+0x10c],0x0
    0x21d016a: mov    eax,DWORD PTR [rsp+0xc]
    0x21d016e: mov    DWORD PTR [rsp+0x110],eax
    0x21d0175: mov    rdi,rbx
    0x21d0178: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d017d: movss  DWORD PTR [rsp+0x114],xmm0
    0x21d0186: cmp    QWORD PTR [rsp+0x170],0x0
    0x21d018f: mov    r14,r12
    0x21d0192: je     21d01ca
    0x21d0194: mov    rdi,r14
    0x21d0197: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d019c: lea    rbx,[rsp+0x38]
    0x21d01a1: mov    rdi,rbx
    0x21d01a4: mov    rsi,rbp
    0x21d01a7: mov    rdx,QWORD PTR [rsp+0x170]
    0x21d01af: mov    rcx,r14
    0x21d01b2: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d01b7: mov    rdi,rsp
    0x21d01ba: mov    rsi,rbx
    0x21d01bd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d01c2: mov    rdi,r14
    0x21d01c5: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d01ca: mov    rbx,rbp
    0x21d01cd: lea    rbp,[rsp+0x8]
    0x21d01d2: mov    rdi,rbp
    0x21d01d5: mov    r12,rsp
    0x21d01d8: mov    rsi,r12
    0x21d01db: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d01e0: test   al,al
    0x21d01e2: mov    rsi,rbp
    0x21d01e5: cmovne rsi,r12
    0x21d01e9: mov    rdi,rbp
    0x21d01ec: mov    rbp,rbx
    0x21d01ef: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d01f4: mov    rdi,rbp
    0x21d01f7: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d01fc: add    r13,0x8
    0x21d0200: cmp    QWORD PTR [rsp+0x20],r13
    0x21d0205: jne    21d00b0
    0x21d020b: lea    rsi,[rsp+0x8]
    0x21d0210: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d0215: mov    rdi,rbx
    0x21d0218: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d021d: jmp    21d0235
    0x21d021f: xor    esi,esi
    0x21d0221: jmp    21d022d
    0x21d0223: mov    esi,0xffffffff
    0x21d0228: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d022d: mov    rdi,rbx
    0x21d0230: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0235: mov    rax,rbx
    0x21d0238: add    rsp,0x138
    0x21d023f: pop    rbx
    0x21d0240: pop    r12
    0x21d0242: pop    r13
    0x21d0244: pop    r14
    0x21d0246: pop    r15
    0x21d0248: pop    rbp
    0x21d0249: ret
    0x21d024a: mov    rbx,rax
    0x21d024d: lea    rdi,[rsp+0x40]
    0x21d0252: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d0257: jmp    21d025e
    0x21d0259: jmp    21d025b
    0x21d025b: mov    rbx,rax
    0x21d025e: lea    rdi,[rsp+0x58]
    0x21d0263: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0268: mov    rdi,rbx
    0x21d026b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d0010);
}

// Linux XP2 RVA 0x21d0270
FixedPointT<8> ValueManager::NetValue(GameCore::ImprovementTypes improvement, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x21d0270: push   rbp
    0x21d0271: push   r15
    0x21d0273: push   r14
    0x21d0275: push   r13
    0x21d0277: push   r12
    0x21d0279: push   rbx
    0x21d027a: sub    rsp,0xf8
    0x21d0281: mov    r13,r9
    0x21d0284: mov    r12d,r8d
    0x21d0287: mov    r15d,ecx
    0x21d028a: mov    r14,rdi
    0x21d028d: cmp    r15d,r12d
    0x21d0290: jge    21d043d
    0x21d0296: mov    DWORD PTR [rsp+0x38],esi
    0x21d029a: mov    QWORD PTR [rsp+0x40],rdx
    0x21d029f: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x21d02a4: mov    rbx,rax
    0x21d02a7: mov    rdi,rbx
    0x21d02aa: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x21d02af: mov    rbp,rax
    0x21d02b2: mov    rdi,r13
    0x21d02b5: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21d02ba: mov    rdi,rbp
    0x21d02bd: mov    esi,eax
    0x21d02bf: call   1f7bcb0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtTypeAtPlot(int) const@plt>
    0x21d02c4: mov    ebp,eax
    0x21d02c6: cmp    ebp,0xffffffff
    0x21d02c9: je     21d02e9
    0x21d02cb: mov    rdi,rbx
    0x21d02ce: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x21d02d3: mov    rdi,rax
    0x21d02d6: mov    esi,ebp
    0x21d02d8: mov    edx,DWORD PTR [rsp+0x38]
    0x21d02dc: call   1e4dd80 <GameCore::Game::Climate::DroughtModel::IsDroughtRelatedImprovement(GameCore::RandomEventTypes, GameCore::ImprovementTypes) const@plt>
    0x21d02e1: test   al,al
    0x21d02e3: jne    21d09b3
    0x21d02e9: mov    rbx,QWORD PTR [rsp+0x130]
    0x21d02f1: mov    rdi,rbx
    0x21d02f4: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21d02f9: mov    edi,eax
    0x21d02fb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d0300: mov    rbp,rax
    0x21d0303: mov    edi,DWORD PTR [rsp+0x38]
    0x21d0307: mov    rsi,rbp
    0x21d030a: call   1f5ef30 <GameCore::AI::ValueManager::GetCheapestBuilderForImprovement(GameCore::ImprovementTypes, GameCore::Player::Instance const&)@plt>
    0x21d030f: cmp    eax,0xffffffff
    0x21d0312: je     21d043d
    0x21d0318: mov    rdi,rbx
    0x21d031b: mov    ebx,eax
    0x21d031d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21d0322: mov    edi,eax
    0x21d0324: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d0329: mov    rdi,rax
    0x21d032c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d0331: mov    rdi,rax
    0x21d0334: mov    DWORD PTR [rsp+0xcc],ebx
    0x21d033b: mov    esi,ebx
    0x21d033d: call   1e55940 <GameCore::Player::Units::GetExtraBuildCharges(GameCore::UnitTypes) const@plt>
    0x21d0342: mov    DWORD PTR [rsp+0xc8],eax
    0x21d0349: mov    rdi,rbp
    0x21d034c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x21d0351: mov    rbx,rax
    0x21d0354: mov    rdi,r13
    0x21d0357: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x21d035c: mov    rdi,rbx
    0x21d035f: mov    ebx,DWORD PTR [rsp+0x38]
    0x21d0363: mov    esi,eax
    0x21d0365: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x21d036a: mov    DWORD PTR [rsp+0x1c],eax
    0x21d036e: lea    rdi,[rsp+0x30]
    0x21d0373: xor    esi,esi
    0x21d0375: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d037a: mov    rdi,r13
    0x21d037d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21d0382: mov    rdi,r13
    0x21d0385: cmp    eax,ebx
    0x21d0387: jne    21d0451
    0x21d038d: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21d0392: test   al,al
    0x21d0394: je     21d09b3
    0x21d039a: lea    rbx,[rsp+0x58]
    0x21d039f: mov    rdi,rbx
    0x21d03a2: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d03a7: lea    rdi,[rsp+0xc0]
    0x21d03af: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d03b4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d03b9: mov    QWORD PTR [rsp+0x8],rbx
    0x21d03be: mov    rax,QWORD PTR [rsp+0x130]
    0x21d03c6: mov    QWORD PTR [rsp],rax
    0x21d03ca: lea    rdi,[rsp+0xb8]
    0x21d03d2: lea    rdx,[rsp+0xc0]
    0x21d03da: mov    esi,DWORD PTR [rsp+0x38]
    0x21d03de: mov    ecx,r15d
    0x21d03e1: mov    r8d,r12d
    0x21d03e4: mov    r9,r13
    0x21d03e7: call   1e497b0 <GameCore::AI::ValueManager::Value(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d03ec: lea    rdi,[rsp+0xb0]
    0x21d03f4: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d03f9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d03fe: mov    DWORD PTR [rsp],r12d
    0x21d0402: lea    rdi,[rsp+0x28]
    0x21d0407: lea    r8,[rsp+0xb0]
    0x21d040f: mov    ecx,0x1
    0x21d0414: mov    rsi,rbp
    0x21d0417: mov    edx,DWORD PTR [rsp+0x1c]
    0x21d041b: mov    r9d,r15d
    0x21d041e: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21d0423: lea    rsi,[rsp+0xb8]
    0x21d042b: lea    rdx,[rsp+0x28]
    0x21d0430: mov    rdi,r14
    0x21d0433: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21d0438: jmp    21d09a7
    0x21d043d: mov    rsi,QWORD PTR [rip+0x193bf44]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d0444: mov    rdi,r14
    0x21d0447: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d044c: jmp    21d09bd
    0x21d0451: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21d0456: cmp    eax,0xffffffff
    0x21d0459: mov    QWORD PTR [rsp+0x50],rbp
    0x21d045e: je     21d053e
    0x21d0464: mov    rdi,r13
    0x21d0467: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x21d046c: test   al,al
    0x21d046e: jne    21d053e
    0x21d0474: lea    rbx,[rsp+0x58]
    0x21d0479: mov    rdi,rbx
    0x21d047c: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d0481: mov    rdi,r13
    0x21d0484: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21d0489: mov    ebp,eax
    0x21d048b: lea    rdi,[rsp+0xa8]
    0x21d0493: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d0498: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d049d: mov    QWORD PTR [rsp+0x8],rbx
    0x21d04a2: mov    rax,QWORD PTR [rsp+0x130]
    0x21d04aa: mov    QWORD PTR [rsp],rax
    0x21d04ae: lea    rdi,[rsp+0xa0]
    0x21d04b6: lea    rdx,[rsp+0xa8]
    0x21d04be: mov    esi,ebp
    0x21d04c0: mov    ecx,r15d
    0x21d04c3: mov    r8d,r12d
    0x21d04c6: mov    r9,r13
    0x21d04c9: call   1e497b0 <GameCore::AI::ValueManager::Value(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d04ce: lea    rdi,[rsp+0x98]
    0x21d04d6: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d04db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d04e0: mov    rbp,QWORD PTR [rsp+0x50]
    0x21d04e5: mov    DWORD PTR [rsp],r12d
    0x21d04e9: lea    rdi,[rsp+0x48]
    0x21d04ee: lea    r8,[rsp+0x98]
    0x21d04f6: mov    ecx,0xffffffff
    0x21d04fb: mov    rsi,rbp
    0x21d04fe: mov    edx,DWORD PTR [rsp+0x1c]
    0x21d0502: mov    r9d,r15d
    0x21d0505: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21d050a: lea    rdi,[rsp+0x28]
    0x21d050f: lea    rsi,[rsp+0xa0]
    0x21d0517: lea    rdx,[rsp+0x48]
    0x21d051c: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21d0521: lea    rdi,[rsp+0x30]
    0x21d0526: lea    rsi,[rsp+0x28]
    0x21d052b: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d0530: lea    rdi,[rsp+0x58]
    0x21d0535: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d053a: mov    ebx,DWORD PTR [rsp+0x38]
    0x21d053e: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x21d0543: mov    rdi,rax
    0x21d0546: mov    esi,ebx
    0x21d0548: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x21d054d: mov    rbx,rax
    0x21d0550: lea    rdi,[rsp+0x28]
    0x21d0555: mov    esi,0x1
    0x21d055a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d055f: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x21d0564: mov    DWORD PTR [rsp+0x4c],r15d
    0x21d0569: mov    DWORD PTR [rsp+0x3c],r12d
    0x21d056e: je     21d05df
    0x21d0570: mov    QWORD PTR [rsp+0xd0],rbx
    0x21d0578: mov    rdi,rbx
    0x21d057b: call   1ed9490 <GameCore::Definition::Improvement::GetValidResources() const@plt>
    0x21d0580: mov    rbp,rax
    0x21d0583: mov    rdi,rbp
    0x21d0586: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x21d058b: mov    rbx,rax
    0x21d058e: mov    rdi,rbp
    0x21d0591: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x21d0596: mov    rbp,rax
    0x21d0599: cmp    rbx,rbp
    0x21d059c: je     21d05ef
    0x21d059e: mov    r12b,0x1
    0x21d05a1: mov    r15b,0x1
    0x21d05a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d05b0: mov    rdi,QWORD PTR [rbx]
    0x21d05b3: call   1f4eef0 <GameCore::Definition::Improvement_ValidResource::GetResourceReference() const@plt>
    0x21d05b8: mov    rdi,rax
    0x21d05bb: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21d05c0: cmp    eax,DWORD PTR [rsp+0x1c]
    0x21d05c4: jne    21d05d4
    0x21d05c6: mov    rdi,QWORD PTR [rbx]
    0x21d05c9: call   1f39530 <GameCore::Definition::Improvement_ValidResource::IsMustRemoveFeature() const@plt>
    0x21d05ce: mov    r12d,eax
    0x21d05d1: xor    r15d,r15d
    0x21d05d4: add    rbx,0x8
    0x21d05d8: cmp    rbp,rbx
    0x21d05db: jne    21d05b0
    0x21d05dd: jmp    21d05f5
    0x21d05df: mov    r12b,0x1
    0x21d05e2: mov    DWORD PTR [rsp+0x1c],0xffffffff
    0x21d05ea: jmp    21d0767
    0x21d05ef: mov    r15b,0x1
    0x21d05f2: mov    r12b,0x1
    0x21d05f5: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21d05fa: mov    rdi,rax
    0x21d05fd: mov    esi,DWORD PTR [rsp+0x1c]
    0x21d0601: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21d0606: mov    rbx,rax
    0x21d0609: test   r15b,0x1
    0x21d060d: jne    21d06f5
    0x21d0613: call   1e34ab0 <GameCore::Definitions::GetResource_ConsumptionDefinitions()@plt>
    0x21d0618: mov    rbp,rax
    0x21d061b: mov    rdi,rbx
    0x21d061e: call   1f86880 <GameCore::Definition::Resource::GetResourceTypeHash() const@plt>
    0x21d0623: mov    rdi,rbp
    0x21d0626: mov    esi,eax
    0x21d0628: call   1e5a430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::Find(unsigned int) const@plt>
    0x21d062d: mov    rbx,rax
    0x21d0630: mov    rdi,QWORD PTR [rsp+0x130]
    0x21d0638: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x21d063d: mov    rbp,rax
    0x21d0640: mov    rdi,r13
    0x21d0643: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x21d0648: mov    rdi,rbp
    0x21d064b: mov    esi,eax
    0x21d064d: call   1e109c0 <GameCore::City::Resources::GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes) const@plt>
    0x21d0652: cvtsi2ss xmm0,eax
    0x21d0656: mulss  xmm0,DWORD PTR [rip+0xc2d526]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d065e: addss  xmm0,DWORD PTR [rip+0xc2a606]        # 2dfac6c <_fini+0xc98>
    0x21d0666: lea    rdi,[rsp+0x58]
    0x21d066b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d0670: test   rbx,rbx
    0x21d0673: je     21d06ee
    0x21d0675: mov    rdi,rbx
    0x21d0678: call   1f23cd0 <GameCore::Definition::Resource_Consumption::IsAccumulate() const@plt>
    0x21d067d: test   al,al
    0x21d067f: je     21d06ee
    0x21d0681: mov    rdi,rbx
    0x21d0684: call   1f05ff0 <GameCore::Definition::Resource_Consumption::GetImprovedExtractionRate() const@plt>
    0x21d0689: lea    rbx,[rsp+0x20]
    0x21d068e: mov    rdi,rbx
    0x21d0691: mov    esi,eax
    0x21d0693: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0698: lea    r15,[rsp+0xe8]
    0x21d06a0: lea    rsi,[rsp+0x58]
    0x21d06a5: mov    rdi,r15
    0x21d06a8: mov    rdx,rbx
    0x21d06ab: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d06b0: lea    rbx,[rsp+0xe0]
    0x21d06b8: mov    rdi,rbx
    0x21d06bb: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d06c0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d06c5: lea    rbp,[rsp+0x48]
    0x21d06ca: mov    rdi,rbp
    0x21d06cd: mov    rsi,r15
    0x21d06d0: mov    rdx,rbx
    0x21d06d3: mov    ecx,DWORD PTR [rsp+0x4c]
    0x21d06d7: mov    r8d,DWORD PTR [rsp+0x3c]
    0x21d06dc: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d06e1: lea    rdi,[rsp+0x28]
    0x21d06e6: mov    rsi,rbp
    0x21d06e9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d06ee: mov    rbp,QWORD PTR [rsp+0x50]
    0x21d06f3: jmp    21d075f
    0x21d06f5: mov    rdi,rbx
    0x21d06f8: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x21d06fd: mov    rdi,rax
    0x21d0700: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x21d0705: test   eax,eax
    0x21d0707: je     21d09b3
    0x21d070d: lea    rbx,[rsp+0xf0]
    0x21d0715: mov    rdi,rbx
    0x21d0718: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d071d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0722: lea    rbp,[rsp+0x58]
    0x21d0727: mov    rdi,rbp
    0x21d072a: mov    esi,DWORD PTR [rsp+0x1c]
    0x21d072e: mov    rdx,rbx
    0x21d0731: mov    ecx,DWORD PTR [rsp+0x4c]
    0x21d0735: mov    r8d,DWORD PTR [rsp+0x3c]
    0x21d073a: mov    rbx,QWORD PTR [rsp+0x50]
    0x21d073f: mov    r9,rbx
    0x21d0742: call   1eedec0 <GameCore::AI::ValueManager::HarvestResourceValue(GameCore::ResourceTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x21d0747: lea    rdi,[rsp+0x30]
    0x21d074c: mov    rsi,rbp
    0x21d074f: mov    rbp,rbx
    0x21d0752: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0757: mov    DWORD PTR [rsp+0x1c],0xffffffff
    0x21d075f: mov    rbx,QWORD PTR [rsp+0xd0]
    0x21d0767: mov    rdi,r13
    0x21d076a: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21d076f: mov    r15d,eax
    0x21d0772: test   r12b,0x1
    0x21d0776: je     21d0844
    0x21d077c: cmp    r15d,0xffffffff
    0x21d0780: je     21d0844
    0x21d0786: mov    rdi,rbx
    0x21d0789: call   1e33f90 <GameCore::Definition::Improvement::GetValidFeatures() const@plt>
    0x21d078e: mov    rbp,rax
    0x21d0791: mov    rdi,rbp
    0x21d0794: call   1e3e0f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::begin() const@plt>
    0x21d0799: mov    rbx,rax
    0x21d079c: mov    rdi,rbp
    0x21d079f: call   1f817b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::end() const@plt>
    0x21d07a4: mov    rbp,rax
    0x21d07a7: cmp    rbx,rbp
    0x21d07aa: je     21d07ce
    0x21d07ac: nop    DWORD PTR [rax+0x0]
    0x21d07b0: mov    rdi,QWORD PTR [rbx]
    0x21d07b3: test   rdi,rdi
    0x21d07b6: je     21d07c5
    0x21d07b8: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x21d07bd: cmp    eax,r15d
    0x21d07c0: jne    21d07c5
    0x21d07c2: xor    r12d,r12d
    0x21d07c5: add    rbx,0x8
    0x21d07c9: cmp    rbp,rbx
    0x21d07cc: jne    21d07b0
    0x21d07ce: test   r12b,0x1
    0x21d07d2: mov    rbp,QWORD PTR [rsp+0x50]
    0x21d07d7: je     21d0844
    0x21d07d9: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21d07de: mov    rdi,rax
    0x21d07e1: mov    esi,r15d
    0x21d07e4: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x21d07e9: mov    rdi,rax
    0x21d07ec: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x21d07f1: test   al,al
    0x21d07f3: je     21d09b3
    0x21d07f9: lea    rbx,[rsp+0xd8]
    0x21d0801: mov    rdi,rbx
    0x21d0804: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d0809: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d080e: mov    QWORD PTR [rsp],rbp
    0x21d0812: lea    rbp,[rsp+0x58]
    0x21d0817: mov    rdi,rbp
    0x21d081a: mov    esi,r15d
    0x21d081d: mov    rdx,rbx
    0x21d0820: mov    rcx,r13
    0x21d0823: mov    r8d,DWORD PTR [rsp+0x4c]
    0x21d0828: mov    r9d,DWORD PTR [rsp+0x3c]
    0x21d082d: call   1e40620 <GameCore::AI::ValueManager::HarvestFeatureValue(GameCore::FeatureTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*, int, int, GameCore::Player::Instance const&)@plt>
    0x21d0832: lea    rdi,[rsp+0x30]
    0x21d0837: mov    rsi,rbp
    0x21d083a: mov    rbp,QWORD PTR [rsp+0x50]
    0x21d083f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0844: lea    r12,[rsp+0x58]
    0x21d0849: mov    rdi,r12
    0x21d084c: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d0851: mov    rdi,rbp
    0x21d0854: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d0859: mov    rdi,rax
    0x21d085c: mov    esi,DWORD PTR [rsp+0xcc]
    0x21d0863: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x21d0868: mov    edx,DWORD PTR [rsp+0xc8]
    0x21d086f: add    edx,0x3
    0x21d0872: test   edx,edx
    0x21d0874: mov    ecx,0x1
    0x21d0879: cmovg  ecx,edx
    0x21d087c: cdq
    0x21d087d: idiv   ecx
    0x21d087f: lea    rdi,[rsp+0x48]
    0x21d0884: mov    esi,eax
    0x21d0886: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d088b: mov    rbx,QWORD PTR [rsp+0x40]
    0x21d0890: lea    rdi,[rsp+0x88]
    0x21d0898: lea    rsi,[rsp+0x48]
    0x21d089d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d08a2: mov    ebp,DWORD PTR [rsp+0x4c]
    0x21d08a6: mov    rax,QWORD PTR [rip+0x193bfab]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21d08ad: mov    edx,DWORD PTR [rax]
    0x21d08af: lea    rdi,[rsp+0x90]
    0x21d08b7: lea    rsi,[rsp+0x88]
    0x21d08bf: xor    ecx,ecx
    0x21d08c1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21d08c6: lea    rdi,[rsp+0x80]
    0x21d08ce: mov    rsi,rbx
    0x21d08d1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d08d6: lea    rdi,[rsp+0x20]
    0x21d08db: lea    rsi,[rsp+0x90]
    0x21d08e3: lea    rdx,[rsp+0x80]
    0x21d08eb: mov    ecx,ebp
    0x21d08ed: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21d08f2: lea    rdi,[rsp+0x30]
    0x21d08f7: lea    rsi,[rsp+0x20]
    0x21d08fc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d0901: lea    rdi,[rsp+0x78]
    0x21d0906: mov    rsi,rbx
    0x21d0909: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d090e: mov    QWORD PTR [rsp+0x8],r12
    0x21d0913: mov    rax,QWORD PTR [rsp+0x130]
    0x21d091b: mov    QWORD PTR [rsp],rax
    0x21d091f: lea    rdi,[rsp+0x20]
    0x21d0924: lea    rdx,[rsp+0x78]
    0x21d0929: mov    esi,DWORD PTR [rsp+0x38]
    0x21d092d: mov    ecx,ebp
    0x21d092f: mov    r8d,DWORD PTR [rsp+0x3c]
    0x21d0934: mov    r9,r13
    0x21d0937: call   1e497b0 <GameCore::AI::ValueManager::Value(GameCore::ImprovementTypes, FixedPointT<8u>, int, int, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d093c: lea    rdi,[rsp+0x30]
    0x21d0941: lea    rsi,[rsp+0x20]
    0x21d0946: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d094b: lea    rdi,[rsp+0x28]
    0x21d0950: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21d0955: mov    ebx,eax
    0x21d0957: lea    rdi,[rsp+0x70]
    0x21d095c: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d0961: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0966: mov    eax,DWORD PTR [rsp+0x3c]
    0x21d096a: mov    DWORD PTR [rsp],eax
    0x21d096d: lea    rdi,[rsp+0x20]
    0x21d0972: lea    r8,[rsp+0x70]
    0x21d0977: mov    rsi,QWORD PTR [rsp+0x50]
    0x21d097c: mov    edx,DWORD PTR [rsp+0x1c]
    0x21d0980: mov    ecx,ebx
    0x21d0982: mov    r9d,ebp
    0x21d0985: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21d098a: lea    rbx,[rsp+0x30]
    0x21d098f: lea    rsi,[rsp+0x20]
    0x21d0994: mov    rdi,rbx
    0x21d0997: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d099c: mov    rdi,r14
    0x21d099f: mov    rsi,rbx
    0x21d09a2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d09a7: lea    rdi,[rsp+0x58]
    0x21d09ac: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d09b1: jmp    21d09bd
    0x21d09b3: xor    esi,esi
    0x21d09b5: mov    rdi,r14
    0x21d09b8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d09bd: mov    rax,r14
    0x21d09c0: add    rsp,0xf8
    0x21d09c7: pop    rbx
    0x21d09c8: pop    r12
    0x21d09ca: pop    r13
    0x21d09cc: pop    r14
    0x21d09ce: pop    r15
    0x21d09d0: pop    rbp
    0x21d09d1: ret
    0x21d09d2: jmp    21d09e2
    0x21d09d4: jmp    21d09e2
    0x21d09d6: jmp    21d09e2
    0x21d09d8: jmp    21d09e2
    0x21d09da: jmp    21d09e2
    0x21d09dc: jmp    21d09e2
    0x21d09de: jmp    21d09e2
    0x21d09e0: jmp    21d09e2
    0x21d09e2: mov    rbx,rax
    0x21d09e5: lea    rdi,[rsp+0x58]
    0x21d09ea: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d09ef: mov    rdi,rbx
    0x21d09f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    const FixedPointT<8> invalid{Simulation::AICities::invalid_value};
    if (!plot || startTurn >= endTurn) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    if (rules.climate.GetActiveDroughtTypeAtPlot(plot->plot.index) != -1) return invalid;
    const auto& player = builder.game.grants.game.players.at(city.GetOwner());
    const auto unit = GetCheapestBuilderForImprovement(improvement, player);
    if (unit == UnitTypes{-1}) return invalid;
    const auto& units = *player.GetUnits();
    const int extra = units.GetExtraBuildCharges(unit);
    const auto& tile = plot->tile();
    const int resource = rules.GetVisibleResource(city.GetOwner(), tile.resource);
    const ImprovementTypes current{tile.GetImprovementType()};
    const bool repair = current == improvement;
    if (repair && !tile.IsImprovementPillaged()) return {};
    // Ordinary improvements on clear ground. Harvest and extraction can
    // change both the start turn and the number of resources acquired.
    if (resource != -1 || (!repair && tile.feature != -1)) return invalid;
    auto gross = [&](ImprovementTypes type) {
        AiMapChanges changes;
        auto value = Value(type, discountRate, startTurn, endTurn, plot, city, changes);
        if (value.raw != invalid.raw)
            value.raw = add(value.raw, rules.defs.GainResourceValue(player, resource, 1, discountRate, startTurn, endTurn).raw);
        return value;
    };
    if (repair) return gross(improvement);
    FixedPointT<8> net{};
    if (current != ImprovementTypes{-1} && !tile.IsImprovementPillaged()) {
        const auto lost = gross(current);
        if (lost.raw == invalid.raw) return invalid;
        net.raw = multiply(lost.raw, -1);
    }
    const auto& production = units.unit_manager->training.player;
    const int yield = rules.defs.types.production;
    if (static_cast<unsigned>(unit) >= production.entries.size() ||
        !Definitions::GetYieldDefinitions().At(yield)) return invalid;
    const int cost = production.GetCost(static_cast<int>(unit)) / std::max(1, add(extra, 3));
    const auto normalized = NormalizeYields({q8(cost)}, YieldTypes{yield}, nullptr);
    net.raw = add(net.raw, multiply(DiscountFixedAmount(normalized, discountRate, startTurn).raw, -1));
    const auto gained = gross(improvement);
    if (gained.raw == invalid.raw) return invalid;
    return {add(net.raw, gained.raw)};
}

// Linux XP2 RVA 0x21d0a00
UnitTypes ValueManager::GetCheapestBuilderForImprovement(ImprovementTypes improvement, const Player::Instance& player) {
    const auto* row = Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement));
    const auto* units = player.GetUnits();
    UnitTypes best{-1};
    if (!row || !units || !units->unit_manager) return best;
    const auto& training = units->unit_manager->training;
    int bestCost = 0;
    for (const auto* entry : row->GetValidBuildUnits()) {
        if (!entry) continue;
        if (!entry->GetUnitReference()) return UnitTypes{-1};
        const int index = entry->GetUnitReference()->GetCollectionIndex();
        if (!training.CanEverTrain(index) && units->GetNumUnitsOfType(index) <= 0) continue;
        if (entry->IsConsumesCharge() && std::size_t(index) >= training.player.entries.size()) return UnitTypes{-1};
        const int cost = entry->IsConsumesCharge() ? training.player.GetCost(index) : 0;
        if (best == UnitTypes{-1} || cost < bestCost) {
            best = UnitTypes{index};
            bestCost = cost;
        }
    }
    return best;
}

// XP2 pending 0x21d0b10
GameCore::FixedPoint ValueManager::Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21d0b10: push   rbp
    0x21d0b11: push   r15
    0x21d0b13: push   r14
    0x21d0b15: push   r13
    0x21d0b17: push   r12
    0x21d0b19: push   rbx
    0x21d0b1a: sub    rsp,0x108
    0x21d0b21: mov    r15,r9
    0x21d0b24: mov    ebx,r8d
    0x21d0b27: mov    ebp,ecx
    0x21d0b29: mov    r12,rdx
    0x21d0b2c: mov    r13d,esi
    0x21d0b2f: mov    r14,rdi
    0x21d0b32: cmp    ebp,ebx
    0x21d0b34: jge    21d0b4d
    0x21d0b36: mov    rdi,r15
    0x21d0b39: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21d0b3e: mov    rdi,rax
    0x21d0b41: mov    esi,r13d
    0x21d0b44: call   1fb94d8 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const@plt>
    0x21d0b49: test   al,al
    0x21d0b4b: je     21d0b61
    0x21d0b4d: mov    rsi,QWORD PTR [rip+0x193b834]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d0b54: mov    rdi,r14
    0x21d0b57: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0b5c: jmp    21d0c98
    0x21d0b61: mov    rdi,rsp
    0x21d0b64: xor    esi,esi
    0x21d0b66: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0b6b: lea    rdi,[rsp+0x28]
    0x21d0b70: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d0b75: mov    QWORD PTR [rsp+0xa8],r15
    0x21d0b7d: mov    DWORD PTR [rsp+0xdc],ebp
    0x21d0b84: mov    DWORD PTR [rsp+0xe0],ebx
    0x21d0b8b: mov    rdi,r12
    0x21d0b8e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d0b93: movss  DWORD PTR [rsp+0xe4],xmm0
    0x21d0b9c: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x21d0ba1: mov    rdi,rax
    0x21d0ba4: mov    esi,r13d
    0x21d0ba7: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x21d0bac: mov    rbx,rax
    0x21d0baf: call   1f5c3d0 <GameCore::Definitions::GetPolicy_XP1Definitions()@plt>
    0x21d0bb4: mov    rbp,rax
    0x21d0bb7: mov    rdi,rbx
    0x21d0bba: call   1fb63d0 <GameCore::Definition::Policy::GetPolicyTypeHash() const@plt>
    0x21d0bbf: mov    rdi,rbp
    0x21d0bc2: mov    esi,eax
    0x21d0bc4: call   1ed55c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::Find(unsigned int) const@plt>
    0x21d0bc9: mov    rbx,rax
    0x21d0bcc: test   rbx,rbx
    0x21d0bcf: je     21d0c3e
    0x21d0bd1: mov    rdi,rbx
    0x21d0bd4: call   1e9cf30 <GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const@plt>
    0x21d0bd9: test   al,al
    0x21d0bdb: je     21d0c02
    0x21d0bdd: mov    rdi,r15
    0x21d0be0: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x21d0be5: mov    rdi,rax
    0x21d0be8: call   1e64440 <GameCore::Player::Eras::HasDarkAge() const@plt>
    0x21d0bed: test   al,al
    0x21d0bef: je     21d0c02
    0x21d0bf1: lea    rdi,[rsp+0x10]
    0x21d0bf6: mov    esi,0xfa
    0x21d0bfb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0c00: jmp    21d0c31
    0x21d0c02: mov    rdi,rbx
    0x21d0c05: call   1f86e40 <GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const@plt>
    0x21d0c0a: test   al,al
    0x21d0c0c: je     21d0c3e
    0x21d0c0e: mov    rdi,r15
    0x21d0c11: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x21d0c16: mov    rdi,rax
    0x21d0c19: call   1e4c550 <GameCore::Player::Eras::HasGoldenAge() const@plt>
    0x21d0c1e: test   al,al
    0x21d0c20: je     21d0c3e
    0x21d0c22: lea    rdi,[rsp+0x10]
    0x21d0c27: mov    esi,0xfa
    0x21d0c2c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0c31: mov    rdi,rsp
    0x21d0c34: lea    rsi,[rsp+0x10]
    0x21d0c39: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0c3e: mov    rbx,QWORD PTR [rsp+0x140]
    0x21d0c46: test   rbx,rbx
    0x21d0c49: je     21d0c83
    0x21d0c4b: lea    rdi,[rsp+0x10]
    0x21d0c50: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d0c55: lea    rdi,[rsp+0x8]
    0x21d0c5a: lea    rsi,[rsp+0x28]
    0x21d0c5f: lea    rcx,[rsp+0x10]
    0x21d0c64: mov    rdx,rbx
    0x21d0c67: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d0c6c: mov    rdi,rsp
    0x21d0c6f: lea    rsi,[rsp+0x8]
    0x21d0c74: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0c79: lea    rdi,[rsp+0x10]
    0x21d0c7e: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d0c83: mov    rsi,rsp
    0x21d0c86: mov    rdi,r14
    0x21d0c89: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0c8e: lea    rdi,[rsp+0x28]
    0x21d0c93: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0c98: mov    rax,r14
    0x21d0c9b: add    rsp,0x108
    0x21d0ca2: pop    rbx
    0x21d0ca3: pop    r12
    0x21d0ca5: pop    r13
    0x21d0ca7: pop    r14
    0x21d0ca9: pop    r15
    0x21d0cab: pop    rbp
    0x21d0cac: ret
    0x21d0cad: jmp    21d0cc6
    0x21d0caf: jmp    21d0cc6
    0x21d0cb1: mov    rbx,rax
    0x21d0cb4: lea    rdi,[rsp+0x10]
    0x21d0cb9: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d0cbe: jmp    21d0cc9
    0x21d0cc0: jmp    21d0cc6
    0x21d0cc2: jmp    21d0cc6
    0x21d0cc4: jmp    21d0cc6
    0x21d0cc6: mov    rbx,rax
    0x21d0cc9: lea    rdi,[rsp+0x28]
    0x21d0cce: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0cd3: mov    rdi,rbx
    0x21d0cd6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d0b10);
}

// XP2 pending 0x21d0d00
GameCore::FixedPoint ValueManager::Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x21d0d00: push   rbp
    0x21d0d01: push   r15
    0x21d0d03: push   r14
    0x21d0d05: push   r13
    0x21d0d07: push   r12
    0x21d0d09: push   rbx
    0x21d0d0a: sub    rsp,0x118
    0x21d0d11: mov    r12d,r8d
    0x21d0d14: mov    r13,rcx
    0x21d0d17: mov    r15d,edx
    0x21d0d1a: mov    ebp,esi
    0x21d0d1c: mov    rbx,rdi
    0x21d0d1f: lea    eax,[r15-0x1]
    0x21d0d23: cmp    eax,0x2
    0x21d0d26: jae    21d0d4a
    0x21d0d28: mov    DWORD PTR [rsp+0xc],r9d
    0x21d0d2d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d0d32: mov    rdi,rax
    0x21d0d35: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d0d3a: mov    rdi,rax
    0x21d0d3d: cmp    r15d,0x1
    0x21d0d41: jne    21d0d61
    0x21d0d43: call   1eaa410 <GameCore::AI::GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const@plt>
    0x21d0d48: jmp    21d0d66
    0x21d0d4a: mov    rsi,QWORD PTR [rip+0x193b637]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d0d51: mov    rdi,rbx
    0x21d0d54: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0d59: mov    rax,rbx
    0x21d0d5c: jmp    21d0e78
    0x21d0d61: call   1e6b3d0 <GameCore::AI::GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const@plt>
    0x21d0d66: mov    QWORD PTR [rsp+0x10],rbx
    0x21d0d6b: movsxd rbp,ebp
    0x21d0d6e: mov    rdi,rax
    0x21d0d71: mov    rsi,rbp
    0x21d0d74: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21d0d79: mov    QWORD PTR [rsp+0x18],rax
    0x21d0d7e: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x21d0d83: mov    rdi,rax
    0x21d0d86: mov    esi,ebp
    0x21d0d88: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x21d0d8d: mov    r14,rax
    0x21d0d90: lea    rdi,[rsp+0x38]
    0x21d0d95: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d0d9a: mov    rdi,QWORD PTR [rsp+0x150]
    0x21d0da2: mov    QWORD PTR [rsp+0xb8],rdi
    0x21d0daa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d0daf: mov    DWORD PTR [rsp+0x78],eax
    0x21d0db3: mov    DWORD PTR [rsp+0xec],r12d
    0x21d0dbb: mov    eax,DWORD PTR [rsp+0xc]
    0x21d0dbf: mov    DWORD PTR [rsp+0xf0],eax
    0x21d0dc6: mov    rdi,r13
    0x21d0dc9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d0dce: movss  DWORD PTR [rsp+0xf4],xmm0
    0x21d0dd7: mov    rdi,rsp
    0x21d0dda: xor    esi,esi
    0x21d0ddc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0de1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21d0de6: mov    rdi,rax
    0x21d0de9: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d0dee: mov    rdi,rax
    0x21d0df1: call   1f58e50 <GameCore::AI::GlobalAi::GetCongressSupport() const@plt>
    0x21d0df6: mov    rbp,rax
    0x21d0df9: mov    rdi,r14
    0x21d0dfc: call   1f7edb0 <GameCore::Definition::Resolution::GetAITargetChooserHash() const@plt>
    0x21d0e01: lea    r8,[rsp+0x38]
    0x21d0e06: mov    rdi,rbp
    0x21d0e09: mov    esi,eax
    0x21d0e0b: mov    rdx,QWORD PTR [rsp+0x150]
    0x21d0e13: mov    ecx,r15d
    0x21d0e16: call   1e9f360 <GameCore::AI::CongressSupport::FindTarget(unsigned int, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x21d0e1b: test   al,al
    0x21d0e1d: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d0e22: je     21d0e5e
    0x21d0e24: lea    rdi,[rsp+0x20]
    0x21d0e29: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d0e2e: lea    rdi,[rsp+0x8]
    0x21d0e33: lea    rsi,[rsp+0x38]
    0x21d0e38: lea    rcx,[rsp+0x20]
    0x21d0e3d: mov    rdx,QWORD PTR [rsp+0x18]
    0x21d0e42: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d0e47: mov    rdi,rsp
    0x21d0e4a: lea    rsi,[rsp+0x8]
    0x21d0e4f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0e54: lea    rdi,[rsp+0x20]
    0x21d0e59: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d0e5e: mov    rsi,rsp
    0x21d0e61: mov    rdi,rbx
    0x21d0e64: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0e69: lea    rdi,[rsp+0x38]
    0x21d0e6e: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0e73: mov    rax,QWORD PTR [rsp+0x10]
    0x21d0e78: add    rsp,0x118
    0x21d0e7f: pop    rbx
    0x21d0e80: pop    r12
    0x21d0e82: pop    r13
    0x21d0e84: pop    r14
    0x21d0e86: pop    r15
    0x21d0e88: pop    rbp
    0x21d0e89: ret
    0x21d0e8a: mov    rbx,rax
    0x21d0e8d: lea    rdi,[rsp+0x20]
    0x21d0e92: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d0e97: jmp    21d0ea0
    0x21d0e99: jmp    21d0e9d
    0x21d0e9b: jmp    21d0e9d
    0x21d0e9d: mov    rbx,rax
    0x21d0ea0: lea    rdi,[rsp+0x38]
    0x21d0ea5: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d0eaa: mov    rdi,rbx
    0x21d0ead: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d0d00);
}

// XP2 pending 0x21d0ec0
GameCore::FixedPoint ValueManager::Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    /* XP2 assembly
    0x21d0ec0: push   rbp
    0x21d0ec1: push   r15
    0x21d0ec3: push   r14
    0x21d0ec5: push   r13
    0x21d0ec7: push   r12
    0x21d0ec9: push   rbx
    0x21d0eca: sub    rsp,0x268
    0x21d0ed1: mov    r15,r9
    0x21d0ed4: mov    rbx,rdi
    0x21d0ed7: cmp    ecx,r8d
    0x21d0eda: jle    21d0ef0
    0x21d0edc: mov    rsi,QWORD PTR [rip+0x193b4a5]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d0ee3: mov    rdi,rbx
    0x21d0ee6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d0eeb: jmp    21d20a8
    0x21d0ef0: mov    DWORD PTR [rsp+0x18],ecx
    0x21d0ef4: mov    DWORD PTR [rsp+0x1c],r8d
    0x21d0ef9: mov    QWORD PTR [rsp+0x48],rdx
    0x21d0efe: mov    QWORD PTR [rsp+0xb0],rbx
    0x21d0f06: lea    rbx,[rsp+0x178]
    0x21d0f0e: mov    ebp,esi
    0x21d0f10: mov    esi,0x1
    0x21d0f15: mov    rdi,rbx
    0x21d0f18: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0f1d: mov    rax,QWORD PTR [rip+0x194b00c]        # 3b1bf30 <GameCore::PSEUDOYIELD_TECHNOLOGY-0xe4844>
    0x21d0f24: mov    edx,DWORD PTR [rax]
    0x21d0f26: lea    rdi,[rsp+0x10]
    0x21d0f2b: mov    r8d,0xffffffff
    0x21d0f31: mov    rsi,rbx
    0x21d0f34: mov    rcx,r15
    0x21d0f37: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d0f3c: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21d0f41: mov    rdi,rax
    0x21d0f44: mov    DWORD PTR [rsp+0x54],ebp
    0x21d0f48: mov    esi,ebp
    0x21d0f4a: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x21d0f4f: mov    rbx,rax
    0x21d0f52: mov    rdi,rbx
    0x21d0f55: call   1e56020 <GameCore::Definition::Technology::GetEmbarkUnitReference() const@plt>
    0x21d0f5a: test   rax,rax
    0x21d0f5d: mov    QWORD PTR [rsp+0x40],rbx
    0x21d0f62: je     21d0f8b
    0x21d0f64: lea    rbx,[rsp+0x180]
    0x21d0f6c: mov    esi,0x1
    0x21d0f71: mov    rdi,rbx
    0x21d0f74: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0f79: lea    rdi,[rsp+0x10]
    0x21d0f7e: mov    rsi,rbx
    0x21d0f81: mov    rbx,QWORD PTR [rsp+0x40]
    0x21d0f86: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0f8b: mov    rdi,rbx
    0x21d0f8e: call   1e40b00 <GameCore::Definition::Technology::IsEmbarkAll() const@plt>
    0x21d0f93: test   al,al
    0x21d0f95: je     21d0ffd
    0x21d0f97: lea    rbx,[rsp+0x180]
    0x21d0f9f: mov    esi,0x5
    0x21d0fa4: mov    rdi,rbx
    0x21d0fa7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0fac: lea    rdi,[rsp+0x10]
    0x21d0fb1: mov    rsi,rbx
    0x21d0fb4: mov    rbx,QWORD PTR [rsp+0x40]
    0x21d0fb9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0fbe: mov    rdi,r15
    0x21d0fc1: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x21d0fc6: mov    rdi,rax
    0x21d0fc9: mov    esi,DWORD PTR [rsp+0x54]
    0x21d0fcd: call   1e30ed0 <GameCore::AI::Research::IsFavoredTech(GameCore::TechTypes) const@plt>
    0x21d0fd2: test   al,al
    0x21d0fd4: je     21d0ffd
    0x21d0fd6: lea    rbx,[rsp+0x180]
    0x21d0fde: mov    esi,0x5
    0x21d0fe3: mov    rdi,rbx
    0x21d0fe6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d0feb: lea    rdi,[rsp+0x10]
    0x21d0ff0: mov    rsi,rbx
    0x21d0ff3: mov    rbx,QWORD PTR [rsp+0x40]
    0x21d0ff8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d0ffd: mov    rdi,rbx
    0x21d1000: call   1ed10c0 <GameCore::Definition::Technology::GetEraReference() const@plt>
    0x21d1005: test   rax,rax
    0x21d1008: je     21d101e
    0x21d100a: mov    rdi,rbx
    0x21d100d: call   1ed10c0 <GameCore::Definition::Technology::GetEraReference() const@plt>
    0x21d1012: mov    rdi,rax
    0x21d1015: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x21d101a: mov    ebx,eax
    0x21d101c: jmp    21d1023
    0x21d101e: mov    ebx,0xffffffff
    0x21d1023: mov    rdi,r15
    0x21d1026: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x21d102b: mov    rdi,rax
    0x21d102e: call   1e76e80 <GameCore::Player::Eras::GetGameEra() const@plt>
    0x21d1033: cmp    ebx,eax
    0x21d1035: mov    QWORD PTR [rsp+0x20],r15
    0x21d103a: jge    21d1064
    0x21d103c: mov    esi,0x1
    0x21d1041: sub    esi,ebx
    0x21d1043: add    esi,eax
    0x21d1045: lea    rbx,[rsp+0x180]
    0x21d104d: mov    rdi,rbx
    0x21d1050: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1055: lea    rdi,[rsp+0x10]
    0x21d105a: mov    rsi,rbx
    0x21d105d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d1062: jmp    21d10c2
    0x21d1064: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21d1069: mov    rbx,rax
    0x21d106c: mov    rdi,r15
    0x21d106f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d1074: mov    rdi,rbx
    0x21d1077: mov    esi,eax
    0x21d1079: call   1ea63a0 <GameCore::Game::Eras::GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes) const@plt>
    0x21d107e: lea    r14,[rsp+0x170]
    0x21d1086: mov    rdi,r14
    0x21d1089: mov    esi,eax
    0x21d108b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1090: mov    rax,QWORD PTR [rip+0x194f621]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21d1097: mov    edx,DWORD PTR [rax]
    0x21d1099: lea    rbx,[rsp+0x180]
    0x21d10a1: mov    r8d,0xffffffff
    0x21d10a7: mov    rdi,rbx
    0x21d10aa: mov    rsi,r14
    0x21d10ad: mov    rcx,r15
    0x21d10b0: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d10b5: lea    rdi,[rsp+0x10]
    0x21d10ba: mov    rsi,rbx
    0x21d10bd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d10c2: lea    r15,[rsp+0x168]
    0x21d10ca: lea    r14,[rsp+0x10]
    0x21d10cf: mov    rdi,r15
    0x21d10d2: mov    rsi,r14
    0x21d10d5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d10da: lea    rbp,[rsp+0x160]
    0x21d10e2: mov    rdi,rbp
    0x21d10e5: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d10ea: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d10ef: lea    rbx,[rsp+0x180]
    0x21d10f7: mov    rdi,rbx
    0x21d10fa: mov    rsi,r15
    0x21d10fd: mov    rdx,rbp
    0x21d1100: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d1104: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d1109: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d110e: mov    rdi,r14
    0x21d1111: mov    rsi,rbx
    0x21d1114: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d1119: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d111e: call   1f66560 <GameCore::Definition::Technology::GetUnitCollection() const@plt>
    0x21d1123: mov    rbp,rax
    0x21d1126: mov    rdi,rbp
    0x21d1129: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x21d112e: mov    r13,rax
    0x21d1131: mov    rdi,rbp
    0x21d1134: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x21d1139: mov    rbp,rax
    0x21d113c: cmp    r13,rbp
    0x21d113f: mov    r14,QWORD PTR [rsp+0x20]
    0x21d1144: je     21d1471
    0x21d114a: lea    r15,[rsp+0x180]
    0x21d1152: lea    r12,[rsp+0x68]
    0x21d1157: mov    QWORD PTR [rsp+0x60],rbp
    0x21d115c: nop    DWORD PTR [rax+0x0]
    0x21d1160: mov    rdi,QWORD PTR [r13+0x0]
    0x21d1164: test   rdi,rdi
    0x21d1167: je     21d1464
    0x21d116d: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21d1172: mov    ebx,eax
    0x21d1174: mov    rdi,r14
    0x21d1177: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d117c: mov    rdi,rax
    0x21d117f: mov    esi,ebx
    0x21d1181: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x21d1186: test   al,al
    0x21d1188: je     21d1464
    0x21d118e: xor    esi,esi
    0x21d1190: lea    rdi,[rsp+0x28]
    0x21d1195: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d119a: mov    rdi,r14
    0x21d119d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21d11a2: mov    rdi,rax
    0x21d11a5: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21d11aa: mov    rbp,rax
    0x21d11ad: mov    rdi,rbp
    0x21d11b0: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21d11b5: mov    QWORD PTR [rsp+0x180],rax
    0x21d11bd: mov    rdi,rbp
    0x21d11c0: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21d11c5: mov    QWORD PTR [rsp+0x68],rax
    0x21d11ca: mov    rdi,r15
    0x21d11cd: mov    rsi,r12
    0x21d11d0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d11d5: test   al,al
    0x21d11d7: mov    DWORD PTR [rsp+0x38],ebx
    0x21d11db: je     21d12fe
    0x21d11e1: mov    DWORD PTR [rsp+0x30],0x0
    0x21d11e9: nop    DWORD PTR [rax+0x0]
    0x21d11f0: mov    rdi,r15
    0x21d11f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21d11f8: mov    rbp,rax
    0x21d11fb: mov    rdi,rbp
    0x21d11fe: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21d1203: mov    rdi,rax
    0x21d1206: mov    esi,ebx
    0x21d1208: call   1eae410 <GameCore::City::BuildQueue::IsValidDomainForUnit(GameCore::UnitTypes) const@plt>
    0x21d120d: test   al,al
    0x21d120f: je     21d129b
    0x21d1215: mov    esi,0x32
    0x21d121a: mov    r14d,ebx
    0x21d121d: lea    rbx,[rsp+0xa8]
    0x21d1225: mov    rdi,rbx
    0x21d1228: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d122d: mov    rdi,rbp
    0x21d1230: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21d1235: lea    rbp,[rsp+0xa0]
    0x21d123d: mov    rdi,rbp
    0x21d1240: mov    rsi,rax
    0x21d1243: mov    edx,r14d
    0x21d1246: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x21d124b: mov    rdi,rbp
    0x21d124e: mov    rsi,rbx
    0x21d1251: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d1256: test   al,al
    0x21d1258: mov    rsi,rbx
    0x21d125b: cmovne rsi,rbp
    0x21d125f: lea    rbp,[rsp+0x58]
    0x21d1264: mov    rdi,rbp
    0x21d1267: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d126c: xor    esi,esi
    0x21d126e: mov    rdi,rbx
    0x21d1271: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1276: mov    rdi,rbp
    0x21d1279: mov    rsi,rbx
    0x21d127c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d1281: test   al,al
    0x21d1283: je     21d1297
    0x21d1285: lea    rdi,[rsp+0x28]
    0x21d128a: mov    rsi,rbp
    0x21d128d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1292: add    DWORD PTR [rsp+0x30],0x1
    0x21d1297: mov    ebx,DWORD PTR [rsp+0x38]
    0x21d129b: mov    rdi,r15
    0x21d129e: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21d12a3: mov    rdi,r15
    0x21d12a6: mov    rsi,r12
    0x21d12a9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d12ae: test   al,al
    0x21d12b0: jne    21d11f0
    0x21d12b6: mov    esi,DWORD PTR [rsp+0x30]
    0x21d12ba: test   esi,esi
    0x21d12bc: jle    21d12fe
    0x21d12be: mov    rdi,r15
    0x21d12c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d12c6: lea    rbp,[rsp+0x28]
    0x21d12cb: mov    rdi,rbp
    0x21d12ce: mov    rsi,r15
    0x21d12d1: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x21d12d6: mov    esi,0xa
    0x21d12db: mov    rdi,r12
    0x21d12de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d12e3: mov    rdi,r15
    0x21d12e6: mov    rsi,rbp
    0x21d12e9: mov    rdx,r12
    0x21d12ec: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d12f1: lea    rdi,[rsp+0x10]
    0x21d12f6: mov    rsi,r15
    0x21d12f9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d12fe: mov    QWORD PTR [rsp+0x30],r13
    0x21d1303: mov    rdi,QWORD PTR [r13+0x0]
    0x21d1307: call   1f508c0 <GameCore::Definition::Unit::GetBaseUnitCollection() const@plt>
    0x21d130c: mov    rbp,rax
    0x21d130f: mov    rdi,rbp
    0x21d1312: call   1e9f190 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::begin() const@plt>
    0x21d1317: mov    r15,rax
    0x21d131a: mov    rdi,rbp
    0x21d131d: call   1e6c9b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::end() const@plt>
    0x21d1322: mov    r12,rax
    0x21d1325: cmp    r15,r12
    0x21d1328: je     21d1448
    0x21d132e: xchg   ax,ax
    0x21d1330: mov    rdi,QWORD PTR [r15]
    0x21d1333: test   rdi,rdi
    0x21d1336: je     21d143b
    0x21d133c: call   1e636e0 <GameCore::Definition::UnitUpgrade::GetUnitReference() const@plt>
    0x21d1341: mov    rdi,rax
    0x21d1344: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21d1349: mov    r14d,eax
    0x21d134c: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d1351: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d1356: mov    rdi,rax
    0x21d1359: mov    esi,r14d
    0x21d135c: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x21d1361: mov    r13d,eax
    0x21d1364: test   r13d,r13d
    0x21d1367: jle    21d143b
    0x21d136d: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21d1372: mov    QWORD PTR [rsp],0x0
    0x21d137a: xor    r8d,r8d
    0x21d137d: mov    r9d,0xffffffff
    0x21d1383: mov    rdi,rax
    0x21d1386: mov    esi,r14d
    0x21d1389: mov    edx,ebx
    0x21d138b: mov    rbx,QWORD PTR [rsp+0x20]
    0x21d1390: mov    rcx,rbx
    0x21d1393: call   1e233c0 <GameCore::Rules::Units::Instance::GetUpgradeCost(GameCore::UnitTypes, GameCore::UnitTypes, GameCore::Player::Instance const*, int, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21d1398: lea    r14,[rsp+0x158]
    0x21d13a0: mov    rdi,r14
    0x21d13a3: mov    esi,eax
    0x21d13a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d13aa: mov    rax,QWORD PTR [rip+0x193b64f]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21d13b1: mov    edx,DWORD PTR [rax]
    0x21d13b3: lea    rbp,[rsp+0x58]
    0x21d13b8: mov    rdi,rbp
    0x21d13bb: mov    rsi,r14
    0x21d13be: mov    rcx,rbx
    0x21d13c1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21d13c6: lea    rbx,[rsp+0x68]
    0x21d13cb: mov    rdi,rbx
    0x21d13ce: lea    rsi,[rsp+0x28]
    0x21d13d3: mov    rdx,rbp
    0x21d13d6: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21d13db: mov    esi,0x14
    0x21d13e0: lea    rbp,[rsp+0xa8]
    0x21d13e8: mov    rdi,rbp
    0x21d13eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d13f0: mov    rdi,rbx
    0x21d13f3: mov    rsi,rbp
    0x21d13f6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d13fb: test   al,al
    0x21d13fd: cmovne rbx,rbp
    0x21d1401: lea    r14,[rsp+0xa0]
    0x21d1409: mov    rdi,r14
    0x21d140c: mov    esi,r13d
    0x21d140f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1414: lea    rbp,[rsp+0x180]
    0x21d141c: mov    rdi,rbp
    0x21d141f: mov    rsi,rbx
    0x21d1422: mov    ebx,DWORD PTR [rsp+0x38]
    0x21d1426: mov    rdx,r14
    0x21d1429: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d142e: lea    rdi,[rsp+0x10]
    0x21d1433: mov    rsi,rbp
    0x21d1436: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d143b: add    r15,0x8
    0x21d143f: cmp    r12,r15
    0x21d1442: jne    21d1330
    0x21d1448: mov    r14,QWORD PTR [rsp+0x20]
    0x21d144d: mov    r13,QWORD PTR [rsp+0x30]
    0x21d1452: mov    rbp,QWORD PTR [rsp+0x60]
    0x21d1457: lea    r15,[rsp+0x180]
    0x21d145f: lea    r12,[rsp+0x68]
    0x21d1464: add    r13,0x8
    0x21d1468: cmp    r13,rbp
    0x21d146b: jne    21d1160
    0x21d1471: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21d1476: mov    rbp,rax
    0x21d1479: mov    rdi,r14
    0x21d147c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d1481: mov    edx,0x2
    0x21d1486: mov    ecx,0x1
    0x21d148b: xor    r8d,r8d
    0x21d148e: mov    rdi,rbp
    0x21d1491: mov    esi,eax
    0x21d1493: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21d1498: test   al,al
    0x21d149a: jne    21d1503
    0x21d149c: mov    rdi,r14
    0x21d149f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d14a4: mov    esi,0x1
    0x21d14a9: mov    edx,0x1
    0x21d14ae: mov    rdi,rax
    0x21d14b1: call   1e242f0 <GameCore::Player::Units::GetCorpsArmyUnlockTech(bool, bool) const@plt>
    0x21d14b6: cmp    eax,DWORD PTR [rsp+0x54]
    0x21d14ba: jne    21d1503
    0x21d14bc: lea    rbx,[rsp+0x150]
    0x21d14c4: mov    esi,0x64
    0x21d14c9: mov    rdi,rbx
    0x21d14cc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d14d1: mov    rax,QWORD PTR [rip+0x19375f0]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21d14d8: mov    edx,DWORD PTR [rax]
    0x21d14da: lea    rbp,[rsp+0x180]
    0x21d14e2: mov    r8d,0xffffffff
    0x21d14e8: mov    rdi,rbp
    0x21d14eb: mov    rsi,rbx
    0x21d14ee: mov    rcx,r14
    0x21d14f1: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d14f6: lea    rdi,[rsp+0x10]
    0x21d14fb: mov    rsi,rbp
    0x21d14fe: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1503: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x21d1508: mov    rbp,rax
    0x21d150b: mov    rdi,r14
    0x21d150e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d1513: xor    ecx,ecx
    0x21d1515: mov    QWORD PTR [rsp+0x30],rcx
    0x21d151a: mov    edx,0x2
    0x21d151f: mov    ecx,0x2
    0x21d1524: xor    r8d,r8d
    0x21d1527: mov    rdi,rbp
    0x21d152a: mov    esi,eax
    0x21d152c: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x21d1531: test   al,al
    0x21d1533: jne    21d1599
    0x21d1535: mov    rdi,r14
    0x21d1538: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d153d: mov    esi,0x1
    0x21d1542: xor    edx,edx
    0x21d1544: mov    rdi,rax
    0x21d1547: call   1e242f0 <GameCore::Player::Units::GetCorpsArmyUnlockTech(bool, bool) const@plt>
    0x21d154c: cmp    eax,DWORD PTR [rsp+0x54]
    0x21d1550: jne    21d1599
    0x21d1552: lea    rbx,[rsp+0x148]
    0x21d155a: mov    esi,0x64
    0x21d155f: mov    rdi,rbx
    0x21d1562: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1567: mov    rax,QWORD PTR [rip+0x193755a]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x21d156e: mov    edx,DWORD PTR [rax]
    0x21d1570: lea    rbp,[rsp+0x180]
    0x21d1578: mov    r8d,0xffffffff
    0x21d157e: mov    rdi,rbp
    0x21d1581: mov    rsi,rbx
    0x21d1584: mov    rcx,r14
    0x21d1587: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d158c: lea    rdi,[rsp+0x10]
    0x21d1591: mov    rsi,rbp
    0x21d1594: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1599: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21d159e: mov    rbp,rax
    0x21d15a1: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d15a6: call   1ef4ea0 <GameCore::Definition::Technology::GetImprovementTourismCollection() const@plt>
    0x21d15ab: mov    rbx,rax
    0x21d15ae: mov    rdi,rbx
    0x21d15b1: call   1f53b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::begin() const@plt>
    0x21d15b6: mov    r13,rax
    0x21d15b9: mov    rdi,rbx
    0x21d15bc: call   1e53bb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::end() const@plt>
    0x21d15c1: mov    QWORD PTR [rsp+0xb8],rax
    0x21d15c9: cmp    r13,rax
    0x21d15cc: je     21d16c0
    0x21d15d2: xor    eax,eax
    0x21d15d4: mov    QWORD PTR [rsp+0x30],rax
    0x21d15d9: nop    DWORD PTR [rax+0x0]
    0x21d15e0: mov    rdi,QWORD PTR [r13+0x0]
    0x21d15e4: test   rdi,rdi
    0x21d15e7: je     21d16a9
    0x21d15ed: call   1e7bb60 <GameCore::Definition::Improvement_Tourism::GetTourismSourceHash() const@plt>
    0x21d15f2: mov    edi,eax
    0x21d15f4: call   1e42a60 <GameCore::Definition::Utility::NameToTourismSourceType(int)@plt>
    0x21d15f9: mov    DWORD PTR [rsp+0x60],eax
    0x21d15fd: mov    rdi,QWORD PTR [r13+0x0]
    0x21d1601: call   1e80d70 <GameCore::Definition::Improvement_Tourism::GetImprovementReference() const@plt>
    0x21d1606: mov    rdi,rax
    0x21d1609: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x21d160e: mov    DWORD PTR [rsp+0x38],eax
    0x21d1612: mov    rdi,r14
    0x21d1615: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x21d161a: mov    rdi,rax
    0x21d161d: call   1f11410 <GameCore::Player::Improvements::GetImprovementPlots() const@plt>
    0x21d1622: mov    rbx,rax
    0x21d1625: mov    rdi,rbx
    0x21d1628: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21d162d: mov    r15,rax
    0x21d1630: mov    rdi,rbx
    0x21d1633: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21d1638: mov    r14,rax
    0x21d163b: cmp    r15,r14
    0x21d163e: je     21d16a9
    0x21d1640: mov    rax,QWORD PTR [rbp+0x0]
    0x21d1644: mov    esi,DWORD PTR [r15]
    0x21d1647: mov    rdi,rbp
    0x21d164a: call   QWORD PTR [rax+0x48]
    0x21d164d: mov    r12,rax
    0x21d1650: test   r12,r12
    0x21d1653: je     21d16a0
    0x21d1655: mov    rdi,r12
    0x21d1658: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21d165d: mov    ebx,eax
    0x21d165f: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d1664: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d1669: cmp    ebx,eax
    0x21d166b: jne    21d16a0
    0x21d166d: mov    rdi,r12
    0x21d1670: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21d1675: cmp    eax,DWORD PTR [rsp+0x38]
    0x21d1679: jne    21d16a0
    0x21d167b: mov    rdi,QWORD PTR [r13+0x0]
    0x21d167f: call   1f5c120 <GameCore::Definition::Improvement_Tourism::GetScalingFactor() const@plt>
    0x21d1684: mov    edi,DWORD PTR [rsp+0x60]
    0x21d1688: mov    rsi,r12
    0x21d168b: mov    edx,eax
    0x21d168d: call   1f37520 <GameCore::City::Culture::GetTourismFromImprovementOnPlot(GameCore::TourismSourceTypes, GameCore::Map::Plot::Instance const*, int)@plt>
    0x21d1692: mov    rcx,QWORD PTR [rsp+0x30]
    0x21d1697: add    ecx,eax
    0x21d1699: mov    QWORD PTR [rsp+0x30],rcx
    0x21d169e: xchg   ax,ax
    0x21d16a0: add    r15,0x4
    0x21d16a4: cmp    r14,r15
    0x21d16a7: jne    21d1640
    0x21d16a9: add    r13,0x8
    0x21d16ad: cmp    r13,QWORD PTR [rsp+0xb8]
    0x21d16b5: mov    r14,QWORD PTR [rsp+0x20]
    0x21d16ba: jne    21d15e0
    0x21d16c0: lea    rbp,[rsp+0x138]
    0x21d16c8: mov    rdi,rbp
    0x21d16cb: mov    rsi,QWORD PTR [rsp+0x30]
    0x21d16d0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d16d5: mov    rax,QWORD PTR [rip+0x194c08c]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x21d16dc: mov    edx,DWORD PTR [rax]
    0x21d16de: lea    r15,[rsp+0x140]
    0x21d16e6: mov    r8d,0xffffffff
    0x21d16ec: mov    rdi,r15
    0x21d16ef: mov    rsi,rbp
    0x21d16f2: mov    rcx,r14
    0x21d16f5: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d16fa: lea    rbx,[rsp+0x130]
    0x21d1702: mov    rdi,rbx
    0x21d1705: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d170a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d170f: lea    rbp,[rsp+0x180]
    0x21d1717: mov    rdi,rbp
    0x21d171a: mov    rsi,r15
    0x21d171d: mov    rdx,rbx
    0x21d1720: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d1724: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d1729: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d172e: lea    rdi,[rsp+0x10]
    0x21d1733: mov    rsi,rbp
    0x21d1736: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d173b: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d1740: call   1f06a70 <GameCore::Definition::Technology::GetBuildingCollectionReference() const@plt>
    0x21d1745: mov    rbp,rax
    0x21d1748: mov    rdi,rbp
    0x21d174b: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x21d1750: mov    rbx,rax
    0x21d1753: mov    rdi,rbp
    0x21d1756: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x21d175b: mov    rbp,rax
    0x21d175e: cmp    rbx,rbp
    0x21d1761: je     21d187e
    0x21d1767: lea    r13,[rsp+0x180]
    0x21d176f: lea    r15,[rsp+0x10]
    0x21d1774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d1780: cmp    QWORD PTR [rbx],0x0
    0x21d1784: je     21d1871
    0x21d178a: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d178f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21d1794: mov    r14,rax
    0x21d1797: mov    rdi,QWORD PTR [rbx]
    0x21d179a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21d179f: mov    rdi,r14
    0x21d17a2: mov    esi,eax
    0x21d17a4: call   1f87190 <GameCore::Player::Cities::CanEverConstruct(GameCore::BuildingTypes) const@plt>
    0x21d17a9: test   al,al
    0x21d17ab: je     21d1871
    0x21d17b1: mov    rdi,QWORD PTR [rbx]
    0x21d17b4: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21d17b9: test   al,al
    0x21d17bb: je     21d1822
    0x21d17bd: lea    r14,[rsp+0x120]
    0x21d17c5: mov    rdi,r14
    0x21d17c8: movss  xmm0,DWORD PTR [rip+0xc2ab84]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21d17d0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d17d5: mov    rax,QWORD PTR [rip+0x19457ac]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x21d17dc: mov    edx,DWORD PTR [rax]
    0x21d17de: mov    r8d,0xffffffff
    0x21d17e4: mov    r12,r15
    0x21d17e7: lea    r15,[rsp+0x128]
    0x21d17ef: mov    rdi,r15
    0x21d17f2: mov    rsi,r14
    0x21d17f5: mov    rcx,QWORD PTR [rsp+0x20]
    0x21d17fa: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d17ff: lea    r14,[rsp+0x118]
    0x21d1807: mov    rdi,r14
    0x21d180a: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d180f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1814: mov    rdi,r13
    0x21d1817: mov    rsi,r15
    0x21d181a: mov    r15,r12
    0x21d181d: mov    rdx,r14
    0x21d1820: jmp    21d1858
    0x21d1822: lea    r14,[rsp+0x110]
    0x21d182a: mov    rdi,r14
    0x21d182d: movss  xmm0,DWORD PTR [rip+0xc2ab1f]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21d1835: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d183a: lea    r12,[rsp+0x108]
    0x21d1842: mov    rdi,r12
    0x21d1845: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d184a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d184f: mov    rdi,r13
    0x21d1852: mov    rsi,r14
    0x21d1855: mov    rdx,r12
    0x21d1858: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d185c: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d1861: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d1866: mov    rdi,r15
    0x21d1869: mov    rsi,r13
    0x21d186c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1871: add    rbx,0x8
    0x21d1875: cmp    rbp,rbx
    0x21d1878: jne    21d1780
    0x21d187e: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d1883: call   1f06520 <GameCore::Definition::Technology::GetDistrictCollectionReference() const@plt>
    0x21d1888: mov    rbp,rax
    0x21d188b: mov    rdi,rbp
    0x21d188e: call   1ef4120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::begin() const@plt>
    0x21d1893: mov    rbx,rax
    0x21d1896: mov    rdi,rbp
    0x21d1899: call   1f67870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::end() const@plt>
    0x21d189e: mov    r15,rax
    0x21d18a1: cmp    rbx,r15
    0x21d18a4: je     21d196a
    0x21d18aa: lea    r12,[rsp+0xf0]
    0x21d18b2: lea    r13,[rsp+0x180]
    0x21d18ba: nop    WORD PTR [rax+rax*1+0x0]
    0x21d18c0: cmp    QWORD PTR [rbx],0x0
    0x21d18c4: je     21d195d
    0x21d18ca: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d18cf: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21d18d4: mov    r14,rax
    0x21d18d7: mov    rdi,QWORD PTR [rbx]
    0x21d18da: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x21d18df: mov    rdi,r14
    0x21d18e2: mov    esi,eax
    0x21d18e4: call   1f79990 <GameCore::Player::Districts::CanEverZone(GameCore::DistrictTypes) const@plt>
    0x21d18e9: test   al,al
    0x21d18eb: je     21d195d
    0x21d18ed: lea    r14,[rsp+0xf8]
    0x21d18f5: mov    rdi,r14
    0x21d18f8: movss  xmm0,DWORD PTR [rip+0xc2aa54]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21d1900: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d1905: mov    rax,QWORD PTR [rip+0x194b994]        # 3b1d2a0 <GameCore::PSEUDOYIELD_DISTRICT-0xe3490>
    0x21d190c: mov    edx,DWORD PTR [rax]
    0x21d190e: mov    r8d,0xffffffff
    0x21d1914: lea    rbp,[rsp+0x100]
    0x21d191c: mov    rdi,rbp
    0x21d191f: mov    rsi,r14
    0x21d1922: mov    rcx,QWORD PTR [rsp+0x20]
    0x21d1927: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d192c: mov    rdi,r12
    0x21d192f: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d1934: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1939: mov    rdi,r13
    0x21d193c: mov    rsi,rbp
    0x21d193f: mov    rdx,r12
    0x21d1942: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d1946: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d194b: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d1950: lea    rdi,[rsp+0x10]
    0x21d1955: mov    rsi,r13
    0x21d1958: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d195d: add    rbx,0x8
    0x21d1961: cmp    r15,rbx
    0x21d1964: jne    21d18c0
    0x21d196a: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d196f: call   1f317a0 <GameCore::Definition::Technology::GetProjectCollection() const@plt>
    0x21d1974: mov    rbp,rax
    0x21d1977: mov    rdi,rbp
    0x21d197a: call   1f59e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::begin() const@plt>
    0x21d197f: mov    rbx,rax
    0x21d1982: mov    rdi,rbp
    0x21d1985: call   1e27b50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::end() const@plt>
    0x21d198a: mov    QWORD PTR [rsp+0x38],rax
    0x21d198f: cmp    rbx,rax
    0x21d1992: je     21d1b7f
    0x21d1998: lea    r15,[rsp+0x68]
    0x21d199d: lea    r12,[rsp+0x180]
    0x21d19a5: lea    r14,[rsp+0x98]
    0x21d19ad: nop    DWORD PTR [rax]
    0x21d19b0: cmp    QWORD PTR [rbx],0x0
    0x21d19b4: je     21d1b70
    0x21d19ba: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d19bf: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21d19c4: mov    r13,rax
    0x21d19c7: mov    rdi,QWORD PTR [rbx]
    0x21d19ca: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21d19cf: mov    rdi,r13
    0x21d19d2: mov    esi,eax
    0x21d19d4: call   1f8a790 <GameCore::AI::GrandStrategic::IsProjectFavored(GameCore::ProjectTypes) const@plt>
    0x21d19d9: movzx  eax,al
    0x21d19dc: lea    esi,[rax+rax*2]
    0x21d19df: add    esi,0x1
    0x21d19e2: mov    rdi,r15
    0x21d19e5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d19ea: mov    rdi,QWORD PTR [rbx]
    0x21d19ed: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21d19f2: test   al,al
    0x21d19f4: je     21d1a83
    0x21d19fa: mov    rdi,r12
    0x21d19fd: mov    rsi,r12
    0x21d1a00: call   21d2110 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::function<GameCore::AI::ValueManager::Value(GameCore::TechTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)::$_5, void>(GameCore::AI::ValueManager::Value(GameCore::TechTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)::$_5)>
    0x21d1a05: xor    esi,esi
    0x21d1a07: mov    rdi,r12
    0x21d1a0a: mov    rdx,rbx
    0x21d1a0d: call   1fb6d60 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::operator()(int, GameCore::Definition::Project const* const&) const@plt>
    0x21d1a12: imul   eax,eax
    0x21d1a15: mov    rdi,r14
    0x21d1a18: mov    esi,eax
    0x21d1a1a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1a1f: mov    rax,QWORD PTR [rip+0x19455ba]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x21d1a26: mov    edx,DWORD PTR [rax]
    0x21d1a28: mov    r8d,0xffffffff
    0x21d1a2e: lea    rdi,[rsp+0x90]
    0x21d1a36: mov    rsi,r14
    0x21d1a39: mov    rcx,QWORD PTR [rsp+0x20]
    0x21d1a3e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d1a43: lea    rbp,[rsp+0x58]
    0x21d1a48: mov    rdi,rbp
    0x21d1a4b: movss  xmm0,DWORD PTR [rip+0xc3937d]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x21d1a53: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d1a58: lea    r14,[rsp+0x28]
    0x21d1a5d: mov    rdi,r14
    0x21d1a60: lea    rsi,[rsp+0x90]
    0x21d1a68: mov    rdx,rbp
    0x21d1a6b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d1a70: mov    rdi,r15
    0x21d1a73: mov    rsi,r14
    0x21d1a76: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d1a7b: mov    rdi,r12
    0x21d1a7e: call   1e28660 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::~function()@plt>
    0x21d1a83: lea    r14,[rsp+0xe8]
    0x21d1a8b: mov    rdi,r14
    0x21d1a8e: mov    rsi,r15
    0x21d1a91: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1a96: lea    rbp,[rsp+0xe0]
    0x21d1a9e: mov    rdi,rbp
    0x21d1aa1: mov    r15,QWORD PTR [rsp+0x48]
    0x21d1aa6: mov    rsi,r15
    0x21d1aa9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1aae: mov    rdi,r12
    0x21d1ab1: mov    rsi,r14
    0x21d1ab4: mov    rdx,rbp
    0x21d1ab7: lea    rbp,[rsp+0x10]
    0x21d1abc: mov    r14d,DWORD PTR [rsp+0x18]
    0x21d1ac1: mov    ecx,r14d
    0x21d1ac4: mov    r13d,DWORD PTR [rsp+0x1c]
    0x21d1ac9: mov    r8d,r13d
    0x21d1acc: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d1ad1: mov    rdi,rbp
    0x21d1ad4: mov    rsi,r12
    0x21d1ad7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1adc: mov    rdi,QWORD PTR [rbx]
    0x21d1adf: call   1f35c00 <GameCore::Definition::Project::GetPrereqResourceReference() const@plt>
    0x21d1ae4: test   rax,rax
    0x21d1ae7: je     21d1b63
    0x21d1ae9: mov    esi,0x1
    0x21d1aee: lea    rbp,[rsp+0x80]
    0x21d1af6: mov    rdi,rbp
    0x21d1af9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1afe: mov    rax,QWORD PTR [rip+0x194444b]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x21d1b05: mov    edx,DWORD PTR [rax]
    0x21d1b07: mov    r8d,0xffffffff
    0x21d1b0d: lea    rbp,[rsp+0x88]
    0x21d1b15: mov    rdi,rbp
    0x21d1b18: lea    rsi,[rsp+0x80]
    0x21d1b20: mov    rcx,QWORD PTR [rsp+0x20]
    0x21d1b25: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d1b2a: lea    rbp,[rsp+0xd8]
    0x21d1b32: mov    rdi,rbp
    0x21d1b35: mov    rsi,r15
    0x21d1b38: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1b3d: mov    rdi,r12
    0x21d1b40: lea    rsi,[rsp+0x88]
    0x21d1b48: mov    rdx,rbp
    0x21d1b4b: mov    ecx,r14d
    0x21d1b4e: mov    r8d,r13d
    0x21d1b51: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d1b56: lea    rdi,[rsp+0x10]
    0x21d1b5b: mov    rsi,r12
    0x21d1b5e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1b63: lea    r15,[rsp+0x68]
    0x21d1b68: lea    r14,[rsp+0x98]
    0x21d1b70: add    rbx,0x8
    0x21d1b74: cmp    QWORD PTR [rsp+0x38],rbx
    0x21d1b79: jne    21d19b0
    0x21d1b7f: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d1b84: call   1ecf160 <GameCore::Definition::Technology::GetImprovementCollection() const@plt>
    0x21d1b89: mov    rbp,rax
    0x21d1b8c: mov    rdi,rbp
    0x21d1b8f: call   1fadc50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::begin() const@plt>
    0x21d1b94: mov    rbx,rax
    0x21d1b97: mov    rdi,rbp
    0x21d1b9a: call   1e20a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::end() const@plt>
    0x21d1b9f: mov    QWORD PTR [rsp+0x60],rax
    0x21d1ba4: cmp    rbx,rax
    0x21d1ba7: mov    r15,QWORD PTR [rsp+0x20]
    0x21d1bac: je     21d1d64
    0x21d1bb2: lea    rbp,[rsp+0x180]
    0x21d1bba: lea    r14,[rsp+0x68]
    0x21d1bbf: nop
    0x21d1bc0: mov    QWORD PTR [rsp+0x30],rbx
    0x21d1bc5: mov    rdi,QWORD PTR [rbx]
    0x21d1bc8: test   rdi,rdi
    0x21d1bcb: je     21d1d50
    0x21d1bd1: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x21d1bd6: mov    ebx,eax
    0x21d1bd8: mov    rdi,r15
    0x21d1bdb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d1be0: mov    edi,ebx
    0x21d1be2: mov    esi,eax
    0x21d1be4: call   1f043e0 <GameCore::Map::Improvement::Builder::CanEverHave(GameCore::ImprovementTypes, GameCore::PlayerTypes)@plt>
    0x21d1be9: test   al,al
    0x21d1beb: je     21d1d50
    0x21d1bf1: mov    rax,QWORD PTR [rsp+0x30]
    0x21d1bf6: mov    rdi,QWORD PTR [rax]
    0x21d1bf9: call   1ed9490 <GameCore::Definition::Improvement::GetValidResources() const@plt>
    0x21d1bfe: mov    rbx,rax
    0x21d1c01: mov    rdi,rbx
    0x21d1c04: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x21d1c09: mov    r13,rax
    0x21d1c0c: mov    rdi,rbx
    0x21d1c0f: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x21d1c14: mov    rbx,rax
    0x21d1c17: cmp    r13,rbx
    0x21d1c1a: je     21d1d50
    0x21d1c20: mov    QWORD PTR [rsp+0x38],rbx
    0x21d1c25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d1c30: mov    rdi,QWORD PTR [r13+0x0]
    0x21d1c34: test   rdi,rdi
    0x21d1c37: je     21d1d35
    0x21d1c3d: call   1f4eef0 <GameCore::Definition::Improvement_ValidResource::GetResourceReference() const@plt>
    0x21d1c42: mov    rdi,rax
    0x21d1c45: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21d1c4a: mov    r12d,eax
    0x21d1c4d: mov    rdi,r15
    0x21d1c50: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21d1c55: mov    rdi,rax
    0x21d1c58: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21d1c5d: mov    r15,rax
    0x21d1c60: mov    rdi,r15
    0x21d1c63: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21d1c68: mov    QWORD PTR [rsp+0x180],rax
    0x21d1c70: mov    rdi,r15
    0x21d1c73: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21d1c78: mov    QWORD PTR [rsp+0x68],rax
    0x21d1c7d: mov    rdi,rbp
    0x21d1c80: mov    rsi,r14
    0x21d1c83: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d1c88: test   al,al
    0x21d1c8a: je     21d1d30
    0x21d1c90: xor    ebx,ebx
    0x21d1c92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d1ca0: mov    rdi,rbp
    0x21d1ca3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21d1ca8: mov    rdi,rax
    0x21d1cab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21d1cb0: mov    rdi,rax
    0x21d1cb3: mov    esi,r12d
    0x21d1cb6: call   1e473b0 <GameCore::AI::CityBuild::NumUnimprovedResources(GameCore::ResourceTypes) const@plt>
    0x21d1cbb: add    ebx,eax
    0x21d1cbd: mov    rdi,rbp
    0x21d1cc0: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21d1cc5: mov    rdi,rbp
    0x21d1cc8: mov    rsi,r14
    0x21d1ccb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d1cd0: test   al,al
    0x21d1cd2: jne    21d1ca0
    0x21d1cd4: test   ebx,ebx
    0x21d1cd6: mov    r15,QWORD PTR [rsp+0x20]
    0x21d1cdb: mov    rbx,QWORD PTR [rsp+0x38]
    0x21d1ce0: jle    21d1d35
    0x21d1ce2: lea    rbx,[rsp+0xd0]
    0x21d1cea: mov    rdi,rbx
    0x21d1ced: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d1cf2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1cf7: mov    eax,DWORD PTR [rsp+0x1c]
    0x21d1cfb: mov    DWORD PTR [rsp],eax
    0x21d1cfe: mov    ecx,0x1
    0x21d1d03: mov    rdi,rbp
    0x21d1d06: mov    rsi,r15
    0x21d1d09: mov    edx,r12d
    0x21d1d0c: mov    r8,rbx
    0x21d1d0f: mov    rbx,QWORD PTR [rsp+0x38]
    0x21d1d14: mov    r9d,DWORD PTR [rsp+0x18]
    0x21d1d19: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x21d1d1e: lea    rdi,[rsp+0x10]
    0x21d1d23: mov    rsi,rbp
    0x21d1d26: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1d2b: jmp    21d1d35
    0x21d1d2d: nop    DWORD PTR [rax]
    0x21d1d30: mov    r15,QWORD PTR [rsp+0x20]
    0x21d1d35: add    r13,0x8
    0x21d1d39: cmp    r13,rbx
    0x21d1d3c: jne    21d1c30
    0x21d1d42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d1d50: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d1d55: add    rbx,0x8
    0x21d1d59: cmp    rbx,QWORD PTR [rsp+0x60]
    0x21d1d5e: jne    21d1bc0
    0x21d1d64: mov    rdi,QWORD PTR [rsp+0x40]
    0x21d1d69: call   1eeda30 <GameCore::Definition::Technology::GetPolicyCollection() const@plt>
    0x21d1d6e: mov    rbx,rax
    0x21d1d71: mov    rdi,rbx
    0x21d1d74: call   1f52360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::GetCount() const@plt>
    0x21d1d79: test   eax,eax
    0x21d1d7b: je     21d1f9b
    0x21d1d81: mov    QWORD PTR [rsp+0x30],rbx
    0x21d1d86: lea    rdi,[rsp+0x180]
    0x21d1d8e: xor    ebp,ebp
    0x21d1d90: xor    esi,esi
    0x21d1d92: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1d97: mov    rdi,r15
    0x21d1d9a: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21d1d9f: mov    rbx,rax
    0x21d1da2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d1da7: mov    rdi,rax
    0x21d1daa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d1daf: mov    rdi,rax
    0x21d1db2: call   1f08330 <GameCore::AI::GlobalAi::GetPolicyModifierAnalyzers() const@plt>
    0x21d1db7: mov    QWORD PTR [rsp+0x38],rax
    0x21d1dbc: mov    rdi,rbx
    0x21d1dbf: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x21d1dc4: test   eax,eax
    0x21d1dc6: jle    21d1e6d
    0x21d1dcc: lea    r12,[rsp+0xc8]
    0x21d1dd4: lea    r13,[rsp+0x68]
    0x21d1dd9: xor    r15d,r15d
    0x21d1ddc: nop    DWORD PTR [rax+0x0]
    0x21d1de0: mov    rdi,rbx
    0x21d1de3: mov    esi,ebp
    0x21d1de5: call   1fb8ab0 <GameCore::Player::Culture::GetSlotPolicy(int) const@plt>
    0x21d1dea: mov    r14d,eax
    0x21d1ded: cmp    r14d,0xffffffff
    0x21d1df1: je     21d1e5a
    0x21d1df3: mov    rdi,r12
    0x21d1df6: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d1dfb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1e00: movsxd rsi,r14d
    0x21d1e03: mov    rdi,QWORD PTR [rsp+0x38]
    0x21d1e08: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d1e0d: mov    QWORD PTR [rsp],rax
    0x21d1e11: mov    rdi,r13
    0x21d1e14: mov    esi,r14d
    0x21d1e17: mov    rdx,r12
    0x21d1e1a: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d1e1e: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d1e23: mov    r9,QWORD PTR [rsp+0x20]
    0x21d1e28: call   1eb1790 <GameCore::AI::ValueManager::Value(GameCore::PolicyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21d1e2d: test   r15b,0x1
    0x21d1e31: je     21d1e47
    0x21d1e33: mov    rdi,r13
    0x21d1e36: lea    rsi,[rsp+0x180]
    0x21d1e3e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d1e43: test   al,al
    0x21d1e45: je     21d1e5a
    0x21d1e47: lea    rdi,[rsp+0x180]
    0x21d1e4f: mov    rsi,r13
    0x21d1e52: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d1e57: mov    r15b,0x1
    0x21d1e5a: add    ebp,0x1
    0x21d1e5d: mov    rdi,rbx
    0x21d1e60: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x21d1e65: cmp    ebp,eax
    0x21d1e67: jl     21d1de0
    0x21d1e6d: lea    rbx,[rsp+0x68]
    0x21d1e72: xor    esi,esi
    0x21d1e74: mov    rdi,rbx
    0x21d1e77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1e7c: lea    rdi,[rsp+0x180]
    0x21d1e84: mov    rsi,rbx
    0x21d1e87: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d1e8c: test   al,al
    0x21d1e8e: je     21d1f96
    0x21d1e94: lea    rdi,[rsp+0x68]
    0x21d1e99: xor    esi,esi
    0x21d1e9b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1ea0: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d1ea5: mov    rdi,rbx
    0x21d1ea8: call   1f618b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::begin() const@plt>
    0x21d1ead: mov    rbp,rax
    0x21d1eb0: mov    rdi,rbx
    0x21d1eb3: call   1edeb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::end() const@plt>
    0x21d1eb8: mov    r15,rax
    0x21d1ebb: cmp    rbp,r15
    0x21d1ebe: je     21d1f4f
    0x21d1ec4: lea    r13,[rsp+0x28]
    0x21d1ec9: nop    DWORD PTR [rax+0x0]
    0x21d1ed0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21d1ed4: test   rdi,rdi
    0x21d1ed7: je     21d1f46
    0x21d1ed9: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x21d1ede: mov    r12d,eax
    0x21d1ee1: lea    r14,[rsp+0xc0]
    0x21d1ee9: mov    rdi,r14
    0x21d1eec: mov    rsi,QWORD PTR [rsp+0x48]
    0x21d1ef1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d1ef6: movsxd rbx,r12d
    0x21d1ef9: mov    rdi,QWORD PTR [rsp+0x38]
    0x21d1efe: mov    rsi,rbx
    0x21d1f01: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d1f06: mov    QWORD PTR [rsp],rax
    0x21d1f0a: mov    rdi,r13
    0x21d1f0d: mov    esi,ebx
    0x21d1f0f: mov    rdx,r14
    0x21d1f12: mov    ecx,DWORD PTR [rsp+0x18]
    0x21d1f16: mov    r8d,DWORD PTR [rsp+0x1c]
    0x21d1f1b: mov    r9,QWORD PTR [rsp+0x20]
    0x21d1f20: call   1eb1790 <GameCore::AI::ValueManager::Value(GameCore::PolicyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21d1f25: lea    rbx,[rsp+0x68]
    0x21d1f2a: mov    rdi,rbx
    0x21d1f2d: mov    rsi,r13
    0x21d1f30: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d1f35: test   al,al
    0x21d1f37: mov    rsi,rbx
    0x21d1f3a: cmovne rsi,r13
    0x21d1f3e: mov    rdi,rbx
    0x21d1f41: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d1f46: add    rbp,0x8
    0x21d1f4a: cmp    r15,rbp
    0x21d1f4d: jne    21d1ed0
    0x21d1f4f: lea    rbx,[rsp+0x28]
    0x21d1f54: lea    rsi,[rsp+0x68]
    0x21d1f59: lea    rdx,[rsp+0x180]
    0x21d1f61: mov    rdi,rbx
    0x21d1f64: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21d1f69: lea    rbp,[rsp+0x58]
    0x21d1f6e: xor    esi,esi
    0x21d1f70: mov    rdi,rbp
    0x21d1f73: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d1f78: mov    rdi,rbx
    0x21d1f7b: mov    rsi,rbp
    0x21d1f7e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d1f83: test   al,al
    0x21d1f85: cmovne rbx,rbp
    0x21d1f89: lea    rdi,[rsp+0x10]
    0x21d1f8e: mov    rsi,rbx
    0x21d1f91: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d1f96: mov    r15,QWORD PTR [rsp+0x20]
    0x21d1f9b: mov    rbx,QWORD PTR [rsp+0x2a0]
    0x21d1fa3: mov    rdi,r15
    0x21d1fa6: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x21d1fab: mov    rdi,rax
    0x21d1fae: call   1ed7e10 <GameCore::AI::Military::GetDesiredTech() const@plt>
    0x21d1fb3: cmp    eax,DWORD PTR [rsp+0x54]
    0x21d1fb7: jne    21d1ff2
    0x21d1fb9: mov    rdi,r15
    0x21d1fbc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d1fc1: mov    rdi,rax
    0x21d1fc4: call   1e7c360 <GameCore::Player::Diplomacy::IsAtWarWithAnyMajorCiv() const@plt>
    0x21d1fc9: test   al,al
    0x21d1fcb: je     21d1ff2
    0x21d1fcd: lea    r14,[rsp+0x180]
    0x21d1fd5: movss  xmm0,DWORD PTR [rip+0xc2a36b]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21d1fdd: mov    rdi,r14
    0x21d1fe0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d1fe5: lea    rdi,[rsp+0x10]
    0x21d1fea: mov    rsi,r14
    0x21d1fed: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d1ff2: lea    rdi,[rsp+0x180]
    0x21d1ffa: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d1fff: mov    eax,DWORD PTR [rsp+0x18]
    0x21d2003: mov    DWORD PTR [rsp+0x234],eax
    0x21d200a: mov    eax,DWORD PTR [rsp+0x1c]
    0x21d200e: mov    DWORD PTR [rsp+0x238],eax
    0x21d2015: mov    rbp,QWORD PTR [rsp+0x48]
    0x21d201a: mov    rdi,rbp
    0x21d201d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d2022: movss  DWORD PTR [rsp+0x23c],xmm0
    0x21d202b: mov    QWORD PTR [rsp+0x200],r15
    0x21d2033: mov    rdi,rbp
    0x21d2036: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d203b: movss  DWORD PTR [rsp+0x23c],xmm0
    0x21d2044: test   rbx,rbx
    0x21d2047: je     21d2086
    0x21d2049: lea    rdi,[rsp+0x68]
    0x21d204e: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d2053: lea    rdi,[rsp+0x28]
    0x21d2058: lea    rsi,[rsp+0x180]
    0x21d2060: lea    rcx,[rsp+0x68]
    0x21d2065: mov    rdx,rbx
    0x21d2068: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d206d: lea    rdi,[rsp+0x10]
    0x21d2072: lea    rsi,[rsp+0x28]
    0x21d2077: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d207c: lea    rdi,[rsp+0x68]
    0x21d2081: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d2086: lea    rsi,[rsp+0x10]
    0x21d208b: mov    rbx,QWORD PTR [rsp+0xb0]
    0x21d2093: mov    rdi,rbx
    0x21d2096: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d209b: lea    rdi,[rsp+0x180]
    0x21d20a3: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d20a8: mov    rax,rbx
    0x21d20ab: add    rsp,0x268
    0x21d20b2: pop    rbx
    0x21d20b3: pop    r12
    0x21d20b5: pop    r13
    0x21d20b7: pop    r14
    0x21d20b9: pop    r15
    0x21d20bb: pop    rbp
    0x21d20bc: ret
    0x21d20bd: mov    rbx,rax
    0x21d20c0: lea    rdi,[rsp+0x68]
    0x21d20c5: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d20ca: jmp    21d20d1
    0x21d20cc: jmp    21d20ce
    0x21d20ce: mov    rbx,rax
    0x21d20d1: lea    rdi,[rsp+0x180]
    0x21d20d9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d20de: mov    rdi,rbx
    0x21d20e1: call   1f76d40 <_Unwind_Resume@plt>
    0x21d20e6: jmp    21d20ea
    0x21d20e8: jmp    21d20ea
    0x21d20ea: mov    rbx,rax
    0x21d20ed: lea    rdi,[rsp+0x180]
    0x21d20f5: call   1e28660 <std::__1::function<int (int, GameCore::Definition::Project const* const&)>::~function()@plt>
    0x21d20fa: mov    rdi,rbx
    0x21d20fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d0ec0);
}

// XP2 pending 0x21d2130
GameCore::FixedPoint ValueManager::Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const ModList * mods) {
    /* XP2 assembly
    0x21d2130: push   rbp
    0x21d2131: push   r15
    0x21d2133: push   r14
    0x21d2135: push   r13
    0x21d2137: push   r12
    0x21d2139: push   rbx
    0x21d213a: sub    rsp,0x178
    0x21d2141: mov    r13,r9
    0x21d2144: mov    ebp,r8d
    0x21d2147: mov    r14d,ecx
    0x21d214a: mov    r15,rdx
    0x21d214d: mov    ebx,esi
    0x21d214f: mov    r12,rdi
    0x21d2152: cmp    r14d,ebp
    0x21d2155: jle    21d216b
    0x21d2157: mov    rsi,QWORD PTR [rip+0x193a22a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d215e: mov    rdi,r12
    0x21d2161: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2166: jmp    21d2205
    0x21d216b: mov    rdi,r13
    0x21d216e: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x21d2173: xor    edx,edx
    0x21d2175: mov    rdi,rax
    0x21d2178: mov    esi,ebx
    0x21d217a: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x21d217f: test   al,al
    0x21d2181: je     21d21fb
    0x21d2183: mov    DWORD PTR [rsp+0x44],ebp
    0x21d2187: mov    QWORD PTR [rsp+0x50],r15
    0x21d218c: mov    DWORD PTR [rsp+0x40],ebx
    0x21d2190: mov    rdi,r13
    0x21d2193: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21d2198: mov    edi,eax
    0x21d219a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d219f: mov    rbp,rax
    0x21d21a2: mov    rdi,rbp
    0x21d21a5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21d21aa: mov    rdi,rax
    0x21d21ad: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x21d21b2: mov    r15,rax
    0x21d21b5: mov    rdi,r13
    0x21d21b8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21d21bd: lea    rdi,[rsp+0x38]
    0x21d21c2: mov    rsi,r15
    0x21d21c5: mov    edx,eax
    0x21d21c7: call   1e20290 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const@plt>
    0x21d21cc: mov    rdi,r13
    0x21d21cf: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21d21d4: mov    ebx,eax
    0x21d21d6: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21d21db: mov    rdi,rax
    0x21d21de: call   1f80620 <GameCore::Game::GlobalParameters::EXPERIENCE_PROMOTE_HEALED() const@plt>
    0x21d21e3: cmp    ebx,eax
    0x21d21e5: mov    QWORD PTR [rsp+0x58],r12
    0x21d21ea: mov    QWORD PTR [rsp+0x48],rbp
    0x21d21ef: jge    21d220d
    0x21d21f1: mov    rdi,r13
    0x21d21f4: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21d21f9: jmp    21d221a
    0x21d21fb: xor    esi,esi
    0x21d21fd: mov    rdi,r12
    0x21d2200: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2205: mov    rax,r12
    0x21d2208: jmp    21d2425
    0x21d220d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21d2212: mov    rdi,rax
    0x21d2215: call   1f80620 <GameCore::Game::GlobalParameters::EXPERIENCE_PROMOTE_HEALED() const@plt>
    0x21d221a: mov    esi,eax
    0x21d221c: lea    rbx,[rsp+0x98]
    0x21d2224: mov    rdi,rbx
    0x21d2227: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d222c: lea    r15,[rsp+0x90]
    0x21d2234: lea    rsi,[rsp+0x38]
    0x21d2239: mov    rdi,r15
    0x21d223c: mov    rdx,rbx
    0x21d223f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d2244: mov    rdi,r13
    0x21d2247: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x21d224c: lea    rbx,[rsp+0x60]
    0x21d2251: mov    rdi,rbx
    0x21d2254: mov    esi,eax
    0x21d2256: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d225b: lea    rbp,[rsp+0x30]
    0x21d2260: mov    rdi,rbp
    0x21d2263: mov    rsi,r15
    0x21d2266: mov    rdx,rbx
    0x21d2269: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21d226e: lea    rbx,[rsp+0x88]
    0x21d2276: mov    rdi,rbx
    0x21d2279: mov    rsi,rbp
    0x21d227c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2281: lea    rbp,[rsp+0x80]
    0x21d2289: mov    rdi,rbp
    0x21d228c: mov    r15,QWORD PTR [rsp+0x50]
    0x21d2291: mov    rsi,r15
    0x21d2294: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2299: lea    rdi,[rsp+0x28]
    0x21d229e: mov    rsi,rbx
    0x21d22a1: mov    rdx,rbp
    0x21d22a4: mov    r12d,DWORD PTR [rsp+0x44]
    0x21d22a9: mov    ecx,r12d
    0x21d22ac: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21d22b1: lea    rdi,[rsp+0x20]
    0x21d22b6: lea    rsi,[rsp+0x30]
    0x21d22bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d22c0: lea    rbx,[rsp+0x78]
    0x21d22c5: mov    rdi,rbx
    0x21d22c8: mov    rsi,r15
    0x21d22cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d22d0: lea    rbp,[rsp+0x98]
    0x21d22d8: mov    rdi,rbp
    0x21d22db: lea    rsi,[rsp+0x20]
    0x21d22e0: mov    rdx,rbx
    0x21d22e3: mov    ecx,r14d
    0x21d22e6: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x21d22eb: lea    rdi,[rsp+0x8]
    0x21d22f0: lea    rsi,[rsp+0x28]
    0x21d22f5: mov    rdx,rbp
    0x21d22f8: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21d22fd: lea    rdi,[rsp+0x98]
    0x21d2305: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d230a: mov    DWORD PTR [rsp+0x14c],r14d
    0x21d2312: mov    DWORD PTR [rsp+0x150],r12d
    0x21d231a: mov    rdi,r15
    0x21d231d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d2322: movss  DWORD PTR [rsp+0x154],xmm0
    0x21d232b: mov    rax,QWORD PTR [rsp+0x48]
    0x21d2330: mov    QWORD PTR [rsp+0x118],rax
    0x21d2338: mov    QWORD PTR [rsp+0x128],r13
    0x21d2340: mov    r14,QWORD PTR [rsp+0x1b0]
    0x21d2348: test   r14,r14
    0x21d234b: mov    rbx,QWORD PTR [rsp+0x58]
    0x21d2350: je     21d2408
    0x21d2356: lea    rdi,[rsp+0x60]
    0x21d235b: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d2360: lea    rdi,[rsp+0x18]
    0x21d2365: lea    rsi,[rsp+0x98]
    0x21d236d: lea    rcx,[rsp+0x60]
    0x21d2372: mov    rdx,r14
    0x21d2375: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d237a: mov    ebp,DWORD PTR [rsp+0x40]
    0x21d237e: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x21d2383: mov    rdi,rax
    0x21d2386: mov    esi,ebp
    0x21d2388: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x21d238d: mov    rdi,rax
    0x21d2390: call   1f886c0 <GameCore::Definition::UnitPromotion::GetLevel() const@plt>
    0x21d2395: lea    esi,[rax+rax*4]
    0x21d2398: lea    rdi,[rsp+0x10]
    0x21d239d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d23a2: lea    rdi,[rsp+0x18]
    0x21d23a7: lea    rsi,[rsp+0x10]
    0x21d23ac: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d23b1: test   al,al
    0x21d23b3: je     21d23cf
    0x21d23b5: mov    rdi,rsp
    0x21d23b8: lea    rsi,[rsp+0x98]
    0x21d23c0: lea    rcx,[rsp+0x60]
    0x21d23c5: mov    rdx,r14
    0x21d23c8: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d23cd: jmp    21d23f1
    0x21d23cf: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x21d23d4: mov    rdi,rax
    0x21d23d7: mov    esi,ebp
    0x21d23d9: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x21d23de: mov    rdi,rax
    0x21d23e1: call   1f886c0 <GameCore::Definition::UnitPromotion::GetLevel() const@plt>
    0x21d23e6: lea    esi,[rax+rax*4]
    0x21d23e9: mov    rdi,rsp
    0x21d23ec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d23f1: lea    rdi,[rsp+0x8]
    0x21d23f6: mov    rsi,rsp
    0x21d23f9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d23fe: lea    rdi,[rsp+0x60]
    0x21d2403: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d2408: lea    rsi,[rsp+0x8]
    0x21d240d: mov    rdi,rbx
    0x21d2410: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2415: lea    rdi,[rsp+0x98]
    0x21d241d: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d2422: mov    rax,rbx
    0x21d2425: add    rsp,0x178
    0x21d242c: pop    rbx
    0x21d242d: pop    r12
    0x21d242f: pop    r13
    0x21d2431: pop    r14
    0x21d2433: pop    r15
    0x21d2435: pop    rbp
    0x21d2436: ret
    0x21d2437: jmp    21d2440
    0x21d2439: jmp    21d243b
    0x21d243b: mov    rbx,rax
    0x21d243e: jmp    21d244d
    0x21d2440: mov    rbx,rax
    0x21d2443: lea    rdi,[rsp+0x60]
    0x21d2448: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d244d: lea    rdi,[rsp+0x98]
    0x21d2455: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d245a: mov    rdi,rbx
    0x21d245d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d2130);
}

// XP2 pending 0x21d2470
GameCore::FixedPoint ValueManager::TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes) {
    /* XP2 assembly
    0x21d2470: push   rbp
    0x21d2471: push   r15
    0x21d2473: push   r14
    0x21d2475: push   r13
    0x21d2477: push   r12
    0x21d2479: push   rbx
    0x21d247a: sub    rsp,0x48
    0x21d247e: mov    r13d,r9d
    0x21d2481: mov    rbx,rsi
    0x21d2484: mov    r14,rdi
    0x21d2487: test   rbx,rbx
    0x21d248a: je     21d261b
    0x21d2490: mov    QWORD PTR [rsp+0x20],rdx
    0x21d2495: mov    DWORD PTR [rsp+0x1c],r8d
    0x21d249a: mov    QWORD PTR [rsp+0x28],rcx
    0x21d249f: mov    rdi,rbx
    0x21d24a2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d24a7: mov    rbp,rax
    0x21d24aa: mov    rdi,rbp
    0x21d24ad: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x21d24b2: mov    QWORD PTR [rsp+0x10],rax
    0x21d24b7: mov    rdi,rbp
    0x21d24ba: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x21d24bf: mov    QWORD PTR [rsp+0x8],rax
    0x21d24c4: lea    rdi,[rsp+0x10]
    0x21d24c9: lea    rsi,[rsp+0x8]
    0x21d24ce: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d24d3: xor    ebp,ebp
    0x21d24d5: test   al,al
    0x21d24d7: je     21d2524
    0x21d24d9: xor    ebp,ebp
    0x21d24db: lea    r12,[rsp+0x10]
    0x21d24e0: lea    r15,[rsp+0x8]
    0x21d24e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d24f0: mov    rdi,r12
    0x21d24f3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21d24f8: mov    rdi,rax
    0x21d24fb: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21d2500: mov    rdi,rax
    0x21d2503: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x21d2508: movzx  eax,al
    0x21d250b: add    ebp,eax
    0x21d250d: mov    rdi,r12
    0x21d2510: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21d2515: mov    rdi,r12
    0x21d2518: mov    rsi,r15
    0x21d251b: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d2520: test   al,al
    0x21d2522: jne    21d24f0
    0x21d2524: mov    rdi,rbx
    0x21d2527: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21d252c: mov    rdi,rax
    0x21d252f: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21d2534: add    eax,r13d
    0x21d2537: cmp    ebp,eax
    0x21d2539: jge    21d261b
    0x21d253f: lea    r15,[rsp+0x10]
    0x21d2544: mov    rdi,r15
    0x21d2547: mov    rsi,rbx
    0x21d254a: call   1e4fb40 <GameCore::AI::ValueManager::GetBestTradeRouteValue(GameCore::Player::Instance const*)@plt>
    0x21d254f: lea    r12,[rsp+0x40]
    0x21d2554: mov    rdi,r12
    0x21d2557: mov    rsi,r15
    0x21d255a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d255f: lea    r13,[rsp+0x38]
    0x21d2564: mov    rdi,r13
    0x21d2567: mov    rsi,QWORD PTR [rsp+0x20]
    0x21d256c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2571: mov    rcx,QWORD PTR [rsp+0x28]
    0x21d2576: lea    r8d,[rcx+0x1e]
    0x21d257a: mov    eax,DWORD PTR [rsp+0x1c]
    0x21d257e: cmp    r8d,eax
    0x21d2581: cmovg  r8d,eax
    0x21d2585: lea    rbp,[rsp+0x8]
    0x21d258a: mov    rdi,rbp
    0x21d258d: mov    rsi,r12
    0x21d2590: mov    rdx,r13
    0x21d2593: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x21d2598: mov    rdi,r15
    0x21d259b: mov    rsi,rbp
    0x21d259e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d25a3: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21d25a8: mov    rbp,rax
    0x21d25ab: mov    rdi,rbx
    0x21d25ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d25b3: mov    rdi,rbp
    0x21d25b6: mov    esi,eax
    0x21d25b8: call   1ec52f0 <GameCore::Game::Eras::GetPlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes) const@plt>
    0x21d25bd: lea    r12,[rsp+0x30]
    0x21d25c2: mov    rdi,r12
    0x21d25c5: mov    esi,eax
    0x21d25c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d25cc: mov    rax,QWORD PTR [rip+0x194e0e5]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x21d25d3: mov    edx,DWORD PTR [rax]
    0x21d25d5: lea    rbp,[rsp+0x8]
    0x21d25da: mov    r8d,0xffffffff
    0x21d25e0: mov    rdi,rbp
    0x21d25e3: mov    rsi,r12
    0x21d25e6: mov    rcx,rbx
    0x21d25e9: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d25ee: mov    rdi,r15
    0x21d25f1: mov    rsi,rbp
    0x21d25f4: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d25f9: lea    rbx,[rsp+0x8]
    0x21d25fe: mov    esi,0x4
    0x21d2603: mov    rdi,rbx
    0x21d2606: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d260b: mov    rdi,r14
    0x21d260e: mov    rsi,r15
    0x21d2611: mov    rdx,rbx
    0x21d2614: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d2619: jmp    21d2625
    0x21d261b: xor    esi,esi
    0x21d261d: mov    rdi,r14
    0x21d2620: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2625: mov    rax,r14
    0x21d2628: add    rsp,0x48
    0x21d262c: pop    rbx
    0x21d262d: pop    r12
    0x21d262f: pop    r13
    0x21d2631: pop    r14
    0x21d2633: pop    r15
    0x21d2635: pop    rbp
    0x21d2636: ret
    */
    ::xp2::unimplemented(0x21d2470);
}

// XP2 pending 0x21d2640
GameCore::FixedPoint ValueManager::AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21d2640: push   rbp
    0x21d2641: push   r15
    0x21d2643: push   r14
    0x21d2645: push   r13
    0x21d2647: push   r12
    0x21d2649: push   rbx
    0x21d264a: sub    rsp,0x48
    0x21d264e: mov    ebx,r8d
    0x21d2651: mov    rbp,rcx
    0x21d2654: mov    r12,rdi
    0x21d2657: xor    esi,esi
    0x21d2659: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d265e: mov    QWORD PTR [rsp+0x18],rbp
    0x21d2663: mov    rdi,rbp
    0x21d2666: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x21d266b: lea    rbp,[rsp+0x40]
    0x21d2670: mov    rdi,rbp
    0x21d2673: mov    QWORD PTR [rsp+0x20],rax
    0x21d2678: mov    rsi,rax
    0x21d267b: mov    DWORD PTR [rsp+0x14],ebx
    0x21d267f: mov    edx,ebx
    0x21d2681: call   1f2ab10 <GameCore::AI::Diplomatic::GetTrustValue(GameCore::PlayerTypes) const@plt>
    0x21d2686: lea    rbx,[rsp+0x38]
    0x21d268b: mov    esi,0x14
    0x21d2690: mov    rdi,rbx
    0x21d2693: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2698: lea    r14,[rsp+0x8]
    0x21d269d: movss  xmm0,DWORD PTR [rip+0xc2b4d3]        # 2dfdb78 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x48>
    0x21d26a5: mov    rdi,r14
    0x21d26a8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d26ad: lea    r15,[rsp+0x28]
    0x21d26b2: mov    rdi,r15
    0x21d26b5: mov    rsi,rbp
    0x21d26b8: mov    rdx,r14
    0x21d26bb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d26c0: lea    r13,[rsp+0x30]
    0x21d26c5: mov    rdi,r13
    0x21d26c8: mov    rsi,r15
    0x21d26cb: mov    rdx,rbx
    0x21d26ce: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d26d3: mov    rdi,r14
    0x21d26d6: mov    rsi,rbx
    0x21d26d9: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21d26de: mov    rdi,r13
    0x21d26e1: mov    rsi,r14
    0x21d26e4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d26e9: test   al,al
    0x21d26eb: cmove  r14,r13
    0x21d26ef: mov    rdi,r13
    0x21d26f2: mov    rsi,r14
    0x21d26f5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d26fa: mov    rdi,rbx
    0x21d26fd: mov    rsi,r13
    0x21d2700: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d2705: test   al,al
    0x21d2707: cmove  rbx,r13
    0x21d270b: mov    rdi,r13
    0x21d270e: mov    rsi,rbx
    0x21d2711: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d2716: mov    rdi,r12
    0x21d2719: mov    rsi,r13
    0x21d271c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d2721: lea    rbx,[rsp+0x8]
    0x21d2726: xor    esi,esi
    0x21d2728: mov    rdi,rbx
    0x21d272b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2730: mov    rdi,r12
    0x21d2733: mov    rsi,rbx
    0x21d2736: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d273b: test   al,al
    0x21d273d: je     21d2848
    0x21d2743: mov    r14,r12
    0x21d2746: mov    rbp,QWORD PTR [rsp+0x18]
    0x21d274b: mov    rdi,rbp
    0x21d274e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2753: mov    rdi,rax
    0x21d2756: call   1e02810 <GameCore::Player::Diplomacy::GetNumAlliances() const@plt>
    0x21d275b: mov    DWORD PTR [rsp+0x10],eax
    0x21d275f: mov    rdi,rbp
    0x21d2762: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2767: mov    rdi,rax
    0x21d276a: mov    ebx,DWORD PTR [rsp+0x14]
    0x21d276e: mov    esi,ebx
    0x21d2770: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x21d2775: mov    r12d,eax
    0x21d2778: mov    rdi,rbp
    0x21d277b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d2780: mov    r15,QWORD PTR [rsp+0x20]
    0x21d2785: mov    rdi,r15
    0x21d2788: mov    esi,eax
    0x21d278a: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x21d278f: mov    r13d,eax
    0x21d2792: mov    rdi,r15
    0x21d2795: mov    esi,ebx
    0x21d2797: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x21d279c: mov    ebx,eax
    0x21d279e: cmp    r13d,0x2
    0x21d27a2: jl     21d27eb
    0x21d27a4: mov    rdi,r15
    0x21d27a7: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x21d27ac: cdqe
    0x21d27ae: imul   rax,rax,0x55555556
    0x21d27b5: mov    rcx,rax
    0x21d27b8: shr    rcx,0x3f
    0x21d27bc: shr    rax,0x20
    0x21d27c0: add    eax,ecx
    0x21d27c2: cmp    DWORD PTR [rsp+0x10],eax
    0x21d27c6: jge    21d27eb
    0x21d27c8: mov    ebp,r12d
    0x21d27cb: lea    r12,[rsp+0x8]
    0x21d27d0: mov    esi,0x2
    0x21d27d5: mov    rdi,r12
    0x21d27d8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d27dd: mov    rdi,r14
    0x21d27e0: mov    rsi,r12
    0x21d27e3: mov    r12d,ebp
    0x21d27e6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d27eb: cmp    r12d,0x2
    0x21d27ef: jl     21d280a
    0x21d27f1: cmp    r13d,ebx
    0x21d27f4: jle    21d280a
    0x21d27f6: lea    rbx,[rsp+0x8]
    0x21d27fb: mov    esi,0x2
    0x21d2800: mov    rdi,rbx
    0x21d2803: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2808: jmp    21d283a
    0x21d280a: mov    rdi,r15
    0x21d280d: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x21d2812: cvtsi2ss xmm0,eax
    0x21d2816: sub    r13d,ebx
    0x21d2819: mov    eax,r13d
    0x21d281c: neg    eax
    0x21d281e: cmovl  eax,r13d
    0x21d2822: add    eax,0x3
    0x21d2825: cvtsi2ss xmm1,eax
    0x21d2829: divss  xmm0,xmm1
    0x21d282d: lea    rbx,[rsp+0x8]
    0x21d2832: mov    rdi,rbx
    0x21d2835: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d283a: mov    r12,r14
    0x21d283d: mov    rdi,r12
    0x21d2840: mov    rsi,rbx
    0x21d2843: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2848: mov    rax,r12
    0x21d284b: add    rsp,0x48
    0x21d284f: pop    rbx
    0x21d2850: pop    r12
    0x21d2852: pop    r13
    0x21d2854: pop    r14
    0x21d2856: pop    r15
    0x21d2858: pop    rbp
    0x21d2859: ret
    */
    ::xp2::unimplemented(0x21d2640);
}

// XP2 pending 0x21d2860
GameCore::FixedPoint ValueManager::AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ModList * mods) {
    /* XP2 assembly
    0x21d2860: push   rbp
    0x21d2861: push   r15
    0x21d2863: push   r14
    0x21d2865: push   r13
    0x21d2867: push   r12
    0x21d2869: push   rbx
    0x21d286a: sub    rsp,0x108
    0x21d2871: mov    r12d,r9d
    0x21d2874: mov    rbx,r8
    0x21d2877: mov    ebp,ecx
    0x21d2879: mov    r13,rdx
    0x21d287c: mov    r15,rdi
    0x21d287f: mov    r14,QWORD PTR [rsp+0x140]
    0x21d2887: xor    esi,esi
    0x21d2889: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d288e: lea    rdi,[rsp+0x28]
    0x21d2893: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d2898: mov    DWORD PTR [rsp+0xdc],ebp
    0x21d289f: mov    DWORD PTR [rsp+0xe0],0x1e
    0x21d28aa: mov    QWORD PTR [rsp+0xa8],rbx
    0x21d28b2: mov    DWORD PTR [rsp+0x68],r12d
    0x21d28b7: mov    rdi,r13
    0x21d28ba: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d28bf: movss  DWORD PTR [rsp+0xe4],xmm0
    0x21d28c8: test   r14,r14
    0x21d28cb: je     21d2905
    0x21d28cd: lea    rdi,[rsp+0x10]
    0x21d28d2: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d28d7: lea    rdi,[rsp+0x8]
    0x21d28dc: lea    rsi,[rsp+0x28]
    0x21d28e1: lea    rcx,[rsp+0x10]
    0x21d28e6: mov    rdx,r14
    0x21d28e9: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d28ee: lea    rsi,[rsp+0x8]
    0x21d28f3: mov    rdi,r15
    0x21d28f6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d28fb: lea    rdi,[rsp+0x10]
    0x21d2900: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d2905: lea    rdi,[rsp+0x28]
    0x21d290a: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d290f: mov    rax,r15
    0x21d2912: add    rsp,0x108
    0x21d2919: pop    rbx
    0x21d291a: pop    r12
    0x21d291c: pop    r13
    0x21d291e: pop    r14
    0x21d2920: pop    r15
    0x21d2922: pop    rbp
    0x21d2923: ret
    0x21d2924: mov    rbx,rax
    0x21d2927: lea    rdi,[rsp+0x10]
    0x21d292c: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d2931: jmp    21d2936
    0x21d2933: mov    rbx,rax
    0x21d2936: lea    rdi,[rsp+0x28]
    0x21d293b: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d2940: mov    rdi,rbx
    0x21d2943: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d2860);
}

// XP2 pending 0x21d2950
GameCore::FixedPoint ValueManager::WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21d2950: push   rbp
    0x21d2951: push   r15
    0x21d2953: push   r14
    0x21d2955: push   r13
    0x21d2957: push   r12
    0x21d2959: push   rbx
    0x21d295a: sub    rsp,0x88
    0x21d2961: mov    r12d,r8d
    0x21d2964: mov    rbx,rcx
    0x21d2967: mov    QWORD PTR [rsp+0x68],rsi
    0x21d296c: mov    r14,rdi
    0x21d296f: lea    rdi,[rsp+0x8]
    0x21d2974: xor    r13d,r13d
    0x21d2977: xor    esi,esi
    0x21d2979: mov    QWORD PTR [rsp+0x38],rdi
    0x21d297e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2983: mov    QWORD PTR [rsp+0x18],rbx
    0x21d2988: mov    rdi,rbx
    0x21d298b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21d2990: mov    rbp,rax
    0x21d2993: mov    rdi,rbp
    0x21d2996: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21d299b: mov    rbx,rax
    0x21d299e: mov    rdi,rbp
    0x21d29a1: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21d29a6: mov    rbp,rax
    0x21d29a9: cmp    rbx,rbp
    0x21d29ac: mov    QWORD PTR [rsp+0x60],r14
    0x21d29b1: je     21d2ace
    0x21d29b7: sub    rbp,rbx
    0x21d29ba: add    rbx,0x10
    0x21d29be: xor    r13d,r13d
    0x21d29c1: mov    r15,QWORD PTR [rip+0x1949238]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21d29c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21d29d0: mov    rdi,rbx
    0x21d29d3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21d29d8: cmp    eax,r12d
    0x21d29db: jne    21d2ac0
    0x21d29e1: mov    eax,DWORD PTR [rbx-0x10]
    0x21d29e4: cmp    eax,DWORD PTR [r15]
    0x21d29e7: je     21d29f8
    0x21d29e9: mov    rcx,QWORD PTR [rip+0x19355a0]        # 3b07f90 <GameCore::AI::TARGET_NEUTRAL_CIVILIAN-0xf891c>
    0x21d29f0: cmp    eax,DWORD PTR [rcx]
    0x21d29f2: jne    21d2ac0
    0x21d29f8: mov    rdi,rbx
    0x21d29fb: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21d2a00: mov    r14,rax
    0x21d2a03: test   r14,r14
    0x21d2a06: je     21d2ac0
    0x21d2a0c: mov    rdi,r14
    0x21d2a0f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21d2a14: test   al,al
    0x21d2a16: jne    21d2ac0
    0x21d2a1c: mov    rdi,r14
    0x21d2a1f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21d2a24: mov    r14d,eax
    0x21d2a27: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21d2a2c: mov    rdi,rax
    0x21d2a2f: mov    esi,r14d
    0x21d2a32: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21d2a37: mov    rdi,rax
    0x21d2a3a: call   1eaafc0 <GameCore::Definition::Unit::GetCaptureCollection() const@plt>
    0x21d2a3f: mov    r13,rax
    0x21d2a42: mov    rdi,r13
    0x21d2a45: call   1f37ac0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::begin() const@plt>
    0x21d2a4a: mov    r14,rax
    0x21d2a4d: mov    rdi,r13
    0x21d2a50: call   1f57330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::end() const@plt>
    0x21d2a55: mov    r13b,0x1
    0x21d2a58: cmp    r14,rax
    0x21d2a5b: je     21d2ac0
    0x21d2a5d: mov    rdi,QWORD PTR [r14]
    0x21d2a60: call   1e2a210 <GameCore::Definition::UnitCapture::GetBecomeUnitReference() const@plt>
    0x21d2a65: mov    rdi,rax
    0x21d2a68: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21d2a6d: mov    r14d,eax
    0x21d2a70: cmp    r14d,0xffffffff
    0x21d2a74: je     21d2ac0
    0x21d2a76: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2a7b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d2a80: mov    rdi,rax
    0x21d2a83: mov    esi,r14d
    0x21d2a86: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x21d2a8b: lea    r13,[rsp+0x48]
    0x21d2a90: mov    rdi,r13
    0x21d2a93: mov    esi,eax
    0x21d2a95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2a9a: lea    r14,[rsp+0x8]
    0x21d2a9f: mov    rdi,r14
    0x21d2aa2: mov    rsi,r13
    0x21d2aa5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d2aaa: test   al,al
    0x21d2aac: mov    rsi,r14
    0x21d2aaf: cmovne rsi,r13
    0x21d2ab3: mov    r13b,0x1
    0x21d2ab6: mov    rdi,r14
    0x21d2ab9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d2abe: xchg   ax,ax
    0x21d2ac0: add    rbx,0x28
    0x21d2ac4: add    rbp,0xffffffffffffffd8
    0x21d2ac8: jne    21d29d0
    0x21d2ace: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21d2ad3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2ad8: mov    rdi,rax
    0x21d2adb: mov    esi,r12d
    0x21d2ade: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d2ae3: mov    r15,rax
    0x21d2ae6: mov    rbp,QWORD PTR [rsp+0x18]
    0x21d2aeb: mov    rdi,rbp
    0x21d2aee: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21d2af3: mov    rdi,rax
    0x21d2af6: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21d2afb: mov    rbx,rax
    0x21d2afe: mov    rdi,rbp
    0x21d2b01: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21d2b06: mov    rdi,rax
    0x21d2b09: call   1e39fe0 <GameCore::AI::GrandStrategic::GetCityPlanner() const@plt>
    0x21d2b0e: mov    rdi,rax
    0x21d2b11: call   1f10da0 <GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const@plt>
    0x21d2b16: mov    r14d,eax
    0x21d2b19: lea    rdi,[rsp+0x48]
    0x21d2b1e: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d2b23: mov    rdi,rbx
    0x21d2b26: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21d2b2b: mov    rbp,rax
    0x21d2b2e: mov    rdi,rbp
    0x21d2b31: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21d2b36: mov    rbx,rax
    0x21d2b39: mov    QWORD PTR [rsp+0x40],r15
    0x21d2b3e: mov    DWORD PTR [rsp+0x2c],r13d
    0x21d2b43: mov    rdi,rbp
    0x21d2b46: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21d2b4b: mov    rbp,rax
    0x21d2b4e: cmp    rbx,rbp
    0x21d2b51: je     21d2c16
    0x21d2b57: cvtsi2ss xmm0,r14d
    0x21d2b5c: mulss  xmm0,DWORD PTR [rip+0xc2b014]        # 2dfdb78 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x48>
    0x21d2b64: addss  xmm0,DWORD PTR [rip+0xc28100]        # 2dfac6c <_fini+0xc98>
    0x21d2b6c: movss  DWORD PTR [rsp+0x34],xmm0
    0x21d2b72: lea    r15,[rsp+0x20]
    0x21d2b77: lea    r14,[rsp+0x78]
    0x21d2b7c: lea    r13,[rsp+0x70]
    0x21d2b81: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d2b90: mov    rdi,rbx
    0x21d2b93: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21d2b98: cmp    eax,r12d
    0x21d2b9b: jne    21d2c06
    0x21d2b9d: mov    rdi,r15
    0x21d2ba0: mov    rsi,rbx
    0x21d2ba3: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21d2ba8: lea    rdi,[rsp+0x80]
    0x21d2bb0: mov    rsi,QWORD PTR [rsp+0x68]
    0x21d2bb5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d2bba: xor    r8d,r8d
    0x21d2bbd: mov    r9d,0x1
    0x21d2bc3: mov    rdi,r14
    0x21d2bc6: mov    rsi,r15
    0x21d2bc9: mov    rcx,QWORD PTR [rsp+0x18]
    0x21d2bce: call   1ed7950 <GameCore::AI::ValueManager::CityCaptureValue(GameCore::Player::CityID const&, FixedPointT<8u>, GameCore::Player::Instance const&, bool, bool)@plt>
    0x21d2bd3: mov    rdi,r13
    0x21d2bd6: movss  xmm0,DWORD PTR [rsp+0x34]
    0x21d2bdc: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2be1: lea    rdi,[rsp+0x10]
    0x21d2be6: mov    rsi,r14
    0x21d2be9: mov    rdx,r13
    0x21d2bec: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21d2bf1: lea    rdi,[rsp+0x48]
    0x21d2bf6: lea    rsi,[rsp+0x10]
    0x21d2bfb: call   1eeff50 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::push_back(FixedPointT<8u>&&)@plt>
    0x21d2c00: mov    al,0x1
    0x21d2c02: mov    DWORD PTR [rsp+0x2c],eax
    0x21d2c06: add    rbx,0xe0
    0x21d2c0d: cmp    rbp,rbx
    0x21d2c10: jne    21d2b90
    0x21d2c16: lea    rbx,[rsp+0x48]
    0x21d2c1b: mov    rdi,rbx
    0x21d2c1e: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21d2c23: mov    rbp,rax
    0x21d2c26: mov    rdi,rbx
    0x21d2c29: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21d2c2e: mov    rdi,rbp
    0x21d2c31: mov    rsi,rax
    0x21d2c34: call   1e7aa10 <void ASL::StdLib::Sort::sort<FixedPointT<8u>*>(FixedPointT<8u>*, FixedPointT<8u>*)@plt>
    0x21d2c39: lea    r14,[rsp+0x48]
    0x21d2c3e: mov    rdi,r14
    0x21d2c41: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21d2c46: mov    ebx,eax
    0x21d2c48: mov    rdi,r14
    0x21d2c4b: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21d2c50: mov    rbp,rax
    0x21d2c53: mov    rdi,r14
    0x21d2c56: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21d2c5b: mov    r14,rax
    0x21d2c5e: cmp    rbp,r14
    0x21d2c61: je     21d2cba
    0x21d2c63: add    ebx,0x1
    0x21d2c66: lea    r15,[rsp+0x20]
    0x21d2c6b: lea    r13,[rsp+0x10]
    0x21d2c70: xor    esi,esi
    0x21d2c72: mov    rdi,r15
    0x21d2c75: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2c7a: mov    rdi,rbp
    0x21d2c7d: mov    rsi,r15
    0x21d2c80: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x21d2c85: test   al,al
    0x21d2c87: je     21d2cae
    0x21d2c89: mov    rdi,r13
    0x21d2c8c: mov    esi,ebx
    0x21d2c8e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2c93: mov    rdi,r15
    0x21d2c96: mov    rsi,rbp
    0x21d2c99: mov    rdx,r13
    0x21d2c9c: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21d2ca1: lea    rdi,[rsp+0x8]
    0x21d2ca6: mov    rsi,r15
    0x21d2ca9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d2cae: add    ebx,0xffffffff
    0x21d2cb1: add    rbp,0x4
    0x21d2cb5: cmp    r14,rbp
    0x21d2cb8: jne    21d2c70
    0x21d2cba: mov    rbx,QWORD PTR [rsp+0x40]
    0x21d2cbf: mov    rdi,rbx
    0x21d2cc2: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21d2cc7: test   al,al
    0x21d2cc9: je     21d2dd6
    0x21d2ccf: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2cd4: mov    rdi,rax
    0x21d2cd7: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21d2cdc: mov    rbp,rax
    0x21d2cdf: mov    rdi,rbp
    0x21d2ce2: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d2ce7: mov    rbx,rax
    0x21d2cea: mov    rdi,rbp
    0x21d2ced: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d2cf2: mov    rbp,rax
    0x21d2cf5: cmp    rbx,rbp
    0x21d2cf8: je     21d2d51
    0x21d2cfa: lea    r14,[rsp+0x20]
    0x21d2cff: lea    r15,[rsp+0x8]
    0x21d2d04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d2d10: cmp    DWORD PTR [rbx],r12d
    0x21d2d13: je     21d2d48
    0x21d2d15: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2d1a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2d1f: mov    esi,DWORD PTR [rbx]
    0x21d2d21: mov    rdi,rax
    0x21d2d24: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d2d29: test   al,al
    0x21d2d2b: je     21d2d48
    0x21d2d2d: mov    rdi,r14
    0x21d2d30: movss  xmm0,DWORD PTR [rip+0xc2961c]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21d2d38: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2d3d: mov    rdi,r15
    0x21d2d40: mov    rsi,r14
    0x21d2d43: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2d48: add    rbx,0x4
    0x21d2d4c: cmp    rbp,rbx
    0x21d2d4f: jne    21d2d10
    0x21d2d51: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2d56: mov    rdi,rax
    0x21d2d59: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x21d2d5e: mov    rbp,rax
    0x21d2d61: mov    rdi,rbp
    0x21d2d64: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d2d69: mov    rbx,rax
    0x21d2d6c: mov    rdi,rbp
    0x21d2d6f: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d2d74: mov    rbp,rax
    0x21d2d77: cmp    rbx,rbp
    0x21d2d7a: je     21d2ee1
    0x21d2d80: lea    r14,[rsp+0x20]
    0x21d2d85: lea    r15,[rsp+0x8]
    0x21d2d8a: nop    WORD PTR [rax+rax*1+0x0]
    0x21d2d90: cmp    DWORD PTR [rbx],r12d
    0x21d2d93: je     21d2dc8
    0x21d2d95: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2d9a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2d9f: mov    esi,DWORD PTR [rbx]
    0x21d2da1: mov    rdi,rax
    0x21d2da4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d2da9: test   al,al
    0x21d2dab: je     21d2dc8
    0x21d2dad: mov    rdi,r14
    0x21d2db0: movss  xmm0,DWORD PTR [rip+0xc295a0]        # 2dfc358 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa8>
    0x21d2db8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2dbd: mov    rdi,r15
    0x21d2dc0: mov    rsi,r14
    0x21d2dc3: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2dc8: add    rbx,0x4
    0x21d2dcc: cmp    rbp,rbx
    0x21d2dcf: jne    21d2d90
    0x21d2dd1: jmp    21d2ee1
    0x21d2dd6: mov    rdi,rbx
    0x21d2dd9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21d2dde: test   al,al
    0x21d2de0: jne    21d2ee1
    0x21d2de6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2deb: mov    rdi,rax
    0x21d2dee: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21d2df3: mov    rbp,rax
    0x21d2df6: mov    rdi,rbp
    0x21d2df9: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d2dfe: mov    rbx,rax
    0x21d2e01: mov    rdi,rbp
    0x21d2e04: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d2e09: mov    rbp,rax
    0x21d2e0c: cmp    rbx,rbp
    0x21d2e0f: je     21d2e61
    0x21d2e11: lea    r14,[rsp+0x20]
    0x21d2e16: lea    r15,[rsp+0x8]
    0x21d2e1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21d2e20: cmp    DWORD PTR [rbx],r12d
    0x21d2e23: je     21d2e58
    0x21d2e25: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2e2a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2e2f: mov    esi,DWORD PTR [rbx]
    0x21d2e31: mov    rdi,rax
    0x21d2e34: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d2e39: test   al,al
    0x21d2e3b: je     21d2e58
    0x21d2e3d: mov    rdi,r14
    0x21d2e40: movss  xmm0,DWORD PTR [rip+0xc37f90]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x21d2e48: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2e4d: mov    rdi,r15
    0x21d2e50: mov    rsi,r14
    0x21d2e53: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2e58: add    rbx,0x4
    0x21d2e5c: cmp    rbp,rbx
    0x21d2e5f: jne    21d2e20
    0x21d2e61: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2e66: mov    rdi,rax
    0x21d2e69: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x21d2e6e: mov    rbp,rax
    0x21d2e71: mov    rdi,rbp
    0x21d2e74: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d2e79: mov    rbx,rax
    0x21d2e7c: mov    rdi,rbp
    0x21d2e7f: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d2e84: mov    rbp,rax
    0x21d2e87: cmp    rbx,rbp
    0x21d2e8a: je     21d2ee1
    0x21d2e8c: lea    r14,[rsp+0x20]
    0x21d2e91: lea    r15,[rsp+0x8]
    0x21d2e96: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d2ea0: cmp    DWORD PTR [rbx],r12d
    0x21d2ea3: je     21d2ed8
    0x21d2ea5: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2eaa: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2eaf: mov    esi,DWORD PTR [rbx]
    0x21d2eb1: mov    rdi,rax
    0x21d2eb4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d2eb9: test   al,al
    0x21d2ebb: je     21d2ed8
    0x21d2ebd: mov    rdi,r14
    0x21d2ec0: movss  xmm0,DWORD PTR [rip+0xc5a370]        # 2e2d238 <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x38>
    0x21d2ec8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2ecd: mov    rdi,r15
    0x21d2ed0: mov    rsi,r14
    0x21d2ed3: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2ed8: add    rbx,0x4
    0x21d2edc: cmp    rbp,rbx
    0x21d2edf: jne    21d2ea0
    0x21d2ee1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d2ee6: mov    rdi,rax
    0x21d2ee9: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x21d2eee: mov    rbx,rax
    0x21d2ef1: mov    rdi,rbx
    0x21d2ef4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d2ef9: mov    rbp,rax
    0x21d2efc: mov    rdi,rbx
    0x21d2eff: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d2f04: mov    r14,rax
    0x21d2f07: cmp    rbp,r14
    0x21d2f0a: mov    r15,QWORD PTR [rsp+0x40]
    0x21d2f0f: je     21d2fbd
    0x21d2f15: lea    r13,[rsp+0x20]
    0x21d2f1a: nop    WORD PTR [rax+rax*1+0x0]
    0x21d2f20: mov    rdi,QWORD PTR [rbp+0x0]
    0x21d2f24: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d2f29: mov    ebx,eax
    0x21d2f2b: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2f30: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d2f35: cmp    ebx,eax
    0x21d2f37: je     21d2fb0
    0x21d2f39: mov    rdi,r15
    0x21d2f3c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d2f41: mov    rbx,rax
    0x21d2f44: mov    rdi,QWORD PTR [rbp+0x0]
    0x21d2f48: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d2f4d: mov    rdi,rbx
    0x21d2f50: mov    esi,eax
    0x21d2f52: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d2f57: test   al,al
    0x21d2f59: je     21d2fb0
    0x21d2f5b: mov    rdi,QWORD PTR [rbp+0x0]
    0x21d2f5f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21d2f64: test   al,al
    0x21d2f66: je     21d2f7a
    0x21d2f68: mov    rdi,r13
    0x21d2f6b: movss  xmm0,DWORD PTR [rip+0xc5f60d]        # 2e32580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x90>
    0x21d2f73: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2f78: jmp    21d2f97
    0x21d2f7a: mov    rdi,QWORD PTR [rbp+0x0]
    0x21d2f7e: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x21d2f83: test   al,al
    0x21d2f85: je     21d2fb0
    0x21d2f87: mov    rdi,r13
    0x21d2f8a: movss  xmm0,DWORD PTR [rip+0xc5c942]        # 2e2f8d4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x24>
    0x21d2f92: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d2f97: lea    rdi,[rsp+0x8]
    0x21d2f9c: mov    rsi,r13
    0x21d2f9f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21d2fa4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d2fb0: add    rbp,0x8
    0x21d2fb4: cmp    r14,rbp
    0x21d2fb7: jne    21d2f20
    0x21d2fbd: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d2fc2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21d2fc7: mov    rdi,rax
    0x21d2fca: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21d2fcf: mov    r14,QWORD PTR [rsp+0x60]
    0x21d2fd4: mov    r15d,DWORD PTR [rsp+0x2c]
    0x21d2fd9: mov    rdi,rax
    0x21d2fdc: mov    esi,r12d
    0x21d2fdf: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x21d2fe4: lea    rdi,[rsp+0x20]
    0x21d2fe9: mov    rsi,rax
    0x21d2fec: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x21d2ff1: lea    rdi,[rsp+0x10]
    0x21d2ff6: xor    esi,esi
    0x21d2ff8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d2ffd: lea    rdi,[rsp+0x20]
    0x21d3002: lea    rsi,[rsp+0x10]
    0x21d3007: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d300c: test   al,al
    0x21d300e: je     21d302f
    0x21d3010: lea    rdi,[rsp+0x20]
    0x21d3015: lea    rsi,[rsp+0x8]
    0x21d301a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d301f: test   al,al
    0x21d3021: je     21d302f
    0x21d3023: lea    rdi,[rsp+0x8]
    0x21d3028: lea    rsi,[rsp+0x20]
    0x21d302d: jmp    21d3099
    0x21d302f: lea    rdi,[rsp+0x10]
    0x21d3034: xor    esi,esi
    0x21d3036: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d303b: lea    rdi,[rsp+0x20]
    0x21d3040: lea    rsi,[rsp+0x10]
    0x21d3045: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d304a: test   al,al
    0x21d304c: je     21d309e
    0x21d304e: lea    rdi,[rsp+0x30]
    0x21d3053: lea    rsi,[rsp+0x20]
    0x21d3058: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x21d305d: lea    rdi,[rsp+0x30]
    0x21d3062: lea    rbx,[rsp+0x8]
    0x21d3067: mov    rsi,rbx
    0x21d306a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21d306f: test   al,al
    0x21d3071: je     21d309e
    0x21d3073: lea    rbp,[rsp+0x10]
    0x21d3078: xor    esi,esi
    0x21d307a: mov    rdi,rbp
    0x21d307d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d3082: mov    rdi,rbp
    0x21d3085: mov    rsi,rbx
    0x21d3088: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d308d: test   al,al
    0x21d308f: cmove  rbp,rbx
    0x21d3093: mov    rdi,rbx
    0x21d3096: mov    rsi,rbp
    0x21d3099: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d309e: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d30a3: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21d30a8: mov    rdi,rax
    0x21d30ab: mov    esi,r12d
    0x21d30ae: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x21d30b3: test   eax,eax
    0x21d30b5: jg     21d30d4
    0x21d30b7: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d30bc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21d30c1: mov    rdi,rax
    0x21d30c4: mov    esi,r12d
    0x21d30c7: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x21d30cc: test   eax,eax
    0x21d30ce: jle    21d3176
    0x21d30d4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d30d9: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x21d30de: mov    rdi,rax
    0x21d30e1: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x21d30e6: test   eax,eax
    0x21d30e8: jne    21d3108
    0x21d30ea: lea    rdi,[rsp+0x10]
    0x21d30ef: mov    esi,0x2710
    0x21d30f4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d30f9: lea    rdi,[rsp+0x8]
    0x21d30fe: lea    rsi,[rsp+0x10]
    0x21d3103: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d3108: lea    rbx,[rsp+0x10]
    0x21d310d: xor    esi,esi
    0x21d310f: mov    rdi,rbx
    0x21d3112: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d3117: lea    rbp,[rsp+0x8]
    0x21d311c: mov    rdi,rbp
    0x21d311f: mov    rsi,rbx
    0x21d3122: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21d3127: test   al,al
    0x21d3129: cmovne rbx,rbp
    0x21d312d: mov    rdi,rbp
    0x21d3130: mov    rsi,rbx
    0x21d3133: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d3138: test   r15b,0x1
    0x21d313c: jne    21d314a
    0x21d313e: mov    rax,QWORD PTR [rip+0x1939243]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x21d3145: mov    QWORD PTR [rsp+0x38],rax
    0x21d314a: mov    rdi,r14
    0x21d314d: mov    rsi,QWORD PTR [rsp+0x38]
    0x21d3152: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d3157: lea    rdi,[rsp+0x48]
    0x21d315c: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d3161: mov    rax,r14
    0x21d3164: add    rsp,0x88
    0x21d316b: pop    rbx
    0x21d316c: pop    r12
    0x21d316e: pop    r13
    0x21d3170: pop    r14
    0x21d3172: pop    r15
    0x21d3174: pop    rbp
    0x21d3175: ret
    0x21d3176: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d317b: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x21d3180: mov    rdi,rax
    0x21d3183: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x21d3188: test   eax,eax
    0x21d318a: jle    21d3138
    0x21d318c: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d3191: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21d3196: mov    rdi,rax
    0x21d3199: mov    esi,r12d
    0x21d319c: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x21d31a1: test   eax,eax
    0x21d31a3: jne    21d3138
    0x21d31a5: lea    rbx,[rsp+0x10]
    0x21d31aa: xor    esi,esi
    0x21d31ac: mov    rdi,rbx
    0x21d31af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d31b4: mov    rdi,rbx
    0x21d31b7: lea    rbp,[rsp+0x8]
    0x21d31bc: mov    rsi,rbp
    0x21d31bf: jmp    21d3122
    0x21d31c4: jmp    21d3200
    0x21d31c6: jmp    21d3200
    0x21d31c8: jmp    21d3200
    0x21d31ca: jmp    21d3200
    0x21d31cc: jmp    21d3200
    0x21d31ce: jmp    21d3200
    0x21d31d0: jmp    21d3200
    0x21d31d2: jmp    21d3200
    0x21d31d4: jmp    21d3200
    0x21d31d6: jmp    21d3200
    0x21d31d8: jmp    21d3200
    0x21d31da: jmp    21d3200
    0x21d31dc: jmp    21d3200
    0x21d31de: jmp    21d3200
    0x21d31e0: jmp    21d3200
    0x21d31e2: jmp    21d3200
    0x21d31e4: jmp    21d3200
    0x21d31e6: jmp    21d3200
    0x21d31e8: jmp    21d3200
    0x21d31ea: jmp    21d3200
    0x21d31ec: jmp    21d3200
    0x21d31ee: jmp    21d3200
    0x21d31f0: jmp    21d3200
    0x21d31f2: jmp    21d3200
    0x21d31f4: jmp    21d3200
    0x21d31f6: jmp    21d3200
    0x21d31f8: jmp    21d3200
    0x21d31fa: jmp    21d3200
    0x21d31fc: jmp    21d3200
    0x21d31fe: jmp    21d3200
    0x21d3200: mov    rbx,rax
    0x21d3203: lea    rdi,[rsp+0x48]
    0x21d3208: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d320d: mov    rdi,rbx
    0x21d3210: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d2950);
}

// XP2 pending 0x21d3220
GameCore::FixedPoint ValueManager::WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21d3220: push   rbp
    0x21d3221: push   r15
    0x21d3223: push   r14
    0x21d3225: push   r13
    0x21d3227: push   r12
    0x21d3229: push   rbx
    0x21d322a: sub    rsp,0x28
    0x21d322e: mov    ebx,r8d
    0x21d3231: mov    rbp,rcx
    0x21d3234: mov    r12,rdi
    0x21d3237: xor    esi,esi
    0x21d3239: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d323e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d3243: mov    rdi,rax
    0x21d3246: mov    esi,ebx
    0x21d3248: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d324d: mov    r14,rax
    0x21d3250: mov    rdi,rbp
    0x21d3253: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21d3258: mov    esi,0xffffffff
    0x21d325d: mov    edx,0x1
    0x21d3262: mov    rdi,rax
    0x21d3265: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21d326a: mov    r15d,eax
    0x21d326d: mov    rdi,r14
    0x21d3270: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21d3275: mov    esi,0xffffffff
    0x21d327a: mov    edx,0x1
    0x21d327f: mov    rdi,rax
    0x21d3282: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21d3287: mov    r13d,eax
    0x21d328a: mov    QWORD PTR [rsp+0x10],rbp
    0x21d328f: mov    rdi,rbp
    0x21d3292: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x21d3297: mov    rdi,rax
    0x21d329a: mov    DWORD PTR [rsp+0x1c],ebx
    0x21d329e: mov    esi,ebx
    0x21d32a0: call   1ea71a0 <GameCore::AI::Military::GetRegionalStrengthOf(GameCore::PlayerTypes) const@plt>
    0x21d32a5: cvtsi2ss xmm0,eax
    0x21d32a9: cvtsi2ss xmm1,r13d
    0x21d32ae: mulss  xmm1,DWORD PTR [rip+0xc279ae]        # 2dfac64 <_fini+0xc90>
    0x21d32b6: ucomiss xmm1,xmm0
    0x21d32b9: jbe    21d32c7
    0x21d32bb: lea    r14,[rsp+0x8]
    0x21d32c0: mov    rdi,r14
    0x21d32c3: mov    esi,eax
    0x21d32c5: jmp    21d32e2
    0x21d32c7: lea    eax,[r13+0x1e]
    0x21d32cb: cmp    eax,r15d
    0x21d32ce: jle    21d32f2
    0x21d32d0: cmp    r15d,r13d
    0x21d32d3: mov    esi,r13d
    0x21d32d6: cmovle esi,r15d
    0x21d32da: lea    r14,[rsp+0x8]
    0x21d32df: mov    rdi,r14
    0x21d32e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d32e7: mov    rdi,r12
    0x21d32ea: mov    rsi,r14
    0x21d32ed: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d32f2: xor    eax,eax
    0x21d32f4: sub    r15d,r13d
    0x21d32f7: setg   al
    0x21d32fa: mov    esi,0x2
    0x21d32ff: sub    esi,eax
    0x21d3301: imul   esi,r15d
    0x21d3305: lea    rbx,[rsp+0x8]
    0x21d330a: mov    rdi,rbx
    0x21d330d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d3312: mov    r13,r12
    0x21d3315: mov    rdi,r12
    0x21d3318: mov    rsi,rbx
    0x21d331b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d3320: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d3325: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d332a: mov    edi,eax
    0x21d332c: call   1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    0x21d3331: mov    rbp,rax
    0x21d3334: mov    rdi,rbp
    0x21d3337: call   1e584a0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::begin() const@plt>
    0x21d333c: mov    rbx,rax
    0x21d333f: mov    rdi,rbp
    0x21d3342: call   1e39ad0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::end() const@plt>
    0x21d3347: mov    QWORD PTR [rsp+0x20],rax
    0x21d334c: cmp    rbx,rax
    0x21d334f: je     21d340f
    0x21d3355: lea    r12,[rsp+0x8]
    0x21d335a: nop    WORD PTR [rax+rax*1+0x0]
    0x21d3360: mov    rbp,QWORD PTR [rbx]
    0x21d3363: test   rbp,rbp
    0x21d3366: je     21d3400
    0x21d336c: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d3371: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d3376: mov    rdi,rbp
    0x21d3379: mov    esi,eax
    0x21d337b: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x21d3380: cmp    eax,DWORD PTR [rsp+0x1c]
    0x21d3384: jne    21d3400
    0x21d3386: mov    rdi,QWORD PTR [rbx]
    0x21d3389: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x21d338e: mov    rbp,rax
    0x21d3391: mov    rdi,rbp
    0x21d3394: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x21d3399: mov    r14,rax
    0x21d339c: mov    rdi,rbp
    0x21d339f: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x21d33a4: mov    r15,rax
    0x21d33a7: cmp    r14,r15
    0x21d33aa: je     21d3400
    0x21d33ac: nop    DWORD PTR [rax+0x0]
    0x21d33b0: mov    rdi,QWORD PTR [r14]
    0x21d33b3: test   rdi,rdi
    0x21d33b6: je     21d33ea
    0x21d33b8: mov    rax,QWORD PTR [rdi]
    0x21d33bb: call   QWORD PTR [rax+0x88]
    0x21d33c1: test   al,al
    0x21d33c3: jne    21d33ea
    0x21d33c5: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d33ca: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x21d33cf: mov    rdx,QWORD PTR [r14]
    0x21d33d2: xor    ecx,ecx
    0x21d33d4: mov    rdi,r12
    0x21d33d7: mov    rsi,rax
    0x21d33da: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x21d33df: mov    rdi,r13
    0x21d33e2: mov    rsi,r12
    0x21d33e5: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d33ea: add    r14,0x8
    0x21d33ee: cmp    r15,r14
    0x21d33f1: jne    21d33b0
    0x21d33f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d3400: add    rbx,0x8
    0x21d3404: cmp    rbx,QWORD PTR [rsp+0x20]
    0x21d3409: jne    21d3360
    0x21d340f: mov    rax,r13
    0x21d3412: add    rsp,0x28
    0x21d3416: pop    rbx
    0x21d3417: pop    r12
    0x21d3419: pop    r13
    0x21d341b: pop    r14
    0x21d341d: pop    r15
    0x21d341f: pop    rbp
    0x21d3420: ret
    */
    ::xp2::unimplemented(0x21d3220);
}

// XP2 pending 0x21d3430
GameCore::FixedPoint ValueManager::WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x21d3430: push   rbp
    0x21d3431: push   r15
    0x21d3433: push   r14
    0x21d3435: push   r13
    0x21d3437: push   r12
    0x21d3439: push   rbx
    0x21d343a: sub    rsp,0x18
    0x21d343e: mov    r13d,r9d
    0x21d3441: mov    r12,r8
    0x21d3444: xor    esi,esi
    0x21d3446: mov    QWORD PTR [rsp+0x8],rdi
    0x21d344b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d3450: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x21d3455: mov    r15,rax
    0x21d3458: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d345d: mov    rdi,rax
    0x21d3460: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21d3465: mov    r14,rax
    0x21d3468: mov    rdi,r14
    0x21d346b: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21d3470: mov    rbp,rax
    0x21d3473: mov    rdi,r14
    0x21d3476: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21d347b: mov    rbx,rax
    0x21d347e: cmp    rbp,rbx
    0x21d3481: je     21d350d
    0x21d3487: nop    WORD PTR [rax+rax*1+0x0]
    0x21d3490: mov    r14d,DWORD PTR [rbp+0x0]
    0x21d3494: mov    rdi,r12
    0x21d3497: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d349c: cmp    r14d,r13d
    0x21d349f: je     21d3504
    0x21d34a1: cmp    r14d,eax
    0x21d34a4: je     21d3504
    0x21d34a6: mov    rdi,r12
    0x21d34a9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d34ae: mov    rdi,r15
    0x21d34b1: mov    esi,eax
    0x21d34b3: mov    edx,r14d
    0x21d34b6: call   1f55760 <GameCore::Game::DiplomaticRelations::HasMet(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x21d34bb: test   al,al
    0x21d34bd: je     21d3504
    0x21d34bf: xor    esi,esi
    0x21d34c1: mov    r14,rsp
    0x21d34c4: mov    rdi,r14
    0x21d34c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d34cc: mov    rax,QWORD PTR [rip+0x194e7cd]        # 3b21ca0 <GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS-0xdeab8>
    0x21d34d3: mov    edx,DWORD PTR [rax]
    0x21d34d5: mov    r14,rbx
    0x21d34d8: mov    rbx,r15
    0x21d34db: lea    r15,[rsp+0x10]
    0x21d34e0: mov    rdi,r15
    0x21d34e3: mov    rsi,rsp
    0x21d34e6: mov    rcx,r12
    0x21d34e9: mov    r8d,r13d
    0x21d34ec: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x21d34f1: mov    rdi,QWORD PTR [rsp+0x8]
    0x21d34f6: mov    rsi,r15
    0x21d34f9: mov    r15,rbx
    0x21d34fc: mov    rbx,r14
    0x21d34ff: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d3504: add    rbp,0x4
    0x21d3508: cmp    rbx,rbp
    0x21d350b: jne    21d3490
    0x21d350d: mov    rax,QWORD PTR [rsp+0x8]
    0x21d3512: add    rsp,0x18
    0x21d3516: pop    rbx
    0x21d3517: pop    r12
    0x21d3519: pop    r13
    0x21d351b: pop    r14
    0x21d351d: pop    r15
    0x21d351f: pop    rbp
    0x21d3520: ret
    */
    ::xp2::unimplemented(0x21d3430);
}

// XP2 pending 0x21d35e0
GameCore::FixedPoint ValueManager::InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const ModList * mods) {
    /* XP2 assembly
    0x21d35e0: push   rbp
    0x21d35e1: push   r15
    0x21d35e3: push   r14
    0x21d35e5: push   r13
    0x21d35e7: push   r12
    0x21d35e9: push   rbx
    0x21d35ea: sub    rsp,0x118
    0x21d35f1: mov    rbp,r9
    0x21d35f4: mov    r13d,r8d
    0x21d35f7: mov    ebx,ecx
    0x21d35f9: mov    QWORD PTR [rsp+0x18],rdx
    0x21d35fe: mov    r15d,esi
    0x21d3601: mov    r12,rdi
    0x21d3604: mov    r14,QWORD PTR [rsp+0x150]
    0x21d360c: mov    rdi,r14
    0x21d360f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d3614: mov    rdi,rbp
    0x21d3617: mov    esi,eax
    0x21d3619: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21d361e: test   al,al
    0x21d3620: je     21d3631
    0x21d3622: xor    esi,esi
    0x21d3624: mov    rdi,r12
    0x21d3627: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d362c: jmp    21d36e0
    0x21d3631: lea    rdi,[rsp+0x8]
    0x21d3636: xor    esi,esi
    0x21d3638: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d363d: lea    rdi,[rsp+0x38]
    0x21d3642: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21d3647: mov    DWORD PTR [rsp+0xec],ebx
    0x21d364e: mov    DWORD PTR [rsp+0xf0],r13d
    0x21d3656: mov    QWORD PTR [rsp+0xb8],rbp
    0x21d365e: mov    rdi,r14
    0x21d3661: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d3666: mov    rbx,QWORD PTR [rsp+0x158]
    0x21d366e: mov    DWORD PTR [rsp+0x78],eax
    0x21d3672: mov    DWORD PTR [rsp+0x40],r15d
    0x21d3677: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d367c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21d3681: movss  DWORD PTR [rsp+0xf4],xmm0
    0x21d368a: test   rbx,rbx
    0x21d368d: je     21d36c9
    0x21d368f: lea    rdi,[rsp+0x20]
    0x21d3694: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d3699: lea    rdi,[rsp+0x10]
    0x21d369e: lea    rsi,[rsp+0x38]
    0x21d36a3: lea    rcx,[rsp+0x20]
    0x21d36a8: mov    rdx,rbx
    0x21d36ab: call   1f800a0 <GameCore::AI::ValueManager::ModifierValue(GameCore::AI::GameModifierAnalysis&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21d36b0: lea    rdi,[rsp+0x8]
    0x21d36b5: lea    rsi,[rsp+0x10]
    0x21d36ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d36bf: lea    rdi,[rsp+0x20]
    0x21d36c4: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d36c9: lea    rsi,[rsp+0x8]
    0x21d36ce: mov    rdi,r12
    0x21d36d1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d36d6: lea    rdi,[rsp+0x38]
    0x21d36db: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d36e0: mov    rax,r12
    0x21d36e3: add    rsp,0x118
    0x21d36ea: pop    rbx
    0x21d36eb: pop    r12
    0x21d36ed: pop    r13
    0x21d36ef: pop    r14
    0x21d36f1: pop    r15
    0x21d36f3: pop    rbp
    0x21d36f4: ret
    0x21d36f5: mov    rbx,rax
    0x21d36f8: lea    rdi,[rsp+0x20]
    0x21d36fd: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d3702: jmp    21d3709
    0x21d3704: jmp    21d3706
    0x21d3706: mov    rbx,rax
    0x21d3709: lea    rdi,[rsp+0x38]
    0x21d370e: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21d3713: mov    rdi,rbx
    0x21d3716: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21d35e0);
}

// XP2 pending 0x21d3720
GameCore::UnitTypes ValueManager::GetBuilderType() {
    /* XP2 assembly
    0x21d3720: mov    edi,0x11d57532
    0x21d3725: jmp    1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    */
    ::xp2::unimplemented(0x21d3720);
}

// XP2 pending 0x21d3750
GameCore::FixedPoint ValueManager::GetBestTradeRouteValue(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21d3750: push   rbx
    0x21d3751: mov    rbx,rdi
    0x21d3754: mov    rdi,rsi
    0x21d3757: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21d375c: mov    rdi,rax
    0x21d375f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21d3764: mov    rdi,rax
    0x21d3767: call   1e88800 <GameCore::AI::CivKnowledge::GetTradeKnowledge() const@plt>
    0x21d376c: mov    rdi,rax
    0x21d376f: call   1f9e520 <GameCore::AI::TradeKnowledge::GetBestTradeCity() const@plt>
    0x21d3774: lea    rsi,[rax+0x58]
    0x21d3778: mov    rdi,rbx
    0x21d377b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d3780: mov    rax,rbx
    0x21d3783: pop    rbx
    0x21d3784: ret
    */
    ::xp2::unimplemented(0x21d3750);
}

// XP2 pending 0x21d3790
GameCore::FixedPoint ValueManager::LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    /* XP2 assembly
    0x21d3790: push   rbp
    0x21d3791: push   r15
    0x21d3793: push   r14
    0x21d3795: push   r13
    0x21d3797: push   r12
    0x21d3799: push   rbx
    0x21d379a: sub    rsp,0x58
    0x21d379e: mov    DWORD PTR [rsp+0x14],r9d
    0x21d37a3: mov    DWORD PTR [rsp+0x10],r8d
    0x21d37a8: mov    QWORD PTR [rsp+0x40],rcx
    0x21d37ad: mov    r14d,edx
    0x21d37b0: mov    rbp,rdi
    0x21d37b3: mov    QWORD PTR [rsp+0x38],rsi
    0x21d37b8: mov    rdi,rsi
    0x21d37bb: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21d37c0: mov    rdi,rax
    0x21d37c3: mov    esi,r14d
    0x21d37c6: call   1eaa4d0 <GameCore::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const@plt>
    0x21d37cb: mov    ebx,eax
    0x21d37cd: xor    esi,esi
    0x21d37cf: mov    QWORD PTR [rsp+0x18],rbp
    0x21d37d4: mov    rdi,rbp
    0x21d37d7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d37dc: test   bl,bl
    0x21d37de: je     21d38e7
    0x21d37e4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21d37e9: mov    rdi,rax
    0x21d37ec: mov    esi,r14d
    0x21d37ef: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21d37f4: mov    rbx,rax
    0x21d37f7: mov    rdi,rbx
    0x21d37fa: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21d37ff: mov    rdi,rax
    0x21d3802: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x21d3807: mov    QWORD PTR [rsp+0x30],rax
    0x21d380c: test   rax,rax
    0x21d380f: je     21d38e7
    0x21d3815: mov    rdi,rbx
    0x21d3818: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21d381d: mov    rbx,rax
    0x21d3820: mov    rdi,rbx
    0x21d3823: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x21d3828: mov    QWORD PTR [rsp+0x28],rax
    0x21d382d: mov    rdi,rbx
    0x21d3830: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x21d3835: mov    QWORD PTR [rsp+0x20],rax
    0x21d383a: lea    rdi,[rsp+0x28]
    0x21d383f: lea    rsi,[rsp+0x20]
    0x21d3844: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d3849: test   al,al
    0x21d384b: je     21d38e7
    0x21d3851: lea    r15,[rsp+0x28]
    0x21d3856: lea    r13,[rsp+0x20]
    0x21d385b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21d3860: mov    rdi,r15
    0x21d3863: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21d3868: mov    r12,rax
    0x21d386b: mov    rdi,r12
    0x21d386e: mov    esi,r14d
    0x21d3871: call   1f3c280 <GameCore::Unit::Instance::CanBeLevied(GameCore::PlayerTypes) const@plt>
    0x21d3876: test   al,al
    0x21d3878: je     21d38cc
    0x21d387a: mov    rdi,r12
    0x21d387d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21d3882: mov    ebx,eax
    0x21d3884: lea    rbp,[rsp+0x48]
    0x21d3889: mov    rdi,rbp
    0x21d388c: mov    rsi,QWORD PTR [rsp+0x40]
    0x21d3891: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d3896: mov    rax,QWORD PTR [rsp+0x30]
    0x21d389b: mov    QWORD PTR [rsp],rax
    0x21d389f: lea    r12,[rsp+0x50]
    0x21d38a4: mov    rdi,r12
    0x21d38a7: mov    esi,ebx
    0x21d38a9: mov    rdx,rbp
    0x21d38ac: mov    ecx,DWORD PTR [rsp+0x10]
    0x21d38b0: mov    r8d,DWORD PTR [rsp+0x14]
    0x21d38b5: mov    r9,QWORD PTR [rsp+0x38]
    0x21d38ba: call   1e8edf0 <GameCore::AI::ValueManager::Value(GameCore::UnitTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x21d38bf: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d38c4: mov    rsi,r12
    0x21d38c7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d38cc: mov    rdi,r15
    0x21d38cf: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21d38d4: mov    rdi,r15
    0x21d38d7: mov    rsi,r13
    0x21d38da: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21d38df: test   al,al
    0x21d38e1: jne    21d3860
    0x21d38e7: mov    rax,QWORD PTR [rsp+0x18]
    0x21d38ec: add    rsp,0x58
    0x21d38f0: pop    rbx
    0x21d38f1: pop    r12
    0x21d38f3: pop    r13
    0x21d38f5: pop    r14
    0x21d38f7: pop    r15
    0x21d38f9: pop    rbp
    0x21d38fa: ret
    */
    ::xp2::unimplemented(0x21d3790);
}

} // namespace GameCore::AI

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27993a0
bool Instance::IsValidFoundLocation() const {
    return cache_variants.m_bValidFoundLocation;
}

// Linux XP2 RVA 0x27f7df0
Instance::Instance() = default;

// Linux XP2 RVA 0x27f7e20
// Linux XP2 RVA 0x27f7e50
Instance::~Instance() = default;

// Linux XP2 RVA 0x27f7e70
bool Instance::IsKindOf(unsigned int uiType) const {
    return uiType == 0x49ec56a8 || Simulation::PlotYield::Plot::IsKindOf(uiType);
}

} // namespace GameCore::Cache::Map::Plot

namespace Simulation::PlotYield {

namespace {
namespace Reflection = GameCore::Map::Plot::Reflection;

void apply_plot(GameCore::Cache::Map::Plot::Instance& dst, const Reflection::Constants1& c, const Reflection::Variants1& v) {
    dst.plot.location = {c.m_iX, c.m_iY};
    dst.terrain = c.m_eTerrainType;
    dst.continent = c.m_eContinentType;
    dst.flow = {c.m_eRiverEFlowDirection, c.m_eRiverSEFlowDirection, c.m_eRiverSWFlowDirection};
    dst.river_count = c.m_iRiverCrossingCount;
    dst.river_crossings = c.m_cRiverCrossing;
    dst.cliff_crossings = c.m_cCliffCrossing;
    dst.rivers = (c.m_bNEOfRiver << 3) | (c.m_bWOfRiver << 1) | (c.m_bNWOfRiver << 2);
    dst.cliffs = (c.m_bNEOfCliff << 3) | (c.m_bWOfCliff << 1) | (c.m_bNWOfCliff << 2);
    dst.river = dst.river_count > 0;
    dst.hills = c.m_bHills;
    dst.rough_feature = c.m_bRoughFeature;
    dst.adjacent_to_land = c.m_bIsAdjacentToLand;
    dst.impassable = c.m_bIsImpassable;
    dst.feature = v.m_eFeatureType;
    dst.layout = v.m_uiFeatureLayoutIndex;
    dst.resource = v.m_eResourceType;
    dst.resource_count = v.m_iResourceNum;
    dst.improvement = v.m_eImprovementType;
    dst.improvement_owner = v.m_eImprovementOwner;
    dst.route = v.m_eRouteType;
    dst.route_era = v.m_eRouteEra;
    dst.appeal = v.m_iPlotAppeal;
    dst.units = v.m_cUnitCount;
    dst.pillaged = v.m_bImprovementPillaged;
    dst.route_pillaged = v.m_bRoutePillaged;
    dst.bridged = v.m_bRouteIsBridgey;
    dst.starting = v.m_bStartingPlot;
    dst.added = v.m_bFeatureAdded;
    dst.feature_volatile = v.m_bIsFeatureVolatile;
}

void snapshot_plot(GameCore::Cache::Map::Plot::Instance& dst, const GameCore::Map::Plot::Instance& source) {
    dst.area = source.GetArea();
    dst.landmass = source.GetLandmass();
    dst.region = source.GetRegion();
    dst.plot.index = source.plot.index;
    Reflection::Constants1 constants{};
    Reflection::Variants1 variants{};
    GameCore::Cache::Map::Plot::Instance::Fill(&source, &constants);
    GameCore::Cache::Map::Plot::Instance::Fill(&source, &variants, false);
    apply_plot(dst, constants, variants);
    GameCore::Cache::Map::Plot::Instance::Fill(&source, &dst.cache_variants);
}

void update_attributes(GameCore::Cache::Map::Plot::Instance& dst, const Reflection::CityAttributes1& data) {
    if (data.IsValid()) {
        dst.EditCityAttributes().Update(data, dst);
    } else {
        dst.ClearCityAttributes();
        dst.owner = -1;
        dst.city_id = UINT32_MAX;
        dst.wonder = -1;
        dst.district = nullptr;
        dst.effects = nullptr;
    }
}
} // namespace

}

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e90
void Instance::Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects) {
    Simulation::PlotYield::snapshot_plot(*this, *pkPlot);
    InitializeCityAttributes();
    Simulation::PlotYield::Reflection::CityAttributes1 data;
    Fill(pkPlot, &data, false);
    Simulation::PlotYield::update_attributes(*this, data);
    cached_properties.reset();
}

// Linux XP2 RVA 0x27f7f40
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData) {
    const auto& e = pkPlot->edges();
    const auto& t = pkPlot->tile();
    *pkData = {std::int16_t(pkPlot->plot.GetX()), std::int16_t(pkPlot->plot.GetY()),
               t.terrain, t.continent, e.flow[0], e.flow[1], e.flow[2], e.river_count,
               e.river_crossings, e.cliff_crossings, e.hills, t.rough_feature,
               e.adjacent_to_land, t.impassable, pkPlot->IsNEOfRiver(), pkPlot->IsWOfRiver(),
               pkPlot->IsNWOfRiver(), pkPlot->IsNEOfCliff(), pkPlot->IsWOfCliff(), pkPlot->IsNWOfCliff()};
}

// Linux XP2 RVA 0x27f8040
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    const GameCore::Map::Plot::Instance snapshot(*pkPlot);
    const auto& fields = *snapshot.CopiedFields();
    const auto& t = fields.tile;
    const auto& yields = pkPlot->terrain.world.build.yields;
    const auto value = yields.GetAppeal(pkPlot->plot);
    // XP2 leaves the valid-found bit in Variants1 alone.
    *pkData = {t.feature, fields.feature.layout, t.resource, fields.resources, t.improvement,
               fields.improvement_owner, fields.route, fields.route_era, std::int16_t(value),
               fields.units, t.pillaged, fields.route_pillaged, fields.bridged, fields.starting,
               pkData->m_bValidFoundLocation, fields.feature.added, t.feature_volatile};
}

// Linux XP2 RVA 0x27f80f0
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) {
    const auto& build = pkPlot->terrain.world.build;
    const auto& t = pkPlot->tile();
    const auto& defs = build.yields.defs;
    Simulation::Movement::Plot movement{};
    int defense = 0;
    if (t.terrain != -1) {
        const auto& terrain = defs.terrains.at(t.terrain);
        movement.terrain_cost = terrain.movement_cost;
        defense = terrain.GetDefenseModifier();
        if (t.feature != -1) {
            const auto& feature = defs.features.at(t.feature);
            movement.feature_change = feature.GetMovementChange();
            defense += feature.GetDefenseModifier();
        }
    }
    using GameCore::Context::Globals;
    movement.city = t.IsCity(defs);
    if (!movement.city && movement.terrain_cost && t.improvement != -1 &&
        Globals::GetContext() && Globals::GetDefinitions()) {
        if (const auto* improvement = GameCore::Definitions::GetImprovementDefinitions().At(t.improvement))
            movement.improvement_change = improvement->GetMovementChange();
    }
    const auto* parameters = movement.city ? Globals::GetParameters() : nullptr;
    // Isolated map fixtures use the same default as GlobalParameters.
    pkData->m_iMovementCost = std::int8_t(movement.GetMovementCost(
        parameters ? parameters->CITY_MOVEMENT_COST() : 1));
    const auto* region = pkPlot->GetRegion();
    pkData->m_bChokepoint = region && region->IsChokepoint(
        build.game.grants.game.GetMap()->GetRegions(), pkPlot->plot.location);
    pkData->m_cWorkerCount = std::int8_t(build.game.GetWorkerCount(pkPlot->plot));
    pkData->m_iDefenseModifier = std::int8_t(defense);
    pkData->m_bValidFoundLocation = build.game.IsValidFoundLocation(-1, pkPlot->plot.location);
    pkData->m_bWorkedOverride = t.IsForcedWorkedState();
}

// Linux XP2 RVA 0x27f81c0
void Instance::Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects) {
    Simulation::PlotYield::snapshot_plot(*this, *pkPlot);
    Simulation::PlotYield::Reflection::CityAttributes1 data;
    Fill(pkPlot, &data, false);
    Simulation::PlotYield::update_attributes(*this, data);
}

// Linux XP2 RVA 0x27f8250
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects) {
    parent->Update(kEventData, *this);
    Simulation::PlotYield::apply_plot(*this, kEventData.m_kConstants, kEventData.m_kVariants);
    plot.index = parent->GetPlotIndex(plot.location);
    cache_variants = kEventData.m_kCacheVariants;
    Simulation::PlotYield::update_attributes(*this, kEventData.m_kCityAttributes);
}

// XP2 pending 0x27f82e0
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f82e0: mov    rax,rsi
    0x27f82e3: mov    esi,DWORD PTR [rax+0x8]
    0x27f82e6: test   esi,esi
    0x27f82e8: je     27f82f8
    0x27f82ea: mov    rdx,QWORD PTR [rax+0x10]
    0x27f82ee: test   rdx,rdx
    0x27f82f1: je     27f82f9
    0x27f82f3: jmp    1ecca60 <GameCore::Cache::Map::Plot::Instance::SetCachedProperties(unsigned int, Data::VariantContainer const&)@plt>
    0x27f82f8: ret
    0x27f82f9: jmp    1f65900 <GameCore::Cache::Map::Plot::Instance::ClearCachedProperties(unsigned int)@plt>
    */
    ::xp2::unimplemented(0x27f82e0);
}

// XP2 pending 0x27f8300
void Instance::SetCachedProperties(unsigned int hKey, const ::Data::VariantContainer & kContainer) {
    /* XP2 assembly
    0x27f8300: push   rbp
    0x27f8301: push   r15
    0x27f8303: push   r14
    0x27f8305: push   rbx
    0x27f8306: sub    rsp,0x18
    0x27f830a: mov    rbp,rdx
    0x27f830d: mov    r14d,esi
    0x27f8310: mov    r15,rdi
    0x27f8313: mov    rbx,QWORD PTR [r15+0x58]
    0x27f8317: test   rbx,rbx
    0x27f831a: jne    27f8335
    0x27f831c: mov    edi,0x48
    0x27f8321: call   1e72570 <operator new(unsigned long)@plt>
    0x27f8326: mov    rbx,rax
    0x27f8329: mov    rdi,rbx
    0x27f832c: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x27f8331: mov    QWORD PTR [r15+0x58],rbx
    0x27f8335: mov    rax,QWORD PTR [rbx]
    0x27f8338: mov    rdi,rbx
    0x27f833b: mov    esi,r14d
    0x27f833e: call   QWORD PTR [rax+0x148]
    0x27f8344: mov    rdi,rsp
    0x27f8347: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x27f834c: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8350: mov    rdi,rbp
    0x27f8353: call   QWORD PTR [rax+0x10]
    0x27f8356: cmp    eax,0x5
    0x27f8359: jne    27f837f
    0x27f835b: mov    rbx,QWORD PTR [r15+0x58]
    0x27f835f: mov    rax,QWORD PTR [rbx]
    0x27f8362: mov    r15,QWORD PTR [rax+0x138]
    0x27f8369: mov    rdi,rbp
    0x27f836c: call   1e97400 <Data::TypedVariantSingle::GetVariant() const@plt>
    0x27f8371: mov    rdi,rbx
    0x27f8374: mov    esi,r14d
    0x27f8377: mov    rdx,rax
    0x27f837a: call   r15
    0x27f837d: jmp    27f83fa
    0x27f837f: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8383: mov    rdi,rbp
    0x27f8386: call   QWORD PTR [rax+0x10]
    0x27f8389: cmp    eax,0x2
    0x27f838c: je     27f83ac
    0x27f838e: mov    rax,QWORD PTR [rbp+0x0]
    0x27f8392: mov    rdi,rbp
    0x27f8395: call   QWORD PTR [rax+0x10]
    0x27f8398: cmp    eax,0x3
    0x27f839b: je     27f83ac
    0x27f839d: mov    rax,QWORD PTR [rbp+0x0]
    0x27f83a1: mov    rdi,rbp
    0x27f83a4: call   QWORD PTR [rax+0x10]
    0x27f83a7: cmp    eax,0x4
    0x27f83aa: jne    27f83fa
    0x27f83ac: mov    rdi,QWORD PTR [r15+0x58]
    0x27f83b0: mov    rax,QWORD PTR [rdi]
    0x27f83b3: call   QWORD PTR [rax+0x20]
    0x27f83b6: mov    rbx,rax
    0x27f83b9: mov    rax,QWORD PTR [rbp+0x0]
    0x27f83bd: mov    rdi,rbp
    0x27f83c0: call   QWORD PTR [rax+0x10]
    0x27f83c3: mov    rsi,rsp
    0x27f83c6: mov    rdi,rbx
    0x27f83c9: mov    edx,eax
    0x27f83cb: call   1f40cc0 <Data::TypedVariantManager::CreateVariantContainer(Data::TypedVariant&, Data::VariantContainerTypes)@plt>
    0x27f83d0: mov    rdi,rsp
    0x27f83d3: call   1ee0a20 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer*()@plt>
    0x27f83d8: mov    rcx,QWORD PTR [rax]
    0x27f83db: mov    rdi,rax
    0x27f83de: mov    rsi,rbp
    0x27f83e1: call   QWORD PTR [rcx+0x1d0]
    0x27f83e7: mov    rdi,QWORD PTR [r15+0x58]
    0x27f83eb: mov    rax,QWORD PTR [rdi]
    0x27f83ee: mov    rdx,rsp
    0x27f83f1: mov    esi,r14d
    0x27f83f4: call   QWORD PTR [rax+0x140]
    0x27f83fa: mov    rdi,rsp
    0x27f83fd: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x27f8402: add    rsp,0x18
    0x27f8406: pop    rbx
    0x27f8407: pop    r14
    0x27f8409: pop    r15
    0x27f840b: pop    rbp
    0x27f840c: ret
    0x27f840d: mov    rbp,rax
    0x27f8410: mov    rdi,rbx
    0x27f8413: call   1e79f60 <operator delete(void*)@plt>
    0x27f8418: mov    rdi,rbp
    0x27f841b: call   1f76d40 <_Unwind_Resume@plt>
    0x27f8420: jmp    27f8422
    0x27f8422: mov    rbp,rax
    0x27f8425: mov    rdi,rsp
    0x27f8428: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x27f842d: mov    rdi,rbp
    0x27f8430: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x27f8300);
}

// Linux XP2 RVA 0x27f8440
void Instance::ClearCachedProperties(unsigned int hKey) {
    if (cached_properties) cached_properties->RemoveVariant(hKey);
}

// XP2 pending 0x27f8460
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f8460: movzx  eax,WORD PTR [rsi]
    0x27f8463: mov    WORD PTR [rdi+0x4a],ax
    0x27f8467: ret
    */
    ::xp2::unimplemented(0x27f8460);
}

// XP2 pending 0x27f8470
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) {
    /* XP2 assembly
    0x27f8470: push   r14
    0x27f8472: push   rbx
    0x27f8473: push   rax
    0x27f8474: mov    r14,rsi
    0x27f8477: mov    rbx,rdi
    0x27f847a: movzx  eax,WORD PTR [rbx+0x28]
    0x27f847e: mov    WORD PTR [r14],ax
    0x27f8482: movzx  eax,WORD PTR [rbx+0x2a]
    0x27f8486: mov    WORD PTR [r14+0x2],ax
    0x27f848b: movzx  eax,WORD PTR [rbx+0x2c]
    0x27f848f: mov    WORD PTR [r14+0x4],ax
    0x27f8494: movzx  eax,WORD PTR [rbx+0x3c]
    0x27f8498: mov    WORD PTR [r14+0x6],ax
    0x27f849d: movzx  eax,WORD PTR [rbx+0x3e]
    0x27f84a1: mov    WORD PTR [r14+0x8],ax
    0x27f84a6: mov    eax,DWORD PTR [rbx+0x30]
    0x27f84a9: mov    DWORD PTR [r14+0xc],eax
    0x27f84ad: movzx  eax,WORD PTR [rbx+0x40]
    0x27f84b1: mov    WORD PTR [r14+0x10],ax
    0x27f84b6: movzx  eax,WORD PTR [rbx+0x42]
    0x27f84ba: mov    WORD PTR [r14+0x12],ax
    0x27f84bf: mov    rax,QWORD PTR [rbx]
    0x27f84c2: call   QWORD PTR [rax+0x20]
    0x27f84c5: mov    BYTE PTR [r14+0x14],al
    0x27f84c9: mov    rax,QWORD PTR [rbx]
    0x27f84cc: mov    rdi,rbx
    0x27f84cf: call   QWORD PTR [rax+0x28]
    0x27f84d2: mov    BYTE PTR [r14+0x15],al
    0x27f84d6: movzx  eax,WORD PTR [rbx+0x44]
    0x27f84da: mov    WORD PTR [r14+0x16],ax
    0x27f84df: mov    rax,QWORD PTR [rbx]
    0x27f84e2: mov    rdi,rbx
    0x27f84e5: call   QWORD PTR [rax+0x38]
    0x27f84e8: mov    rdi,rax
    0x27f84eb: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x27f84f0: mov    WORD PTR [r14+0x18],ax
    0x27f84f5: mov    rax,QWORD PTR [rbx]
    0x27f84f8: mov    rdi,rbx
    0x27f84fb: call   QWORD PTR [rax+0x38]
    0x27f84fe: mov    rdi,rax
    0x27f8501: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x27f8506: mov    WORD PTR [r14+0x1a],ax
    0x27f850b: mov    al,BYTE PTR [rbx+0x47]
    0x27f850e: mov    BYTE PTR [r14+0x1c],al
    0x27f8512: mov    al,BYTE PTR [rbx+0x34]
    0x27f8515: mov    BYTE PTR [r14+0x1d],al
    0x27f8519: mov    al,BYTE PTR [rbx+0x35]
    0x27f851c: mov    BYTE PTR [r14+0x1e],al
    0x27f8520: mov    al,BYTE PTR [rbx+0x36]
    0x27f8523: mov    BYTE PTR [r14+0x1f],al
    0x27f8527: mov    al,BYTE PTR [rbx+0x37]
    0x27f852a: mov    BYTE PTR [r14+0x20],al
    0x27f852e: mov    al,BYTE PTR [rbx+0x38]
    0x27f8531: mov    BYTE PTR [r14+0x21],al
    0x27f8535: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8539: and    eax,0x1
    0x27f853c: movzx  ecx,WORD PTR [r14+0x22]
    0x27f8541: and    ecx,0xfffe
    0x27f8547: or     ecx,eax
    0x27f8549: mov    WORD PTR [r14+0x22],cx
    0x27f854e: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8552: and    eax,0x2
    0x27f8555: and    ecx,0xfffffffd
    0x27f8558: or     ecx,eax
    0x27f855a: mov    WORD PTR [r14+0x22],cx
    0x27f855f: movzx  eax,WORD PTR [rbx+0x3a]
    0x27f8563: and    eax,0x1
    0x27f8566: and    ecx,0xfffffffb
    0x27f8569: lea    eax,[rcx+rax*4]
    0x27f856c: mov    WORD PTR [r14+0x22],ax
    0x27f8571: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8575: shr    ecx,1
    0x27f8577: and    ecx,0x8
    0x27f857a: and    eax,0xfffffff7
    0x27f857d: or     eax,ecx
    0x27f857f: mov    WORD PTR [r14+0x22],ax
    0x27f8584: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8588: shr    ecx,1
    0x27f858a: and    ecx,0x10
    0x27f858d: and    eax,0xffffffef
    0x27f8590: or     eax,ecx
    0x27f8592: mov    WORD PTR [r14+0x22],ax
    0x27f8597: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f859b: shr    ecx,1
    0x27f859d: and    ecx,0x20
    0x27f85a0: and    eax,0xffffffdf
    0x27f85a3: or     eax,ecx
    0x27f85a5: mov    WORD PTR [r14+0x22],ax
    0x27f85aa: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85ae: shr    ecx,1
    0x27f85b0: and    ecx,0x40
    0x27f85b3: and    eax,0xffffffbf
    0x27f85b6: or     eax,ecx
    0x27f85b8: mov    WORD PTR [r14+0x22],ax
    0x27f85bd: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85c1: shr    ecx,1
    0x27f85c3: and    ecx,0x80
    0x27f85c9: and    eax,0xffffff7f
    0x27f85ce: or     eax,ecx
    0x27f85d0: mov    WORD PTR [r14+0x22],ax
    0x27f85d5: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85d9: shr    ecx,1
    0x27f85db: and    ecx,0x100
    0x27f85e1: and    eax,0xfffffeff
    0x27f85e6: or     eax,ecx
    0x27f85e8: mov    WORD PTR [r14+0x22],ax
    0x27f85ed: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f85f1: and    ecx,0x2
    0x27f85f4: shl    ecx,0x8
    0x27f85f7: and    eax,0xfffffdff
    0x27f85fc: or     eax,ecx
    0x27f85fe: mov    WORD PTR [r14+0x22],ax
    0x27f8603: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8607: and    ecx,0x4
    0x27f860a: shl    ecx,0x8
    0x27f860d: and    eax,0xfffffbff
    0x27f8612: or     eax,ecx
    0x27f8614: mov    WORD PTR [r14+0x22],ax
    0x27f8619: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f861d: and    ecx,0x8
    0x27f8620: shl    ecx,0x8
    0x27f8623: and    eax,0xfffff7ff
    0x27f8628: or     eax,ecx
    0x27f862a: mov    WORD PTR [r14+0x22],ax
    0x27f862f: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f8632: shr    cl,0x5
    0x27f8635: and    cl,0x1
    0x27f8638: movzx  ecx,cl
    0x27f863b: shl    ecx,0xc
    0x27f863e: and    eax,0xffffefff
    0x27f8643: or     eax,ecx
    0x27f8645: mov    WORD PTR [r14+0x22],ax
    0x27f864a: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f864d: shr    cl,0x6
    0x27f8650: and    cl,0x1
    0x27f8653: movzx  ecx,cl
    0x27f8656: shl    ecx,0xd
    0x27f8659: and    eax,0xffffdfff
    0x27f865e: or     eax,ecx
    0x27f8660: mov    WORD PTR [r14+0x22],ax
    0x27f8665: add    rsp,0x8
    0x27f8669: pop    rbx
    0x27f866a: pop    r14
    0x27f866c: ret
    */
    ::xp2::unimplemented(0x27f8470);
}

// Linux XP2 RVA 0x27f8670
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) {
    const auto& city = pkPlot->terrain.world.build.game.GetCityAttributes(pkPlot->plot);
    *pkData = {city.working ? city.working->id : UINT32_MAX,
               city.purchased ? city.purchased->id : UINT32_MAX, city.district_id,
               city.valid_domains, city.yield_effect, std::int8_t(city.GetPlayer()), pkPlot->tile().wonder};
}

// XP2 pending 0x27f8690
void Instance::Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    /* XP2 assembly
    0x27f8690: push   r14
    0x27f8692: push   rbx
    0x27f8693: push   rax
    0x27f8694: mov    r14,rsi
    0x27f8697: mov    rbx,rdi
    0x27f869a: movzx  eax,WORD PTR [rbx+0x28]
    0x27f869e: mov    WORD PTR [r14],ax
    0x27f86a2: movzx  eax,WORD PTR [rbx+0x2a]
    0x27f86a6: mov    WORD PTR [r14+0x2],ax
    0x27f86ab: movzx  eax,WORD PTR [rbx+0x2c]
    0x27f86af: mov    WORD PTR [r14+0x4],ax
    0x27f86b4: movzx  eax,WORD PTR [rbx+0x3c]
    0x27f86b8: mov    WORD PTR [r14+0x6],ax
    0x27f86bd: movzx  eax,WORD PTR [rbx+0x3e]
    0x27f86c1: mov    WORD PTR [r14+0x8],ax
    0x27f86c6: mov    eax,DWORD PTR [rbx+0x30]
    0x27f86c9: mov    DWORD PTR [r14+0xc],eax
    0x27f86cd: movzx  eax,WORD PTR [rbx+0x40]
    0x27f86d1: mov    WORD PTR [r14+0x10],ax
    0x27f86d6: movzx  eax,WORD PTR [rbx+0x42]
    0x27f86da: mov    WORD PTR [r14+0x12],ax
    0x27f86df: mov    rax,QWORD PTR [rbx]
    0x27f86e2: call   QWORD PTR [rax+0x20]
    0x27f86e5: mov    BYTE PTR [r14+0x14],al
    0x27f86e9: mov    rax,QWORD PTR [rbx]
    0x27f86ec: mov    rdi,rbx
    0x27f86ef: call   QWORD PTR [rax+0x28]
    0x27f86f2: mov    BYTE PTR [r14+0x15],al
    0x27f86f6: movzx  eax,WORD PTR [rbx+0x44]
    0x27f86fa: mov    WORD PTR [r14+0x16],ax
    0x27f86ff: mov    rax,QWORD PTR [rbx]
    0x27f8702: mov    rdi,rbx
    0x27f8705: call   QWORD PTR [rax+0x38]
    0x27f8708: mov    rdi,rax
    0x27f870b: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x27f8710: mov    WORD PTR [r14+0x18],ax
    0x27f8715: mov    rax,QWORD PTR [rbx]
    0x27f8718: mov    rdi,rbx
    0x27f871b: call   QWORD PTR [rax+0x38]
    0x27f871e: mov    rdi,rax
    0x27f8721: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x27f8726: mov    WORD PTR [r14+0x1a],ax
    0x27f872b: mov    al,BYTE PTR [rbx+0x47]
    0x27f872e: mov    BYTE PTR [r14+0x1c],al
    0x27f8732: mov    al,BYTE PTR [rbx+0x34]
    0x27f8735: mov    BYTE PTR [r14+0x1d],al
    0x27f8739: mov    al,BYTE PTR [rbx+0x35]
    0x27f873c: mov    BYTE PTR [r14+0x1e],al
    0x27f8740: mov    al,BYTE PTR [rbx+0x36]
    0x27f8743: mov    BYTE PTR [r14+0x1f],al
    0x27f8747: mov    al,BYTE PTR [rbx+0x37]
    0x27f874a: mov    BYTE PTR [r14+0x20],al
    0x27f874e: mov    al,BYTE PTR [rbx+0x38]
    0x27f8751: mov    BYTE PTR [r14+0x21],al
    0x27f8755: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8759: and    eax,0x1
    0x27f875c: movzx  ecx,WORD PTR [r14+0x22]
    0x27f8761: and    ecx,0xfffe
    0x27f8767: or     ecx,eax
    0x27f8769: mov    WORD PTR [r14+0x22],cx
    0x27f876e: movzx  eax,BYTE PTR [rbx+0x4d]
    0x27f8772: and    eax,0x2
    0x27f8775: and    ecx,0xfffffffd
    0x27f8778: or     ecx,eax
    0x27f877a: mov    WORD PTR [r14+0x22],cx
    0x27f877f: movzx  eax,WORD PTR [rbx+0x3a]
    0x27f8783: and    eax,0x1
    0x27f8786: and    ecx,0xfffffffb
    0x27f8789: lea    eax,[rcx+rax*4]
    0x27f878c: mov    WORD PTR [r14+0x22],ax
    0x27f8791: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8795: shr    ecx,1
    0x27f8797: and    ecx,0x8
    0x27f879a: and    eax,0xfffffff7
    0x27f879d: or     eax,ecx
    0x27f879f: mov    WORD PTR [r14+0x22],ax
    0x27f87a4: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87a8: shr    ecx,1
    0x27f87aa: and    ecx,0x10
    0x27f87ad: and    eax,0xffffffef
    0x27f87b0: or     eax,ecx
    0x27f87b2: mov    WORD PTR [r14+0x22],ax
    0x27f87b7: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87bb: shr    ecx,1
    0x27f87bd: and    ecx,0x20
    0x27f87c0: and    eax,0xffffffdf
    0x27f87c3: or     eax,ecx
    0x27f87c5: mov    WORD PTR [r14+0x22],ax
    0x27f87ca: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87ce: shr    ecx,1
    0x27f87d0: and    ecx,0x40
    0x27f87d3: and    eax,0xffffffbf
    0x27f87d6: or     eax,ecx
    0x27f87d8: mov    WORD PTR [r14+0x22],ax
    0x27f87dd: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87e1: shr    ecx,1
    0x27f87e3: and    ecx,0x80
    0x27f87e9: and    eax,0xffffff7f
    0x27f87ee: or     eax,ecx
    0x27f87f0: mov    WORD PTR [r14+0x22],ax
    0x27f87f5: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f87f9: shr    ecx,1
    0x27f87fb: and    ecx,0x100
    0x27f8801: and    eax,0xfffffeff
    0x27f8806: or     eax,ecx
    0x27f8808: mov    WORD PTR [r14+0x22],ax
    0x27f880d: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8811: and    ecx,0x2
    0x27f8814: shl    ecx,0x8
    0x27f8817: and    eax,0xfffffdff
    0x27f881c: or     eax,ecx
    0x27f881e: mov    WORD PTR [r14+0x22],ax
    0x27f8823: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f8827: and    ecx,0x4
    0x27f882a: shl    ecx,0x8
    0x27f882d: and    eax,0xfffffbff
    0x27f8832: or     eax,ecx
    0x27f8834: mov    WORD PTR [r14+0x22],ax
    0x27f8839: movzx  ecx,WORD PTR [rbx+0x3a]
    0x27f883d: and    ecx,0x8
    0x27f8840: shl    ecx,0x8
    0x27f8843: and    eax,0xfffff7ff
    0x27f8848: or     eax,ecx
    0x27f884a: mov    WORD PTR [r14+0x22],ax
    0x27f884f: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f8852: shr    cl,0x5
    0x27f8855: and    cl,0x1
    0x27f8858: movzx  ecx,cl
    0x27f885b: shl    ecx,0xc
    0x27f885e: and    eax,0xffffefff
    0x27f8863: or     eax,ecx
    0x27f8865: mov    WORD PTR [r14+0x22],ax
    0x27f886a: mov    cl,BYTE PTR [rbx+0x4d]
    0x27f886d: shr    cl,0x6
    0x27f8870: and    cl,0x1
    0x27f8873: movzx  ecx,cl
    0x27f8876: shl    ecx,0xd
    0x27f8879: and    eax,0xffffdfff
    0x27f887e: or     eax,ecx
    0x27f8880: mov    WORD PTR [r14+0x22],ax
    0x27f8885: add    rsp,0x8
    0x27f8889: pop    rbx
    0x27f888a: pop    r14
    0x27f888c: ret
    */
    ::xp2::unimplemented(0x27f8690);
}

// XP2 pending 0x27f8890
void Instance::Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x27f8890: movzx  eax,WORD PTR [rdi+0x28]
    0x27f8894: mov    WORD PTR [rsi],ax
    0x27f8897: movzx  eax,WORD PTR [rdi+0x2a]
    0x27f889b: mov    WORD PTR [rsi+0x2],ax
    0x27f889f: movzx  eax,WORD PTR [rdi+0x2c]
    0x27f88a3: mov    WORD PTR [rsi+0x4],ax
    0x27f88a7: mov    eax,DWORD PTR [rdi+0x30]
    0x27f88aa: mov    DWORD PTR [rsi+0x8],eax
    0x27f88ad: mov    al,BYTE PTR [rdi+0x34]
    0x27f88b0: mov    BYTE PTR [rsi+0xc],al
    0x27f88b3: mov    al,BYTE PTR [rdi+0x35]
    0x27f88b6: mov    BYTE PTR [rsi+0xd],al
    0x27f88b9: mov    al,BYTE PTR [rdi+0x36]
    0x27f88bc: mov    BYTE PTR [rsi+0xe],al
    0x27f88bf: mov    al,BYTE PTR [rdi+0x37]
    0x27f88c2: mov    BYTE PTR [rsi+0xf],al
    0x27f88c5: mov    al,BYTE PTR [rdi+0x38]
    0x27f88c8: mov    BYTE PTR [rsi+0x10],al
    0x27f88cb: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88cf: and    ecx,0x10
    0x27f88d2: movzx  eax,WORD PTR [rsi+0x12]
    0x27f88d6: and    eax,0xffef
    0x27f88db: or     eax,ecx
    0x27f88dd: mov    WORD PTR [rsi+0x12],ax
    0x27f88e1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88e5: and    ecx,0x20
    0x27f88e8: and    eax,0xffffffdf
    0x27f88eb: or     eax,ecx
    0x27f88ed: mov    WORD PTR [rsi+0x12],ax
    0x27f88f1: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f88f5: and    ecx,0x40
    0x27f88f8: and    eax,0xffffffbf
    0x27f88fb: or     eax,ecx
    0x27f88fd: mov    WORD PTR [rsi+0x12],ax
    0x27f8901: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8905: and    ecx,0x80
    0x27f890b: and    eax,0xffffff7f
    0x27f8910: or     eax,ecx
    0x27f8912: mov    WORD PTR [rsi+0x12],ax
    0x27f8916: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f891a: and    ecx,0x100
    0x27f8920: and    eax,0xfffffeff
    0x27f8925: or     eax,ecx
    0x27f8927: mov    WORD PTR [rsi+0x12],ax
    0x27f892b: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f892f: and    ecx,0x200
    0x27f8935: and    eax,0xfffffdff
    0x27f893a: or     eax,ecx
    0x27f893c: mov    WORD PTR [rsi+0x12],ax
    0x27f8940: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8944: and    ecx,0x1
    0x27f8947: and    eax,0xfffffffe
    0x27f894a: or     eax,ecx
    0x27f894c: mov    WORD PTR [rsi+0x12],ax
    0x27f8950: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8954: and    ecx,0x2
    0x27f8957: and    eax,0xfffffffd
    0x27f895a: or     eax,ecx
    0x27f895c: mov    WORD PTR [rsi+0x12],ax
    0x27f8960: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8964: and    ecx,0x4
    0x27f8967: and    eax,0xfffffffb
    0x27f896a: or     eax,ecx
    0x27f896c: mov    WORD PTR [rsi+0x12],ax
    0x27f8970: movzx  ecx,WORD PTR [rdi+0x3a]
    0x27f8974: and    ecx,0x8
    0x27f8977: and    eax,0xfffffff7
    0x27f897a: or     eax,ecx
    0x27f897c: mov    WORD PTR [rsi+0x12],ax
    0x27f8980: ret
    */
    ::xp2::unimplemented(0x27f8890);
}

// XP2 pending 0x27f8990
void Instance::Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27f8990: push   rbx
    0x27f8991: mov    rbx,rsi
    0x27f8994: mov    al,BYTE PTR [rdi+0x4c]
    0x27f8997: mov    BYTE PTR [rbx+0x10],al
    0x27f899a: movzx  eax,WORD PTR [rdi+0x3c]
    0x27f899e: mov    WORD PTR [rbx],ax
    0x27f89a1: movzx  eax,WORD PTR [rdi+0x3e]
    0x27f89a5: mov    WORD PTR [rbx+0x2],ax
    0x27f89a9: movzx  eax,WORD PTR [rdi+0x40]
    0x27f89ad: mov    WORD PTR [rbx+0x4],ax
    0x27f89b1: movzx  eax,WORD PTR [rdi+0x42]
    0x27f89b5: mov    WORD PTR [rbx+0x6],ax
    0x27f89b9: movzx  eax,WORD PTR [rdi+0x44]
    0x27f89bd: mov    WORD PTR [rbx+0x8],ax
    0x27f89c1: mov    al,BYTE PTR [rdi+0x46]
    0x27f89c4: mov    BYTE PTR [rbx+0xa],al
    0x27f89c7: mov    al,BYTE PTR [rdi+0x47]
    0x27f89ca: mov    BYTE PTR [rbx+0xb],al
    0x27f89cd: mov    al,BYTE PTR [rdi+0x48]
    0x27f89d0: mov    BYTE PTR [rbx+0xc],al
    0x27f89d3: movzx  eax,WORD PTR [rdi+0x4a]
    0x27f89d7: mov    WORD PTR [rbx+0xe],ax
    0x27f89db: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89de: and    cl,0x1
    0x27f89e1: mov    al,BYTE PTR [rbx+0x11]
    0x27f89e4: and    al,0xfe
    0x27f89e6: or     al,cl
    0x27f89e8: mov    BYTE PTR [rbx+0x11],al
    0x27f89eb: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89ee: and    cl,0x2
    0x27f89f1: and    al,0xfd
    0x27f89f3: or     al,cl
    0x27f89f5: mov    BYTE PTR [rbx+0x11],al
    0x27f89f8: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f89fb: and    cl,0x4
    0x27f89fe: and    al,0xfb
    0x27f8a00: or     al,cl
    0x27f8a02: mov    BYTE PTR [rbx+0x11],al
    0x27f8a05: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a08: and    cl,0x8
    0x27f8a0b: and    al,0xf7
    0x27f8a0d: or     al,cl
    0x27f8a0f: mov    BYTE PTR [rbx+0x11],al
    0x27f8a12: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a15: and    cl,0x20
    0x27f8a18: and    al,0xdf
    0x27f8a1a: or     al,cl
    0x27f8a1c: mov    BYTE PTR [rbx+0x11],al
    0x27f8a1f: mov    cl,BYTE PTR [rdi+0x4d]
    0x27f8a22: and    cl,0x40
    0x27f8a25: and    al,0xbf
    0x27f8a27: or     al,cl
    0x27f8a29: mov    BYTE PTR [rbx+0x11],al
    0x27f8a2c: mov    rax,QWORD PTR [rdi]
    0x27f8a2f: call   QWORD PTR [rax+0x30]
    0x27f8a32: mov    WORD PTR [rbx+0xe],ax
    0x27f8a36: pop    rbx
    0x27f8a37: ret
    */
    ::xp2::unimplemented(0x27f8990);
}

// XP2 pending 0x27f8a40
void Instance::Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x27f8a40: push   rbx
    0x27f8a41: mov    rbx,rsi
    0x27f8a44: mov    rax,QWORD PTR [rdi]
    0x27f8a47: call   QWORD PTR [rax+0x38]
    0x27f8a4a: movups xmm0,XMMWORD PTR [rax+0x8]
    0x27f8a4e: movups XMMWORD PTR [rbx],xmm0
    0x27f8a51: mov    rax,QWORD PTR [rax+0x18]
    0x27f8a55: mov    QWORD PTR [rbx+0x10],rax
    0x27f8a59: pop    rbx
    0x27f8a5a: ret
    */
    ::xp2::unimplemented(0x27f8a40);
}

// XP2 pending 0x27f8a60
void Instance::Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const {
    /* XP2 assembly
    0x27f8a60: push   rbp
    0x27f8a61: push   r15
    0x27f8a63: push   r14
    0x27f8a65: push   r12
    0x27f8a67: push   rbx
    0x27f8a68: sub    rsp,0x10
    0x27f8a6c: mov    r14,rsi
    0x27f8a6f: mov    rbx,rdi
    0x27f8a72: mov    rax,QWORD PTR [rbx]
    0x27f8a75: call   QWORD PTR [rax+0x20]
    0x27f8a78: mov    BYTE PTR [r14+0x2],al
    0x27f8a7c: mov    rdi,rbx
    0x27f8a7f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8a84: test   rax,rax
    0x27f8a87: je     27f8abe
    0x27f8a89: mov    rdi,rbx
    0x27f8a8c: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x27f8a91: mov    r15,rax
    0x27f8a94: lea    r12,[rsp+0x8]
    0x27f8a99: mov    rdi,r12
    0x27f8a9c: mov    rsi,rbx
    0x27f8a9f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x27f8aa4: mov    rdi,r15
    0x27f8aa7: mov    rsi,r12
    0x27f8aaa: call   1e1bf50 <GameCore::Map::Region::Instance::IsChokepoint(GameCore::PlotCoord const&) const@plt>
    0x27f8aaf: add    al,al
    0x27f8ab1: mov    cl,BYTE PTR [r14]
    0x27f8ab4: and    cl,0xfd
    0x27f8ab7: or     cl,al
    0x27f8ab9: mov    BYTE PTR [r14],cl
    0x27f8abc: jmp    27f8ac2
    0x27f8abe: and    BYTE PTR [r14],0xfd
    0x27f8ac2: mov    rdi,rbx
    0x27f8ac5: call   1e2a0c0 <GameCore::Cache::Map::Plot::Instance::GetWorkerCount() const@plt>
    0x27f8aca: mov    BYTE PTR [r14+0x1],al
    0x27f8ace: mov    rax,QWORD PTR [rbx]
    0x27f8ad1: mov    rdi,rbx
    0x27f8ad4: call   QWORD PTR [rax+0x28]
    0x27f8ad7: mov    BYTE PTR [r14+0x3],al
    0x27f8adb: mov    rdi,rbx
    0x27f8ade: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x27f8ae3: mov    ebp,eax
    0x27f8ae5: mov    rdi,rbx
    0x27f8ae8: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x27f8aed: mov    edi,0xffffffff
    0x27f8af2: mov    esi,ebp
    0x27f8af4: mov    edx,eax
    0x27f8af6: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x27f8afb: cmp    eax,0x1
    0x27f8afe: sete   al
    0x27f8b01: mov    cl,BYTE PTR [r14]
    0x27f8b04: and    cl,0xfe
    0x27f8b07: or     cl,al
    0x27f8b09: mov    BYTE PTR [r14],cl
    0x27f8b0c: mov    rdi,rbx
    0x27f8b0f: call   1f19870 <GameCore::Cache::Map::Plot::Instance::IsForcedWorkedState() const@plt>
    0x27f8b14: mov    cl,BYTE PTR [r14]
    0x27f8b17: shl    al,0x2
    0x27f8b1a: and    cl,0xfb
    0x27f8b1d: or     cl,al
    0x27f8b1f: mov    BYTE PTR [r14],cl
    0x27f8b22: add    rsp,0x10
    0x27f8b26: pop    rbx
    0x27f8b27: pop    r12
    0x27f8b29: pop    r14
    0x27f8b2b: pop    r15
    0x27f8b2d: pop    rbp
    0x27f8b2e: ret
    */
    ::xp2::unimplemented(0x27f8a60);
}

// Linux XP2 RVA 0x27f8b30
const GameCore::Cache::Map::Plot::CityAttributes & Instance::GetCityAttributes() const {
    return GameCore::Cache::Map::CityPlots::GetAttributes(city_attribute_index);
}

// Linux XP2 RVA 0x27f8b40
GameCore::Cache::Map::Plot::CityAttributes & Instance::EditCityAttributes() {
    using GameCore::Cache::Map::CityPlots;
    if (!city_attribute_index) city_attribute_index = static_cast<std::uint16_t>(CityPlots::AllocateAttributes());
    return CityPlots::EditAttributes(city_attribute_index);
}

// Linux XP2 RVA 0x27f8b60
void Instance::ClearCityAttributes() {
    GameCore::Cache::Map::CityPlots::DeallocateAttributes(city_attribute_index);
    city_attribute_index = 0;
}

// Linux XP2 RVA 0x27f8b80
void Instance::InitializeCityAttributes() {
    city_attribute_index = 0;
}

// XP2 pending 0x27f8b90
const ::Data::TypedVariantKeyedContainer & Instance::GetDynamicProperties() const {
    /* XP2 assembly
    0x27f8b90: push   r15
    0x27f8b92: push   r14
    0x27f8b94: push   rbx
    0x27f8b95: mov    r14,rdi
    0x27f8b98: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27f8b9d: mov    rbx,rax
    0x27f8ba0: mov    rax,QWORD PTR [rbx]
    0x27f8ba3: mov    r15,QWORD PTR [rax+0x48]
    0x27f8ba7: mov    rdi,r14
    0x27f8baa: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27f8baf: mov    rdi,rbx
    0x27f8bb2: mov    esi,eax
    0x27f8bb4: call   r15
    0x27f8bb7: mov    rcx,QWORD PTR [rax]
    0x27f8bba: mov    rdi,rax
    0x27f8bbd: call   QWORD PTR [rcx+0x50]
    0x27f8bc0: pop    rbx
    0x27f8bc1: pop    r14
    0x27f8bc3: pop    r15
    0x27f8bc5: ret
    */
    ::xp2::unimplemented(0x27f8b90);
}

// XP2 pending 0x27f8bd0
const GameCore::Map::IInstance & Instance::GetMap() const {
    /* XP2 assembly
    0x27f8bd0: push   rax
    0x27f8bd1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27f8bd6: pop    rcx
    0x27f8bd7: ret
    */
    ::xp2::unimplemented(0x27f8bd0);
}

// XP2 pending 0x27f8be0
GameCore::Map::IInstance & Instance::EditMap() {
    /* XP2 assembly
    0x27f8be0: push   rax
    0x27f8be1: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27f8be6: pop    rcx
    0x27f8be7: ret
    */
    ::xp2::unimplemented(0x27f8be0);
}

// Linux XP2 RVA 0x27f8bf0
const ::Data::TypedVariantKeyedContainer & Instance::GetCachedProperties() const {
    return cached_properties ? *cached_properties : Simulation::PlotYield::empty_cached_properties;
}

// Linux XP2 RVA 0x27f8c10
const ::Data::TypedVariantKeyedContainer & Instance::GetCachedProperties(unsigned int hKey) const {
    if (cached_properties) {
        if (auto* entry = cached_properties->FindVariant(hKey)) {
            if (auto* map = static_cast<const ::Data::TypedVariantKeyedContainer*>(*entry)) return *map;
        }
    }
    return Simulation::PlotYield::empty_cached_properties;
}

// Linux XP2 RVA 0x27f8c60
int Instance::GetWorkerCount() const {
    return cache_variants.m_cWorkerCount;
}

// Linux XP2 RVA 0x27f8c70
bool Instance::IsForcedWorkedState() const {
    return cache_variants.m_bWorkedOverride;
}

// Linux XP2 RVA 0x27f8c90
int Instance::GetMovementCost() const {
    return cache_variants.m_iMovementCost;
}

// Linux XP2 RVA 0x27f8ca0
int Instance::GetDefenseModifier() const {
    return cache_variants.m_iDefenseModifier;
}

// Linux XP2 RVA 0x27f8cb0
int Instance::GetAppeal() const {
    return appeal;
}

// Linux XP2 RVA 0x2cc9c40
bool Instance::IsChokepoint() const {
    return cache_variants.m_bChokepoint;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8940
void Feature::SetAddCivic(const char* value) {
    if (value) add_civic = value;
    else add_civic.reset();
    add_civic_hash = value ? GameCore::Utilities::MakeHash(add_civic->c_str()) : 0;
}

// Linux XP2 RVA 0x21f89c0
void Feature::SetCustomPlacement(const char* value) {
    if (value) custom_placement = value;
    else custom_placement.reset();
}

// Linux XP2 RVA 0x21f8a20
void Feature::SetDescription(const char* value) {
    if (value) description = value;
    else description.reset();
}

// Linux XP2 RVA 0x21f8ac0
void Feature::SetName(const char* value) {
    display_name = value ? value : "";
}

// Linux XP2 RVA 0x21f8ae0
void Feature::SetQuote(const char* value) {
    if (value) quote = value;
    else quote.reset();
}

// Linux XP2 RVA 0x21f8b50
void Feature::SetQuoteAudio(const char* value) {
    if (value) quote_audio = value;
    else quote_audio.reset();
}

// Linux XP2 RVA 0x21f8bc0
void Feature::SetRemoveTech(const char* value) {
    if (value) remove_tech_name = value;
    else remove_tech_name.reset();
    remove_tech_hash = value ? GameCore::Utilities::MakeHash(remove_tech_name->c_str()) : 0;
}

// XP2 pending 0x2233700
void Feature::Construct() {
    /* XP2 assembly
    0x2233700: push   rbp
    0x2233701: push   r15
    0x2233703: push   r14
    0x2233705: push   r13
    0x2233707: push   r12
    0x2233709: push   rbx
    0x223370a: sub    rsp,0x18
    0x223370e: mov    rbx,rdi
    0x2233711: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2233716: mov    rax,QWORD PTR [rip+0x18d64fb]        # 3b09c18 <vtable for GameCore::Definition::Feature+0xe4df0>
    0x223371d: add    rax,0x10
    0x2233721: mov    QWORD PTR [rbx],rax
    0x2233724: lea    r14,[rbx+0x50]
    0x2233728: mov    rdi,r14
    0x223372b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233730: lea    rbp,[rbx+0x58]
    0x2233734: mov    rdi,rbp
    0x2233737: mov    QWORD PTR [rsp+0x10],r14
    0x223373c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233741: lea    r12,[rbx+0x60]
    0x2233745: mov    rdi,r12
    0x2233748: mov    QWORD PTR [rsp+0x8],rbp
    0x223374d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2233752: lea    r13,[rbx+0x70]
    0x2233756: mov    rdi,r13
    0x2233759: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223375e: mov    rbp,rbx
    0x2233761: sub    rbp,0xffffffffffffff80
    0x2233765: mov    rdi,rbp
    0x2233768: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223376d: lea    r14,[rbx+0x90]
    0x2233774: mov    rdi,r14
    0x2233777: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223377c: lea    r15,[rbx+0xa0]
    0x2233783: mov    rdi,r15
    0x2233786: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223378b: lea    rdi,[rbx+0xb0]
    0x2233792: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2233797: lea    rdi,[rbx+0xd0]
    0x223379e: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22337a3: lea    rdi,[rbx+0xe8]
    0x22337aa: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x22337af: lea    rdi,[rbx+0x100]
    0x22337b6: call   1ee9340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::DefinitionReferenceCollection()@plt>
    0x22337bb: lea    rdi,[rbx+0x118]
    0x22337c2: call   1e686b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::DefinitionReferenceCollection()@plt>
    0x22337c7: lea    rdi,[rbx+0x130]
    0x22337ce: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x22337d3: lea    rdi,[rbx+0x148]
    0x22337da: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22337df: lea    rdi,[rbx+0x168]
    0x22337e6: call   1f79930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::DefinitionReferenceCollection()@plt>
    0x22337eb: lea    rdi,[rbx+0x180]
    0x22337f2: call   1ed8870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::DefinitionReferenceCollection()@plt>
    0x22337f7: lea    rdi,[rbx+0x198]
    0x22337fe: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2233803: add    rbx,0x1b0
    0x223380a: mov    rdi,rbx
    0x223380d: add    rsp,0x18
    0x2233811: pop    rbx
    0x2233812: pop    r12
    0x2233814: pop    r13
    0x2233816: pop    r14
    0x2233818: pop    r15
    0x223381a: pop    rbp
    0x223381b: jmp    1f8e990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2233820: mov    QWORD PTR [rsp],rax
    0x2233824: mov    rdi,r15
    0x2233827: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223382c: jmp    2233832
    0x223382e: mov    QWORD PTR [rsp],rax
    0x2233832: mov    rdi,r14
    0x2233835: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223383a: jmp    2233840
    0x223383c: mov    QWORD PTR [rsp],rax
    0x2233840: mov    rdi,rbp
    0x2233843: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233848: jmp    223384e
    0x223384a: mov    QWORD PTR [rsp],rax
    0x223384e: mov    rdi,r13
    0x2233851: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233856: jmp    223385c
    0x2233858: mov    QWORD PTR [rsp],rax
    0x223385c: mov    rdi,r12
    0x223385f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233864: mov    rdi,QWORD PTR [rsp+0x8]
    0x2233869: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223386e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2233873: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233878: mov    rdi,rbx
    0x223387b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2233880: mov    rdi,QWORD PTR [rsp]
    0x2233884: call   1f76d40 <_Unwind_Resume@plt>
    0x2233889: mov    QWORD PTR [rsp],rax
    0x223388d: jmp    2233864
    0x223388f: mov    QWORD PTR [rsp],rax
    0x2233893: jmp    223386e
    0x2233895: mov    QWORD PTR [rsp],rax
    0x2233899: jmp    2233878
    */
    ::xp2::unimplemented(0x2233700);
}

// Linux XP2 RVA 0x22338a0
void Feature::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x22338b0
void Feature::SetIsAddsFreshWater(bool value) {
    adds_fresh_water = value;
}

// Linux XP2 RVA 0x22338d0
void Feature::SetIsAdjacent(bool value) {
    is_adjacent = value;
}

// Linux XP2 RVA 0x22338f0
void Feature::SetAntiquityPriority(std::int32_t value) {
    antiquity_priority = value;
}

// Linux XP2 RVA 0x2233900
void Feature::SetAppeal(std::int32_t value) {
    appeal = value;
}

// Linux XP2 RVA 0x2233910
void Feature::SetIsCoast(bool value) {
    coast = value;
}

// Linux XP2 RVA 0x2233930
void Feature::SetDangerValue(std::int32_t value) {
    danger_value = value;
}

// Linux XP2 RVA 0x2233940
void Feature::SetDefenseModifier(std::int32_t value) {
    defense_modifier = value;
}

// Linux XP2 RVA 0x2233970
void Feature::SetIsFollowRulesInWB(bool value) {
    follow_rules_in_wb = value;
}

// Linux XP2 RVA 0x2233990
void Feature::SetIsForest(bool value) {
    forest = value;
}

// Linux XP2 RVA 0x22339b0
void Feature::SetIsImpassable(bool value) {
    impassable = value;
}

// Linux XP2 RVA 0x22339d0
void Feature::SetIsLake(bool value) {
    lake = value;
}

// Linux XP2 RVA 0x22339f0
void Feature::SetMaxDistanceLand(std::int32_t value) {
    max_distance_land = value;
}

// Linux XP2 RVA 0x2233a00
void Feature::SetMinDistanceLand(std::int32_t value) {
    min_distance_land = value;
}

// Linux XP2 RVA 0x2233a10
void Feature::SetMinDistanceNW(std::int32_t value) {
    min_distance_wonder = value;
}

// Linux XP2 RVA 0x2233a20
void Feature::SetMovementChange(std::int32_t value) {
    movement_change = value;
}

// Linux XP2 RVA 0x2233a50
void Feature::SetIsNoAdjacentFeatures(bool value) {
    no_adjacent_features = value;
}

// Linux XP2 RVA 0x2233a70
void Feature::SetIsNoCoast(bool value) {
    no_coast = value;
}

// Linux XP2 RVA 0x2233a90
void Feature::SetIsNoResource(bool value) {
    no_resource = value;
}

// Linux XP2 RVA 0x2233ab0
void Feature::SetIsNoRiver(bool value) {
    no_river = value;
}

// Linux XP2 RVA 0x2233ad0
void Feature::SetIsNotCliff(bool value) {
    not_cliff = value;
}

// Linux XP2 RVA 0x2233af0
void Feature::SetIsNotNearFeature(bool value) {
    not_near_feature = value;
}

// Linux XP2 RVA 0x2233b10
void Feature::SetIsRemovable(bool value) {
    removable = value;
}

// Linux XP2 RVA 0x2233b30
void Feature::SetIsRequiresRiver(bool value) {
    requires_river = value;
}

// Linux XP2 RVA 0x2233b50
void Feature::SetIsSettlement(bool value) {
    settlement = value;
}

// Linux XP2 RVA 0x2233b70
void Feature::SetSightThroughModifier(std::int32_t value) {
    sight_through_modifier = value;
}

// Linux XP2 RVA 0x2233b80
void Feature::SetTiles(std::int32_t value) {
    tiles = value;
}

// XP2 pending 0x227bce0
// XP2 pending 0x227bdd0
void Feature::Destruct() {
    /* XP2 assembly
    0x227bce0: push   rbx
    0x227bce1: mov    rbx,rdi
    0x227bce4: mov    rax,QWORD PTR [rip+0x188df2d]        # 3b09c18 <vtable for GameCore::Definition::Feature+0xe4df0>
    0x227bceb: add    rax,0x10
    0x227bcef: mov    QWORD PTR [rbx],rax
    0x227bcf2: lea    rdi,[rbx+0x1b0]
    0x227bcf9: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227bcfe: lea    rdi,[rbx+0x198]
    0x227bd05: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd0a: lea    rdi,[rbx+0x180]
    0x227bd11: call   1f06a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::~DefinitionReferenceCollection()@plt>
    0x227bd16: lea    rdi,[rbx+0x168]
    0x227bd1d: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x227bd22: lea    rdi,[rbx+0x148]
    0x227bd29: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227bd2e: lea    rdi,[rbx+0x130]
    0x227bd35: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd3a: lea    rdi,[rbx+0x118]
    0x227bd41: call   1f98d60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::~DefinitionReferenceCollection()@plt>
    0x227bd46: lea    rdi,[rbx+0x100]
    0x227bd4d: call   1e4d250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::~DefinitionReferenceCollection()@plt>
    0x227bd52: lea    rdi,[rbx+0xe8]
    0x227bd59: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd5e: lea    rdi,[rbx+0xd0]
    0x227bd65: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227bd6a: lea    rdi,[rbx+0xb0]
    0x227bd71: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd76: lea    rdi,[rbx+0xa0]
    0x227bd7d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd82: lea    rdi,[rbx+0x90]
    0x227bd89: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd8e: mov    rdi,rbx
    0x227bd91: sub    rdi,0xffffffffffffff80
    0x227bd95: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd9a: lea    rdi,[rbx+0x70]
    0x227bd9e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bda3: lea    rdi,[rbx+0x60]
    0x227bda7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bdac: lea    rdi,[rbx+0x58]
    0x227bdb0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bdb5: lea    rdi,[rbx+0x50]
    0x227bdb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bdbe: mov    rdi,rbx
    0x227bdc1: pop    rbx
    0x227bdc2: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bdd0: push   rbx
    0x227bdd1: mov    rbx,rdi
    0x227bdd4: call   1f58ed0 <GameCore::Definition::Feature::~Feature()@plt>
    0x227bdd9: mov    rdi,rbx
    0x227bddc: pop    rbx
    0x227bddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bce0);
}

// Linux XP2 RVA 0x2281fe0
std::int32_t Feature::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x22929d0
void Feature::SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference) {
    add_civic_reference = addCivicReference;
}

// Linux XP2 RVA 0x2292a00
void Feature::SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures) {
    adjacent_features = GameCore::Definition::reference_indices(adjacentFeatures);
}

// Linux XP2 RVA 0x2292a30
void Feature::SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains) {
    adjacent_terrains = GameCore::Definition::reference_indices(adjacentTerrains);
}

// Linux XP2 RVA 0x2292d20
void Feature::SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    adjacent.clear();
    adjacent.reserve(adjacentYields.GetCount());
    for (auto* row : adjacentYields) adjacent.emplace_back(*row);
}

// Linux XP2 RVA 0x22930a0
void Feature::SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection&& value) {
    removal_yields = std::move(value);
}

// Linux XP2 RVA 0x2293160
void Feature::SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains) {
    not_adjacent_terrains = GameCore::Definition::reference_indices(notAdjacentTerrains);
}

// Linux XP2 RVA 0x2293190
void Feature::SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures) {
    not_near_features = GameCore::Definition::reference_indices(notNearFeatures);
}

// Linux XP2 RVA 0x22931c0
void Feature::SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference) {
    remove_tech = removeTechReference;
}

// Linux XP2 RVA 0x22931f0
void Feature::SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    start_bias_feature_collection = std::move(startBiasFeatureCollection);
}

// Linux XP2 RVA 0x22934e0
void Feature::SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements) {
    unit_movements = std::move(unitMovements);
}

// Linux XP2 RVA 0x22935a0
void Feature::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    valid_terrains = GameCore::Definition::reference_indices(validTerrains);
}

// Linux XP2 RVA 0x2293890
void Feature::SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges) {
    yield_changes = std::move(yieldChanges.m_Items);
}

// Linux XP2 RVA 0x22cac00
void Feature::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231bf00
void Feature::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x285fc90
const char* Feature::GetName() const {
    return display_name.c_str();
}

// Linux XP2 RVA 0x20dff10
const GameCore::Definition::UnitReferenceCollection& Resource::GetStrategicUnitCollection() const {
    return strategic_unit_collection;
}

// Linux XP2 RVA 0x21d68a0
const GameCore::Definition::ProjectReferenceCollection& Resource::GetResourceProjectCollection() const {
    return resource_project_collection;
}

// Linux XP2 RVA 0x2215160
void Resource::SetName(const char* value) {
    display_name = value ? value : "";
}

// XP2 pending 0x226b500
void Resource::Construct() {
    /* XP2 assembly
    0x226b500: push   rbp
    0x226b501: push   r15
    0x226b503: push   r14
    0x226b505: push   r13
    0x226b507: push   r12
    0x226b509: push   rbx
    0x226b50a: push   rax
    0x226b50b: mov    rbx,rdi
    0x226b50e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b513: mov    rax,QWORD PTR [rip+0x18aa276]        # 3b15790 <vtable for GameCore::Definition::Resource+0xee6e8>
    0x226b51a: add    rax,0x10
    0x226b51e: mov    QWORD PTR [rbx],rax
    0x226b521: lea    r14,[rbx+0x30]
    0x226b525: mov    rdi,r14
    0x226b528: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b52d: lea    r15,[rbx+0x38]
    0x226b531: mov    rdi,r15
    0x226b534: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b539: lea    r12,[rbx+0x40]
    0x226b53d: mov    rdi,r12
    0x226b540: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b545: lea    rbp,[rbx+0x48]
    0x226b549: mov    rdi,rbp
    0x226b54c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b551: lea    r13,[rbx+0x50]
    0x226b555: mov    rdi,r13
    0x226b558: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b55d: lea    rdi,[rbx+0x60]
    0x226b561: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b566: lea    rdi,[rbx+0x78]
    0x226b56a: call   1f5b160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::DefinitionReferenceCollection()@plt>
    0x226b56f: lea    rdi,[rbx+0x90]
    0x226b576: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x226b57b: lea    rdi,[rbx+0xa8]
    0x226b582: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x226b587: lea    rdi,[rbx+0xd0]
    0x226b58e: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x226b593: lea    rdi,[rbx+0xe8]
    0x226b59a: call   1e49f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::DefinitionReferenceCollection()@plt>
    0x226b59f: lea    rdi,[rbx+0x100]
    0x226b5a6: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x226b5ab: lea    rdi,[rbx+0x118]
    0x226b5b2: call   1f52cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x226b5b7: lea    rdi,[rbx+0x130]
    0x226b5be: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x226b5c3: add    rbx,0x148
    0x226b5ca: mov    rdi,rbx
    0x226b5cd: add    rsp,0x8
    0x226b5d1: pop    rbx
    0x226b5d2: pop    r12
    0x226b5d4: pop    r13
    0x226b5d6: pop    r14
    0x226b5d8: pop    r15
    0x226b5da: pop    rbp
    0x226b5db: jmp    1f21e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::DefinitionReferenceCollection()@plt>
    0x226b5e0: mov    QWORD PTR [rsp],rax
    0x226b5e4: mov    rdi,r13
    0x226b5e7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b5ec: jmp    226b5f2
    0x226b5ee: mov    QWORD PTR [rsp],rax
    0x226b5f2: mov    rdi,rbp
    0x226b5f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b5fa: jmp    226b600
    0x226b5fc: mov    QWORD PTR [rsp],rax
    0x226b600: mov    rdi,r12
    0x226b603: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b608: jmp    226b60e
    0x226b60a: mov    QWORD PTR [rsp],rax
    0x226b60e: mov    rdi,r15
    0x226b611: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b616: jmp    226b61c
    0x226b618: mov    QWORD PTR [rsp],rax
    0x226b61c: mov    rdi,r14
    0x226b61f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b624: mov    rdi,rbx
    0x226b627: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b62c: mov    rdi,QWORD PTR [rsp]
    0x226b630: call   1f76d40 <_Unwind_Resume@plt>
    0x226b635: mov    QWORD PTR [rsp],rax
    0x226b639: jmp    226b624
    */
    ::xp2::unimplemented(0x226b500);
}

// Linux XP2 RVA 0x226b640
void Resource::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226b650
void Resource::SetIsAdjacentToLand(bool value) {
    adjacent_land = value;
}

// Linux XP2 RVA 0x226b660
void Resource::SetIsClumped(bool value) {
    clumped = value;
}

// Linux XP2 RVA 0x226b690
void Resource::SetIsLakeEligible(bool value) {
    lake_eligible = value;
}

// Linux XP2 RVA 0x226b6a0
void Resource::SetIsNoRiver(bool value) {
    no_river = value;
}

// Linux XP2 RVA 0x226b6b0
void Resource::SetIsRequiresRiver(bool value) {
    requires_river = value;
}

// Linux XP2 RVA 0x226b6c0
void Resource::SetRevealedEra(std::int32_t value) {
    revealed_era = value;
}

// XP2 pending 0x227fb50
// XP2 pending 0x227fc10
void Resource::Destruct() {
    /* XP2 assembly
    0x227fb50: push   rbx
    0x227fb51: mov    rbx,rdi
    0x227fb54: mov    rax,QWORD PTR [rip+0x1895c35]        # 3b15790 <vtable for GameCore::Definition::Resource+0xee6e8>
    0x227fb5b: add    rax,0x10
    0x227fb5f: mov    QWORD PTR [rbx],rax
    0x227fb62: lea    rdi,[rbx+0x148]
    0x227fb69: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227fb6e: lea    rdi,[rbx+0x130]
    0x227fb75: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227fb7a: lea    rdi,[rbx+0x118]
    0x227fb81: call   1e986b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x227fb86: lea    rdi,[rbx+0x100]
    0x227fb8d: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x227fb92: lea    rdi,[rbx+0xe8]
    0x227fb99: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x227fb9e: lea    rdi,[rbx+0xd0]
    0x227fba5: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x227fbaa: lea    rdi,[rbx+0xa8]
    0x227fbb1: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x227fbb6: lea    rdi,[rbx+0x90]
    0x227fbbd: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x227fbc2: lea    rdi,[rbx+0x78]
    0x227fbc6: call   1e83c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::~DefinitionReferenceCollection()@plt>
    0x227fbcb: lea    rdi,[rbx+0x60]
    0x227fbcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fbd4: lea    rdi,[rbx+0x50]
    0x227fbd8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fbdd: lea    rdi,[rbx+0x48]
    0x227fbe1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbe6: lea    rdi,[rbx+0x40]
    0x227fbea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbef: lea    rdi,[rbx+0x38]
    0x227fbf3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbf8: lea    rdi,[rbx+0x30]
    0x227fbfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fc01: mov    rdi,rbx
    0x227fc04: pop    rbx
    0x227fc05: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fc10: push   rbx
    0x227fc11: mov    rbx,rdi
    0x227fc14: call   1ef6400 <GameCore::Definition::Resource::~Resource()@plt>
    0x227fc19: mov    rdi,rbx
    0x227fc1c: pop    rbx
    0x227fc1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fb50);
}

// Linux XP2 RVA 0x2283780
std::int32_t Resource::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x22fccb0
void Resource::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231dd80
void Resource::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231fb50
void Resource::SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    this->harvests = std::move(harvests.m_Items);
}

// Linux XP2 RVA 0x231fc10
void Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    improvement_adjacent_resource_collection = std::move(improvementAdjacentResourceCollection);
}

// Linux XP2 RVA 0x231fc40
void Resource::SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    improvements = std::move(improvementCollection.m_Items);
}

// Linux XP2 RVA 0x231fcd0
void Resource::SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection) {
    resource_project_collection = std::move(resourceProjectCollection);
}

// Linux XP2 RVA 0x231fd00
void Resource::SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    start_bias_resource_collection = std::move(startBiasResourceCollection);
}

// Linux XP2 RVA 0x231fd30
void Resource::SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection) {
    strategic_unit_collection = std::move(strategicUnitCollection);
}

// Linux XP2 RVA 0x2320020
void Resource::SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    trade_route_yield_changes = std::move(tradeRouteYieldChanges);
}

// Linux XP2 RVA 0x23200e0
void Resource::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    valid_terrains = GameCore::Definition::reference_indices(validTerrains);
}

// Linux XP2 RVA 0x23203d0
void Resource::SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    changes.clear();
    changes.reserve(yieldChangeCollection.GetCount());
    for (auto* row : yieldChangeCollection) changes.emplace_back(std::in_place, *row);
}

// Linux XP2 RVA 0x264cae0
const char* Resource::GetName() const {
    return display_name.c_str();
}

// Linux XP2 RVA 0x2216620
void Resource_ValidFeature::SetFeatureType(const char* value) {
    feature = value ? value : "";
}

// Linux XP2 RVA 0x2216640
void Resource_ValidFeature::SetResourceType(const char* value) {
    resource = value ? value : "";
}

// XP2 pending 0x226cf20
void Resource_ValidFeature::Construct() {
    /* XP2 assembly
    0x226cf20: push   r15
    0x226cf22: push   r14
    0x226cf24: push   rbx
    0x226cf25: mov    rbx,rdi
    0x226cf28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cf2d: mov    rax,QWORD PTR [rip+0x18b4554]        # 3b21488 <vtable for GameCore::Definition::Resource_ValidFeature+0xfa160>
    0x226cf34: add    rax,0x10
    0x226cf38: mov    QWORD PTR [rbx],rax
    0x226cf3b: lea    r14,[rbx+0x18]
    0x226cf3f: mov    rdi,r14
    0x226cf42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cf47: lea    rdi,[rbx+0x20]
    0x226cf4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cf50: pop    rbx
    0x226cf51: pop    r14
    0x226cf53: pop    r15
    0x226cf55: ret
    0x226cf56: mov    r15,rax
    0x226cf59: mov    rdi,r14
    0x226cf5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cf61: jmp    226cf66
    0x226cf63: mov    r15,rax
    0x226cf66: mov    rdi,rbx
    0x226cf69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cf6e: mov    rdi,r15
    0x226cf71: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226cf20);
}

// Linux XP2 RVA 0x226cf80
void Resource_ValidFeature::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// XP2 pending 0x227ff30
// XP2 pending 0x227ff60
void Resource_ValidFeature::Destruct() {
    /* XP2 assembly
    0x227ff30: push   rbx
    0x227ff31: mov    rbx,rdi
    0x227ff34: mov    rax,QWORD PTR [rip+0x18a154d]        # 3b21488 <vtable for GameCore::Definition::Resource_ValidFeature+0xfa160>
    0x227ff3b: add    rax,0x10
    0x227ff3f: mov    QWORD PTR [rbx],rax
    0x227ff42: lea    rdi,[rbx+0x20]
    0x227ff46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff4b: lea    rdi,[rbx+0x18]
    0x227ff4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff54: mov    rdi,rbx
    0x227ff57: pop    rbx
    0x227ff58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ff60: push   rbx
    0x227ff61: mov    rbx,rdi
    0x227ff64: call   1e58910 <GameCore::Definition::Resource_ValidFeature::~Resource_ValidFeature()@plt>
    0x227ff69: mov    rdi,rbx
    0x227ff6c: pop    rbx
    0x227ff6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ff30);
}

// Linux XP2 RVA 0x22ff3f0
void Resource_ValidFeature::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231df80
void Resource_ValidFeature::ResolveProperties(Database::IDatabaseQuery1*) {}

// XP2 pending 0x2194cd0
const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & Terrain::GetImprovementCollection() const {
    /* XP2 assembly
    0x2194cd0: lea    rax,[rdi+0x68]
    0x2194cd4: ret
    */
    ::xp2::unimplemented(0x2194cd0);
}

// Linux XP2 RVA 0x2219be0
void Terrain::SetName(const char* value) {
    display_name = value ? value : "";
}

// XP2 pending 0x2271ee0
void Terrain::Construct() {
    /* XP2 assembly
    0x2271ee0: push   r15
    0x2271ee2: push   r14
    0x2271ee4: push   rbx
    0x2271ee5: mov    rbx,rdi
    0x2271ee8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2271eed: mov    rax,QWORD PTR [rip+0x18af554]        # 3b21448 <vtable for GameCore::Definition::Terrain+0xf98e0>
    0x2271ef4: add    rax,0x10
    0x2271ef8: mov    QWORD PTR [rbx],rax
    0x2271efb: lea    r14,[rbx+0x38]
    0x2271eff: mov    rdi,r14
    0x2271f02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2271f07: lea    rdi,[rbx+0x40]
    0x2271f0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2271f10: lea    rdi,[rbx+0x50]
    0x2271f14: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f19: lea    rdi,[rbx+0x68]
    0x2271f1d: call   1e8ba40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f22: mov    rdi,rbx
    0x2271f25: sub    rdi,0xffffffffffffff80
    0x2271f29: call   1e839c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f2e: lea    rdi,[rbx+0x98]
    0x2271f35: call   1f3da40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::DefinitionReferenceCollection()@plt>
    0x2271f3a: add    rbx,0xb0
    0x2271f41: mov    rdi,rbx
    0x2271f44: pop    rbx
    0x2271f45: pop    r14
    0x2271f47: pop    r15
    0x2271f49: jmp    1e28940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::DefinitionReferenceCollection()@plt>
    0x2271f4e: mov    r15,rax
    0x2271f51: mov    rdi,r14
    0x2271f54: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2271f59: jmp    2271f5e
    0x2271f5b: mov    r15,rax
    0x2271f5e: mov    rdi,rbx
    0x2271f61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2271f66: mov    rdi,r15
    0x2271f69: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2271ee0);
}

// Linux XP2 RVA 0x2271f70
void Terrain::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x2271f80
void Terrain::SetAntiquityPriority(std::int32_t value) {
    antiquity_priority = value;
}

// Linux XP2 RVA 0x2271f90
void Terrain::SetAppeal(std::int32_t value) {
    appeal = value;
}

// Linux XP2 RVA 0x2271fa0
void Terrain::SetDefenseModifier(std::int32_t value) {
    defense_modifier = value;
}

// Linux XP2 RVA 0x2271fb0
void Terrain::SetIsHills(bool value) {
    hills = value;
}

// Linux XP2 RVA 0x2271fc0
void Terrain::SetIsImpassable(bool value) {
    impassable = value;
}

// Linux XP2 RVA 0x2271fd0
void Terrain::SetInfluenceCost(std::int32_t value) {
    influence_cost = value;
}

// Linux XP2 RVA 0x2271ff0
void Terrain::SetMovementCost(std::int32_t value) {
    movement_cost = value;
}

// Linux XP2 RVA 0x2272000
void Terrain::SetIsShallowWater(bool value) {
    shallow_water = value;
}

// Linux XP2 RVA 0x2272010
void Terrain::SetSightModifier(std::int32_t value) {
    sight_modifier = value;
}

// Linux XP2 RVA 0x2272020
void Terrain::SetSightThroughModifier(std::int32_t value) {
    sight_through_modifier = value;
}

// Linux XP2 RVA 0x2272030
void Terrain::SetIsWater(bool value) {
    water = value;
}

// XP2 pending 0x2280d00
// XP2 pending 0x2280d70
void Terrain::Destruct() {
    /* XP2 assembly
    0x2280d00: push   rbx
    0x2280d01: mov    rbx,rdi
    0x2280d04: mov    rax,QWORD PTR [rip+0x18a073d]        # 3b21448 <vtable for GameCore::Definition::Terrain+0xf98e0>
    0x2280d0b: add    rax,0x10
    0x2280d0f: mov    QWORD PTR [rbx],rax
    0x2280d12: lea    rdi,[rbx+0xb0]
    0x2280d19: call   1eee030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::~DefinitionReferenceCollection()@plt>
    0x2280d1e: lea    rdi,[rbx+0x98]
    0x2280d25: call   1f86690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::~DefinitionReferenceCollection()@plt>
    0x2280d2a: mov    rdi,rbx
    0x2280d2d: sub    rdi,0xffffffffffffff80
    0x2280d31: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d36: lea    rdi,[rbx+0x68]
    0x2280d3a: call   1f201b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d3f: lea    rdi,[rbx+0x50]
    0x2280d43: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d48: lea    rdi,[rbx+0x40]
    0x2280d4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280d51: lea    rdi,[rbx+0x38]
    0x2280d55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280d5a: mov    rdi,rbx
    0x2280d5d: pop    rbx
    0x2280d5e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280d70: push   rbx
    0x2280d71: mov    rbx,rdi
    0x2280d74: call   1eece00 <GameCore::Definition::Terrain::~Terrain()@plt>
    0x2280d79: mov    rdi,rbx
    0x2280d7c: pop    rbx
    0x2280d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280d00);
}

// Linux XP2 RVA 0x22821c0
std::int32_t Terrain::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x230b4b0
void Terrain::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231e980
void Terrain::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x2322840
void Terrain::SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    improvement_adjacent_terrain_collection = std::move(improvementAdjacentTerrainCollection);
}

// Linux XP2 RVA 0x2322b20
void Terrain::SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    improvement_collection = std::move(improvementCollection);
}

// Linux XP2 RVA 0x2322be0
void Terrain::SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    start_bias_terrain_collection = std::move(startBiasTerrainCollection);
}

// Linux XP2 RVA 0x2322ed0
void Terrain::SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses) {
    classes = GameCore::Definition::reference_indices(terrainClasses);
}

// Linux XP2 RVA 0x23231f0
void Terrain::SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources) {
    valid_resources = std::move(validResources);
}

// Linux XP2 RVA 0x295ba70
const char* Terrain::GetName() const {
    return display_name.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Map::Improvement {

// XP2 pending 0x2a3e760
GameCore::PlayerTypes Instance::GetOwner() const {
    /* XP2 assembly
    0x2a3e760: mov    rdi,QWORD PTR [rdi]
    0x2a3e763: jmp    1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    */
    ::xp2::unimplemented(0x2a3e760);
}

// XP2 pending 0x2a3e770
GameCore::Map::Improvement::IDType Instance::GetID() const {
    /* XP2 assembly
    0x2a3e770: push   rbx
    0x2a3e771: mov    rbx,rdi
    0x2a3e774: mov    rsi,QWORD PTR [rsi]
    0x2a3e777: call   1e62dd0 <GameCore::Map::Plot::Instance::GetImprovementID() const@plt>
    0x2a3e77c: mov    rax,rbx
    0x2a3e77f: pop    rbx
    0x2a3e780: ret
    */
    ::xp2::unimplemented(0x2a3e770);
}

// Linux XP2 RVA 0x2a3e910
Simulation::PlotYield::Index Yields::GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y,
    std::span<const Simulation::PlotYield::MapChange> changes) const {
    const auto* plot = map.GetPlot(x, y);
    return plot ? GetDistrictYieldFrom(district, yield, plot, changes) : 0;
}

// Linux XP2 RVA 0x2a3ed30
Simulation::PlotYield::Index Yields::GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotYield::Index x, Simulation::PlotYield::Index y) const {
    const auto* plot = map.GetPlot(x, y);
    return plot ? GetYieldFrom(improvement, yield, plot) : 0;
}

// Linux XP2 RVA 0x2a3edf0
Simulation::PlotYield::Index Yields::GetYieldFrom(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index yield, Simulation::PlotCoord location) const {
    const auto* plot = map.GetPlot(location);
    return plot ? GetYieldFrom(improvement, yield, plot) : 0;
}

// Linux XP2 RVA 0x2a40190
GameCore::AdjacencyBonusTypes Yields::GetAdjacencyBonusType(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city,
    Simulation::PlotYield::Index district, const GameCore::Map::Plot::Instance& neighbor, Simulation::PlotYield::Index direction, Simulation::PlotYield::Index& subtype) const {
    using enum GameCore::AdjacencyBonusTypes;
    if (!Simulation::PlotYield::in_range(defs.districts, district)) return NO_ADJACENCY;
    const auto& live = plots.at(neighbor.plot.index);
    const auto& tile = neighbor.CopiedFields() ? neighbor.CopiedFields()->tile : live;
    const auto district_type = neighbor.GetDistrictType();
    const auto typed = [&](GameCore::AdjacencyBonusTypes bonus, Simulation::PlotYield::Index type) {
        subtype = type;
        return bonus;
    };
    const auto other_district = [&] {
        return live.owner == player && district_type != -1 && !live.IsInternalOnlyDistrict(defs)
            && live.IsDistrictComplete();
    };
    const auto crosses_river = [&] {
        const auto location = neighbor.plot.GetLocation();
        const auto* center = map.GetAdjacentPlot(location, direction > 2 ? direction - 3 : direction + 3);
        if (!center) return false;
        const auto& edges = neighbor.terrain.edges;
        const auto found = edges.find(center->index);
        return found != edges.end()
            && found->second.IsRiverCrossing(map.GetDirectionToPlot(center->GetLocation(), location));
    };

    // First matching selector wins, regardless of yield or TilesRequired.
    for (const auto index : defs.districts[district].adjacency) {
        if (index == -1) continue;
        const auto& row = defs.adjacency.at(index);
        if (!IsBonusValid(player, &row)) continue;
        const auto resource = ReadRevealedResource(player, neighbor.plot.index);
        if (resource != -1) {
            const auto& type = defs.resources.at(resource);
            if (type.class_hash != Simulation::PlotYield::artifact_class) {
                if (row.sea_resource && tile.IsWater(defs)) return ADJACENCY_SEA_RESOURCE;
                if (row.resource) return ADJACENCY_RESOURCE;
            }
            if (type.GetResourceClassType() == row.resource_class) return ADJACENCY_RESOURCE_CLASS;
        }
        if (row.other_district && other_district() && !live.IsDistrictPillaged())
            return typed(ADJACENCY_DISTRICT, district_type);
        if (row.natural_wonder && tile.IsNaturalWonder(defs)) return ADJACENCY_NATURAL_WONDER;
        if (row.feature != -1 && row.feature == tile.feature)
            return typed(ADJACENCY_FEATURE, tile.feature);
        if (row.improvement != -1 && row.improvement == tile.improvement && !tile.pillaged)
            return typed(ADJACENCY_IMPROVEMENT, tile.improvement);
        if (row.terrain != -1 && row.terrain == tile.terrain)
            return typed(ADJACENCY_TERRAIN, tile.terrain);
        if (row.district != -1 && row.district == district_type)
            return typed(live.IsInternalOnlyDistrict(defs) ? ADJACENCY_WONDER : ADJACENCY_DISTRICT,
                district_type);
        if (row.river && crosses_river()) return ADJACENCY_RIVER;
    }

    if (!players.IsValid(player)) return NO_ADJACENCY;
    const auto* owner = FindCity(player, city);
    if (!owner) return NO_ADJACENCY;
    for (const auto& row : owner->GetDynamicAdjacencyBonuses(defs, district, -1)) {
        if (!row.adjacent_district && row.minimum_appeal < 0 && !row.river) {
            if (row.feature == -1 && row.improvement == -1 && row.terrain == tile.terrain)
                return typed(ADJACENCY_TERRAIN, tile.terrain);
            if (row.terrain == -1 && row.improvement == -1 && row.feature == tile.feature)
                return typed(ADJACENCY_FEATURE, tile.feature);
            if (row.terrain == -1 && row.feature == -1 && row.improvement == tile.improvement)
                return typed(ADJACENCY_IMPROVEMENT, tile.improvement);
        }
        if (row.river && crosses_river()) return ADJACENCY_RIVER;
        if (row.adjacent_district && other_district()) return typed(ADJACENCY_DISTRICT, district_type);
    }
    return NO_ADJACENCY;
}

// XP2 pending 0x2a409a0
String::Basic Yields::GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2a409a0: push   rbp
    0x2a409a1: push   r15
    0x2a409a3: push   r14
    0x2a409a5: push   r13
    0x2a409a7: push   r12
    0x2a409a9: push   rbx
    0x2a409aa: sub    rsp,0xd8
    0x2a409b1: mov    QWORD PTR [rsp+0x18],r9
    0x2a409b6: mov    ebx,r8d
    0x2a409b9: mov    ebp,ecx
    0x2a409bb: mov    DWORD PTR [rsp+0x14],edx
    0x2a409bf: mov    QWORD PTR [rsp+0x30],rsi
    0x2a409c4: mov    r15,rdi
    0x2a409c7: lea    rdi,[rsp+0x8]
    0x2a409cc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a409d1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2a409d6: mov    rdi,rax
    0x2a409d9: mov    esi,ebx
    0x2a409db: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2a409e0: test   rax,rax
    0x2a409e3: je     2a40fa7
    0x2a409e9: mov    DWORD PTR [rsp+0x24],ebp
    0x2a409ed: mov    DWORD PTR [rsp+0x20],ebx
    0x2a409f1: mov    QWORD PTR [rsp+0x28],r15
    0x2a409f6: mov    rdi,rax
    0x2a409f9: call   1ee0230 <GameCore::Definition::District::GetAdjacencyYieldChanges() const@plt>
    0x2a409fe: mov    rbp,rax
    0x2a40a01: mov    rdi,rbp
    0x2a40a04: call   1f20cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::begin() const@plt>
    0x2a40a09: mov    r15,rax
    0x2a40a0c: mov    rdi,rbp
    0x2a40a0f: call   1e67400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::end() const@plt>
    0x2a40a14: mov    r12,rax
    0x2a40a17: mov    bl,0x1
    0x2a40a19: cmp    r15,r12
    0x2a40a1c: je     2a40ad4
    0x2a40a22: lea    r13,[rsp+0x58]
    0x2a40a27: nop    WORD PTR [rax+rax*1+0x0]
    0x2a40a30: mov    rdi,QWORD PTR [r15]
    0x2a40a33: call   1f566e0 <GameCore::Definition::District_Adjacency::GetYieldChangeReference() const@plt>
    0x2a40a38: mov    rbp,rax
    0x2a40a3b: test   rbp,rbp
    0x2a40a3e: je     2a40ac7
    0x2a40a44: mov    QWORD PTR [rsp],0x0
    0x2a40a4c: xor    r9d,r9d
    0x2a40a4f: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a40a54: mov    esi,DWORD PTR [rsp+0x14]
    0x2a40a58: mov    rdx,rbp
    0x2a40a5b: mov    ecx,DWORD PTR [rsp+0x110]
    0x2a40a62: mov    r8,QWORD PTR [rsp+0x18]
    0x2a40a67: call   1f70a70 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::Definition::Adjacency_YieldChange const*, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*, std::__1::vector<int, std::__1::allocator<int> >*) const@plt>
    0x2a40a6c: mov    r14d,eax
    0x2a40a6f: test   r14d,r14d
    0x2a40a72: je     2a40ac7
    0x2a40a74: test   bl,0x1
    0x2a40a77: jne    2a40a8a
    0x2a40a79: lea    rdi,[rsp+0x8]
    0x2a40a7e: lea    rsi,[rip+0x4c7367]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40a85: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40a8a: mov    rdi,rbp
    0x2a40a8d: call   1f2ce50 <GameCore::Definition::Adjacency_YieldChange::GetDescription() const@plt>
    0x2a40a92: mov    rdi,r13
    0x2a40a95: mov    rsi,rax
    0x2a40a98: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40a9d: mov    rdi,r13
    0x2a40aa0: mov    esi,r14d
    0x2a40aa3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40aa8: mov    rdi,r13
    0x2a40aab: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ab0: lea    rdi,[rsp+0x8]
    0x2a40ab5: mov    rsi,rax
    0x2a40ab8: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40abd: mov    rdi,r13
    0x2a40ac0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ac5: xor    ebx,ebx
    0x2a40ac7: add    r15,0x8
    0x2a40acb: cmp    r12,r15
    0x2a40ace: jne    2a40a30
    0x2a40ad4: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2a40ad9: mov    r15,QWORD PTR [rsp+0x28]
    0x2a40ade: mov    rdi,rax
    0x2a40ae1: mov    esi,DWORD PTR [rsp+0x14]
    0x2a40ae5: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2a40aea: test   al,al
    0x2a40aec: mov    ebp,DWORD PTR [rsp+0x24]
    0x2a40af0: je     2a40f98
    0x2a40af6: mov    edi,DWORD PTR [rsp+0x14]
    0x2a40afa: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a40aff: mov    rdi,rax
    0x2a40b02: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a40b07: mov    rdi,rax
    0x2a40b0a: mov    esi,ebp
    0x2a40b0c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a40b11: test   rax,rax
    0x2a40b14: je     2a40f98
    0x2a40b1a: lea    rdi,[rsp+0x38]
    0x2a40b1f: mov    rsi,rax
    0x2a40b22: mov    edx,DWORD PTR [rsp+0x20]
    0x2a40b26: mov    ecx,DWORD PTR [rsp+0x110]
    0x2a40b2d: call   1e2ba50 <GameCore::City::Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes, GameCore::YieldTypes) const@plt>
    0x2a40b32: lea    r14,[rsp+0x38]
    0x2a40b37: mov    rdi,r14
    0x2a40b3a: call   1ebf400 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::begin()@plt>
    0x2a40b3f: mov    rbp,rax
    0x2a40b42: mov    rdi,r14
    0x2a40b45: call   1ec0fe0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::end()@plt>
    0x2a40b4a: mov    r12,rax
    0x2a40b4d: cmp    rbp,r12
    0x2a40b50: je     2a40f8e
    0x2a40b56: sub    r12,rbp
    0x2a40b59: add    rbp,0x28
    0x2a40b5d: nop    DWORD PTR [rax]
    0x2a40b60: cmp    DWORD PTR [rbp-0x20],0xffffffff
    0x2a40b64: jne    2a40b90
    0x2a40b66: cmp    DWORD PTR [rbp-0x1c],0xffffffff
    0x2a40b6a: jne    2a40b90
    0x2a40b6c: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40b70: jne    2a40b90
    0x2a40b72: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40b76: jns    2a40b90
    0x2a40b78: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40b7c: je     2a40c7f
    0x2a40b82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a40b90: xor    r13d,r13d
    0x2a40b93: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40b97: jne    2a40da0
    0x2a40b9d: cmp    DWORD PTR [rbp-0x1c],0xffffffff
    0x2a40ba1: jne    2a40bb9
    0x2a40ba3: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40ba7: jne    2a40bb9
    0x2a40ba9: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40bad: jns    2a40bb9
    0x2a40baf: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40bb3: je     2a40d0f
    0x2a40bb9: mov    r14d,r13d
    0x2a40bbc: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40bc0: jne    2a40d9d
    0x2a40bc6: cmp    DWORD PTR [rbp-0x20],0xffffffff
    0x2a40bca: jne    2a40d9d
    0x2a40bd0: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40bd4: jne    2a40d9d
    0x2a40bda: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40bde: jns    2a40d9d
    0x2a40be4: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40be8: jne    2a40d9d
    0x2a40bee: mov    esi,DWORD PTR [rbp-0x1c]
    0x2a40bf1: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40bf4: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40bf9: call   1eb9070 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40bfe: mov    r13d,eax
    0x2a40c01: add    r13d,r14d
    0x2a40c04: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40c07: cmp    ecx,0x2
    0x2a40c0a: jl     2a40c15
    0x2a40c0c: mov    eax,r13d
    0x2a40c0f: cdq
    0x2a40c10: idiv   ecx
    0x2a40c12: mov    r13d,eax
    0x2a40c15: test   r13d,r13d
    0x2a40c18: jle    2a40da0
    0x2a40c1e: test   bl,0x1
    0x2a40c21: jne    2a40c34
    0x2a40c23: lea    rdi,[rsp+0x8]
    0x2a40c28: lea    rsi,[rip+0x4c71bd]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40c2f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40c34: mov    rdi,rbp
    0x2a40c37: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40c3c: lea    rbx,[rsp+0x58]
    0x2a40c41: mov    rdi,rbx
    0x2a40c44: mov    rsi,rax
    0x2a40c47: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40c4c: mov    rdi,rbx
    0x2a40c4f: mov    esi,r13d
    0x2a40c52: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40c57: lea    rdi,[rsp+0x58]
    0x2a40c5c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40c61: lea    rdi,[rsp+0x8]
    0x2a40c66: mov    rsi,rax
    0x2a40c69: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40c6e: lea    rdi,[rsp+0x58]
    0x2a40c73: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40c78: xor    ebx,ebx
    0x2a40c7a: jmp    2a40da0
    0x2a40c7f: mov    esi,DWORD PTR [rbp-0x24]
    0x2a40c82: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40c85: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40c8a: call   1e37da0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::TerrainTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40c8f: mov    r13d,eax
    0x2a40c92: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40c95: cmp    ecx,0x2
    0x2a40c98: jl     2a40ca3
    0x2a40c9a: mov    eax,r13d
    0x2a40c9d: cdq
    0x2a40c9e: idiv   ecx
    0x2a40ca0: mov    r13d,eax
    0x2a40ca3: test   r13d,r13d
    0x2a40ca6: jle    2a40d00
    0x2a40ca8: test   bl,0x1
    0x2a40cab: jne    2a40cbe
    0x2a40cad: lea    rdi,[rsp+0x8]
    0x2a40cb2: lea    rsi,[rip+0x4c7133]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40cb9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40cbe: mov    rdi,rbp
    0x2a40cc1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40cc6: lea    r14,[rsp+0x58]
    0x2a40ccb: mov    rdi,r14
    0x2a40cce: mov    rsi,rax
    0x2a40cd1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40cd6: mov    rdi,r14
    0x2a40cd9: mov    esi,r13d
    0x2a40cdc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40ce1: mov    rdi,r14
    0x2a40ce4: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ce9: lea    rdi,[rsp+0x8]
    0x2a40cee: mov    rsi,rax
    0x2a40cf1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40cf6: mov    rdi,r14
    0x2a40cf9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40cfe: xor    ebx,ebx
    0x2a40d00: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40d04: jne    2a40da0
    0x2a40d0a: jmp    2a40b9d
    0x2a40d0f: mov    esi,DWORD PTR [rbp-0x20]
    0x2a40d12: mov    edx,DWORD PTR [rbp-0x8]
    0x2a40d15: mov    rcx,QWORD PTR [rsp+0x18]
    0x2a40d1a: call   1e48ec0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::FeatureTypes, int, GameCore::Map::Plot::Instance const*) const@plt>
    0x2a40d1f: mov    r14d,eax
    0x2a40d22: add    r14d,r13d
    0x2a40d25: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40d28: cmp    ecx,0x2
    0x2a40d2b: jl     2a40d36
    0x2a40d2d: mov    eax,r14d
    0x2a40d30: cdq
    0x2a40d31: idiv   ecx
    0x2a40d33: mov    r14d,eax
    0x2a40d36: test   r14d,r14d
    0x2a40d39: jle    2a40d93
    0x2a40d3b: test   bl,0x1
    0x2a40d3e: jne    2a40d51
    0x2a40d40: lea    rdi,[rsp+0x8]
    0x2a40d45: lea    rsi,[rip+0x4c70a0]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40d4c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40d51: mov    rdi,rbp
    0x2a40d54: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40d59: lea    r13,[rsp+0x58]
    0x2a40d5e: mov    rdi,r13
    0x2a40d61: mov    rsi,rax
    0x2a40d64: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40d69: mov    rdi,r13
    0x2a40d6c: mov    esi,r14d
    0x2a40d6f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40d74: mov    rdi,r13
    0x2a40d77: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40d7c: lea    rdi,[rsp+0x8]
    0x2a40d81: mov    rsi,rax
    0x2a40d84: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40d89: mov    rdi,r13
    0x2a40d8c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40d91: xor    ebx,ebx
    0x2a40d93: cmp    DWORD PTR [rbp-0x24],0xffffffff
    0x2a40d97: je     2a40bc6
    0x2a40d9d: mov    r13d,r14d
    0x2a40da0: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40da5: mov    rax,QWORD PTR [rdi]
    0x2a40da8: call   QWORD PTR [rax+0x38]
    0x2a40dab: mov    rdi,rax
    0x2a40dae: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x2a40db3: cmp    eax,DWORD PTR [rsp+0x14]
    0x2a40db7: jne    2a40e55
    0x2a40dbd: cmp    BYTE PTR [rbp-0x17],0x0
    0x2a40dc1: je     2a40ef3
    0x2a40dc7: mov    esi,DWORD PTR [rbp-0x8]
    0x2a40dca: xor    ecx,ecx
    0x2a40dcc: mov    rdx,QWORD PTR [rsp+0x18]
    0x2a40dd1: call   1f77820 <GameCore::Map::Improvement::Yields::GetYieldFromAdjacentDistrict(int, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2a40dd6: mov    r14d,eax
    0x2a40dd9: add    r14d,r13d
    0x2a40ddc: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40ddf: cmp    ecx,0x2
    0x2a40de2: jl     2a40ded
    0x2a40de4: mov    eax,r14d
    0x2a40de7: cdq
    0x2a40de8: idiv   ecx
    0x2a40dea: mov    r14d,eax
    0x2a40ded: test   r14d,r14d
    0x2a40df0: jle    2a40e58
    0x2a40df2: test   bl,0x1
    0x2a40df5: jne    2a40e08
    0x2a40df7: lea    rdi,[rsp+0x8]
    0x2a40dfc: lea    rsi,[rip+0x4c6fe9]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40e03: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40e08: mov    rdi,rbp
    0x2a40e0b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40e10: lea    rbx,[rsp+0x58]
    0x2a40e15: mov    rdi,rbx
    0x2a40e18: mov    rsi,rax
    0x2a40e1b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40e20: mov    rdi,rbx
    0x2a40e23: mov    esi,r14d
    0x2a40e26: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40e2b: mov    rdi,rbx
    0x2a40e2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40e33: lea    rdi,[rsp+0x8]
    0x2a40e38: mov    rsi,rax
    0x2a40e3b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40e40: mov    rdi,rbx
    0x2a40e43: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40e48: xor    ebx,ebx
    0x2a40e4a: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40e4e: jns    2a40e62
    0x2a40e50: jmp    2a40f00
    0x2a40e55: mov    r14d,r13d
    0x2a40e58: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40e5c: js     2a40f00
    0x2a40e62: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40e67: mov    rax,QWORD PTR [rdi]
    0x2a40e6a: call   QWORD PTR [rax+0x30]
    0x2a40e6d: cmp    eax,DWORD PTR [rbp-0x14]
    0x2a40e70: jl     2a40f00
    0x2a40e76: add    r14d,DWORD PTR [rbp-0x8]
    0x2a40e7a: mov    ecx,DWORD PTR [rbp-0xc]
    0x2a40e7d: cmp    ecx,0x2
    0x2a40e80: jl     2a40e8b
    0x2a40e82: mov    eax,r14d
    0x2a40e85: cdq
    0x2a40e86: idiv   ecx
    0x2a40e88: mov    r14d,eax
    0x2a40e8b: test   r14d,r14d
    0x2a40e8e: jle    2a40f00
    0x2a40e90: test   bl,0x1
    0x2a40e93: jne    2a40ea6
    0x2a40e95: lea    rdi,[rsp+0x8]
    0x2a40e9a: lea    rsi,[rip+0x4c6f4b]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40ea1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40ea6: mov    rdi,rbp
    0x2a40ea9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40eae: lea    rbx,[rsp+0x58]
    0x2a40eb3: mov    rdi,rbx
    0x2a40eb6: mov    rsi,rax
    0x2a40eb9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40ebe: mov    rdi,rbx
    0x2a40ec1: mov    esi,r14d
    0x2a40ec4: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40ec9: mov    rdi,rbx
    0x2a40ecc: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40ed1: lea    rdi,[rsp+0x8]
    0x2a40ed6: mov    rsi,rax
    0x2a40ed9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40ede: mov    rdi,rbx
    0x2a40ee1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ee6: xor    ebx,ebx
    0x2a40ee8: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40eec: jne    2a40f06
    0x2a40eee: jmp    2a40f80
    0x2a40ef3: mov    r14d,r13d
    0x2a40ef6: cmp    DWORD PTR [rbp-0x14],0x0
    0x2a40efa: jns    2a40e62
    0x2a40f00: cmp    BYTE PTR [rbp-0x18],0x0
    0x2a40f04: je     2a40f80
    0x2a40f06: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a40f0b: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2a40f10: test   al,al
    0x2a40f12: je     2a40f80
    0x2a40f14: add    r14d,DWORD PTR [rbp-0x8]
    0x2a40f18: jle    2a40f80
    0x2a40f1a: test   bl,0x1
    0x2a40f1d: jne    2a40f30
    0x2a40f1f: lea    rdi,[rsp+0x8]
    0x2a40f24: lea    rsi,[rip+0x4c6ec1]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x2a40f2b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40f30: mov    rdi,rbp
    0x2a40f33: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a40f38: lea    rbx,[rsp+0x58]
    0x2a40f3d: mov    rdi,rbx
    0x2a40f40: mov    rsi,rax
    0x2a40f43: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a40f48: mov    rdi,rbx
    0x2a40f4b: mov    esi,r14d
    0x2a40f4e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a40f53: mov    rdi,rbx
    0x2a40f56: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a40f5b: lea    rdi,[rsp+0x8]
    0x2a40f60: mov    rsi,rax
    0x2a40f63: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2a40f68: mov    rdi,rbx
    0x2a40f6b: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40f70: xor    ebx,ebx
    0x2a40f72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a40f80: add    rbp,0x30
    0x2a40f84: add    r12,0xffffffffffffffd0
    0x2a40f88: jne    2a40b60
    0x2a40f8e: lea    rdi,[rsp+0x38]
    0x2a40f93: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a40f98: lea    rsi,[rsp+0x8]
    0x2a40f9d: mov    rdi,r15
    0x2a40fa0: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a40fa5: jmp    2a40fb1
    0x2a40fa7: xor    esi,esi
    0x2a40fa9: mov    rdi,r15
    0x2a40fac: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a40fb1: lea    rdi,[rsp+0x8]
    0x2a40fb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a40fbb: mov    rax,r15
    0x2a40fbe: add    rsp,0xd8
    0x2a40fc5: pop    rbx
    0x2a40fc6: pop    r12
    0x2a40fc8: pop    r13
    0x2a40fca: pop    r14
    0x2a40fcc: pop    r15
    0x2a40fce: pop    rbp
    0x2a40fcf: ret
    0x2a40fd0: jmp    2a41010
    0x2a40fd2: jmp    2a41010
    0x2a40fd4: jmp    2a41010
    0x2a40fd6: jmp    2a41010
    0x2a40fd8: jmp    2a41010
    0x2a40fda: jmp    2a40fff
    0x2a40fdc: jmp    2a40ff0
    0x2a40fde: jmp    2a40fff
    0x2a40fe0: jmp    2a40fff
    0x2a40fe2: jmp    2a40ff0
    0x2a40fe4: jmp    2a40ff0
    0x2a40fe6: jmp    2a40fff
    0x2a40fe8: jmp    2a40fff
    0x2a40fea: jmp    2a40fff
    0x2a40fec: jmp    2a40ff0
    0x2a40fee: jmp    2a40ff0
    0x2a40ff0: mov    rbx,rax
    0x2a40ff3: lea    rdi,[rsp+0x58]
    0x2a40ff8: call   1e2f960 <Localization::String::~String()@plt>
    0x2a40ffd: jmp    2a41002
    0x2a40fff: mov    rbx,rax
    0x2a41002: lea    rdi,[rsp+0x38]
    0x2a41007: call   1eeabd0 <eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>::~vector()@plt>
    0x2a4100c: jmp    2a41022
    0x2a4100e: jmp    2a41010
    0x2a41010: mov    rbx,rax
    0x2a41013: jmp    2a41022
    0x2a41015: mov    rbx,rax
    0x2a41018: lea    rdi,[rsp+0x58]
    0x2a4101d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a41022: lea    rdi,[rsp+0x8]
    0x2a41027: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a4102c: mov    rdi,rbx
    0x2a4102f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a409a0);
}

// XP2 pending 0x2a412e0
Yields::YieldContributions::YieldContributions() {
    /* XP2 assembly
    0x2a412e0: xorps  xmm0,xmm0
    0x2a412e3: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a412e7: mov    QWORD PTR [rdi+0x18],0x0
    0x2a412ef: ret
    */
    ::xp2::unimplemented(0x2a412e0);
}

// XP2 pending 0x2a412f0
Yields::YieldContributions::~YieldContributions() {
    /* XP2 assembly
    0x2a412f0: add    rdi,0x8
    0x2a412f4: jmp    1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x2a412f0);
}

// XP2 pending 0x2a41530
Yields::YieldContributions::YieldContributions(Yields::YieldContributions &&) {
    /* XP2 assembly
    0x2a41530: mov    eax,DWORD PTR [rsi]
    0x2a41532: mov    DWORD PTR [rdi],eax
    0x2a41534: xorps  xmm0,xmm0
    0x2a41537: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a4153b: mov    QWORD PTR [rdi+0x18],0x0
    0x2a41543: mov    rax,QWORD PTR [rsi+0x8]
    0x2a41547: mov    QWORD PTR [rdi+0x8],rax
    0x2a4154b: mov    rax,QWORD PTR [rsi+0x10]
    0x2a4154f: mov    QWORD PTR [rdi+0x10],rax
    0x2a41553: mov    rax,QWORD PTR [rsi+0x18]
    0x2a41557: mov    QWORD PTR [rdi+0x18],rax
    0x2a4155b: movups XMMWORD PTR [rsi+0x8],xmm0
    0x2a4155f: mov    QWORD PTR [rsi+0x18],0x0
    0x2a41567: ret
    */
    ::xp2::unimplemented(0x2a41530);
}

} // namespace GameCore::Map::Improvement

namespace GameEffects {

// XP2 pending 0x23f1c80
void PlotYieldData::Construct(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride) {
    /* XP2 assembly
    0x23f1c80: mov    QWORD PTR [rdi],rdx
    0x23f1c83: mov    QWORD PTR [rdi+0x8],rsi
    0x23f1c87: mov    DWORD PTR [rdi+0x10],ecx
    0x23f1c8a: xorps  xmm0,xmm0
    0x23f1c8d: movups XMMWORD PTR [rdi+0x18],xmm0
    0x23f1c91: mov    QWORD PTR [rdi+0x28],0x0
    0x23f1c99: ret
    */
    ::xp2::unimplemented(0x23f1c80);
}

// XP2 pending 0x23f1ca0
const GameCore::City::Instance * PlotYieldData::GetCity() const {
    /* XP2 assembly
    0x23f1ca0: mov    rax,QWORD PTR [rdi]
    0x23f1ca3: ret
    */
    ::xp2::unimplemented(0x23f1ca0);
}

// XP2 pending 0x243d770
void PlotYieldData::Destruct() {
    /* XP2 assembly
    0x243d770: add    rdi,0x18
    0x243d774: jmp    1fa5020 <std::__1::__vector_base<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x243d770);
}

} // namespace GameEffects
