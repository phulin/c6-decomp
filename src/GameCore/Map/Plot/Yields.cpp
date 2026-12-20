#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "Simulation/PlotYield/ReferenceIndices.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/WarEvaluation.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "Hex/GridPolicy_Base.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/OwnerAnalyzer.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"
#include "GameCore/AI/AdjustIgnoreZocEffect.hpp"
#include "GameCore/AI/AdjustUnitExtraMovesEffect.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
#include "GameCore/AI/AdjustMoveAndAttackEffect.hpp"
#include "GameCore/AI/AdjustSeeThroughEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/City/Culture.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Resources.hpp"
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
#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "Serialization/GameStream.hpp"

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

template<class Definition, class Resolved>
auto yield_rows(const GameCore::Definition::DefinitionReferenceCollection<Definition>& refs,
                const std::vector<Resolved>& resolved) {
    const auto count = refs.GetCount() ? refs.m_Items.size() : resolved.size();
    return std::views::iota(std::size_t{}, count) | std::views::transform(
        [&refs, &resolved](std::size_t i) -> std::optional<ResolvedYieldRow<Definition>> {
            if (!refs.GetCount()) return resolved[i];
            if (const auto* row = refs.m_Items[i]) return ResolvedYieldRow<Definition>{*row};
            return {};
        });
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
const GameCore::Definition::Feature_YieldChangeReferenceCollection& Feature::GetYieldChanges() const {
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
const GameCore::Definition::Resource_HarvestReferenceCollection& Resource::GetHarvests() const {
    return harvests;
}

// Linux XP2 RVA 0x2194c70
const GameCore::Definition::Improvement_ValidResourceReferenceCollection& Resource::GetImprovementCollection() const {
    return improvements;
}

// Linux XP2 RVA 0x2d0cc80
const GameCore::Definition::TerrainReferenceCollection& Resource::GetValidTerrains() const {
    return valid_terrain_refs;
}

// Linux XP2 RVA 0x21d6820
const GameCore::Definition::Resource_YieldChangeReferenceCollection& Resource::GetYieldChangeCollection() const {
    return yield_change_collection;
}

} // namespace GameCore::Definition

namespace GameEffects {

// Linux XP2 RVA 0x23f1c80
PlotYieldData::PlotYieldData(const GameCore::Map::Plot::Instance* plot, const GameCore::City::Instance* city,
                             GameCore::ImprovementTypes improvement)
    : m_pCity(city), m_pPlot(plot), m_eImprovementOverride(improvement) {}

// Linux XP2 RVA 0x243d770
PlotYieldData::~PlotYieldData() = default;

// Linux XP2 RVA 0x23f1ca0
const GameCore::City::Instance* PlotYieldData::GetCity() const { return m_pCity; }

// Linux XP2 RVA 0x23ee2e0
const GameCore::Map::Plot::Instance* PlotYieldData::GetPlot() const { return m_pPlot; }

// Linux XP2 RVA 0x2342580
PlotIndex PlotYieldData::GetPlotIndex() const {
    return m_pPlot ? m_pPlot->plot.GetIndex(m_pPlot->GetMap()) : -1;
}

// Linux XP2 RVA 0x23ee420
GameCore::PlotCoord PlotYieldData::GetPlotLocation() const {
    return m_pPlot ? m_pPlot->plot.GetLocation() : GameCore::PlotCoord::Default();
}

// Linux XP2 RVA 0x238e3a0
GameCore::ImprovementTypes PlotYieldData::GetImprovementOverride() const { return m_eImprovementOverride; }

// Linux XP2 RVA 0x23f1ce0
std::vector<std::tuple<GameCore::YieldTypes, int>> PlotYieldData::GetPlotYields() const { return m_PlotYields; }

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
const GameCore::Definition::TerrainClassReferenceCollection& Terrain::GetTerrainClasses() const {
    return terrain_classes;
}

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
const GameCore::Definition::FeatureReferenceCollection& Feature::GetAdjacentFeatures() const {
    return adjacent_feature_refs;
}

// Linux XP2 RVA 0x2d19c40
const GameCore::Definition::TerrainReferenceCollection& Feature::GetAdjacentTerrains() const {
    return adjacent_terrain_refs;
}

// Linux XP2 RVA 0x2bf6a90
const GameCore::Definition::Feature_AdjacentYieldReferenceCollection& Feature::GetAdjacentYields() const {
    return adjacent_yields;
}

// Linux XP2 RVA 0x21d6780
const GameCore::Definition::Feature_RemoveReferenceCollection& Feature::GetFeatureRemoveCollection() const { return removal_yields; }

// Linux XP2 RVA 0x2d19c80
const GameCore::Definition::TerrainReferenceCollection& Feature::GetNotAdjacentTerrains() const {
    return not_adjacent_terrain_refs;
}

// Linux XP2 RVA 0x2d19ca0
const GameCore::Definition::FeatureReferenceCollection& Feature::GetNotNearFeatures() const {
    return not_near_feature_refs;
}

// Linux XP2 RVA 0x26d1570
const Technology* Feature::GetRemoveTechReference() const { return remove_tech; }

// Linux XP2 RVA 0x2d19cb0
const GameCore::Definition::TerrainReferenceCollection& Feature::GetValidTerrains() const {
    return valid_terrain_refs;
}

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

Instance::Instance(GameCore::Map::IInstance::Plot identity) : plot(identity) {}

// Linux XP2 RVA 0x27f7e80
bool Instance::IsFinalKindOf(Simulation::PlotYield::Hash type) {
    return type == 0x49ec56a8;
}

} // namespace GameCore::Cache::Map::Plot

namespace Simulation::PlotYield {

PlotInput::PlotInput(const GameCore::Map::IInstance::Plot& live)
    : plot(live), is_final_kind_of(Plot::IsFinalKindOf) {}

PlotInput::PlotInput(const GameCore::Cache::Map::Plot::Instance& cache)
    : plot(cache.plot), is_final_kind_of(GameCore::Cache::Map::Plot::Instance::IsFinalKindOf) {}

// Linux XP2 RVA 0x2bca7f0
const PropertyMap& Plot::GetDynamicProperties() const {
    return properties ? *properties : empty_properties;
}

// Linux XP2 RVA 0x2bca810
const PropertyMap& Plot::GetDynamicProperties(Hash key) const {
    const auto& root = GetDynamicProperties();
    if (key == root_properties) return root;
    // The host keyed-container conversion (Civ6 VA 0x39673c0) also accepts tag 22.
    const auto* value = find_property(root, key);
    if (value && (value->type == 10 || value->type == 22) && value->entries) {
        return *value->entries;
    }
    return empty_properties;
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

// Linux XP2 RVA 0x23531c0
void PlotYieldData::ChangePlotYield(GameCore::YieldTypes type, int amount) {
    const auto row = std::ranges::find_if(m_PlotYields,
        // Linux XP2 RVA 0x241a0c0
        [&type](const YieldData& entry) { return std::get<0>(entry) == type; });
    if (row == m_PlotYields.end()) {
        m_PlotYields.emplace_back(type, amount);
    } else {
        auto& value = std::get<1>(*row);
        value = Simulation::PlotYield::add(value, amount);
    }
}

// Linux XP2 RVA 0x23f1cb0
int PlotYieldData::GetPlotYield(GameCore::YieldTypes type) const {
    for (const auto& [yield, value] : m_PlotYields)
        if (yield == type) return value;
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

Index CityState::GetYieldPerFlood(Index yield) const {
    if (buildings && buildings->parent)
        return buildings->GetCity().GetYieldPerFlood(GameCore::YieldTypes(yield));
    return in_range(per_flood, yield) ? per_flood[yield] : per_flood_fallback;
}

// Linux XP2 RVA 0x2898170
bool CityState::HasCityTerrainAdjacentImprovementModifier(Index terrain, Index yield) const {
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.terrain_modifiers : terrain_modifiers;
    for (const auto& row : rows) {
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
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.terrain_modifiers : terrain_modifiers;
    for (const auto& row : rows) {
        if (row.terrain == terrain && row.improvement == improvement && row.change.yield == yield) {
            total = add(total, q8(row.change.amount));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2898490
Index CityState::GetYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement) const {
    Index total = 0;
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.class_modifiers : class_modifiers;
    for (const auto& row : rows) {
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
            for (auto index : Simulation::PlotYield::indices(defs.terrains[type].GetTerrainClasses(),
                                                               defs.terrains[type].classes)) {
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
    const auto result = Simulation::PlotYield::q8(effects->get(handle).GetPlotYield(GameCore::YieldTypes(yield)));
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
        const auto& resource = defs.resources.at(visible);
        for (const auto& entry : Simulation::PlotYield::yield_rows(resource.GetYieldChangeCollection(), resource.changes)) {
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
            if (Simulation::PlotYield::in_range(defs.yields, yield)) {
                const auto& properties = data.GetDynamicProperties(Simulation::PlotYield::improvement_properties);
                const auto* changes = properties.FindVariant(Simulation::PlotYield::yield_changes);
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
            total = Simulation::PlotYield::add(total, data.effects->GetPlotYield(GameCore::YieldTypes(yield)));
        }
    }
    for (Simulation::PlotYield::Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        if (other.feature != -1) {
            const auto& feature = defs.features.at(other.feature);
            for (const auto& entry : Simulation::PlotYield::yield_rows(feature.GetAdjacentYields(), feature.adjacent)) {
                if (!entry) continue;
                if (const auto change = Simulation::PlotYield::matching_amount(*entry, yield)) {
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

// Linux XP2 RVA 0x21c3030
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
    FixedPoint result;
    for (const auto& analyzer : mods) {
        if (!analyzer.EffectAnalyzer && !analyzer.CollectionAnalyzer && !analyzer.ModifierId.empty()) {
            // A pending catalog registration retains only the ID. A genuine
            // XP2 lookup miss can also leave both pointers null.
            const auto* game = Context::Globals::GetGame();
            if (!game || !game->effects || !game->global_ai)
                return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
            const auto row = game->effects->GetModifierSystem().GetModifierDefinition(analyzer.ModifierId);
            if (!row || game->global_ai->GetEffectAnalyzer().HasPendingRegistration(*row))
                return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
        }
        GameModifierAnalysis analysis(modInfo);
        if (!GameEffectAnalyzer::AnalyzeModifier(analysis, analyzer, changes)) {
            // Skip unavailable analyzers and the XP2 recursion limit. A bound
            // analyzer can also fail when simulation inputs are missing.
            if (modInfo.AnalysisDepth <= 2 && analyzer.CollectionAnalyzer && analyzer.EffectAnalyzer)
                return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
            continue;
        }
        const int bonus = analysis.ExpectedBonusValue;
        const auto value = analysis.Yield == YieldTypes{-1}
            ? FixedPoint{std::clamp(bonus, -0x7fffff, 0x7fffff)}
            : NormalizeYields(FixedPoint{bonus}, analysis.Yield, nullptr);
        result.raw = Simulation::PlotYield::add(result.raw, value.raw);
    }
    return result;
}

namespace {
std::optional<int> outerDefenseDamage(const City::Instance& city) {
    const auto& effects = city.queue.effects;
    if (effects.buildings && effects.buildings->defense)
        return effects.buildings->defense->GetHighestOuterDefenseDamage();
    if (effects.projects && effects.projects->repair)
        return effects.projects->repair->GetHighestOuterDefenseDamage();
    // A restored city can own live district combat records without a repair project.
    const auto& districts = city.GetDistricts();
    if (!districts.world || !districts.parent) return {};
    int damage = 0;
    for (const auto id : districts) {
        const auto* work = districts.Find(id);
        if (!work || !work->IsComplete()) continue;
        if (!work->defenses) return {};
        damage = std::max(damage, work->defenses->GetDamage(Simulation::Defense::outer));
    }
    return damage;
}
} // namespace

// Linux XP2 RVA 0x21c31b0
FixedPointT<8> ValueManager::Value(GameCore::BuildingTypes building, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes) {
    using namespace Simulation::PlotYield;
    FixedPointT<8> invalid;
    invalid.SetRaw(Simulation::AICities::invalid_value);
    if (startTurn >= endTurn) return invalid;
    const auto index = static_cast<unsigned>(building);
    const auto* row = Definitions::GetBuildingDefinitions().At(index);
    const auto* active = Context::Globals::GetGame();
    const auto* ai = city.m_pCityBuildAI;
    const auto* rates = ai ? ai->yields : nullptr;
    if (!rates && city.yields) rates = &*city.yields;
    if (!row || !active || !active->global_ai ||
        !rates || index >= rates->buildings.size() || !player.grand_strategic_ai ||
        !player.GetCulture() || !Simulation::AICities::HasBuildingInputs(city, *row)) return invalid;
    const auto& lists = active->global_ai->GetBuildingModifierAnalyzers();
    if (index >= lists.size()) return invalid;
    const auto* extra = Definitions::GetBuilding_XP2Definitions().Find(row->GetBuildingTypeHash());
    const auto& defs = rates->rules.defs;
    const auto& yields = Definitions::GetYieldDefinitions();
    const auto* registry = ai ? ai->manager().roster().player.world.cities.grants.game.components : nullptr;
    const auto* eras = registry ? Game::Eras::Get(*registry) : nullptr;
    FixedPointT<8> income;
    const auto increase = [&](FixedPointT<8> delta) { income.SetRaw(add(income.GetRaw(), delta.GetRaw())); };
    for (const auto* link : row->GetYieldChanges()) {
        if (!link) continue;
        if (!link->GetYieldReference()) return invalid;
        const int yield = link->GetYieldReference()->GetCollectionIndex();
        if (!yields.At(yield) || static_cast<unsigned>(yield) >= rates->effects.size()) return invalid;
        const int percent = city.yields ? city.GetYieldModifier(yield) : rates->effects[yield].modifier_percent;
        FixedPointT<8> cityFactor, buildingFactor, amount;
        cityFactor = 1.0f + percent * 0.01f;
        buildingFactor = 1.0f + rates->GetYieldModifier(index, yield) * 0.01f;
        amount = link->GetYieldChange();
        amount.SetRaw(multiply_q8(multiply_q8(cityFactor.GetRaw(), buildingFactor.GetRaw()), amount.GetRaw()));
        increase(NormalizeYields(amount, GameCore::YieldTypes{yield}, &player));

        // Era bonuses are inside the direct-yield loop in XP2.
        if (eras) {
            const auto award = [&](int points) {
                amount = points;
                increase(defs.NormalizePseudoYields(amount, PseudoYieldTypes{defs.PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")},
                                                    &player, PlayerTypes{-1}));
            };
            if (row->GetGreatWorkCollection().GetCount())
                award(eras->GetPlayerEraScorePerCultureBuildingConstructed(city.GetOwner()));
            if (yield == defs.types.science)
                award(eras->GetPlayerEraScorePerScienceBuildingConstructed(city.GetOwner()));
            if (const auto* district = row->GetPrereqDistrictReference();
                district && Simulation::NameToDomainType(district->GetMilitaryDomainHash()) == 1)
                award(eras->GetPlayerEraScorePerAerodromeBuildingConstructed(city.GetOwner()));
            const auto industrial = [](const auto* prereq) {
                const auto* era = prereq ? Definitions::GetEraDefinitions().At(prereq->GetEraReference()) : nullptr;
                return era && era->GetChronologyIndex() >= 5;
            };
            if (industrial(row->GetPrereqTechReference()) || industrial(row->GetPrereqCivicReference()))
                award(eras->GetPlayerEraScorePerIndustrialBuildingConstructed(city.GetOwner()));
        }
    }
    FixedPointT<8> amount;
    for (const auto& yield : yields) {
        const int type = yield->GetCollectionIndex();
        const int adjustment = rates->GetYieldChange(index, type);
        if (adjustment <= 0) continue;
        amount = adjustment;
        increase(NormalizeYields(amount, GameCore::YieldTypes{type}, &player));
    }
    Simulation::ConstructionResults requirements;
    (void)city.queue.CanConstruct(index, requirements);
    if (requirements.district == -1 && requirements.civic == -1 && requirements.technology == -1) {
        amount = player.GetEra();
        increase(amount);
    }
    for (const auto* link : row->GetGreatPersonPointsReference()) {
        if (!link || !link->GetGreatPersonClassReference()) continue;
        const auto* weight = link->GetGreatPersonClassReference()->GetPseudoYieldReference();
        if (!weight) continue;
        amount = link->GetPointsPerTurn();
        increase(defs.NormalizePseudoYields(amount, static_cast<PseudoYieldTypes>(weight->GetCollectionIndex()), &player, PlayerTypes{-1}));
    }
    if (row->IsIsWonder()) {
        if (!ai || !registry) return invalid;
        increase(NormalizePseudoYields(1, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_WONDER")},
                                       &player, PlayerTypes{-1}));
        auto& game = ai->manager().roster().player.world.cities.grants.game;
        const auto& signals = game.GetSignals();
        if (index >= signals.buildings.size() || signals.buildings[index].rules.type_hash != row->GetBuildingTypeHash())
            return invalid;
        const int era = signals.GetEraOfPrereqs(index, game.config);
        unsigned moment = 0xd455d571;
        if (era != -1) {
            if (!player.GetEras()) return invalid;
            if (Simulation::GreatPeople::GetMaxEra(game.config.eras, player.GetEras()->GetGameEra(), era) == era)
                moment = 0xd26a4edd;
        }
        const auto* history = Game::History::Manager::Get(*registry);
        if (!history) return invalid;
        const int points = history->GetEraScore(moment, player.GetID());
        if (points > 0)
            increase(NormalizePseudoYields(points, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")},
                                           &player, PlayerTypes{-1}));
    }
    if (row->GetOuterDefenseHitPoints()) {
        if (!ai || ai->GetCity() != &city || player.GetID() != city.GetOwner()) return invalid;
        FixedPoint priority;
        if (city.GetDistricts().GetList().size() >= 2) priority += FixedPoint{1};
        if (city.IsCapital()) priority += FixedPoint{2};
        if (city.GetBuildings().HasAnyWonders(city.queue.effects.buildings->definitions)) priority += FixedPoint{1};
        priority += FixedPoint{1 + city.city.GetPopulation() / 5};
        if (ai->IsUnderThreat()) priority += FixedPoint{ai->GetCityThreat()};

        const auto& manager = ai->manager();
        const auto& world = manager.roster().player.world.cities;
        const auto& game = world.grants.game;
        const auto* relations = player.game ? DiplomaticRelationsFor(player) : nullptr;
        if (!relations) relations = manager.district_relations;
        const auto* diplomacy = player.GetDiplomacy();
        if (!diplomacy && relations && relations->valid(player.GetID())) diplomacy = &relations->player(player.GetID());
        if (!game.GetAliveMajors().empty() && (!relations || !relations->valid(player.GetID()) || !diplomacy)) return invalid;
        const auto alive = [&](int id) { return game.GetPlayer(id) && game.turn_state(id).IsAlive(); };
        if (relations && relations->valid(player.GetID())) {
            const int turn = game.GetCurrentGameTurn();
            const Simulation::Requirements::RelationQueries queries{*relations, turn, game.GetAliveMajorIDs(), alive};
            if (queries.IsAtWarWithAnyMajorCiv(player.GetID())) {
                priority += FixedPoint{2};
                const auto& cities = world.players.at(player.GetID());
                for (auto it = cities.Begin(); it != cities.End(); ++it) {
                    if (!it->second.m_pCityBuildAI) return invalid;
                    if (it->second.GetCityBuildAI().IsUnderThreat()) {
                        priority += FixedPoint{4};
                        break;
                    }
                }
            }
        }
        if (city.GetBuildings().HasBuilding(index)) {
            const auto damage = outerDefenseDamage(city);
            if (!damage) return invalid;
            if (*damage > 0) priority *= FixedPoint{4};
        }
        const auto strength = Simulation::AICities::CityDefenseAnalysis{city}.DefenseStrength(true);
        if (!strength) return invalid;
        for (const int id : game.GetAliveMajors()) {
            const auto* major = game.GetPlayer(id);
            if (!major || !relations->valid(id)) return invalid;
            if (!(alive(id) && relations->IsAtWar(player.GetID(), id)) && !diplomacy->HasDenounced(id) &&
                !diplomacy->HasBeenDenouncedBy(id, *relations)) continue;
            const auto* stats = major->GetStats();
            if (!stats) return invalid;
            if (stats->GetMaxMeleeStrengthTrained() > *strength) {
                priority *= FixedPoint{2};
                break;
            }
        }
        increase(priority);
    }
    amount = row->GetOuterDefenseStrength();
    increase(amount);
    for (const auto* slots : row->GetGreatWorkCollection()) {
        if (!slots) continue;
        if (!ai) return invalid;
        auto weight = FixedPoint{slots->GetNumSlots()}.ScaleByPercentage(FixedPoint{35}, nullptr);
        const auto& types = Definitions::GetGreatWorkSlotTypeDefinitions();
        const Definition::Utility::SlotIds ids{
            types.FindIndex("GREATWORKSLOT_ARTIFACT"), types.FindIndex("GREATWORKSLOT_CATHEDRAL"),
            types.FindIndex("GREATWORKSLOT_ART"), types.FindIndex("GREATWORKSLOT_RELIC"),
            types.FindIndex("GREATWORKSLOT_PALACE"), types.FindIndex("GREATWORKSLOT_MUSIC"),
            types.FindIndex("GREATWORKSLOT_PRODUCT"), types.FindIndex("GREATWORKSLOT_HERO"),
            types.FindIndex("GREATWORKSLOT_WRITING")};
        const int slot = Definition::Utility::NameToGreatWorkSlotType(slots->GetGreatWorkSlotTypeHash(), ids);
        if (slot == -1) return invalid;
        const auto& world = ai->manager().roster().player.world;
        const auto& cities = world.cities.players.at(player.GetID());
        for (auto it = cities.Begin(); it != cities.End(); ++it) {
            const auto* production = it->second.queue.effects.buildings;
            const auto* works = production ? production->great_works : nullptr;
            if (!works) {
                const auto& states = world.states.at(player.GetID());
                const auto state = states.find(it->second.GetID());
                if (state != states.end() && state->second.works) works = &*state->second.works;
            }
            if (!works || &works->buildings != &it->second.buildings) return invalid;
            if (works->GetNumFreeSlots(slot) > 0) {
                weight = weight.ScaleByPercentage(FixedPoint{80}, nullptr);
                break;
            }
        }
        FixedPoint best;
        for (const auto* object : slots->GetValidObjectTypes()) {
            if (!object) continue;
            const auto* pseudo = object->GetPseudoYieldReference();
            if (!pseudo) return invalid;
            best = std::max(best, NormalizePseudoYields(weight, static_cast<PseudoYieldTypes>(pseudo->GetCollectionIndex()),
                                                        &player, PlayerTypes{-1}));
        }
        increase(best);
    }
    unsigned depth = 0;
    for (const auto* current = row; current && current->GetPrereqBuildingCollection().GetCount();) {
        current = current->GetPrereqBuildingCollection().At(0);
        if (current && ++depth >= Definitions::GetBuildingDefinitions().GetCount()) return invalid;
    }
    income.SetRaw(multiply(income.GetRaw(), 2 * depth + 1));
    if (row->GetMaintenance()) {
        if (!yields.At(defs.types.gold)) return invalid;
        amount = row->GetMaintenance();
        const auto cost = NormalizeYields(amount, GameCore::YieldTypes{defs.types.gold}, &player);
        income.SetRaw(add(income.GetRaw(), multiply(cost.GetRaw(), -1)));
    }
    const auto end = DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = DiscountIncomeStream(income, discountRate, startTurn);
    FixedPointT<8> value;
    value.SetRaw(add(end.GetRaw(), multiply(start.GetRaw(), -1)));
    if (row->GetEntertainment() > 0) {
        if (!ai) return invalid;
        const auto bonus = [&](const City::Instance& target) {
            return AmenityValue(player, target, 1, discountRate, startTurn, endTurn);
        };
        if (row->GetRegionalRange() <= 1) {
            const auto local = bonus(city);
            if (local == invalid) return invalid;
            value.raw = add(value.raw, local.raw);
        } else {
            const auto& world = ai->manager().roster().player.world.cities;
            const auto& cities = world.players.at(city.GetOwner());
            const auto& map = rates->rules.map;
            int total = 0;
            for (auto it = cities.Begin(); it != cities.End(); ++it) {
                const auto& target = it->second;
                if (target.IsDelayedDeath() ||
                    map.GetPlotDistance(target.GetLocation(), city.GetLocation()) > row->GetRegionalRange()) continue;
                const auto regional = bonus(target);
                if (regional == invalid) return invalid;
                total = add(total, regional.raw);
            }
            value.raw = add(value.raw, std::min(total, q8(50)));
        }
    } else if (row->GetRegionalRange() >= 2) {
        const auto* fuel = extra ? extra->GetResourceTypeConvertedToPowerReference() : nullptr;
        const auto* resources = fuel ? player.GetResources() : nullptr;
        if (fuel && (!resources || fuel->GetCollectionIndex() >= resources->Stock().size())) return invalid;
        if (fuel && !resources->HasResource(fuel->GetCollectionIndex(), Simulation::ResourceOwnership::Owned)) {
            value = 0;
        } else {
            if (!ai) return invalid;
            const auto& cities = ai->manager().roster().player.world.cities.players.at(city.GetOwner());
            int count = 0;
            for (auto it = cities.Begin(); it != cities.End(); ++it) {
                const auto& target = it->second;
                if (rates->rules.map.GetPlotDistance(target.GetLocation(), city.GetLocation()) >
                    row->GetRegionalRange()) continue;
                // Unlike entertainment, XP2 includes delayed-death cities here.
                if (!fuel || target.GetPower().GetMissingPower() > 0 || city.GetID() == target.GetID()) ++count;
            }
            value.raw = multiply_q8(value.raw, q8(count));
        }
    }
    if (extra && extra->GetRequiredPower() > 0) {
        const auto penalty = PowerValue(player, city, -extra->GetRequiredPower(), discountRate, startTurn, endTurn);
        if (penalty == invalid) return invalid;
        value.raw = add(value.raw, penalty.raw);
    }
    if (extra && extra->IsBlocksCoastalFlooding()) {
        const auto* work = city.queue.effects.buildings;
        const auto* climate = work->wonders && work->wonders->world.climate ? work->wonders->world.climate : work->climate;
        const auto* map = Context::Globals::GetMap();
        const auto* terrain = map ? map->terrain_manager : nullptr;
        if (!terrain && climate) terrain = &climate->GetTerrain();
        if (!terrain || !rates->rules.FindCity(city.GetOwner(), city.GetID())) return invalid;
        const Simulation::BuildingTerrain sites{rates->rules, *terrain};
        const auto& lowlands = terrain->GetCoastalLowlands();
        int plots = 0, districts = 0;
        // Linux XP2 RVA 0x21d3b90
        sites.EnumerateCityCoastalLowlands(city.key, [&](PlotCoord location) {
            const int site = rates->rules.map.GetPlotIndex(location);
            if (static_cast<int>(lowlands.GetCoastalLowlandType(site)) == -1 || lowlands.IsSubmerged(site)) return;
            ++plots;
            if (rates->rules.plots.at(site).GetDistrictType() != -1) ++districts;
        });
        value += FixedPoint{add(multiply(plots, 100), multiply(districts, 1500))};
        if (!plots) value = 0;
    }
    for (const auto* unit : row->GetUnitsPermittedCollection()) {
        if (!unit) continue;
        const auto* pseudo = unit->GetPseudoYieldReference();
        if (pseudo && static_cast<int>(pseudo->GetCollectionIndex()) == PseudoYieldIndex("PSEUDOYIELD_UNIT_ARCHAEOLOGIST"))
            continue;
        // XP2 adds INVALID_PV too, for example when a minor has reached its unit cap.
        value += Value(static_cast<UnitTypes>(unit->GetCollectionIndex()), discountRate, startTurn, endTurn,
                       player, city);
    }
    if (row->GetHousing() > 0) {
        if (!ai || !yields.At(defs.types.food)) return invalid;
        const auto housing = HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
                                                   city.city.GetPopulation(), row->GetHousing(), startTurn, endTurn);
        value.SetRaw(add(value.GetRaw(), housing.GetRaw()));
    }
    if (player.GetCulture()->IsBuildingCultureBombTrigger(index)) {
        const auto* map = Context::Globals::GetMap();
        if (!map) return invalid;
        const auto* site = map->grid.GetPlot(plot.IsValid() ? plot : city.GetLocation());
        if (!site) return invalid;
        const auto origin = map->View(site->index);
        const auto bonus = CultureBombValue(discountRate, startTurn, endTurn, &origin, city);
        if (bonus == invalid) return invalid;
        value += bonus;
    }
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Building = building;
    analysis.City = &city;
    analysis.CityId = city.GetComponentID();
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.raw / 256.0f;
    if (plot.IsValid()) {
        const auto* map = Context::Globals::GetMap();
        if (!map && lists[index].size()) return invalid;
        if (const auto* site = map ? map->grid.GetPlot(plot) : nullptr)
            analysis.Plot = map->BorrowPlot(site->index);
    }
    const auto modifiers = ModifierValue(analysis, lists[index], changes);
    if (modifiers == invalid) return invalid;
    value += modifiers;
    if (!changes.size() && plot.IsValid()) {
        auto& change = changes.emplace_back();
        change.Location = plot;
        change.PlotIndex = rates->rules.map.GetPlotIndex(plot);
        change.AddedWonder = building;
        const auto adjacent = AdjacenciesWithChanges(plot, changes, discountRate, startTurn, endTurn, player, city);
        if (adjacent == invalid) return invalid;
        value.raw = add(value.raw, adjacent.raw);
    }
    return value;
}

using Simulation::PlotYield::Index;
using Simulation::PlotYield::add;
using Simulation::PlotYield::multiply;
using Simulation::PlotYield::multiply_q8;
using Simulation::PlotYield::q8;
using Simulation::PlotYield::required;

Index ValueManager::PseudoYieldIndex(std::string_view name) {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return -1;
    return GameCore::Definitions::GetPseudoYieldDefinitions().FindIndex(std::string(name).c_str());
}

// Linux XP2 RVA 0x21c4a50
FixedPointT<8> ValueManager::NormalizePseudoYields(FixedPointT<8> initial, PseudoYieldTypes yield,
                                                  const Player::Instance* player, PlayerTypes opponent) {
    using GameCore::Context::Globals;
    if (yield == PseudoYieldTypes{-1} || !Globals::GetContext() || !Globals::GetDefinitions()) return {};
    const auto* row = Definitions::GetPseudoYieldDefinitions().At(static_cast<unsigned>(yield));
    if (!row) return {};

    FixedPoint weight{row->GetDefaultValue()};
    FixedPoint factor{1};
    if (player) {
        if (player->grand_strategic_ai) factor += player->GetGrandStrategicAI().PseudoYieldBonus(yield);
        if (player->m_pkDiplomaticAi) {
            const auto diplomatic = player->GetDiplomaticAI().PseudoYieldBonus(yield, opponent);
            // Abs (0x2003760) negates with a fixed-point product, including INT_MIN wrap.
            const auto magnitude = [](int raw) { return raw < 0 ? multiply(raw, -1) : raw; };
            if (multiply_q8(factor.raw, diplomatic.raw) < 0 && magnitude(diplomatic.raw) > magnitude(factor.raw))
                factor = factor.raw > 0 ? 0.1f : -0.1f;
            else
                factor += diplomatic;
        }
    }
    weight *= factor;
    initial *= weight;
    return initial;
}

// Linux XP2 RVA 0x21c4bf0
FixedPointT<8> ValueManager::DiscountIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return {};
    if (discount == FixedPoint{0}) return initial * FixedPoint{time};

    // The threshold and perpetuity use the Q8 approximation of 0.01.
    // Each term of the finite series instead divides by exactly 100.
    const FixedPoint percent{0.01f};
    if (discount >= FixedPoint{50} || discount * FixedPoint{time} * percent >= FixedPoint{10})
        return initial / (discount * percent);

    const auto n = std::min(time, 400);
    const auto first = FixedPoint{n}.ScaleByPercentage(discount, nullptr);
    const auto second = first.ScaleByPercentage(discount, nullptr) * FixedPoint{n - 1};
    const auto third = second.ScaleByPercentage(discount, nullptr) * FixedPoint{n - 2};
    const auto factor = third * FixedPoint{0.16667f} + second * FixedPoint{0.5f} + first + FixedPoint{1};
    if (factor < FixedPoint{1}) return {};
    const auto numerator = initial * (factor - FixedPoint{1});
    return numerator / std::max(factor.ScaleByPercentage(discount, nullptr), percent);
}

// Linux XP2 RVA 0x21c4f40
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
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (!city.m_pCityBuildAI || !player.grand_strategic_ai) return invalid;
    const auto& ai = city.GetCityBuildAI();
    const auto* rates = ai.yields;
    if (!rates && city.yields) rates = &*city.yields;
    if (!rates) return invalid;

    const auto& defs = rates->rules.defs;
    const auto happiness = defs.PseudoYieldIndex("PSEUDOYIELD_HAPPINESS");
    if (happiness == -1) return invalid;
    (void)player.GetEra();
    (void)Definitions::GetEraDefinitions().GetCount();
    const auto& economic = ai.manager().roster().player.world.cities.grants.economic;
    const auto& growth = city.GetGrowth();
    const int amenities = growth.GetAmenities(growth.sources, economic);
    const int surplus = add(amenities, multiply(economic.GetAmenitiesNeeded(city.city.GetPopulation()), -1));
    const auto before = economic.GetHappinessFromSurplusAmenities(surplus);
    const auto after = economic.GetHappinessFromSurplusAmenities(add(surplus, addResource));
    const int delta = static_cast<int>(after) - static_cast<int>(before);
    auto income = defs.NormalizePseudoYields(FixedPoint{delta ? delta : addResource}, PseudoYieldTypes{happiness}, &player, PlayerTypes{-1});
    if (delta) {
        for (const auto& row : Definitions::GetYieldDefinitions()) {
            const int type = row->GetCollectionIndex();
            if (type == defs.types.food) continue;
            const int oldModifier = rates->GetHappinessNonFoodYieldModifier(before, type);
            int change = rates->GetHappinessNonFoodYieldModifier(after, type);
            // At -100 percent XP2 uses the new modifier directly.
            if (oldModifier != q8(-100)) {
                const auto ratio = std::int64_t{add(change, q8(100))} * 256 / add(oldModifier, q8(100));
                change = add(static_cast<int>(ratio), q8(-1));
            }
            const auto yield = YieldTypes{type};
            const auto amount = FixedPoint::FromRaw(multiply_q8(change, ai.GetCityBaseYield(yield).raw));
            income.raw = add(income.raw, NormalizeYields(amount, yield, &player).raw);
        }
        income.raw = std::max(income.raw, q8(addResource));
    }
    if ((addResource > 0 && surplus < 0) || (addResource < 0 && surplus <= 0)) {
        const auto* params = Context::Globals::GetParameters();
        if (!params) return invalid;
        const int shift = multiply(multiply(surplus, -1), params->THRESHOLD_SHIFT_PER_MISSING_AMENITY());
        const auto goldenAge = defs.PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT");
        if (shift && goldenAge == -1) return invalid;
        const auto points = defs.NormalizePseudoYields(FixedPoint{shift}, PseudoYieldTypes{goldenAge}, &player, PlayerTypes{-1});
        const int magnitude = points.raw < 0 ? multiply(points.raw, -1) : points.raw;
        income.raw = add(income.raw, addResource > 0 ? magnitude : multiply(magnitude, -1));
    }
    return DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
}

// Linux XP2 RVA 0x21c53f0
GameCore::FixedPoint ValueManager::PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    const auto& power = city.GetPower();
    if (!powerChange) return {};
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const int free = power.GetFreePower();
    const int requiredPower = power.GetRequiredPower();
    if (powerChange < 0) {
        const int demand = q8(multiply(powerChange, -1));
        if (free >= add(requiredPower, demand)) return {};
        const auto* resources = player.GetResources();
        if (!resources || !Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return invalid;
        int supply = 0;
        for (const auto& rule : Definitions::GetResource_ConsumptionDefinitions()) {
            if (rule->GetPowerProvided() <= 0) continue;
            const auto* fuel = rule->GetResourceReference();
            if (!fuel || fuel->GetCollectionIndex() >= resources->Stock().size()) return invalid;
            const int rate = resources->GetResourceAccumulationPerTurn(fuel->GetCollectionIndex());
            if (rate > 0) supply = add(supply, multiply_q8(rate, q8(rule->GetPowerProvided())));
        }
        // Compare generation to the new load alone, even if the city has a prior deficit.
        if (supply >= demand) return {};
    }

    FixedPoint value;
    if (powerChange < 0 || free < requiredPower) {
        const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
        constexpr YieldTypes production{1};
        if (!rates || rates->effects.size() <= 1 || !Context::Globals::GetContext() ||
            !Context::Globals::GetDefinitions() || !Definitions::GetYieldDefinitions().At(1)) return invalid;
        const auto half = FixedPoint::FromRaw(multiply_q8(rates->GetYield(1), FixedPoint{0.5f}.raw));
        const auto income = NormalizeYields(half, production, &player);
        value = DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
        if (powerChange < 0) return FixedPoint::FromRaw(multiply(value.raw, -1));
    }

    // The relocation at 0x3b0f048 resolves to PSEUDOYIELD_GPP_SCIENTIST.
    const auto scientist = PseudoYieldIndex("PSEUDOYIELD_GPP_SCIENTIST");
    if (scientist == -1) return invalid;
    const auto income = NormalizePseudoYields(FixedPoint{powerChange}, PseudoYieldTypes{scientist}, &player, PlayerTypes{-1});
    const auto alternative = DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
    return value.raw < alternative.raw ? alternative : value;
}

namespace {
// 0x21c5bf1..0x21c5cb0. An empty base takes the fixed bonus at 0x21c60d6
// without querying capacity. Immediate training still checks the slot limit.
std::optional<FixedPoint> airUnitBonus(const Definition::Unit& row, const City::Instance& city,
                                       const Simulation::UnitTraining& work) {
    const auto* prerequisite = row.GetPrereqDistrictReference();
    if (!prerequisite) {
        if (row.m_PrereqDistrict || work.definitions[row.GetCollectionIndex()].prerequisite_district != -1)
            return std::nullopt;
        return FixedPoint{};
    }
    const auto* districts = city.GetDistricts().production;
    if (!districts) return std::nullopt;
    const auto* base = districts->GetDistrict(prerequisite->GetCollectionIndex(), false);
    if (!base) return FixedPoint{};
    const auto* creation = work.creation;
    if (!creation || !creation->pairing || !base->GetPlot(districts->world.map)) return std::nullopt;
    const auto key = base->GetComponentID(districts->world);
    if (!key.IsValid() || int(key.GetOwner()) != city.GetOwner()) return std::nullopt;
    const auto occupied = static_cast<int>(creation->pairing->GetChildren(key).size());
    if (!occupied) return FixedPoint{30};
    const auto* sites = creation->district_map;
    const auto* site = sites ? sites->GetDistrict(int(key.GetOwner()), key.GetID()) : nullptr;
    if (!site || site->key != key) return std::nullopt;
    const int slots = site->GetAirSlots();
    if (occupied >= slots) return FixedPoint{};
    return FixedPoint{float(slots - occupied) * 5.0f};
}

// 0x21c5ea1..0x21c5f31 applies a second test after queue domain eligibility.
bool canValueNavalUnit(const Definition::Unit& row, const City::Instance& city, const City::Placement& world) {
    const auto& game = world.grants.game;
    const auto* center = game.map ? city.GetPlot(*game.map) : nullptr;
    if (!center) return false;
    if (world.IsCoastalLand(*center, -1)) return true;
    const auto* districts = city.GetDistricts().production;
    if (!districts) return false;
    const auto* harbor = districts->GetDistrict(static_cast<int>(0xcbecc739u), true);
    if (harbor) {
        const auto* terrain = world.terrain_builder;
        if (!terrain && game.map_instance) terrain = &game.map_instance->GetTerrainBuilder();
        const auto* plot = harbor->GetPlot(*game.map);
        if (!terrain || !plot) return false;
        if (!terrain->land.IsLake(*plot)) return true;
    }
    return row.GetRangedCombat() != 0;
}

bool SupportsUnitAbility(const ModifierAnalyzer& mod, const Player::Instance& player) {
    if (dynamic_cast<const UnitCombatAnalyzer*>(mod.CollectionAnalyzer))
        return player.external_targets && dynamic_cast<const PlayerUnitStrengthEffect*>(mod.EffectAnalyzer);
    if (!dynamic_cast<const OwnerAnalyzer*>(mod.CollectionAnalyzer)) return false;
    // A stock ability can have no corresponding AI effect, e.g. see hidden.
    if (!mod.EffectAnalyzer) return !mod.EffectAnalyzerData;
    return dynamic_cast<const AdjustIgnoreZocEffect*>(mod.EffectAnalyzer) ||
           dynamic_cast<const AdjustUnitExtraMovesEffect*>(mod.EffectAnalyzer) ||
           dynamic_cast<const AdjustParadropEffect*>(mod.EffectAnalyzer) ||
           dynamic_cast<const AdjustUnitTerrainEffect*>(mod.EffectAnalyzer) ||
           dynamic_cast<const AdjustMoveAndAttackEffect*>(mod.EffectAnalyzer) ||
           dynamic_cast<const AdjustSeeThroughEffect*>(mod.EffectAnalyzer);
}
} // namespace

// Linux XP2 RVA 0x21c5840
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
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto index = static_cast<unsigned>(unit);
    const int type = static_cast<int>(unit);
    const auto* units = player.GetUnits();
    const auto* work = city.queue.effects.units;
    if (startTurn >= endTurn || !units || !units->unit_manager || !work ||
        !units->unit_manager->training.CanEverTrain(type) || !city.queue.IsValidDomainForUnit(type) ||
        city.GetOwner() != player.GetID() || !player.roster || index >= work->player.entries.size() ||
        index >= city.queue.unit_modifiers.size()) return invalid;
    const auto& game = player.roster->player.world.cities.grants.game;
    if (!game.IsMajor(player.GetID()) && !game.IsBarbarian(player.GetID()) && units->GetCount() >= 6) {
        const auto* diplomacy = game.player_lifecycle.diplomacy;
        if (!diplomacy) return invalid;
        const auto turn = game.GetCurrentGameTurn();
        const auto& majors = game.GetAliveMajorIDs();
        const Simulation::Requirements::RelationQueries relations{diplomacy->contacts.relations, turn, majors,
            [&](int other) { return std::ranges::find(game.GetAliveIDs(), other) != game.GetAliveIDs().end(); }};
        if (!relations.IsAtWarWithAnyMajorCiv(player.GetID())) return invalid;
    }

    const auto* active = Context::Globals::GetGame();
    const auto* rates = city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
    if (!rates && city.yields) rates = &*city.yields;
    if (!rates || !active || !active->global_ai ||
        !player.grand_strategic_ai || !player.military_ai) return invalid;
    const auto& lists = active->global_ai->GetUnitAbilityModifierAnalyzers();
    if (index >= lists.size()) return invalid;
    for (const auto& mod : lists[index])
        if (!SupportsUnitAbility(mod, player)) return invalid;

    const auto* row = Definitions::GetUnitDefinitions().At(index);
    const auto& training = work->definitions[index];
    if (!row || row->GetCollectionIndex() != index || row->GetUnitTypeHash() != training.hash ||
        row->GetParkCharges() ||
        (row->m_PromotionClass && !row->GetPromotionClassReference())) return invalid;
    if (row->m_Spy) {
        if (!game.IsMajor(player.GetID())) return invalid;
        const auto* espionage = player.GetEspionage();
        const auto* stats = player.GetStats();
        if (!espionage || !stats) return invalid;
        const int trained = stats->GetNumUnitsOfType(type, 0, false, false);
        if (espionage->capacity <= add(trained, int(espionage->GetNumSpiesOffMap()))) return invalid;
    }
    const auto* strategic = row->GetStrategicResourceReference();
    if (!strategic && (row->m_StrategicResource || training.strategic_resource != -1)) return invalid;
    const auto* extra = Definitions::GetUnit_XP2Definitions().Find(row->GetUnitType());
    const auto& defs = rates->rules.defs;
    const auto* pseudo = row->GetPseudoYieldReference();
    if (!pseudo && row->m_PseudoYieldType) return invalid;
    const int combat = PseudoYieldIndex("PSEUDOYIELD_UNIT_COMBAT");
    const int categoryYield = pseudo ? int(pseudo->GetCollectionIndex()) : combat;
    if (categoryYield < 0) return invalid;
    FixedPoint income;
    const int naval = PseudoYieldIndex("PSEUDOYIELD_UNIT_NAVAL_COMBAT");
    const int air = PseudoYieldIndex("PSEUDOYIELD_UNIT_AIR_COMBAT");
    // XP2 dispatches by pseudo-yield. Even a zero-strength support unit
    // with no explicit reference uses the combat efficiency calculation.
    if (categoryYield == combat || categoryYield == naval || categoryYield == air) {
        const auto* stats = player.GetStats();
        if (!stats || stats->player != units) return invalid;
        const auto& production = player.GetGrandStrategicAI().GetUnitProduction();
        if (production.calculationIncomplete()) return invalid;
        income = production.GetUnitEfficiency(unit);
        if (production.IsObsoleteUnitOfConcern(unit)) income.raw = multiply_q8(income.raw, q8(3));
        if (row->GetCombat() > stats->GetMaxMeleeStrengthTrained()) {
            const auto* cities = player.GetCities();
            if (!cities) return invalid;
            income.raw = add(income.raw, FixedPoint::FromFloat(cities->Size() * 0.5f));
        }
        if (categoryYield == air) {
            const auto bonus = airUnitBonus(*row, city, *work);
            if (!bonus) return invalid;
            income += *bonus;
        } else if (categoryYield == naval && !canValueNavalUnit(*row, city, player.roster->player.world.cities)) {
            return invalid;
        }
    } else if (categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_EXPLORER") ||
               categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_SETTLER") ||
               categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_SPY") ||
               categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_ARCHAEOLOGIST")) {
        const auto* eras = game.components ? Game::Eras::Get(*game.components) : nullptr;
        const auto points = PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT");
        if (!eras || points < 0) return invalid;
        FixedPoint score;
        if (categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_ARCHAEOLOGIST")) {
            const auto* archaeology = Game::Archaeology::Get(*game.components);
            if (!archaeology) return invalid;
            income = std::min(10, int(archaeology->GetArchaeologyList().size()));
            score = eras->GetPlayerEraScorePerArtifactExtracted(player.GetID());
        } else {
            // XP2 also uses the spy mission score for explorers and settlers.
            income = 1;
            score = eras->GetPlayerEraScorePerSpySuccessfulMission(player.GetID());
        }
        auto bonus = NormalizePseudoYields(score, PseudoYieldTypes{points}, &player, PlayerTypes{-1});
        bonus += FixedPoint{1};
        income *= bonus;
    } else if (categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_TRADE")) {
        if (!player.GetTrade() || !player.external_targets || !game.components || !Game::Eras::Get(*game.components))
            return invalid;
        // XP2 passes the start turn twice, then weights this amount again after copies and preference.
        income = TradeRouteValue(&player, discountRate, startTurn, startTurn, 0);
        income = NormalizePseudoYields(income, PseudoYieldTypes{categoryYield}, &player, PlayerTypes{-1});
    } else if (categoryYield == PseudoYieldIndex("PSEUDOYIELD_UNIT_RELIGIOUS")) {
        return invalid;
    }
    if (row->IsWMDCapable()) {
        const int nuclear = PseudoYieldIndex("PSEUDOYIELD_NUCLEAR_WEAPON");
        if (nuclear >= 0) {
            const FixedPoint base{Definitions::GetPseudoYieldDefinitions().At(nuclear)->GetDefaultValue()};
            if (!base.raw) return invalid;
            const auto weight = NormalizePseudoYields(1, PseudoYieldTypes{nuclear}, &player, PlayerTypes{-1});
            income += (weight / base) * FixedPoint{2};
        }
    }
    income.raw = multiply_q8(income.raw, q8(add(1, city.queue.GetExtraUnitCopy(type))));
    const auto* promotion = row->GetPromotionClassReference();
    const auto category = promotion ? static_cast<UnitPromotionClassTypes>(promotion->GetCollectionIndex())
                                    : UnitPromotionClassTypes::NO_PROMOTION_CLASS;
    income.raw = multiply_q8(income.raw, player.GetMilitaryAI().GetUnitPreference(category).raw);
    if (strategic) {
        const auto* stock = player.GetResources();
        const auto id = strategic->GetCollectionIndex();
        if (!stock || id >= stock->Stock().size()) return invalid;
        using Simulation::ResourceOwnership;
        if (!stock->GetResourceAmount(id, ResourceOwnership::Owned, true) &&
            !stock->GetResourceAmount(id, ResourceOwnership::Imported, true)) {
            const auto* cities = player.GetCities();
            if (!cities) return invalid;
            bool available = false;
            for (const auto& [slot, owned] : cities->GetList()) {
                if (!owned.m_pCityBuildAI || !owned.GetCityBuildAI().HasResourceCounts(id))
                    return invalid;
                if (owned.GetCityBuildAI().NumUnimprovedResources(ResourceTypes(id)) > 0) {
                    available = true;
                    break;
                }
            }
            if (!available) return {};
        }
    }
    income = NormalizePseudoYields(income, PseudoYieldTypes{categoryYield}, &player, PlayerTypes{-1});
    if (Simulation::Requirements::PlayerView{player}.GetHandicap() <= 2) {
        const auto* treasury = player.GetTreasury();
        if (!treasury || static_cast<unsigned>(defs.types.gold) >= Definitions::GetYieldDefinitions().GetCount())
            return invalid;
        const int cost = std::max(0, add(row->GetMaintenance(), multiply(-1, treasury->GetMaintDiscountPerUnit())));
        const auto upkeep = NormalizeYields(FixedPoint{cost}, YieldTypes{defs.types.gold}, &player);
        income.raw = add(income.raw, multiply(-1, upkeep.raw));
    }
    const auto end = DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = DiscountIncomeStream(income, discountRate, startTurn);
    auto value = add(end.raw, multiply(-1, start.raw));
    if (row->IsFoundCity()) {
        auto location = PlotCoord::Default();
        value = add(value, q8(player.GetGrandStrategicAI().GetBestSettleLocation(location, PlotCoord::Default())));
        value = add(value, q8(city.queue.GetProgress({Simulation::ProductionKind::unit, type})));
    }
    if (extra && extra->GetResourceReference()) {
        const auto id = extra->GetResourceReference()->GetCollectionIndex();
        const auto* stock = player.GetResources();
        if (!stock || id >= stock->Stock().size()) return invalid;
        const auto* activation = player.active_upkeep()->unit_activation;
        if (!activation || id >= activation->demand.size()) return invalid;
        const auto rate = stock->GetResourceAccumulationPerTurn(id);
        const auto demand = stock->GetUnitResourceDemandPerTurn(id, *activation);
        if (add(rate, multiply(-1, demand)) <= 0) value = 0;
    }
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.Unit1 = unit;
    analysis.DiscountRate = discountRate.raw / 256.0f;
    AiMapChanges changes;
    const auto modifiers = ModifierValue(analysis, lists[index], changes);
    return FixedPoint::FromRaw(add(value, modifiers.raw));
}

// Linux XP2 RVA 0x21c6b00
FixedPointT<8> ValueManager::HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, FixedPointT<8> discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn) {
    const auto& record = cityAi.city();
    const auto& economic = cityAi.manager().roster().player.world.cities.grants.economic;
    const auto* rates = cityAi.yields;
    if (!rates && record.yields) rates = &*record.yields;
    const int food = rates ? rates->rules.defs.types.food : 0;
    const int foodYield = rates ? rates->GetYield(food) : record.city.GetFoodYield(cityGrowth.sources, record.GetCitizens());
    const int surplus = cityGrowth.GetFoodSurplus(record.city, foodYield, economic);
    const int housing = cityGrowth.GetHousing(cityGrowth.sources);
    const auto reduction = [&](int capacity, int population) {
        return economic.GetHousingSurplusReduction(std::int64_t{capacity} - population) - 256;
    };

    FixedPointT<8> value, loss, nextLoss;
    loss.SetRaw(multiply_q8(multiply(surplus, -1), reduction(housing, currentPopulation)));
    nextLoss = loss;
    int previous = -1, next = endTurn, population = 0;
    while (cityAi.GetNextFoodBoundary(previous, next, population, nextLoss) && next < startTurn) {
        previous = next;
        loss = nextLoss;
        currentPopulation = population;
    }
    const auto interval = [&](int until) {
        FixedPointT<8> delta;
        delta.SetRaw(add(loss.GetRaw(), multiply_q8(surplus, reduction(add(housing, housingIncrease), currentPopulation))));
        delta = NormalizeYields(delta, YieldTypes{food}, nullptr);
        delta.SetRaw(multiply(delta.GetRaw(), 2));
        const auto end = DiscountIncomeStream(delta, discountRate, until);
        const auto start = DiscountIncomeStream(delta, discountRate, std::max(previous, startTurn));
        value.SetRaw(add(value.GetRaw(), add(end.GetRaw(), multiply(start.GetRaw(), -1))));
    };
    while (cityAi.GetNextFoodBoundary(previous, next, population, nextLoss) && previous < endTurn) {
        interval(std::min(next, endTurn));
        previous = next;
        loss = nextLoss;
        currentPopulation = population;
    }
    // The final test uses the last lookup's loss, even beyond the horizon.
    if (nextLoss.GetRaw() > 0) interval(endTurn);
    return value;
}

// Linux XP2 RVA 0x21c7040
FixedPoint ValueManager::CultureBombValue(FixedPoint discountRate, int startTurn, int,
    const Map::Plot::Instance* plot, const City::Instance& city) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (!plot) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    const auto& player = builder.game.grants.game.players.at(city.GetOwner());
    const auto gold = rules.defs.types.gold;
    if (!Definitions::GetYieldDefinitions().At(gold)) return invalid;
    const auto amount = NormalizeYields(FixedPoint{0.5f}, YieldTypes{gold}, &player);
    const auto price = DiscountFixedAmount(amount, discountRate, startTurn);
    FixedPoint value;
    struct CultureBombVisitor {
        const Map::Improvement::Builder& builder;
        const City::Instance& city;
        int owner;
        PlotCoord center;
        FixedPoint& value;
        FixedPoint price;

        CultureBombVisitor(const Map::Improvement::Builder& builder, const City::Instance& city,
                           int owner, FixedPoint& value, FixedPoint price)
            : builder(builder), city(city), owner(owner), center(city.GetLocation()), value(value), price(price) {}
        // Linux XP2 RVA 0x21d3530
        CultureBombVisitor(const CultureBombVisitor&) = default;
        // Linux XP2 RVA 0x21d40f0
        CultureBombVisitor(CultureBombVisitor&&) = default;
        // Linux XP2 RVA 0x21d4150
        void operator()(const Map::IInstance::Plot* neighbor) const {
            const auto& rules = builder.yields;
            const auto& tile = rules.plots.at(neighbor->index);
            if (tile.GetOwner() == owner ||
                rules.map.GetPlotDistance(center, neighbor->GetLocation()) > 3 ||
                (tile.GetWonderType() != -1 && rules.IsWonderComplete(tile)) ||
                (tile.GetDistrictType() != -1 && tile.IsDistrictComplete())) return;
            // Ignoring adjacency still returns -1 for owned plots. XP2 repeats
            // this signed quote for foreign territory and again for an improvement.
            const auto include = [&] {
                const int quote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true, city, builder);
                value.raw = add(value.raw, multiply_q8(price.raw, q8(quote)));
            };
            include();
            if (tile.GetOwner() != -1) {
                include();
                if (tile.GetImprovementType() != -1) include();
            }
        }
    };
    const CultureBombVisitor visit(builder, city, player.GetID(), value, price);
    rules.map.IterateNeighbors(&plot->plot, 1, CultureBombVisitor(visit));
    return value;
}

// Linux XP2 RVA 0x21c71b0
FixedPointT<8> ValueManager::AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    const auto invalid = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    if (!player.roster) return invalid;
    const auto& world = player.roster->player.world.cities;
    auto* terrain = world.terrain_builder;
    if (!terrain && world.grants.game.map_instance) terrain = &world.grants.game.map_instance->GetTerrainBuilder();
    if (!terrain) return invalid;
    const auto& map = terrain->world.build.yields.map;
    FixedPointT<8> total{};
    struct AdjacencyVisitor {
        FixedPoint& total;
        AiMapChanges& changes;
        FixedPoint discountRate;
        int startTurn, endTurn;
        const Player::Instance& player;
        const City::Instance& city;
        decltype(terrain) terrainBuilder;

        AdjacencyVisitor(FixedPoint& total, AiMapChanges& changes, FixedPoint discountRate,
                         int startTurn, int endTurn, const Player::Instance& player,
                         const City::Instance& city, decltype(terrain) builder)
            : total(total), changes(changes), discountRate(discountRate), startTurn(startTurn),
              endTurn(endTurn), player(player), city(city), terrainBuilder(builder) {}
        // Linux XP2 RVA 0x21d3a00
        AdjacencyVisitor(const AdjacencyVisitor&) = default;
        // Linux XP2 RVA 0x21d4f30
        AdjacencyVisitor(AdjacencyVisitor&&) = default;
        // Linux XP2 RVA 0x21d4f80
        void operator()(const Map::IInstance::Plot* site) const {
            const Map::Plot::Instance neighbor{*terrainBuilder, *site};
            // XP2 scans the proposed changes but never consumes the iterator.
            // Linux XP2 RVA 0x21d5210
            const auto matches = [&neighbor](const AiMapChange& change) {
                return change.PlotIndex == neighbor.plot.GetIndex(neighbor.GetMap());
            };
            (void)std::find_if(changes.begin(), changes.end(), matches);
            const auto& tile = neighbor.tile();
            // XP2 evaluates a wonder in preference to an improvement on the same plot.
            // The dummy change suppresses recursive ring evaluation on the baseline.
            AiMapChanges baseline;
            baseline.emplace_back();
            FixedPoint after, before;
            if (tile.GetWonderType() != -1) {
                const BuildingTypes type{tile.GetWonderType()};
                after = Value(type, discountRate, startTurn, endTurn, player, city, site->GetLocation(), changes);
                before = Value(type, discountRate, startTurn, endTurn, player, city, site->GetLocation(), baseline);
            } else {
                const ImprovementTypes type{tile.GetImprovementType()};
                if (type == ImprovementTypes{-1}) return;
                after = Value(type, discountRate, startTurn, endTurn, &neighbor, city, changes);
                before = Value(type, discountRate, startTurn, endTurn, &neighbor, city, baseline);
            }
            total.raw = add(total.raw, add(after.raw, multiply(before.raw, -1)));
        }
    };
    const AdjacencyVisitor visit(total, changes, discountRate, startTurn, endTurn, player, city, terrain);
    map.IterateRing(map.GetPlot(location), 1, AdjacencyVisitor(visit));
    return total;
}

// Linux XP2 RVA 0x21c7290
FixedPointT<8> ValueManager::NetValue(GameCore::BuildingTypes building, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot) {
    FixedPointT<8> invalid;
    invalid.SetRaw(Simulation::AICities::invalid_value);
    if (startTurn > endTurn) return invalid;
    const auto index = static_cast<unsigned>(building);
    const auto* row = Definitions::GetBuildingDefinitions().At(index);
    if (!row) return invalid;
    bool repair = false;
    FixedPoint net;
    if (!plot.IsValid()) {
        if (city.buildings.HasBuilding(index)) {
            repair = city.buildings.IsPillaged(index);
            if (!repair && row->GetOuterDefenseHitPoints().value_or(0) > 0) {
                const auto damage = outerDefenseDamage(city);
                if (!damage) return invalid;
                repair = *damage > 0;
            }
        }
    } else {
        if (!player.roster) return invalid;
        const auto& world = player.roster->player.world.cities;
        auto* terrain = world.terrain_builder;
        if (!terrain && world.grants.game.map_instance) terrain = &world.grants.game.map_instance->GetTerrainBuilder();
        if (!terrain) return invalid;
        const auto& rules = terrain->world.build.yields;
        const auto& owner = world.grants.game.players.at(city.GetOwner());
        if (const auto* site = rules.map.GetPlot(plot)) {
            const Map::Plot::Instance placed{*terrain, *site};
            const auto& tile = placed.tile();
            const int feature = tile.feature;
            if (feature != -1 && !city.queue.GetValidFeatureForWonder(feature) &&
                std::ranges::none_of(row->GetValidFeatures(), [feature](const auto* valid) {
                    return valid && static_cast<int>(valid->GetCollectionIndex()) == feature;
                })) {
                const auto* def = Definitions::GetFeatureDefinitions().At(feature);
                if (!def) return invalid;
                if (!def->IsRemovable()) {
                    const auto* extra = Definitions::GetFeature_XP2Definitions().Find(def->GetFeatureTypeHash());
                    if (!extra || !extra->IsValidWonderPlacement()) return {};
                }
                net = HarvestFeatureValue(FeatureTypes{feature}, discountRate, &placed, startTurn, endTurn, owner);
                if (net == invalid) return invalid;
            }
            const int resource = tile.resource;
            if (resource != -1 && rules.GetVisibleResource(city.GetOwner(), resource) != -1) {
                const auto* def = Definitions::GetResourceDefinitions().At(resource);
                if (!def) return invalid;
                if (def->GetHarvests().GetCount() == 0) return {};
                const auto harvest = HarvestResourceValue(ResourceTypes{resource}, discountRate, startTurn, endTurn, owner);
                if (harvest == invalid) return invalid;
                net.raw = add(net.raw, harvest.raw);
            }
            if (tile.GetImprovementType() != -1 && !tile.IsImprovementPillaged()) {
                AiMapChanges removed;
                const auto lost = Value(ImprovementTypes{tile.GetImprovementType()}, discountRate, startTurn,
                                        endTurn, &placed, city, removed);
                if (lost == invalid) return invalid;
                net.raw = add(net.raw, multiply(lost.raw, -1));
                if (resource != -1 && (!owner.GetResources() ||
                    static_cast<unsigned>(resource) >= owner.GetResources()->Stock().size())) return invalid;
                const auto access = GainResourceValue(owner, ResourceTypes{resource}, -1, discountRate, startTurn, endTurn);
                if (access == invalid) return invalid;
                net.raw = add(net.raw, multiply(access.raw, -1));
            }
        }
    }
    AiMapChanges changes;
    const auto value = Value(building, discountRate, startTurn, endTurn, player, city, plot, changes);
    net.raw = add(net.raw, value.raw);
    if (repair) net.raw = multiply(net.raw, 2);
    return net;
}

namespace {
FixedPoint harvestCharge(const Player::Instance& player, UnitTypes builder, int charges,
                         FixedPoint discountRate, int startTurn) {
    const auto* units = player.GetUnits();
    const auto yield = Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION");
    if (!charges || !units || !units->unit_manager || yield == -1)
        return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto& production = units->unit_manager->training.player;
    if (static_cast<unsigned>(builder) >= production.entries.size())
        return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto cost = production.GetCost(static_cast<int>(builder)) / charges;
    const auto amount = ValueManager::NormalizeYields(FixedPoint{cost}, YieldTypes{yield}, nullptr);
    return ValueManager::DiscountFixedAmount(amount, discountRate, startTurn);
}

FixedPoint subtractLostIncome(FixedPoint total, FixedPoint income, FixedPoint discountRate,
                              int startTurn, int endTurn) {
    const auto end = ValueManager::DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = ValueManager::DiscountIncomeStream(income, discountRate, startTurn);
    return FixedPoint::FromRaw(add(total.raw, multiply(add(end.raw, multiply(start.raw, -1)), -1)));
}
}

// Linux XP2 RVA 0x21c77d0
FixedPoint ValueManager::HarvestFeatureValue(FeatureTypes feature, FixedPoint discountRate,
    const Map::Plot::Instance* plot, int startTurn, int endTurn, const Player::Instance& player) {
    const auto builder = GetBuilderType();
    if (builder == UnitTypes{-1}) return {};
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto* units = player.GetUnits();
    if (!units || !plot) return invalid;
    const int extra = units->GetExtraBuildCharges(builder);
    const auto* row = Definitions::GetFeatureDefinitions().At(static_cast<unsigned>(feature));
    if (!row || !row->IsRemovable()) return {};
    FixedPoint income;
    for (const auto* change : row->GetYieldChanges()) {
        if (!change) continue;
        if (!change->GetYieldReference()) return invalid;
        const auto type = static_cast<YieldTypes>(change->GetYieldReference()->GetCollectionIndex());
        income.raw = add(income.raw, NormalizeYields(FixedPoint{change->GetYieldChange()}, type, nullptr).raw);
    }
    const auto& world = plot->terrain.world;
    const auto& rules = world.build.yields;
    if (row->GetAppeal()) {
        bool housing = false;
        // Linux XP2 RVA 0x21d4420
        rules.map.IterateNeighbors(&plot->plot, 1, [&](const Map::IInstance::Plot* neighbor) {
            const auto type = world.build.game.GetCityAttributes(*neighbor).district;
            if (type == -1) return;
            const auto* district = Definitions::GetDistrictDefinitions().At(type);
            if (district && district->GetHousing() > 0) housing = true;
        });
        if (housing) {
            const auto food = YieldTypes{rules.defs.types.food};
            income.raw = add(income.raw, NormalizeYields(FixedPoint{row->GetAppeal() * 0.5f}, food, nullptr).raw);
        }
    }

    const auto& grants = world.build.game.grants;
    const auto* parameters = Context::Globals::GetParameters();
    const int escalation = parameters ? parameters->GAME_COST_ESCALATION() : world.escalation;
    FixedPoint total;
    for (const auto* removal : row->GetFeatureRemoveCollection()) {
        if (!removal || !removal->GetYieldReference()) continue;
        if (!player.GetTechs() || !player.GetCulture()) return invalid;
        const int tech = player.GetTechs()->GetPercentCompleteAllTechs(grants.techs);
        const int civic = player.GetCulture()->GetPercentCompleteAllCivics(grants.civics);
        const auto scaled = Simulation::ProductionCosts{}.ComputeCostEscalation(
            1, removal->GetYield(), escalation, std::max(tech, civic));
        const auto type = static_cast<YieldTypes>(removal->GetYieldReference()->GetCollectionIndex());
        const auto amount = NormalizeYields(FixedPoint{grants.AdjustForGameSpeed(scaled)}, type, nullptr);
        total.raw = add(total.raw, DiscountFixedAmount(amount, discountRate, startTurn).raw);
    }
    const auto cost = harvestCharge(player, builder, add(extra, 3), discountRate, startTurn);
    if (cost == invalid) return invalid;
    total.raw = add(total.raw, multiply(cost.raw, -1));
    return subtractLostIncome(total, income, discountRate, startTurn, endTurn);
}

// Linux XP2 RVA 0x21c7c50
FixedPoint ValueManager::HarvestResourceValue(ResourceTypes resource, FixedPoint discountRate,
    int startTurn, int endTurn, const Player::Instance& player) {
    const auto builder = GetBuilderType();
    if (builder == UnitTypes{-1}) return {};
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto* units = player.GetUnits();
    if (!units) return invalid;
    const int extra = units->GetExtraBuildCharges(builder);
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    if (!row || row->GetHarvests().GetCount() == 0) return {};
    FixedPoint total;
    for (const auto* harvest : row->GetHarvests()) {
        if (!harvest) continue;
        if (!harvest->GetYieldReference()) return invalid;
        const auto type = static_cast<YieldTypes>(harvest->GetYieldReference()->GetCollectionIndex());
        const auto amount = NormalizeYields(FixedPoint{harvest->GetAmount()}, type, nullptr);
        total.raw = add(total.raw, DiscountFixedAmount(amount, discountRate, startTurn).raw);
    }
    const auto cost = harvestCharge(player, builder, add(extra, 3), discountRate, startTurn);
    if (cost == invalid) return invalid;
    total.raw = add(total.raw, multiply(cost.raw, -1));
    FixedPoint income;
    for (const auto& entry : Simulation::PlotYield::yield_rows(row->GetYieldChangeCollection(), row->changes)) {
        if (!entry) continue;
        if (const auto* resolved = std::get_if<Simulation::PlotYield::Change>(&entry->source)) {
            const auto type = YieldTypes{resolved->yield};
            income.raw = add(income.raw, NormalizeYields(FixedPoint{resolved->amount}, type, nullptr).raw);
        } else if (const auto* change = std::get<1>(entry->source)) {
            if (!change->GetYieldReference()) return invalid;
            const auto type = static_cast<YieldTypes>(change->GetYieldReference()->GetCollectionIndex());
            income.raw = add(income.raw, NormalizeYields(FixedPoint{change->GetYieldChange()}, type, nullptr).raw);
        }
    }
    return subtractLostIncome(total, income, discountRate, startTurn, endTurn);
}

static bool droughtBlocksImprovement(const Map::Improvement::Builder& builder, int site, ImprovementTypes improvement) {
    const auto* components = builder.game.grants.game.components;
    const auto* climate = components ? Game::Climate::Manager::Get(*components) : nullptr;
    if (climate && climate->weather) {
        const auto& model = climate->GetDroughtModel();
        const int event = model.GetActiveDroughtTypeAtPlot(site);
        return event != -1 && model.IsDroughtRelatedImprovement(RandomEventTypes{event}, improvement);
    }
    const int event = builder.yields.climate.GetActiveDroughtTypeAtPlot(site);
    return event != -1 && builder.IsDroughtRelatedImprovement(event, static_cast<int>(improvement));
}

// Linux XP2 RVA 0x21c7f90
FixedPointT<8> ValueManager::Value(GameCore::ImprovementTypes improvement, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    const auto invalid = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    if (!plot || startTurn >= endTurn) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    if (droughtBlocksImprovement(builder, plot->plot.index, improvement)) return {};
    const auto& defs = rules.defs;
    const auto index = static_cast<unsigned>(improvement);
    const auto* row = Definitions::GetImprovementDefinitions().At(index);
    const auto* game = Context::Globals::GetGame();
    if (!row || !game || !game->global_ai) return invalid;
    const auto& lists = game->global_ai->GetImprovementModifierAnalyzers();
    if (index >= lists.size()) return invalid;

    const int site = plot->plot.index;
    const auto& world = builder.game.grants.game;
    const auto* rivers = world.components ? Map::River::Manager::Get(*world.components) : nullptr;
    const auto* work = city.queue.effects.districts;
    if (!rivers && work && work->sites) rivers = work->sites->world.rivers;
    const auto shorten = [&](FixedPoint period) {
        if (period < FixedPoint{endTurn}) endTurn = period.AsInt();
        return endTurn <= startTurn;
    };
    if (!rivers && plot->tile().floodplain_river) return invalid;
    if (rivers && rivers->IsPlotFloodable(site) && shorten(rivers->GetFloodPeriod(site, 1))) return {};
    if (const auto* volcanoes = plot->terrain.volcanoes) {
        if (!volcanoes->GetVolcanosEffecting(site).empty() &&
            shorten(FixedPoint::FromRaw(volcanoes->GetVolcanicPeriod(site, 0)))) return {};
    } else if (plot->terrain.volcano_by_plot.contains(site)) return invalid;

    const auto& player = world.players.at(city.GetOwner());
    const auto* culture = player.GetCulture();
    if (!player.grand_strategic_ai || !culture) return invalid;
    const auto pseudo = defs.PseudoYieldIndex("PSEUDOYIELD_IMPROVEMENT");
    if (pseudo == -1) return invalid;
    auto income = defs.NormalizePseudoYields(FixedPointT<8>{1}, PseudoYieldTypes{pseudo}, &player, PlayerTypes{-1});
    for (const auto* change : row->GetYieldChanges()) {
        if (!change || !change->GetYieldReference()) return invalid;
        const auto type = static_cast<YieldTypes>(change->GetYieldReference()->GetCollectionIndex());
        if (!Definitions::GetYieldDefinitions().At(static_cast<unsigned>(type))) return invalid;
        income.raw = add(income.raw, NormalizeYields(FixedPointT<8>{change->GetYieldChange()}, type, &player).raw);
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
            income.raw = add(income.raw, NormalizeYields(FixedPointT<8>{amount}, YieldTypes{yield}, &player).raw);
        }
    }
    if (const auto* yield = row->GetYieldFromAppealReference()) {
        if (!plot->tile().IsOwned() && !rules.unowned_appeal) return invalid;
        const FixedPoint factor{row->GetYieldFromAppealPercent() * 0.01f};
        const auto amount = factor * FixedPoint{rules.GetAppeal(plot->plot)};
        income += NormalizeYields(amount, static_cast<YieldTypes>(yield->GetCollectionIndex()), &player);
    }
    if (row->GetTourismCollection().GetCount()) {
        const int tourism = defs.PseudoYieldIndex("PSEUDOYIELD_TOURISM");
        if (tourism == -1) return invalid;
        // Tourism uses the live plot's owner and existing yield, even for a replacement bid.
        const auto& tile = plot->tile();
        if (tile.improvement != -1 && unsigned(tile.improvement) >= defs.improvements.size()) return invalid;
        const Simulation::Tourism::Rules tourismRules{builder.game};
        std::optional<Simulation::Tourism::City> owningCity;
        if (auto owner = builder.game.players.find(tile.owner); owner != builder.game.players.end()) {
            auto& cities = owner->second.cities;
            if (auto* found = cities.Slots().Find(tile.city_id))
                owningCity.emplace(*found, tourismRules);
        }
        for (const auto* link : row->GetTourismCollection()) {
            if (!link) return invalid;
            const FixedPoint weight{1.0f - 0.1f * std::max(0, 5 - player.GetEra())};
            const int source = Simulation::Tourism::NameToTourismSourceType(link->GetTourismSourceHash());
            if (source == -1) return invalid;
            const int amount = Simulation::Tourism::City::GetTourismFromImprovementOnPlot(
                source, rules, plot->plot, link->GetScalingFactor(), owningCity ? &*owningCity : nullptr);
            income += defs.NormalizePseudoYields(FixedPoint{amount}, PseudoYieldTypes{tourism},
                                                 &player, PlayerTypes{-1}) * weight;
        }
    }
    const auto* diplomacy = player.GetDiplomacy();
    const auto* relations = diplomacy && player.game ? Simulation::WarEvaluation::Relations(player) : nullptr;
    const int wars = relations ? diplomacy->NumMajorCivWars(*relations) : 0;
    income += FixedPoint{std::min(std::max(1, wars), row->GetDefenseModifier())};
    income += FixedPoint{std::min(wars, row->GetGrantFortification())};
    if (const auto* first = row->FindProperty(0x7d27db83); first && first->AsInt() > 0) {
        if (!player.external_targets) return invalid;
        const auto& knowledge = player.GetTargets().GetKnowledgeBase();
        if (knowledge.m_warKnowledge.size() <= 63) return invalid;
        const auto score = knowledge.GetWarKnowledge(PlayerTypes{63}).CurrentWarScore();
        if (score < FixedPoint{}) income -= score * FixedPoint{first->AsInt()};
        if (const auto* second = row->FindProperty(0x8634aa0f); second && second->AsInt() > 0)
            income -= score * FixedPoint{second->AsInt()};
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
    auto value = FixedPointT<8>::FromRaw(add(end.raw, multiply(start.raw, -1)));
    const Simulation::ImprovementHousingRule housing{row->m_Housing, row->m_TilesRequired};
    if (housing.GetHousing() > 0) {
        if (!city.m_pCityBuildAI || housing.GetTilesRequired() <= 0) return invalid;
        const auto benefit = HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
            city.city.GetPopulation(), housing.GetHousing(), startTurn, endTurn);
        value += benefit / FixedPoint{housing.GetTilesRequired()};
    }
    if (culture->IsImprovementCultureBombTrigger(index)) {
        const auto bonus = CultureBombValue(discountRate, startTurn, endTurn, plot, city);
        if (bonus == invalid) return invalid;
        value += bonus;
    }
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.City = &city;
    analysis.Plot = plot;
    analysis.DiscountRate = discountRate.AsFloat();
    const auto modifiers = ModifierValue(analysis, lists[index], changes);
    if (modifiers == invalid) return invalid;
    value += modifiers;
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
GameCore::FixedPoint ValueManager::GainResourceValue(const GameCore::Player::Instance& player, ResourceTypes type, int addResource, FixedPoint discountRate, int startTurn, int endTurn) {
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
    if (type == ResourceTypes{-1}) return {};
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing resource definitions");
    const Index resource = static_cast<Index>(type);
    const auto& definition = required(Definitions::GetResourceDefinitions().At(resource));
    const auto& stock = required(player.GetResources());
    const auto available = q8(stock.GetAvailableResourceAmount(resource, true));
    const std::string_view category = definition.GetResourceClassType();
    if (category == "RESOURCECLASS_LUXURY") {
        const auto base = NormalizePseudoYields(FixedPointT<8>{1}, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_RESOURCE_LUXURY")},
                                                &player, PlayerTypes{-1});
        const auto stream = DiscountTimedIncomeStream(base, discountRate, startTurn, endTurn).raw;
        if (stock.IsBannedResource(resource) && addResource > 0) return {};
        const auto* parameters = Globals::GetParameters();
        if (!parameters || !parameters->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) {
            if (addResource < 0 && available > q8(1))
                return FixedPointT<8>::FromRaw(std::min(q8(200), multiply(stream, -1)));
            if (addResource > 0 && available > 0) return FixedPointT<8>::FromRaw(std::min(q8(200), stream));
        }
        const auto price = [stream](Index amenities) {
            return FixedPoint::FromRaw(std::min(q8(200), std::max(stream, amenities)));
        };
        const auto* cities = player.GetCities();
        if (!cities) return price(0);
        const auto& grants = player.roster->player.world.cities.grants;
        const auto& config = grants.game.GetConfiguration(player.GetID());
        if (!config.IsMajor() && !config.IsMinor()) return price(0);

        const auto* components = grants.game.components;
        auto* rules = components && components->rules ? Rules::Economic::Instance::Get(*components->rules) : nullptr;
        Rules::Economic::Instance standalone;
        auto& economy = rules ? *rules : standalone;
        const auto current = player.GetEra();
        const auto last = static_cast<int>(Definitions::GetEraDefinitions().GetCount()) - 1;
        const auto next = std::min(last, add(current, 1));
        const auto now = economy.GetHappinessInEra(type, EraTypes{current});
        const auto later = economy.GetHappinessInEra(type, EraTypes{next});
        const auto points = std::max(0, economy.GetHappinessInEra(type, EraTypes{now > later ? current : next}));

        struct CityHappinessSurplus {
            unsigned id;
            int surplus;
        };
        const auto& list = cities->GetList();
        std::vector<CityHappinessSurplus> ranked;
        ranked.reserve(list.size());
        for (const auto& [id, city] : list) {
            const auto& growth = city.GetGrowth();
            const auto have = growth.GetAmenities(growth.sources, grants.economic);
            const auto need = grants.economic.GetAmenitiesNeeded(city.city.GetPopulation());
            ranked.push_back({city.GetID(), add(have, multiply(-1, need))});
        }
        Simulation::Detail::AslSort<CityHappinessSurplus>(ranked, ranked.size(),
            // Linux XP2 RVA 0x21d4b20
            [](const CityHappinessSurplus& a, const CityHappinessSurplus& b) { return a.surplus < b.surplus; });
        const int count = static_cast<int>(ranked.size());
        const int first = addResource < 0 ? std::max(0, count - points) : 0;
        const int end = addResource < 0 ? count : std::min(count, points);
        Index amenities = 0;
        for (int i = first; i < end; ++i) {
            // Losses also price a positive amenity, starting at the high-surplus end.
            const auto& city = list.at(ranked[i].id);
            amenities = add(amenities, AmenityValue(player, city, 1, discountRate, startTurn, endTurn).raw);
        }
        return price(amenities);
    }
    if (category != "RESOURCECLASS_STRATEGIC") return {};

    Index need = 0;
    bool concerned = false;
    const auto* production = player.grand_strategic_ai ? &player.GetGrandStrategicAI().GetUnitProduction() : nullptr;
    for (const auto* unit : definition.GetStrategicUnitCollection()) {
        if (!unit || !production || !production->IsUnitOfConcern(
                static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), true)) continue;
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
    if (shortage > 0 && addResource <= 0 && immediate) return FixedPointT<8>{-9999};
    if (addResource > 0) addResource = std::max(0, std::min(addResource, shortage));
    if (!concerned) return {};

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
    const auto discounted = DiscountFixedAmount(FixedPointT<8>::FromRaw(price), discountRate, startTurn);
    return FixedPointT<8>::FromRaw(std::min(q8(800), multiply_q8(discounted.raw, q8(addResource))));
}

namespace {
template<class Goal>
bool addTreeUnlocks(FixedPoint& value, Goal goal, const Player::Instance& player,
                    const auto& row, FixedPoint discount, int start, int end) {
    constexpr bool technology = std::is_same_v<Goal, TechTypes>;
    const auto* units = player.GetUnits();
    const auto* cities = player.GetCities();
    const auto* training = units && units->unit_manager ? &units->unit_manager->training : nullptr;
    for (const int id : row.units) {
        if (id == -1) continue;
        if (!cities || !training) return false;
        if (technology && !training->CanEverTrain(id)) continue;
        FixedPoint sum{};
        int count = 0;
        for (const auto& [key, city] : cities->GetList()) {
            if (!technology && !training->CanEverTrain(id)) continue;
            if (!city.queue.IsValidDomainForUnit(id)) continue;
            if (!city.HasCityBuildAI()) return false;
            auto bid = FixedPoint::FromRaw(city.GetCityBuildAI().UnitValue(id));
            if (technology) bid = std::min(bid, FixedPoint{50});
            if (bid.raw > 0) {
                sum += bid;
                ++count;
            }
        }
        if (count) {
            sum = FixedPoint::FromRaw(sum.raw / count);
            value += technology ? sum * FixedPoint{10} : sum;
        }
        const auto* definition = Definitions::GetUnitDefinitions().At(id);
        if (!definition) return false;
        for (const auto* link : definition->GetBaseUnitCollection()) {
            if (!link) continue;
            if (!link->GetUnitReference()) return false;
            const int base = link->GetUnitReference()->GetCollectionIndex();
            const int owned = units->GetNumUnitsOfType(base);
            if (owned <= 0) continue;
            const auto* game = player.game;
            const auto* upgrades = game && game->components ? Unit::Upgrade::Manager::Get(*game->components) : nullptr;
            const int gold = Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD");
            if (!upgrades || gold < 0 || unsigned(base) >= training->player.entries.size() ||
                unsigned(id) >= training->player.entries.size()) return false;
            const int cost = upgrades->rules.GetUpgradeCost(upgrades->live.grants, training->player,
                player.GetID(), base, id, 0, -1, nullptr);
            const auto price = ValueManager::NormalizeYields(FixedPoint{cost}, YieldTypes{gold}, &player);
            value += std::max(FixedPoint{20}, sum - price) * FixedPoint{owned};
        }
    }
    if (training) {
        for (int rank : {1, 2}) {
            if (training->CanFormMilitaryFormation(2, rank, nullptr)) continue;
            const int unlock = technology ? training->player.GetCorpsArmyUnlockTech(true, rank == 1)
                                          : training->player.GetCorpsArmyUnlockCivic(true, rank == 1);
            if (unlock == static_cast<int>(goal))
                value += ValueManager::NormalizePseudoYields(100,
                    PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_COMBAT")}, &player, PlayerTypes{-1});
        }
    }
    if constexpr (technology) {
        int tourism = 0;
        for (const auto* link : row.GetImprovementTourismCollection()) {
            if (!link) continue;
            const int source = Simulation::Tourism::NameToTourismSourceType(link->GetTourismSourceHash());
            const auto* plots = player.GetImprovements();
            if (!link->GetImprovementReference() || source == -1 || !plots ||
                !player.game || !player.game->map_instance) return false;
            const int type = link->GetImprovementReference()->GetCollectionIndex();
            const auto& builder = player.game->map_instance->GetImprovementBuilder();
            const auto& rules = builder.yields;
            const Simulation::Tourism::Rules tourismRules{builder.game};
            for (int index : plots->GetImprovementPlots()) {
                const auto* site = rules.map.GetPlot(index);
                if (!site) continue;
                const auto& tile = rules.plots.at(index);
                if (tile.GetOwner() != player.GetID() || tile.GetImprovementType() != type) continue;
                std::optional<Simulation::Tourism::City> owningCity;
                if (const auto owner = builder.game.players.find(tile.owner); owner != builder.game.players.end())
                    if (auto* found = owner->second.cities.Slots().Find(tile.city_id))
                        owningCity.emplace(*found, tourismRules);
                tourism = add(tourism, Simulation::Tourism::City::GetTourismFromImprovementOnPlot(
                    source, rules, *site, link->GetScalingFactor(), owningCity ? &*owningCity : nullptr));
            }
        }
        const auto income = ValueManager::NormalizePseudoYields(tourism,
            PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")}, &player, PlayerTypes{-1});
        value += ValueManager::DiscountTimedIncomeStream(income, discount, start, end);
    }
    for (const int id : row.buildings) {
        if (id == -1) continue;
        if (!cities || !cities->production) return false;
        if (!cities->production->CanEverConstruct(id)) continue;
        const auto* building = Definitions::GetBuildingDefinitions().At(id);
        if (!building) return false;
        FixedPoint income{0.5f};
        if (building->IsIsWonder())
            income = ValueManager::NormalizePseudoYields(income,
                PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_WONDER")}, &player, PlayerTypes{-1});
        value += ValueManager::DiscountTimedIncomeStream(income, discount, start, end);
    }
    for (const int id : row.districts) {
        if (id == -1) continue;
        const auto* districts = player.GetDistricts();
        if (!districts) return false;
        if (!districts->CanEverZone(id)) continue;
        const auto income = ValueManager::NormalizePseudoYields(FixedPoint{0.5f},
            PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DISTRICT")}, &player, PlayerTypes{-1});
        value += ValueManager::DiscountTimedIncomeStream(income, discount, start, end);
    }
    return true;
}

const Simulation::Policies::PlayerPolicies* treePolicies(const Player::Instance& player) {
    const auto* upkeep = player.active_upkeep();
    if (upkeep && upkeep->culture_turn.policies) return upkeep->culture_turn.policies;
    const auto* units = player.GetUnits();
    return units && player.GetCulture() == &units->culture ? &units->policies : nullptr;
}

FixedPoint treeModifiers(const Player::Instance& player, FixedPoint discount, int start, int end,
                         const ValueManager::ModList* mods) {
    GameModifierAnalysis analysis;
    analysis.StartTurn = start;
    analysis.TimeHorizon = end;
    analysis.Player = &player;
    analysis.DiscountRate = discount.raw / 256.0f;
    if (!mods) return {};
    AiMapChanges changes;
    return ValueManager::ModifierValue(analysis, *mods, changes);
}
} // namespace

// Linux XP2 RVA 0x21c9530
FixedPoint ValueManager::Value(CivicTypes civic, FixedPoint discountRate, int startTurn, int endTurn, const Player::Instance& player, const ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>>& policies, const ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>>& govts, const TreeModifierLists&, const TreeModifierLists&, const ModList* mods) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn >= endTurn) return invalid;
    const auto income = NormalizePseudoYields(1, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_CIVIC")}, &player, PlayerTypes{-1});
    auto value = DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
    const auto* state = treePolicies(player);
    if (!govts.empty()) {
        const auto& ai = player.GetCultureAI();
        const auto current = state && state->current != -1
            ? ai.GetValueOfGovt(GovernmentTypes{state->current}) : FixedPoint{};
        for (const auto govt : govts) {
            const auto score = ai.GetValueOfGovt(govt);
            auto half = ai.GetValueOfGovt(govt);
            half *= FixedPoint{0.5f};
            value += std::max(FixedPoint::FromRaw(add(score.raw, multiply(-1, current.raw))), half);
        }
    }
    const auto* row = Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic));
    if (!row) return invalid;
    const auto* eras = player.GetEras();
    const int era = eras ? eras->GetGameEra() : player.game_era;
    const int difference = era - row->GetEraReference();
    if (difference > 0) {
        value *= FixedPoint{difference};
    } else if (eras) {
        const int points = eras->world.GetPlayerEraScorePerCurrentCivic(player.GetID());
        value += NormalizePseudoYields(points, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")}, &player, PlayerTypes{-1});
    } else return invalid;
    if (!addTreeUnlocks(value, civic, player, *row, discountRate, startTurn, endTurn)) return invalid;
    FixedPoint weakest, best;
    bool occupied = false;
    if (state) {
        for (int i = 0; i < state->GetNumPolicySlots(); ++i) {
            const auto id = state->GetSlotPolicy(i);
            if (id == -1) continue;
            const auto score = player.GetCultureAI().GetValueOfPolicy(PolicyTypes{id});
            if (!occupied || score < weakest) weakest = score;
            occupied = true;
        }
    }
    weakest = std::max(weakest, FixedPoint{});
    for (const auto policy : policies)
        best = std::max(best, player.GetCultureAI().GetValueOfPolicy(policy));
    value += std::max(FixedPoint{20}, best - weakest);
    value += treeModifiers(player, discountRate, startTurn, endTurn, mods);
    return value;
}

// Linux XP2 RVA 0x21ca0b0
FixedPointT<8> ValueManager::DiscountTimedIncomeStream(FixedPointT<8> initial, FixedPointT<8> discount, int startTime, int endTime) {
    if (startTime == endTime) return DiscountFixedAmount(initial, discount, startTime);
    const auto end = DiscountIncomeStream(initial, discount, endTime);
    const auto start = DiscountIncomeStream(initial, discount, startTime);
    return FixedPointT<8>::FromRaw(add(end.raw, multiply(start.raw, -1)));
}

// Linux XP2 RVA 0x21ca190
GameCore::FixedPoint ValueManager::Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const ModList * mods) {
    return treeModifiers(player, {}, 0, 1, mods);
}

// Linux XP2 RVA 0x21ca260
FixedPointT<8> ValueManager::Value(GameCore::DistrictTypes district, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    FixedPointT<8> invalid;
    invalid.SetRaw(Simulation::AICities::invalid_value);
    if (!plot || startTurn >= endTurn) return invalid;
    const auto type = static_cast<unsigned>(district);
    const auto& definitions = Definitions::GetDistrictDefinitions();
    const auto* row = definitions.At(type);
    const auto* active = Context::Globals::GetGame();
    const auto* work = city.queue.effects.districts;
    if (!row || !work || !active || !active->global_ai) return invalid;
    const auto& lists = active->global_ai->GetDistrictModifierAnalyzers();
    if (type >= lists.size()) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    const auto& defs = rules.defs;
    auto& game = builder.game.grants.game;
    const auto& player = game.players.at(city.GetOwner());
    const auto* extra = Definitions::GetDistrict_XP2Definitions().Find(row->GetDistrictTypeHash());
    if (!player.grand_strategic_ai || !player.GetCulture() ||
        (row->IsCoast() && plot->terrain.land.IsLake(plot->plot))) return invalid;

    const auto* rivers = game.components ? Map::River::Manager::Get(*game.components) : nullptr;
    if (!rivers && work->sites) rivers = work->sites->world.rivers;
    const int site = plot->plot.index;
    const auto shorten = [&](FixedPoint period) {
        if (period < FixedPoint{endTurn}) endTurn = period.AsInt();
        return endTurn <= startTurn;
    };
    if (!extra || !extra->IsPreventsFloods()) {
        if (!rivers && plot->tile().floodplain_river) return invalid;
        if (rivers && rivers->IsPlotFloodable(site) && shorten(rivers->GetFloodPeriod(site, 1))) return {};
    }
    if (const auto* volcanoes = plot->terrain.volcanoes) {
        if (!volcanoes->GetVolcanosEffecting(site).empty() &&
            shorten(FixedPoint::FromRaw(volcanoes->GetVolcanicPeriod(site, 0)))) return {};
    } else if (plot->terrain.volcano_by_plot.contains(site)) return invalid;

    const auto pseudo = defs.PseudoYieldIndex("PSEUDOYIELD_DISTRICT");
    if (pseudo == -1) return invalid;
    FixedPointT<8> amount;
    amount = 1;
    const auto base = defs.NormalizePseudoYields(amount, PseudoYieldTypes{pseudo}, &player, PlayerTypes{-1});
    auto income = base;
    const auto increase = [&](int delta) { income.SetRaw(add(income.GetRaw(), delta)); };
    if (game.components) {
        if (const auto* eras = Game::Eras::Get(*game.components)) {
            amount = eras->GetPlayerEraScorePerDistrictConstructed(player.GetID());
            increase(defs.NormalizePseudoYields(amount, PseudoYieldTypes{defs.PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")},
                                                &player, PlayerTypes{-1}).GetRaw());
        }
    }
    const Simulation::DistrictWork* existing = nullptr;
    for (const auto& [id, item] : work->player.GetList()) {
        if (item && item->GetType() == static_cast<int>(district)) {
            existing = item;
            break;
        }
    }
    std::vector<Simulation::PlotYield::MapChange> planned;
    for (const auto& change : changes)
        planned.push_back({change.PlotIndex, static_cast<int>(change.AddedDistrict)});
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    std::vector<int> adjacency(definitions.GetCount());
    const auto normalized = [&](int value, int yield) {
        FixedPointT<8> whole;
        whole = value;
        return NormalizeYields(whole, YieldTypes{yield}, &player).GetRaw();
    };
    const auto accumulate = [&](const Definition::District_Adjacency& link, unsigned index, int yield) {
        const auto* ref = link.GetYieldChangeReference();
        if (!ref) return false;
        const auto found = std::ranges::find(defs.adjacency, ref->GetID(), &Simulation::PlotYield::Adjacency::id);
        if (found == defs.adjacency.end()) return false;
        const int value = rules.GetPlayerYieldFrom(city.GetOwner(), &*found, yield, &plot->plot, planned, nullptr);
        adjacency[index] = add(adjacency[index], normalized(value, yield));
        return true;
    };
    for (unsigned yield = 0; yield < count; ++yield) {
        const int value = rules.GetDistrictYieldFrom(type, yield, &plot->plot, planned);
        increase(normalized(value, yield));
        for (const auto* link : row->GetAdjacencyYieldChanges())
            if (link && !accumulate(*link, type, yield)) return invalid;
        if (existing) {
            if (!existing->yields) return invalid;
            increase(normalized(existing->yields->GetYieldChange(yield), yield));
            increase(normalized(existing->yields->GetBaseYieldChange(yield), yield));
        } else if (value > 0) {
            for (int id : game.GetAliveMinors()) {
                auto& minor = game.players.at(id);
                if (!minor.grand_strategic_ai) return invalid;
                const auto& planner = minor.GetGrandStrategicAI().GetCityPlanner();
                if (!planner.hasDistrictPreference(type)) return invalid;
                if (planner.GetDistrictPreference(district) != BuildingPreference{1}) continue;
                const auto* envoys = game.GetSignals().envoys;
                if (!envoys || !envoys->players.contains(id)) return invalid;
                if (envoys->GetTokensReceived(id, player.GetID()) >= 6) increase(normalized(2, yield));
                if (envoys->GetSuzerain(id) == player.GetID()) increase(normalized(4, yield));
            }
        }
    }
    for (const auto& other : definitions) {
        const auto index = other->GetCollectionIndex();
        if (index == type || !work->player.CanEverZone(index) || work->GetNumDistrictsOfType(index, false, true)) continue;
        if (!work->sites) return invalid;
        if (!work->sites->world.CanHaveDistrict(&plot->plot, index, city.GetOwner(), {true, true, true, false}, &city)) continue;
        for (const auto* link : other->GetAdjacencyYieldChanges()) {
            if (!link) continue;
            for (unsigned yield = 0; yield < count; ++yield)
                if (!accumulate(*link, index, yield)) return invalid;
        }
    }
    increase(adjacency[type]);
    const int best = *std::max_element(adjacency.begin(), adjacency.end());
    if (best > adjacency[type] && !row->IsAqueduct()) increase(multiply(best, -1));
    if (const auto hp = row->GetHitPoints()) {
        const auto defenses = PseudoYieldTypes{defs.PseudoYieldIndex("PSEUDOYIELD_CITY_DEFENSES")};
        const auto standard = defs.NormalizePseudoYields(1, defenses, nullptr, PlayerTypes{-1});
        const auto adjusted = defs.NormalizePseudoYields(1, defenses, &player, PlayerTypes{-1});
        if (!standard.raw) return invalid;
        income += FixedPoint{*hp * 0.02f} * ((standard - adjusted) / standard + FixedPoint{1});
    }
    const auto* era = Definitions::GetEraDefinitions().At(player.GetEra());
    if (!era || (row->IsRequiresPopulation() && !work->sites)) return invalid;
    const int eraValue = multiply_q8(base.GetRaw(), q8(era->GetChronologyIndex()));
    if (!row->IsRequiresPopulation() ||
        work->GetNumAllowedDistricts(city.city, work->sites->world.population_per) >
        work->GetNumDistricts(true, false, true, false, false))
        increase(multiply_q8(eraValue, 128));
    if (plot->tile().GetDistrictType() == static_cast<int>(district)) increase(eraValue);

    int range = 0;
    const auto* buildings = city.queue.effects.buildings;
    for (const auto* building : row->GetBuildingCollectionReference()) {
        if (!building || building->GetRegionalRange() <= range) continue;
        if (!buildings || !buildings->player) return invalid;
        const int index = building->GetCollectionIndex();
        if (buildings->player->GetBuildBuilding(index) == index) range = building->GetRegionalRange();
    }
    const auto& cities = builder.game.players.at(city.GetOwner()).GetList();
    if (range > 0) {
        int uncovered = 0;
        for (const auto& [id, target] : cities) {
            if (&target == &city || rules.map.GetPlotDistance(target.GetLocation(), city.GetLocation()) > range) continue;
            const auto covered = std::ranges::any_of(work->player.GetList(), [&](const auto& entry) {
                const auto* placed = entry.second;
                return placed && placed->GetType() == static_cast<int>(district) &&
                    rules.map.GetPlotDistance(placed->GetLocation(rules.map), target.GetLocation()) <= range;
            });
            if (!covered) ++uncovered;
        }
        income *= FixedPoint{(uncovered + 1) * 0.5f};
    }
    if (row->m_Appeal) {
        bool housingNearby = false;
        // Linux XP2 RVA 0x21d3ce0
        rules.map.IterateNeighbors(&plot->plot, 1, [&](const Map::IInstance::Plot* neighbor) {
            const int index = builder.game.GetCityAttributes(*neighbor).district;
            if (index == -1) return;
            const auto* nearby = definitions.At(index);
            if (nearby && nearby->GetHousing() > 0) housingNearby = true;
        });
        if (housingNearby) {
            if (!Definitions::GetYieldDefinitions().At(defs.types.food)) return invalid;
            income += NormalizeYields(FixedPoint{row->m_Appeal * 0.5f}, YieldTypes{defs.types.food}, &player);
        }
    }
    FixedPoint unitValue;
    if (!row->m_MilitaryDomain.empty()) {
        const int domain = Simulation::NameToDomainType(row->GetMilitaryDomainHash());
        const auto canBuild = [&](const City::Instance& target) {
            const auto& queue = target.queue.effects;
            const auto* units = queue.units;
            if (units && units->creation)
                return units->creation->CanBuildUnitsOfDomain(queue.districts, domain, units->sea_domain_valid);
            return domain == 2 || (queue.districts && queue.districts->HasDistrictOfMilitaryDomain(domain)) ||
                   (domain == 0 && units && units->sea_domain_valid);
        };
        bool available = canBuild(city);
        if (!available) {
            FixedPoint bonus{5};
            if (domain == 0 || domain == 1) {
                const auto yield = defs.PseudoYieldIndex(domain == 0 ? "PSEUDOYIELD_UNIT_NAVAL_COMBAT"
                                                                     : "PSEUDOYIELD_UNIT_AIR_COMBAT");
                if (yield == -1) return invalid;
                bonus = defs.NormalizePseudoYields(bonus, PseudoYieldTypes{yield}, &player, PlayerTypes{-1});
            }
            for (const auto& [id, target] : cities) available |= canBuild(target);
            if (!available) bonus *= FixedPoint{2};
            income += bonus;
        }
        const auto accumulateUnit = [&](const Definition::Unit& unit) {
            const int bid = city.GetCityBuildAI().UnitValue(unit.GetCollectionIndex());
            unitValue += FixedPoint::FromRaw(std::max(0, bid));
        };
        if (domain != -1 && !available) {
            const auto hash = domain == 1 ? Utilities::MakeHash("DOMAIN_AIR") : Utilities::MakeHash("DOMAIN_SEA");
            for (const auto& unit : Definitions::GetUnitDefinitions()) {
                if (unit->GetDomainHash() != hash) continue;
                if (!city.m_pCityBuildAI) return invalid;
                accumulateUnit(*unit);
            }
        } else if (domain != -1) {
            const auto* resources = player.GetResources();
            const auto* parameters = Context::Globals::GetParameters();
            if (!resources && Definitions::GetResourceDefinitions().GetCount()) return invalid;
            if (resources) {
                const auto stock = resources->GetAvailableResourceAmounts();
                for (const auto& resource : Definitions::GetResourceDefinitions()) {
                    const auto& units = resource->GetStrategicUnitCollection();
                    if (!units.GetCount()) continue;
                    const auto index = resource->GetCollectionIndex();
                    if (index >= stock.size()) return invalid;
                    if (!stock[index]) continue;
                    if (!parameters) return invalid;
                    if (stock[index] >= parameters->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE()) continue;
                    for (const auto* unit : units) {
                        if (!unit) continue;
                        if (!city.m_pCityBuildAI) return invalid;
                        accumulateUnit(*unit);
                    }
                }
            }
        }
    }
    if (row->GetMaintenance()) {
        if (!Definitions::GetYieldDefinitions().At(defs.types.gold)) return invalid;
        increase(multiply(normalized(row->GetMaintenance(), defs.types.gold), -1));
    }
    for (const auto* link : row->GetGreatPersonPointsReference()) {
        if (!link || !link->GetGreatPersonClassReference()) continue;
        const auto* weight = link->GetGreatPersonClassReference()->GetPseudoYieldReference();
        if (!weight) continue;
        amount = link->GetPointsPerTurn();
        increase(defs.NormalizePseudoYields(amount, static_cast<PseudoYieldTypes>(weight->GetCollectionIndex()), &player, PlayerTypes{-1}).GetRaw());
    }
    const auto end = DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = DiscountIncomeStream(income, discountRate, startTurn);
    FixedPointT<8> value;
    value.SetRaw(add(end.GetRaw(), multiply(start.GetRaw(), -1)));
    value += unitValue;
    int housing = row->GetHousing();
    if (row->IsAqueduct()) {
        const auto* parameters = Context::Globals::GetParameters();
        if (!parameters) return invalid;
        housing = add(housing, parameters->CITY_POPULATION_AQUEDUCT_BOOST());
    }
    if (housing > 0) {
        if (!city.m_pCityBuildAI || !Definitions::GetYieldDefinitions().At(defs.types.food)) return invalid;
        std::vector<Simulation::AppealHousingChange> bands;
        for (const auto* band : row->GetAppealHousingChangeReference()) {
            if (!band) return invalid;
            bands.push_back({band->GetMinimumValue(), band->GetAppealChange()});
        }
        if (!plot->tile().IsOwned() && !rules.unowned_appeal && !bands.empty()) return invalid;
        const int appeal = bands.empty() ? 0 : rules.GetAppeal(plot->plot);
        const int adjusted = city.GetGrowth().AdjustHousingForAppeal({housing, false, false, appeal, bands});
        value += HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
                                      city.city.GetPopulation(), adjusted, startTurn, endTurn);
    }
    if (player.GetCulture()->IsDistrictCultureBombTrigger(work->player, static_cast<int>(district))) {
        const auto bonus = CultureBombValue(discountRate, startTurn, endTurn, plot, city);
        if (bonus == invalid) return invalid;
        value.raw = add(value.raw, bonus.raw);
    }
    if (extra && extra->IsPreventsFloods()) {
        if (!rivers) return invalid;
        for (const auto riverType : rivers->GetRiverTypes(site)) {
            const auto* river = rivers->GetRiver(riverType);
            if (!river) continue;
            for (int index : river->GetRiverFloodplains()) {
                if (!rules.map.GetPlot(index)) continue;
                const auto& tile = rules.plots.at(index);
                if (tile.GetOwner() != city.GetOwner()) continue;
                if (tile.GetImprovementType() != -1) value += FixedPoint{100};
                else if (tile.GetDistrictType() != -1) {
                    const auto* protectedDistrict = definitions.At(tile.GetDistrictType());
                    if (!protectedDistrict) return invalid;
                    if (!protectedDistrict->IsInternalOnly()) value += FixedPoint{300};
                }
            }
        }
    } else if (extra && extra->IsCanal()) {
        const auto* trade = player.GetTrade();
        if (!trade) return invalid;
        value += FixedPoint{multiply(100, trade->GetOutgoingRouteCapacity())};
    }

    // XP2 accumulates all project bids, but only uses the sum when there
    // are positive space projects and this is a new district.
    FixedPoint projects;
    int spaceProjects = -1;
    const auto& projectMods = active->global_ai->GetProjectModifierAnalyzers();
    for (const auto* project : row->GetProjectCollection()) {
        if (!project) continue;
        const auto index = project->GetCollectionIndex();
        if (index >= projectMods.size()) return invalid;
        const auto kind = static_cast<ProjectTypes>(index);
        const auto bid = Value(kind, discountRate, startTurn, endTurn, player, city, &projectMods[index]);
        if (project->IsSpaceRace() && bid == invalid) return invalid;
        auto contribution = bid * FixedPoint{0.1f};
        if (project->IsSpaceRace() && contribution.raw > 0) spaceProjects = std::max(1, spaceProjects + 1);
        if (player.GetGrandStrategicAI().IsProjectFavored(kind)) contribution *= FixedPoint{3};
        projects += std::max(FixedPoint{}, contribution);
    }
    const int limit = static_cast<int>(std::ceil(spaceProjects * 0.5f));
    if (limit > 0 && plot->tile().GetDistrictType() != static_cast<int>(district)) {
        if (!work->sites) return invalid;
        const auto& world = work->sites->world;
        if (world.GetNumDistrictsOfType(city.GetOwner(), type, true, true) > limit) value = 0;
        else value += projects / FixedPoint{1 + world.GetNumDistrictsOfType(city.GetOwner(), type, false, false)};
    }
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.City = &city;
    analysis.District = district;
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.AsFloat();
    const auto modifiers = ModifierValue(analysis, lists[type], changes);
    if (modifiers == invalid) return invalid;
    value += modifiers;
    if (!changes.size()) {
        auto& change = changes.emplace_back();
        change.Location = plot->plot.GetLocation();
        change.PlotIndex = plot->plot.index;
        change.AddedDistrict = district;
        const auto adjacent = AdjacenciesWithChanges(change.Location, changes, discountRate, startTurn, endTurn, player, city);
        if (adjacent == invalid) return invalid;
        value.SetRaw(add(value.GetRaw(), adjacent.GetRaw()));
    }
    return value;
}

// Linux XP2 RVA 0x21cbfd0
FixedPointT<8> ValueManager::Value(GameCore::ProjectTypes project, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const ModList * mods) {
    const auto invalid = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn >= endTurn) return invalid;
    const auto index = static_cast<unsigned>(project);
    const auto& row = *Definitions::GetProjectDefinitions().At(index);
    const auto* work = city.queue.effects.projects;
    if (const auto limit = row.GetMaxPlayerInstances()) {
        const auto* stats = player.GetStats();
        if (!stats && !work) return invalid;
        if ((stats ? stats->projects : work->stats).GetNumProjectsAdvanced(index) >= *limit) return invalid;
    }

    if (row.IsOuterDefenseRepair() && (!work || !work->repair || !city.queue.effects.districts)) return invalid;
    const auto hash = row.GetProjectTypeHash();
    const auto* xp2 = Definitions::GetProject_XP2Definitions().Find(hash);
    if (!xp2 && (row.xp2_unlocks_from_effect || row.create_building != -1 || !row.consumed_buildings.empty()))
        return invalid;
    FixedPoint amount;
    for (const auto* link : row.GetAntecedantProjectCollectionReference()) {
        if (!link) continue;
        const auto* dependent = link->GetProjectReference();
        if (!dependent || !work) return invalid;
        const auto next = dependent->GetCollectionIndex();
        if (next >= work->definitions.size() || next >= city.queue.projects_q8.size() ||
            next >= city.queue.project_multipliers_q8.size() ||
            work->definitions[next].GetProjectTypeHash() != dependent->GetProjectTypeHash()) return invalid;
        const auto* rates = city.m_pCityBuildAI ? city.GetCityBuildAI().yields : nullptr;
        if (!rates && city.yields) rates = &*city.yields;
        if (!rates) return invalid;
        const int turns = city.queue.GetTurnsLeft({Simulation::ProductionKind::project, static_cast<int>(next)},
                                                   {}, rates->GetProductionYield());
        const auto bid = Value(static_cast<ProjectTypes>(next), discountRate, add(startTurn, turns),
                               endTurn, player, city, nullptr);
        amount += std::max(FixedPoint{200}, bid);
        if (dependent->GetPrereqResourceReference()) {
            const auto nuclear = PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_NUCLEAR_WEAPON")};
            amount += NormalizePseudoYields(FixedPoint{250.0f}, nuclear, &player, PlayerTypes{-1});
            const auto weighted = NormalizePseudoYields(500, nuclear, &player, PlayerTypes{-1});
            const auto standard = NormalizePseudoYields(500, nuclear, nullptr, PlayerTypes{-1});
            amount += weighted - standard;
        }
    }
    if (row.IsSpaceRace()) {
        const auto* stats = player.GetStats();
        if (!stats && !work) return invalid;
        const auto& completed = stats ? stats->projects : work->stats;
        const auto space = PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_SPACE_RACE")};
        if (space == PseudoYieldTypes{-1}) return invalid;
        // Each sibling starts from the previous maximum, not the parent depth.
        // Linux XP2 RVA 0x21d3e40
        const auto depth = [&](const auto& self, int level, const Definition::Project& current) -> int {
            level = add(level, 1);
            for (const auto* link : current.GetPrereqProjectCollectionReference()) {
                if (!link) continue;
                const auto* prerequisite = link->GetPrereqProjectReference();
                if (!prerequisite) return -1;
                const int branch = self(self, level, *prerequisite);
                if (branch < 0) return -1;
                level = std::max(level, branch);
            }
            return level;
        };
        const int level = depth(depth, 0, row);
        if (level < 0) return invalid;
        amount += NormalizePseudoYields(multiply(level, level), space, &player, PlayerTypes{-1});
        for (const auto& candidate : Definitions::GetProjectDefinitions())
            if (candidate->IsSpaceRace() && completed.GetNumProjectsAdvanced(candidate->GetCollectionIndex()) > 0)
                amount += NormalizePseudoYields(1, space, &player, PlayerTypes{-1});
    }
    for (const auto* link : row.GetGreatPersonPointsReference()) {
        if (!link) continue;
        const auto* person = link->GetGreatPersonClassReference();
        if (!person || !person->GetPseudoYieldReference() || !player.GetTechs() || !player.GetCulture()) return invalid;
        const auto* grants = player.game ? player.game->grants : nullptr;
        if (!grants && player.roster) grants = &player.roster->player.world.cities.grants;
        if (!grants) return invalid;
        const int tech = player.GetTechs()->GetPercentCompleteAllTechs(grants->techs);
        const int civic = player.GetCulture()->GetPercentCompleteAllCivics(grants->civics);
        const int points = Simulation::ProductionCosts{}.ComputeCostEscalation(
            1, link->GetPoints(), link->GetPointProgressionParam1(), std::max(tech, civic));
        const auto yield = static_cast<PseudoYieldTypes>(person->GetPseudoYieldReference()->GetCollectionIndex());
        amount += NormalizePseudoYields(points, yield, &player, PlayerTypes{-1}) * FixedPoint{4};
    }
    if (row.IsOuterDefenseRepair()) {
        const auto damage = work->repair->GetHighestOuterDefenseDamage();
        if (damage > 0) {
            const auto districts = city.queue.effects.districts->GetNumDistricts(false, true, false, false, false);
            amount += FixedPoint{multiply(multiply(damage, city.city.GetPopulation()), multiply(districts, 10))};
        }
    }
    if ((row.IsUnlocksFromEffect() || (xp2 && xp2->IsUnlocksFromEffect())) &&
        player.GetSpecialAllowedProject(project) && xp2) {
        int chronology = 1;
        if (player.GetEra() != -1) {
            const auto* era = Definitions::GetEraDefinitions().At(player.GetEra());
            if (!era) return invalid;
            chronology = era->GetChronologyIndex();
        }
        for (const auto* source : xp2->GetEmergencyScoreCollectionReference()) {
            const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().Find(source->GetEmergencyTypeHash());
            if (!alliance) continue;
            const auto* game = player.game;
            const auto* manager = game && game->components ? Emergency::Manager::Get(*game->components) : nullptr;
            if (!manager || !manager->congress) return invalid;
            const auto emergencies = manager->Session().emergencies.GetPlayersEmergencies(
                player.GetID(), alliance->GetCollectionIndex());
            const auto points = NormalizePseudoYields(FixedPoint{0.5f} * FixedPoint{chronology},
                PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT")}, &player, PlayerTypes{-1});
            amount += points * FixedPoint{int(emergencies.size())};
        }
    }
    auto result = DiscountFixedAmount(amount, discountRate, startTurn);
    if (const auto* xp1 = Definitions::GetProject_XP1Definitions().Find(hash);
        xp1 && xp1->GetIdentityPerCitizenChange() != 0.0f) {
        if (!player.roster) return invalid;
        const auto& pressure = player.roster->player.world.pressure;
        if (city.GetCulturalIdentity().CalculateLoyaltyPerTurn(pressure) < 0) {
            const FixedPoint loyalty{city.city.GetPopulation() * xp1->GetIdentityPerCitizenChange()};
            result += DiscountTimedIncomeStream(loyalty, discountRate, 0, startTurn);
        }
    }
    AiMapChanges buildingChanges;
    if (xp2 && xp2->GetCreateBuilding()) {
        const auto buildingValue = [&](const Definition::Building* building) {
            return Value(BuildingTypes(building->GetCollectionIndex()), discountRate, startTurn, endTurn,
                         player, city, PlotCoord::Default(), buildingChanges);
        };
        if (!xp2->GetCreateBuildingReference()) return invalid;
        result += buildingValue(xp2->GetCreateBuildingReference());
        const auto& costs = xp2->GetBuildingCostCollectionReference();
        bool consumed = false;
        for (const auto* cost : costs) {
            if (!cost || !cost->GetConsumedBuildingReference()) return invalid;
            const auto* building = cost->GetConsumedBuildingReference();
            if (!city.GetBuildings().HasBuilding(building->GetCollectionIndex())) continue;
            result = result - buildingValue(building);
            consumed = true;
        }
        if (costs.GetCount() && !consumed) return invalid;
    }
    if (!mods) {
        auto* game = Context::Globals::GetGame();
        if (!game || !game->global_ai) return invalid;
        const auto& lists = game->GetGlobalAi().GetProjectModifierAnalyzers();
        if (index >= lists.size()) return invalid;
        mods = &lists[index];
    }
    if (!mods->empty()) {
        GameModifierAnalysis analysis;
        analysis.City = &city;
        analysis.Player = &player;
        analysis.StartTurn = startTurn;
        analysis.TimeHorizon = endTurn;
        analysis.DiscountRate = discountRate.AsFloat();
        AiMapChanges changes;
        const auto bonus = ModifierValue(analysis, *mods, changes);
        if (bonus == invalid) return invalid;
        result += bonus;
    }
    return result;
}

// Linux XP2 RVA 0x21ccc80
FixedPointT<8> ValueManager::NetValue(GameCore::DistrictTypes district, FixedPointT<8> discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn > endTurn) return invalid;
    if (!plot) {
        AiMapChanges changes;
        return Value(district, discountRate, startTurn, endTurn, nullptr, city, changes);
    }
    const auto& tile = plot->tile();
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    const auto& player = builder.game.grants.game.players.at(city.GetOwner());
    const auto type = static_cast<int>(district);
    const auto* row = Definitions::GetDistrictDefinitions().At(type);
    if (!row) return invalid;
    FixedPoint net;
    if (tile.GetOwner() == -1) {
        const auto gold = rules.defs.types.gold;
        if (!Definitions::GetYieldDefinitions().At(gold)) return invalid;
        const int quote = city.GetGold().GetPlotPurchaseCost(plot->plot.GetLocation(), false, city, builder);
        const auto cost = NormalizeYields(FixedPoint{quote}, YieldTypes{gold}, nullptr);
        net.raw = multiply(DiscountFixedAmount(cost, discountRate, startTurn).raw, -1);
    }
    const int feature = tile.feature;
    if (feature != -1 && !city.queue.GetValidFeatureForDistrict(type, feature) &&
        std::ranges::none_of(row->GetRequiredFeatures(), [feature](const auto* required) {
            return required && static_cast<int>(required->GetCollectionIndex()) == feature;
        })) {
        const auto* def = Definitions::GetFeatureDefinitions().At(feature);
        if (!def) return invalid;
        if (!def->IsRemovable()) {
            const auto* extra = Definitions::GetFeature_XP2Definitions().Find(def->GetFeatureTypeHash());
            if (!extra || !extra->IsValidDistrictPlacement()) return {};
        }
        const auto harvest = HarvestFeatureValue(FeatureTypes{feature}, discountRate, plot, startTurn, endTurn, player);
        if (harvest == invalid) return invalid;
        net.raw = add(net.raw, harvest.raw);
    }
    const int resource = rules.GetVisibleResource(city.GetOwner(), tile.resource);
    if (resource != -1) {
        const auto* definition = Definitions::GetResourceDefinitions().At(resource);
        if (!definition) return invalid;
        if (definition->GetHarvests().GetCount() == 0) return {};
        const auto harvest = HarvestResourceValue(ResourceTypes{resource}, discountRate, startTurn, endTurn, player);
        if (harvest == invalid) return invalid;
        net.raw = add(net.raw, harvest.raw);
    }
    if (tile.GetImprovementType() != -1 && !tile.IsImprovementPillaged()) {
        AiMapChanges lostChanges;
        const auto lost = Value(ImprovementTypes{tile.GetImprovementType()}, discountRate, startTurn, endTurn,
                                plot, city, lostChanges);
        if (lost == invalid) return invalid;
        net.raw = add(net.raw, multiply(lost.raw, -1));
        if (resource != -1 && (!player.GetResources() ||
            static_cast<unsigned>(resource) >= player.GetResources()->Stock().size())) return invalid;
        const auto access = GainResourceValue(player, ResourceTypes{resource}, -1, discountRate, startTurn, endTurn);
        net.raw = add(net.raw, multiply(access.raw, -1));
        const auto* districts = player.GetDistricts();
        if (!districts) return invalid;
        YieldTypes yield{-1};
        const int amount = districts->GetDistrictCreationYield(yield, district, plot);
        if (amount > 0 && yield != YieldTypes{-1}) {
            if (!Definitions::GetYieldDefinitions().At(static_cast<unsigned>(yield))) return invalid;
            const auto bonus = NormalizeYields(FixedPointT<8>{amount}, yield, nullptr);
            net.SetRaw(add(net.GetRaw(), DiscountFixedAmount(bonus, discountRate, startTurn).GetRaw()));
        }
    }
    bool repair = false;
    if (tile.GetDistrictType() == type) {
        const auto* work = city.queue.effects.districts;
        const auto* placed = work ? work->GetDistrictAt(plot->plot.index) : nullptr;
        if (!placed) return invalid;
        repair = placed->IsPillaged();
        if (repair && tile.IsCity(rules.defs)) net.SetRaw(add(net.GetRaw(), q8(50000)));
    }
    AiMapChanges changes;
    const auto gross = Value(district, discountRate, startTurn, endTurn, plot, city, changes);
    if (gross == invalid) return invalid;
    net.SetRaw(add(net.GetRaw(), gross.GetRaw()));
    if (repair) net.SetRaw(multiply_q8(net.GetRaw(), q8(2)));
    return net;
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
    return FixedPointT<8>::FromRaw(factor <= q8(1) ? multiply_q8(initial.raw, factor) : 0);
}

// Linux XP2 RVA 0x21cd4b0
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
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto* game = owner.game;
    const auto* manager = game && game->components ? Emergency::Manager::Get(*game->components) : nullptr;
    if (!manager || !manager->congress) return invalid;
    const auto* definition = manager->At(unsigned(emergencyType));
    if (!definition) return invalid;
    const auto* emergency = manager->Session().emergencies.GetEmergency(int(target), int(emergencyType));
    ignoreFavored = false;
    if (!emergency || !emergency->ContainsPlayerID(owner.GetID())) return FixedPoint{-1000};
    const bool active = emergency->IsActive();
    // Linux XP2 RVA 0x21ce770
    const auto strength = [definition](const Player::Instance& player) {
        if (definition->goal_trigger == 0xda9861cd)
            return required(player.GetStats()).GetNumReligiousUnits(false);
        if (definition->trigger == 0x63e0b202)
            return FixedPoint::AsInt(required(player.GetTreasury()).GetGoldBalance());
        return required(player.GetStats()).GetMilitaryStrength(-1, false);
    };
    strength(owner);
    int others = 0;
    for (const int id : emergency->members) {
        if (id == owner.GetID()) continue;
        others = add(others, strength(required(game->GetPlayer(id))));
    }
    if (emergency->GetTarget() == -1) return FixedPoint{active ? 0 : 50};
    if (emergency->GetTarget() != owner.GetID()) {
        const auto& other = required(game->GetPlayer(emergency->GetTarget()));
        if (!strength(definition->hostile.value_or(true) ? other : owner)) return FixedPoint{1000};
        return invalid;
    }
    const int ours = strength(required(game->GetPlayer(emergency->GetTarget())));
    ignoreFavored = true;
    if (!definition->hostile.value_or(false)) return FixedPoint{100};
    if (active) return {};
    if (ours > add(others, others)) return FixedPoint{-1};
    return FixedPoint{ours > others ? -50 : -1000};
}

namespace {

FixedPoint captureRatio(FixedPoint numerator, FixedPoint denominator) {
    if (!denominator.raw) throw std::logic_error("zero city capture divisor");
    return FixedPoint::FromRaw(Index(std::int64_t{numerator.raw} * 256 / denominator.raw));
}

// XP2 constructs HEXVec_i directly from the stored plot coordinates here.
// Only the preliminary range check uses the wrapped map distance.
void subtractApproachDefenses(FixedPoint& value, const CivKnowledge& knowledge, const CityKnowledge& target,
                               const City::Instance& start, int melee, const Player::Instance& player) {
    const auto approach = target.GetLocation() - start.GetLocation();
    const HEXVec_i direction(approach.x, approach.y);
    const int range = Simulation::Hexspace::Distance(direction.i, direction.j);
    for (const auto& other : knowledge.GetKnownCities()) {
        if (other.GetOwner() != target.GetOwner() || other.GetId().GetID() == target.GetId().GetID()) continue;
        if (player.game->map->GetPlotDistance(other.GetLocation(), target.GetLocation()) > range) continue;
        const auto delta = target.GetLocation() - other.GetLocation();
        const HEXVec_i offset(delta.x, delta.y);
        const int dot = add(add(multiply(direction.i, offset.i), multiply(direction.j, offset.j)),
                            multiply(direction.k, offset.k));
        if (dot <= 0) continue;
        const auto cost = ValueManager::NormalizePseudoYields(captureRatio(other.GetDefense(false), melee),
            PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_CITY_DEFENSES")}, &player, PlayerTypes{-1});
        const int twice = multiply_q8(cost.raw, q8(2));
        value.raw = add(value.raw, multiply(twice, -1));
        if (Simulation::Hexspace::Distance(offset.i, offset.j) <= 5)
            value.raw = add(value.raw, multiply(twice, -1));
    }
}

} // namespace

// Linux XP2 RVA 0x21ce800
FixedPoint ValueManager::CityCaptureValue(const Player::CityID& city, FixedPoint /*discountRate*/,
                                         const Player::Instance& player, bool ignoreDefenses, bool checkStartingPoint) {
    const auto* game = player.game;
    if (!game || !player.external_targets || unsigned(city.GetOwner()) >= game->players.size()) return {};
    const auto* enemy = game->GetPlayer(int(city.GetOwner()));
    const auto& knowledge = player.GetTargets().GetKnowledgeBase();
    const auto* target = knowledge.GetKnownCity(city);
    if (!target) return {}; // max(INVALID_PV, 0)

    const auto& cities = required(player.GetCities()).GetList();
    const auto& definitions = required(game->map_instance).GetImprovementBuilder().yields.defs;
    const auto* production = cities.empty() ? nullptr : cities.begin()->second.GetBuildQueue().effects.buildings;
    auto value = definitions.CityValue(*target, &player, production ? production->definitions :
        std::span<const Simulation::BuildingDefinition>{}, player.roster->player.world.pressure);
    if (ignoreDefenses) return FixedPoint::FromRaw(std::max(value.raw, 0));

    if (!enemy || unsigned(enemy->GetID()) >= knowledge.m_warKnowledge.size()) return {};
    const auto warScore = knowledge.GetWarKnowledge(PlayerTypes{enemy->GetID()}).CurrentWarScore();
    const auto& ours = required(player.GetStats());
    const auto& theirs = required(enemy->GetStats());
    const int strength = ours.GetMilitaryStrength(2, true);
    const int enemyStrength = theirs.GetMilitaryStrength(2, true);
    const int melee = ours.GetMaxMeleeStrengthTrained();
    const int enemyMelee = theirs.GetMaxMeleeStrengthTrained();
    const City::Instance* nearest = nullptr;
    int distance = 0;
    for (const auto& entry : cities) {
        const int d = required(game->map).GetPlotDistance(entry.second.GetLocation(), target->GetLocation());
        if (!distance || d < distance) {
            nearest = &entry.second;
            distance = d;
        }
    }

    CivKnowledge::ArmyInfo army;
    const FixedPoint defense{target->GetDefense(true)};
    const int nearby = knowledge.GetArmyAt(PlayerTypes{city.GetOwner()}, target->GetLocation(), 3, army,
                                            add(melee, -30), 2, true);
    FixedPoint defenders{add(nearby, enemyMelee)};
    if (enemyStrength > FixedPoint::AsInt(multiply_q8(defenders.raw, q8(2)))) {
        const auto fraction = captureRatio(multiply(distance, 2), required(game->grants).AdjustForGameSpeed(25));
        defenders.raw = add(defenders.raw, multiply_q8(std::min(q8(1), fraction.raw), q8(enemyStrength)));
    }
    if (melee > 0) {
        if (defense.raw >= q8(melee)) {
            const auto cost = NormalizePseudoYields(captureRatio(defense, melee),
                PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_CITY_DEFENSES")}, &player, PlayerTypes{-1});
            value.raw = add(value.raw, multiply(cost.raw, -1));
        }
        if (nearest && checkStartingPoint)
            subtractApproachDefenses(value, knowledge, *target, *nearest, melee, player);
        if (melee < add(enemyMelee, 30)) {
            if (enemyStrength > multiply(strength, 3) || melee < add(enemyMelee, -15))
                value.raw = multiply_q8(value.raw, FixedPoint{0.25f}.raw);
            const auto cost = NormalizePseudoYields(captureRatio(defenders, melee),
                PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_CITY_DEFENDING_UNITS")}, &player, PlayerTypes{-1});
            value.raw = add(value.raw, multiply(cost.raw, -1));
        }
    }
    return FixedPoint::FromRaw(std::max(add(value.raw, warScore.raw), 0));
}

// Linux XP2 RVA 0x21cf190
GameCore::FixedPoint ValueManager::Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts) {
    auto value = WarValue(discountRate, startTurn, player, opponent);
    if (value.raw != Simulation::AICities::invalid_value && !ignoreCosts) {
        value += WarCost(discountRate, startTurn, player, opponent);
        if (war != WarTypes{-1}) value += WarmongerCost(war, discountRate, startTurn, player, opponent);
    }
    return value;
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
        return NormalizePseudoYields(FixedPointT<8>::FromRaw(raw), PseudoYieldTypes{PseudoYieldIndex(name)}, player, PlayerTypes{-1}).raw;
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
    if (!player) return FixedPointT<8>::FromRaw(total);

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
    const auto resourceCount = Context::Globals::GetContext() && Context::Globals::GetDefinitions()
        ? Definitions::GetResourceDefinitions().GetCount() : 0u;
    for (unsigned i = 0; i < resourceCount; ++i)
        if (counts[i] > 0)
            total = add(total, GainResourceValue(*player, static_cast<ResourceTypes>(i), 1, FixedPointT<8>{2}, 0, 100).raw);
    return FixedPointT<8>::FromRaw(total);
}

// Linux XP2 RVA 0x21cf6a0
GameCore::FixedPoint ValueManager::Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn >= endTurn) return invalid;
    const auto id = static_cast<int>(government);
    const auto* state = treePolicies(player);
    if (state && state->GetGovernmentUsageCount(id) && state->current != id) return invalid;
    const auto* row = Definitions::GetGovernmentDefinitions().At(id);
    const auto* extension = Definitions::GetGovernment_XP2Definitions().Find(static_cast<unsigned>(id));
    FixedPoint value;
    for (const auto* entry : row->GetGovernmentSlotsReference()) {
        const int count = entry->GetNumSlots();
        const auto* slot = entry->GetSlotReference();
        const auto type = GovernmentSlotTypes{static_cast<int>(slot->GetCollectionIndex())};
        const auto tenth = player.GetCultureAI().BestPolicyValue(type).raw / 10;
        for (int i = 0; i < count; ++i) {
            const int divisor = slot->IsAllowsAnyPolicy() ? std::clamp(i, 1, 3) : i + 1;
            value += FixedPoint::FromRaw(tenth / divisor);
        }
    }
    const auto income = [&](int amount, const char* name) {
        const auto yield = NormalizePseudoYields(amount, PseudoYieldTypes{PseudoYieldIndex(name)}, &player, PlayerTypes{-1});
        return DiscountTimedIncomeStream(yield, discountRate, startTurn, endTurn);
    };
    if (extension) value += income(extension->GetFavor(), "PSEUDOYIELD_DIPLOMATIC_FAVOR");
    value += income(Game::Eras::GetThresholdShiftFromGovernment(id), "PSEUDOYIELD_GOLDENAGE_POINT");
    value += treeModifiers(player, discountRate, startTurn, endTurn, mods);
    return value;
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
    const auto invalid = FixedPointT<8>::FromRaw(Simulation::AICities::invalid_value);
    if (!plot || startTurn >= endTurn) return invalid;
    const auto& builder = plot->terrain.world.build;
    const auto& rules = builder.yields;
    if (droughtBlocksImprovement(builder, plot->plot.index, improvement)) return {};
    const auto& player = builder.game.grants.game.players.at(city.GetOwner());
    const auto unit = GetCheapestBuilderForImprovement(improvement, player);
    if (unit == UnitTypes{-1}) return invalid;
    const auto& units = *player.GetUnits();
    const int extra = units.GetExtraBuildCharges(unit);
    const auto& tile = plot->tile();
    int resource = rules.GetVisibleResource(city.GetOwner(), tile.resource);
    const ImprovementTypes current{tile.GetImprovementType()};
    const bool repair = current == improvement;
    if (repair && !tile.IsImprovementPillaged()) return {};
    if (resource != -1 && (repair || (current != ImprovementTypes{-1} && !tile.IsImprovementPillaged())) &&
        (!player.GetResources() || static_cast<unsigned>(resource) >= player.GetResources()->Stock().size()))
        return invalid;
    auto gross = [&](ImprovementTypes type, int quantity) {
        AiMapChanges changes;
        auto value = Value(type, discountRate, startTurn, endTurn, plot, city, changes);
        if (value.raw != invalid.raw)
            value.raw = add(value.raw, GainResourceValue(player, ResourceTypes{resource}, quantity, discountRate, startTurn, endTurn).raw);
        return value;
    };
    if (repair) return gross(improvement, 1);
    FixedPointT<8> net{};
    if (current != ImprovementTypes{-1} && !tile.IsImprovementPillaged()) {
        const auto lost = gross(current, -1);
        if (lost.raw == invalid.raw) return invalid;
        net.raw = multiply(lost.raw, -1);
    }
    const auto* row = Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement));
    if (!row) return invalid;
    FixedPoint quantity{1};
    bool removeFeature = true;
    if (resource != -1) {
        bool harvest = true;
        for (const auto* link : row->GetValidResources()) {
            if (!link || !link->GetResourceReference()) return invalid;
            if (static_cast<int>(link->GetResourceReference()->GetCollectionIndex()) != resource) continue;
            harvest = false;
            removeFeature = link->IsMustRemoveFeature();
        }
        const auto* def = Definitions::GetResourceDefinitions().At(resource);
        if (!def) return invalid;
        if (harvest) {
            if (def->GetHarvests().GetCount() == 0) return {};
            const auto amount = HarvestResourceValue(ResourceTypes{resource}, discountRate, startTurn, endTurn, player);
            if (amount == invalid) return invalid;
            net.raw = add(net.raw, amount.raw);
            resource = -1;
        } else {
            if (!player.GetResources() || static_cast<unsigned>(resource) >= player.GetResources()->Stock().size())
                return invalid;
            const auto* usage = Definitions::GetResource_ConsumptionDefinitions().Find(def->GetResourceTypeHash());
            if (usage && usage->IsAccumulate()) {
                Simulation::ResourceCity source{};
                source.live = &city.GetResources();
                const auto percent = source.GetExtraAccumulationTerrainModifier(tile.terrain);
                const FixedPoint factor{1.0f + percent * 0.01f};
                const auto rate = FixedPoint::FromRaw(multiply_q8(factor.raw, q8(usage->GetImprovedExtractionRate())));
                quantity = DiscountTimedIncomeStream(rate, discountRate, startTurn, endTurn);
            }
        }
    }
    if (removeFeature && tile.feature != -1 && std::ranges::none_of(row->GetValidFeatures(), [&](const auto* valid) {
            return valid && static_cast<int>(valid->GetCollectionIndex()) == tile.feature;
        })) {
        const auto* def = Definitions::GetFeatureDefinitions().At(tile.feature);
        if (!def) return invalid;
        if (!def->IsRemovable()) return {};
        const auto harvest = HarvestFeatureValue(FeatureTypes{tile.feature}, discountRate, plot, startTurn, endTurn, player);
        if (harvest == invalid) return invalid;
        net.raw = add(net.raw, harvest.raw);
    }
    const auto& production = units.unit_manager->training.player;
    const int yield = rules.defs.types.production;
    if (static_cast<unsigned>(unit) >= production.entries.size() ||
        !Definitions::GetYieldDefinitions().At(yield)) return invalid;
    const int cost = production.GetCost(static_cast<int>(unit)) / std::max(1, add(extra, 3));
    const auto normalized = NormalizeYields(FixedPointT<8>{cost}, YieldTypes{yield}, nullptr);
    net.raw = add(net.raw, multiply(DiscountFixedAmount(normalized, discountRate, startTurn).raw, -1));
    const auto gained = gross(improvement, quantity.AsInt());
    if (gained.raw == invalid.raw) return invalid;
    return FixedPointT<8>::FromRaw(add(net.raw, gained.raw));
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

// Linux XP2 RVA 0x21d0b10
GameCore::FixedPoint ValueManager::Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn >= endTurn) return invalid;
    const auto id = static_cast<int>(policy);
    const auto* state = treePolicies(player);
    const auto* upkeep = player.active_upkeep();
    if (state && upkeep && upkeep->culture_turn.context) {
        if (state->IsPolicyObsolete(*upkeep->culture_turn.context, id)) return invalid;
    } else if (state && player.game && player.game->grants) {
        auto& grants = *player.game->grants;
        auto& owner = grants.players.at(player.GetID());
        const Simulation::Policies::Context context{grants.policies, upkeep ? upkeep->civic_rules : grants.civics,
            upkeep ? upkeep->culture : owner.culture, upkeep ? upkeep->tech_rules : grants.techs,
            upkeep ? upkeep->techs : owner.techs, grants.game.GetCurrentGameTurn()};
        if (state->IsPolicyObsolete(context, id)) return invalid;
    }
    FixedPoint value;
    const auto* row = Definitions::GetPolicyDefinitions().At(id);
    const auto* extension = Definitions::GetPolicy_XP1Definitions().Find(row->GetPolicyTypeHash());
    if (extension) {
        const auto* eras = player.GetEras();
        if (eras && ((extension->IsRequiresDarkAge() && eras->HasDarkAge()) ||
                     (extension->IsRequiresGoldenAge() && eras->HasGoldenAge())))
            value += FixedPoint{250};
    }
    value += treeModifiers(player, discountRate, startTurn, endTurn, mods);
    return value;
}

// Linux XP2 RVA 0x21d0d00
GameCore::FixedPoint ValueManager::Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    if (option != 1 && option != 2)
        return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto& global = Context::Globals::GetGame()->GetGlobalAi();
    const auto& lists = option == 1 ? global.GetCongressResolutionOptionOneModifierAnalyzers()
                                    : global.GetCongressResolutionOptionTwoModifierAnalyzers();
    const auto index = unsigned(resolution);
    const auto* row = Definitions::GetResolutionDefinitions().At(index);
    GameModifierAnalysis analysis;
    analysis.Player = &player;
    analysis.Opponent = PlayerTypes{player.GetID()};
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.DiscountRate = discount.AsFloat();
    if (!global.GetCongressSupport().FindTarget(row->GetAITargetChooserHash(), player, option, analysis)
        || index >= lists.size()) return FixedPoint{0};
    AiMapChanges changes;
    return ModifierValue(analysis, lists[index], changes);
}

// Linux XP2 RVA 0x21d0ec0
GameCore::FixedPoint ValueManager::Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const ModList * mods) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn > endTurn) return invalid;
    auto value = NormalizePseudoYields(1, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_TECHNOLOGY")}, &player, PlayerTypes{-1});
    const auto* row = Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech));
    if (!row) return invalid;
    if (row->GetEmbarkUnitReference()) value += FixedPoint{1};
    if (row->IsEmbarkAll()) {
        value += FixedPoint{5};
        if (player.GetResearchAI().IsFavoredTech(tech)) value += FixedPoint{5};
    }
    const auto* eras = player.GetEras();
    const int era = eras ? eras->GetGameEra() : player.game_era;
    if (row->GetEraReference() < era) {
        value *= FixedPoint{1 + era - row->GetEraReference()};
    } else if (eras) {
        const int points = eras->world.GetPlayerEraScorePerCurrentTech(player.GetID());
        value += NormalizePseudoYields(points, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")}, &player, PlayerTypes{-1});
    } else return invalid;
    value = DiscountTimedIncomeStream(value, discountRate, startTurn, endTurn);
    if (!addTreeUnlocks(value, tech, player, *row, discountRate, startTurn, endTurn)) return invalid;
    for (const auto* project : row->GetProjectCollection()) {
        if (!project) continue;
        if (!player.grand_strategic_ai) return invalid;
        const auto type = ProjectTypes(project->GetCollectionIndex());
        FixedPoint income{player.GetGrandStrategicAI().IsProjectFavored(type) ? 4 : 1};
        if (project->IsSpaceRace()) {
            std::function<int(int, const Definition::Project* const&)> depth;
            // Linux XP2 RVA 0x21d3f90
            depth = [&depth](int level, const Definition::Project* const& current) {
                level = add(level, 1);
                for (const auto* link : current->GetPrereqProjectCollectionReference()) {
                    if (link) level = std::max(level, depth(level, link->GetPrereqProjectReference()));
                }
                return level;
            };
            const int steps = depth(0, project);
            income = NormalizePseudoYields(multiply(steps, steps), PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_SPACE_RACE")},
                                          &player, PlayerTypes{-1}) * FixedPoint{0.1f};
        }
        value += DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
        if (project->GetPrereqResourceReference()) {
            const auto nuclear = NormalizePseudoYields(1, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_NUCLEAR_WEAPON")},
                                                       &player, PlayerTypes{-1});
            value += DiscountTimedIncomeStream(nuclear, discountRate, startTurn, endTurn);
        }
    }
    for (const auto* improvement : row->GetImprovementCollection()) {
        if (!improvement) continue;
        if (!player.game || !player.game->map_instance) return invalid;
        const auto& builder = player.game->map_instance->GetImprovementBuilder();
        if (!builder.CanEverHave(improvement->GetCollectionIndex(), player.GetID())) continue;
        for (const auto* link : improvement->GetValidResources()) {
            if (!link) continue;
            const auto resource = ResourceTypes(link->GetResourceReference()->GetCollectionIndex());
            int count = 0;
            if (!player.GetCities()) return invalid;
            for (const auto& [key, city] : player.GetCities()->GetList()) {
                if (!city.HasCityBuildAI()) return invalid;
                count = add(count, city.GetCityBuildAI().NumUnimprovedResources(resource));
            }
            if (count > 0) value += GainResourceValue(player, resource, 1, discountRate, startTurn, endTurn);
        }
    }
    if (!row->policies.empty()) {
        const auto* state = treePolicies(player);
        const auto* game = Context::Globals::GetGame();
        if (!state || !game || !game->global_ai) return invalid;
        const auto& lists = game->GetGlobalAi().GetPolicyModifierAnalyzers();
        const auto score = [&](int id) {
            return Value(PolicyTypes{id}, discountRate, startTurn, endTurn, player, &lists[id]);
        };
        FixedPoint weakest;
        bool occupied = false;
        for (int slot = 0; slot < state->GetNumPolicySlots(); ++slot) {
            const int id = state->GetSlotPolicy(slot);
            if (id == -1) continue;
            if (unsigned(id) >= lists.size()) return invalid;
            const auto current = score(id);
            if (!occupied || current < weakest) weakest = current;
            occupied = true;
        }
        if (weakest.raw > 0) {
            FixedPoint best;
            for (const int id : row->policies) {
                if (id == -1) continue;
                if (unsigned(id) >= lists.size()) return invalid;
                best = std::max(best, score(id));
            }
            value += std::max(FixedPoint{}, best - weakest);
        }
    }
    if (player.military_ai && player.GetMilitaryAI().GetDesiredTech() == tech) {
        const auto& game = required(player.game);
        const auto* diplomacy = game.player_lifecycle.diplomacy;
        if (!diplomacy) return invalid;
        const Simulation::Requirements::RelationQueries relations{diplomacy->contacts.relations,
            game.GetCurrentGameTurn(), game.GetAliveMajorIDs(),
            [&](int other) { return std::ranges::find(game.GetAliveIDs(), other) != game.GetAliveIDs().end(); }};
        if (relations.IsAtWarWithAnyMajorCiv(player.GetID())) value *= FixedPoint{1.5f};
    }
    value += treeModifiers(player, discountRate, startTurn, endTurn, mods);
    return value;
}

// Linux XP2 RVA 0x21d2130
GameCore::FixedPoint ValueManager::Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const ModList * mods) {
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (startTurn > endTurn) return invalid;
    if (!unit.GetExperience().CanEarnPromotion(promotion, false)) return {};
    const auto* map = Context::Globals::GetMap();
    auto* owner = map ? map->game.GetPlayer(unit.GetOwner()) : nullptr;
    if (!owner || owner->game->grants != unit.roster)
        throw std::logic_error("promotion value needs the active unit roster");
    const auto& production = std::as_const(*owner).GetGrandStrategicAI().GetUnitProduction();
    const auto efficiency = production.GetUnitEfficiency(UnitTypes(unit.GetType()));
    const auto* params = Context::Globals::GetParameters();
    if (!params || unit.health.max_damage <= 0) throw std::logic_error("missing promotion health rules");
    const auto healed = std::min(unit.health.damage, params->EXPERIENCE_PROMOTE_HEALED());
    const auto income = efficiency * FixedPoint{healed} / FixedPoint{unit.health.max_damage};
    const auto end = DiscountIncomeStream(income, discountRate, endTurn);
    const auto start = DiscountIncomeStream(income, discountRate, startTurn);
    auto value = end - start;

    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.DiscountRate = discountRate.AsFloat();
    analysis.Player = owner;
    analysis.Unit = &unit;
    if (mods) {
        AiMapChanges changes;
        const auto bonus = ModifierValue(analysis, *mods, changes);
        const auto floor = [promotion] {
            const int level = Definitions::GetUnitPromotionDefinitions().At(unsigned(promotion))->GetLevel();
            return FixedPoint{multiply(5, level)};
        };
        // 0x21d23c8 and 0x21d23cf evaluate the winning expression again.
        value += bonus > floor() ? ModifierValue(analysis, *mods, changes) : floor();
    }
    return value;
}

// Linux XP2 RVA 0x21d2470
GameCore::FixedPoint ValueManager::TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes) {
    if (!player) return {};
    const auto& units = required(player->GetUnits());
    const auto& grants = player->roster->player.world.cities.grants;
    int traders = 0;
    for (auto it = units.Begin(); it != units.End(); ++it) {
        const auto& definition = required(it->second.GetDefinition(grants));
        traders += definition.IsMakeTradeRoute();
    }
    if (traders >= add(required(player->GetTrade()).capacity, extraRoutes)) return {};

    const auto value = DiscountTimedIncomeStream(GetBestTradeRouteValue(player), discount, startTurn,
                                                 std::min(add(startTurn, 30), endTurn));
    const auto& eras = required(Game::Eras::Get(required(grants.game.components)));
    const FixedPoint score{eras.GetPlayerEraScorePerTradeRouteCompleted(player->GetID())};
    const auto bonus = NormalizePseudoYields(score, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")}, player, PlayerTypes{-1});
    return FixedPoint::FromRaw(multiply_q8(add(value.raw, bonus.raw), q8(4)));
}

// Linux XP2 RVA 0x21d2640
GameCore::FixedPoint ValueManager::AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    const auto& ai = player.GetDiplomaticAI();
    auto value = ai.GetTrustValue(opponent);
    value *= FixedPoint{0.02f};
    value *= FixedPoint{20};
    value = std::clamp(value, FixedPoint{-20}, FixedPoint{20});
    if (value.raw <= 0) return value;

    const auto& game = required(player.game);
    const auto* state = game.player_lifecycle.diplomacy;
    const auto* world = state ? &state->contacts.relations :
        game.components ? Game::DiplomaticRelations::Get(*game.components) : nullptr;
    int alliances = 0, level = 0;
    if (world) {
        const int turn = game.GetCurrentGameTurn();
        const Simulation::Requirements::RelationQueries relations{*world, turn, game.GetAliveMajorIDs(),
            [&](int other) { return std::ranges::find(game.GetAliveIDs(), other) != game.GetAliveIDs().end(); }};
        alliances = relations.GetNumAlliances(player.GetID());
        if (const auto* diplomacy = player.GetDiplomacy())
            level = diplomacy->GetAllianceLevelWithPlayer(int(opponent), *world);
    }
    const int ownRank = ai.GetThreatRanking(PlayerTypes{player.GetID()});
    const int theirRank = ai.GetThreatRanking(opponent);
    if (ownRank >= 2 && alliances < ai.GetNumMajorsMet() / 3) value *= FixedPoint{2};
    if (level >= 2 && ownRank > theirRank) value *= FixedPoint{2};
    else value *= FixedPoint{float(ai.GetNumMajorsMet()) / float(std::abs(ownRank - theirRank) + 3)};
    return value;
}

// Linux XP2 RVA 0x21d2860
GameCore::FixedPoint ValueManager::AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ModList * mods) {
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = 30;
    analysis.Player = &player;
    analysis.Opponent = opponent;
    analysis.DiscountRate = static_cast<float>(discountRate.raw) / FixedPoint::scale;
    if (!mods) return FixedPoint{};
    AiMapChanges changes;
    return ModifierValue(analysis, *mods, changes);
}

// Linux XP2 RVA 0x21d2950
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
    const auto& game = required(player.game);
    const auto& other = game.players.at(int(opponent));
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    if (!player.external_targets) return invalid;

    const auto& targets = player.GetTargets();
    const auto& indices = GlobalAi::Get().indices;
    bool found = false;
    FixedPoint value{};
    for (const auto& target : targets) {
        if (int(target.TargetId.GetOwner()) != int(opponent) ||
            (target.TargetType != indices.TARGET_CIVILIAN && target.TargetType != indices.TARGET_NEUTRAL_CIVILIAN))
            continue;
        if (!game.grants) continue;
        const auto owner = game.grants->players.find(int(opponent));
        if (owner == game.grants->players.end()) continue;
        const auto* unit = owner->second.FindByID(target.TargetId.GetID());
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        found = true;
        const auto* row = Definitions::GetUnitDefinitions().At(unit->GetType());
        if (!row || !row->GetCaptureCollection().GetCount()) continue;
        const auto* capture = *row->GetCaptureCollection().begin();
        const auto* captured = capture ? capture->GetBecomeUnitReference() : nullptr;
        const auto* units = player.GetUnits();
        if (!captured || !units || !units->unit_manager) continue;
        const auto& production = units->unit_manager->training.player;
        const auto type = captured->GetCollectionIndex();
        if (type < production.entries.size())
            value = std::max(value, FixedPoint{production.GetCost(int(type))});
    }

    const auto& knowledge = targets.GetKnowledgeBase();
    const int turns = player.grand_strategic_ai
        ? player.GetGrandStrategicAI().GetCityPlanner().GetTurnsSinceLastCityFounding() : 0;
    ::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>> cities;
    for (const auto& city : knowledge.GetKnownCities()) {
        if (city.GetOwner() != opponent) continue;
        auto capture = CityCaptureValue(city.GetId(), discountRate, player, false, true);
        capture *= FixedPoint{float(turns) * 0.02f + 1.0f};
        cities.push_back(capture);
        found = true;
    }
    if (cities.size() > 1) std::sort(cities.begin(), cities.end());
    int divisor = int(cities.size()) + 1;
    for (const auto capture : cities) {
        if (capture.raw >= 0) value += FixedPoint::FromRaw(capture.raw / divisor);
        --divisor;
    }

    const auto* diplomacy = player.GetDiplomacy();
    const auto* state = game.player_lifecycle.diplomacy;
    const auto* world = state ? &state->contacts.relations :
        game.components ? Game::DiplomaticRelations::Get(*game.components) : nullptr;
    const auto atWar = [world](const Player::Instance& actor, int id) {
        if (world) return world->valid(id) && world->IsAtWar(actor.GetID(), id);
        const auto* relations = actor.GetDiplomacy();
        return relations && relations->at_war.at(id);
    };
    const auto level = game.config.GetPlayerConfiguration(int(opponent)).level;
    const bool major = level == Simulation::Initialization::major;
    if (level != Simulation::Initialization::barbarian) {
        for (int id : game.GetAliveMajorIDs())
            if (id != int(opponent) && atWar(player, id)) value *= FixedPoint{major ? 0.5f : 0.75f};
        for (int id : game.GetAliveMinorIDs())
            if (id != int(opponent) && atWar(player, id)) value *= FixedPoint{major ? 0.8f : 0.9f};
    }
    for (int id : game.GetAliveIDs()) {
        if (id == player.GetID() || !atWar(other, id)) continue;
        const auto& slot = game.config.GetPlayerConfiguration(id);
        if (slot.IsMajor()) value *= FixedPoint{1.25f};
        else if (slot.IsMinor()) value *= FixedPoint{1.1f};
    }
    if (unsigned(opponent) < knowledge.m_warKnowledge.size()) {
        const auto score = knowledge.GetWarKnowledge(opponent).CurrentWarScore();
        if (score.raw > 0 && value < score) value = score;
        else if (score.raw < 0 && -int64_t(score.raw) > value.raw) value = std::min(value, FixedPoint{});
    }
    const auto* stats = player.GetStats();
    const int known = stats ? stats->GetOtherPlayerKnownWMDCount(int(opponent)) : 0;
    int own = 0;
    if (const auto* upkeep = player.active_upkeep())
        for (const auto& entry : upkeep->gold.wmds) own = add(own, entry.count);
    if (known > 0 || (diplomacy && diplomacy->NukesUsedAgainstMe(int(opponent)) > 0)) {
        if (!own) value += FixedPoint{-10000};
        value = std::min(value, FixedPoint{});
    } else if (own > 0 && !known) {
        value = std::max(value, FixedPoint{});
    }
    return found ? value : invalid;
}

// Linux XP2 RVA 0x21d3220
GameCore::FixedPoint ValueManager::WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    const auto& other = required(player.game).players.at(int(opponent));
    const auto* ours = player.GetStats();
    const auto* theirs = other.GetStats();
    const int strength = ours ? ours->GetMilitaryStrength(-1, true) : 0;
    const int enemy = theirs ? theirs->GetMilitaryStrength(-1, true) : 0;
    const int regional = player.military_ai && player.GetMilitaryAI().boundTo(player)
        ? player.GetMilitaryAI().GetRegionalStrengthOf(opponent) : 0;
    FixedPoint cost{};
    if (float(regional) < float(enemy) * 0.25f) cost = int(0u - unsigned(regional));
    else if (strength < add(enemy, 30)) cost = int(0u - unsigned(std::min(strength, enemy)));
    const int difference = int(unsigned(strength) - unsigned(enemy));
    cost += FixedPoint{multiply(difference, strength > enemy ? 1 : 2)};

    const auto* context = Context::Globals::GetContext();
    if (context && &context->GetStream().game == player.game) {
        for (const auto* deal : context->GetStream().deals.GetPlayerDeals(player.GetID())) {
            if (!deal || deal->GetOtherPlayer(player.GetID()) != int(opponent)) continue;
            for (const auto& item : deal->GetItems()) {
                if (!item || item->IsExpired()) continue;
                const auto price = player.GetDiplomaticAI().EvaluateDealItem(*item, false);
                cost.raw = int(unsigned(cost.raw) - unsigned(price.raw));
            }
        }
    }
    return cost;
}

// Linux XP2 RVA 0x21d3430
GameCore::FixedPoint ValueManager::WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    FixedPoint cost{0};
    const auto* relations = Simulation::WarEvaluation::Relations(player);
    if (!relations) return cost;
    for (const int major : player.game->GetAliveMajorIDs()) {
        if (major == static_cast<int>(opponent) || major == player.GetID() ||
            !relations->valid(std::min(player.GetID(), major)) || !relations->HasMet(player.GetID(), major)) continue;
        // XP2 passes a literal zero at 0x21d34bf, independently of the war type.
        cost += NormalizePseudoYields(0, PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_BONUS")},
                                      &player, opponent);
    }
    return cost;
}

// Linux XP2 RVA 0x21d35e0
GameCore::FixedPoint ValueManager::InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const ModList * mods) {
    const auto* relations = Simulation::WarEvaluation::Relations(player);
    if (Simulation::WarEvaluation::AtWar(player, recipient.GetID(), relations)) return 0;
    FixedPoint value{0};
    GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.Opponent = PlayerTypes{recipient.GetID()};
    analysis.Count = numTokens;
    analysis.DiscountRate = discountRate.raw / 256.0f;
    if (mods) {
        AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21d3720
UnitTypes ValueManager::GetBuilderType() {
    return Types::GetIndex(UnitTypes{0x11d57532});
}

// Linux XP2 RVA 0x21d3750
GameCore::FixedPoint ValueManager::GetBestTradeRouteValue(const GameCore::Player::Instance * player) {
    return player->GetTargets().GetKnowledgeBase().GetTradeKnowledge().GetBestTradeCity().m_xTotalValue;
}

// Linux XP2 RVA 0x21d3790
GameCore::FixedPoint ValueManager::LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    const auto* upkeep = player.active_upkeep();
    if (!upkeep || !upkeep->levies) throw std::logic_error("missing military levy state");
    if (!upkeep->levies->CanLevyMilitary(player.GetID(), int(minorCiv))) return {};

    const auto& minor = *player.game->GetPlayer(int(minorCiv));
    const auto& cities = minor.GetCities()->GetList();
    const auto capital = std::find_if(cities.begin(), cities.end(), [](const auto& entry) {
        return entry.second.IsCapital();
    });
    if (capital == cities.end()) return {};

    FixedPoint total{};
    for (const auto& [id, unit] : minor.GetUnits()->units) {
        if (!Simulation::DismissalCommands::CanBeLevied(*player.game->grants, unit, int(minorCiv))) continue;
        const auto value = Value(UnitTypes(unit.type), discountRate, startTurn, endTurn, player, capital->second);
        total.raw = int(unsigned(total.raw) + unsigned(value.raw));
    }
    return total;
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

// Linux XP2 RVA 0x2233700
Feature::Feature() = default;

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

// Linux XP2 RVA 0x227bce0
// Linux XP2 RVA 0x227bdd0
Feature::~Feature() = default;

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
    adjacent_feature_refs = std::move(adjacentFeatures);
}

// Linux XP2 RVA 0x2292a30
void Feature::SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains) {
    adjacent_terrain_refs = std::move(adjacentTerrains);
}

// Linux XP2 RVA 0x2292d20
void Feature::SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    adjacent.clear();
    adjacent_yields = std::move(adjacentYields);
}

// Linux XP2 RVA 0x22930a0
void Feature::SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection&& value) {
    removal_yields = std::move(value);
}

// Linux XP2 RVA 0x2293160
void Feature::SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains) {
    not_adjacent_terrain_refs = std::move(notAdjacentTerrains);
}

// Linux XP2 RVA 0x2293190
void Feature::SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures) {
    not_near_feature_refs = std::move(notNearFeatures);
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
    valid_terrain_refs = std::move(validTerrains);
}

// Linux XP2 RVA 0x2293890
void Feature::SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges) {
    yield_changes = std::move(yieldChanges);
}

// Linux XP2 RVA 0x22cac00
void Feature::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231bf00
void Feature::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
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

// Linux XP2 RVA 0x226b500
Resource::Resource() = default;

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

// Linux XP2 RVA 0x227fb50
// Linux XP2 RVA 0x227fc10
Resource::~Resource() = default;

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
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231fb50
void Resource::SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    this->harvests = std::move(harvests);
}

// Linux XP2 RVA 0x231fc10
void Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    improvement_adjacent_resource_collection = std::move(improvementAdjacentResourceCollection);
}

// Linux XP2 RVA 0x231fc40
void Resource::SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    improvements = std::move(improvementCollection);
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
    valid_terrains.clear();
    valid_terrain_refs = std::move(validTerrains);
}

// Linux XP2 RVA 0x23203d0
void Resource::SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    changes.clear();
    yield_change_collection = std::move(yieldChangeCollection);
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

// Linux XP2 RVA 0x226cf20
Resource_ValidFeature::Resource_ValidFeature() = default;

// Linux XP2 RVA 0x226cf80
void Resource_ValidFeature::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x227ff30
// Linux XP2 RVA 0x227ff60
Resource_ValidFeature::~Resource_ValidFeature() = default;

// Linux XP2 RVA 0x22ff3f0
void Resource_ValidFeature::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231df80
void Resource_ValidFeature::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2194cd0
const Improvement_ValidTerrainReferenceCollection& Terrain::GetImprovementCollection() const {
    return improvement_collection;
}

// Linux XP2 RVA 0x2219be0
void Terrain::SetName(const char* value) {
    display_name = value ? value : "";
}

// Linux XP2 RVA 0x2271ee0
Terrain::Terrain() = default;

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

// Linux XP2 RVA 0x2280d00
// Linux XP2 RVA 0x2280d70
Terrain::~Terrain() = default;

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
    _ResolveProperties(query, GetTypeName());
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
    classes.clear();
    terrain_classes = std::move(terrainClasses);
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
        if (!row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
            const int terrain = int(row.m_eTerrainType);
            const int feature = int(row.m_eFeatureType);
            const int improvement = int(row.m_eImprovementType);
            if (feature == -1 && improvement == -1 && terrain == tile.terrain)
                return typed(ADJACENCY_TERRAIN, tile.terrain);
            if (terrain == -1 && improvement == -1 && feature == tile.feature)
                return typed(ADJACENCY_FEATURE, tile.feature);
            if (terrain == -1 && feature == -1 && improvement == tile.improvement)
                return typed(ADJACENCY_IMPROVEMENT, tile.improvement);
        }
        if (row.m_bRiver && crosses_river()) return ADJACENCY_RIVER;
        if (row.m_bAdjacentDistrict && other_district()) return typed(ADJACENCY_DISTRICT, district_type);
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

// Linux XP2 RVA 0x2a412e0
Yields::YieldContributions::YieldContributions() = default;

// Linux XP2 RVA 0x2a412f0
Yields::YieldContributions::~YieldContributions() = default;

// Linux XP2 RVA 0x2a41530
Yields::YieldContributions::YieldContributions(YieldContributions&&) = default;

} // namespace GameCore::Map::Improvement
