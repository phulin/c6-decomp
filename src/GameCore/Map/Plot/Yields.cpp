#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/PlotEffects.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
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
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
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
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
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
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AdjacencyBonusTypes.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Simulation/PlotYield/GreatPeople.hpp"
#include "Simulation/PlotYield/WorkerQuery.hpp"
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

ResourceVisibility::List& ResourceVisibility::values() {
    if (auto bound = source.lock()) return *bound;
    return local;
}

const ResourceVisibility::List& ResourceVisibility::values() const {
    if (auto bound = source.lock()) return *bound;
    return local;
}

void ResourceVisibility::Bind(const std::shared_ptr<List>& flags) {
    local.clear();
    source = flags;
}

void ResourceVisibility::assign(unsigned n, bool value) { values().assign(n, value); }
void ResourceVisibility::resize(unsigned n, bool value) {
    auto& flags = values();
    const auto old = flags.size();
    flags.resize(n);
    if (n > old) std::fill(flags.begin() + old, flags.end(), value);
}
void ResourceVisibility::clear() { values().clear(); }
unsigned ResourceVisibility::size() const { return values().size(); }
bool& ResourceVisibility::operator[](std::size_t i) { return values()[i]; }
bool ResourceVisibility::operator[](std::size_t i) const { return values()[i]; }
bool ResourceVisibility::at(std::size_t i) const { return values().at(i); }
ResourceVisibility& ResourceVisibility::operator=(const std::vector<bool>& flags) {
    auto& target = values();
    target.resize(flags.size());
    std::copy(flags.begin(), flags.end(), target.begin());
    return *this;
}

bool ResourceVisibility::operator==(const std::vector<bool>& flags) const {
    return std::ranges::equal(values(), flags);
}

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
    if (const auto rows = resource_source.lock()) {
        for (const auto& row : *rows)
            if (int(row.m_eYield) == yield && int(row.m_eGreatPersonClass) == person_class &&
                int(row.m_eResource) == resource)
                total = add(total, row.m_iAmount);
        return total;
    }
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
    FixedPoint result;
    for (const auto& analyzer : mods) {
        if (modInfo.AnalysisDepth <= 2 && !analyzer.EffectAnalyzer && !analyzer.CollectionAnalyzer &&
            !analyzer.ModifierId.empty()) {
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
        if (analysis.Yield == YieldTypes{-1}) {
            result += FixedPoint{std::clamp(bonus, -0x7fffff, 0x7fffff)};
        } else {
            result += NormalizeYields(FixedPoint{bonus}, analysis.Yield, nullptr);
            analysis.Yield = YieldTypes{-1};
        }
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
                const auto ratio = FixedPoint::FromRaw(add(change, q8(100))) /
                                   FixedPoint::FromRaw(add(oldModifier, q8(100)));
                change = add(ratio.raw, q8(-1));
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
        if (addResource > 0) income += points.Abs();
        else income -= points.Abs();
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
    if (!creation || !creation->pairing || !base->GetPlot(districts->Yields().map)) return std::nullopt;
    const auto key = base->GetComponentID(districts->Yields());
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

} // namespace

// Linux XP2 RVA 0x21c5840
GameCore::FixedPoint ValueManager::Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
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

    const auto* row = Definitions::GetUnitDefinitions().At(index);
    const auto& training = work->definitions[index];
    if (!row || row->GetCollectionIndex() != index || row->GetUnitTypeHash() != training.hash ||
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
        income = FixedPoint{row->GetReligiousStrength() * 0.01f};
        if (row->GetSpreadCharges() > 0) {
            income *= FixedPoint{row->GetSpreadCharges()};
        } else if (row->GetReligiousHealCharges() > 0) {
            const auto* stats = player.GetStats();
            if (!stats) return invalid;
            const int regular = stats->GetNumReligiousUnits(false);
            const int healers = add(stats->GetNumReligiousUnits(true), multiply(-1, regular));
            if (multiply(3, healers) < regular)
                income *= FixedPoint{multiply(2, row->GetReligiousHealCharges())};
            else if (multiply(2, healers) >= regular)
                income = 0;
        }
        if (!row->IsRequiresInquisition()) {
            const auto* eras = game.components ? Game::Eras::Get(*game.components) : nullptr;
            if (!eras) return invalid;
            const int score = eras->GetPlayerEraScorePerCityReligionConversion(player.GetID());
            const auto points = PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_GOLDENAGE_POINT")};
            income *= NormalizePseudoYields(score, points, &player, PlayerTypes{-1}) + FixedPoint{1};
        }
        if (active->global_ai->GetReligiousManager().empty()) return invalid;
        const auto& religious = player.GetReligiousAI();
        const int favored = int(religious.GetFavoredReligion());
        const auto& faith = city.GetReligion();
        if (favored == -1 || faith.GetMajorityReligion() != favored) {
            income = 0;
        } else if (row->IsEvangelizeBelief() &&
                   player.roster->player.world.cities.grants.faith.players.at(player.GetID()).HasCreatedPantheon() &&
                   !religious.IsReligionComplete()) {
            income += FixedPoint{10};
        } else if (add(city.city.GetPopulation(), multiply(-1, faith.GetNumFollowers(favored))) >
                   faith.GetNumFollowers(-1)) {
            income += FixedPoint{row->GetReligionEvictPercent() * 0.01f};
        }
        // This boost follows even a failed majority check at 0x21c5f98.
        if (row->IsRequiresInquisition()) {
            if (required(player.GetReligion()).HasLaunchedInquisition())
                income += FixedPoint{player.GetGrandStrategicAI().GetUnitPriorityBoost(unit)};
            else
                income = 0;
        }
        const auto tourism = PseudoYieldTypes{PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
        if (row->GetParkCharges()) {
            if (!player.culture_ai) return invalid;
            const int amount = multiply(row->GetParkCharges(), player.GetCultureAI().GetBestParkTourism());
            income += NormalizePseudoYields(amount, tourism, &player, PlayerTypes{-1});
        }
        const auto* mode = Definitions::GetUnit_MODEDefinitions().Find(row->GetUnitTypeHash());
        if (mode && mode->GetActionCharges() > 0)
            income += NormalizePseudoYields(multiply(100, mode->GetActionCharges()), tourism, &player, PlayerTypes{-1});
        if (extra) {
            const int bomb = add(extra->GetTourismBomb(), extra->IsTourismBombPossible() ? 10 : 0);
            income += NormalizePseudoYields(bomb, tourism, &player, PlayerTypes{-1});
        }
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
    if (row->GetParkCharges() > 0) {
        if (!player.culture_ai) return invalid;
        const auto& culture = player.GetCultureAI();
        const int spot = culture.GetBestParkSpot();
        const auto& world = player.roster->player.world.cities;
        if (const auto* site = spot >= 0 && game.map ? game.map->GetPlot(spot) : nullptr) {
            auto* terrain = world.terrain_builder;
            if (!terrain && game.map_instance) terrain = &game.map_instance->GetTerrainBuilder();
            if (!terrain || !player.GetCities()) return invalid;
            const Map::Plot::Instance park{*terrain, *site};
            if (const auto* owner = player.GetCities()->GetList().Slots().Find(park.tile().city_id)) {
                const auto* parks = game.components ? Game::NationalParks::Get(*game.components) : nullptr;
                if (!parks) return invalid;
                const auto amenities = [&](const City::Instance& recipient, int count) {
                    return AmenityValue(player, recipient, count, discountRate, startTurn, endTurn).raw;
                };
                value = add(value, amenities(*owner, parks->owning_amenities));
                ::Types::Vector<City::Instance*, ::Types::LinearAlloc::Default<1, 0>> nearby;
                parks->GetCitiesToReceiveExtraAmeneties(PlayerTypes{player.GetID()}, &park, owner, nearby);
                for (const auto* recipient : nearby) value = add(value, amenities(*recipient, 1));
            }
        }
        if (culture.HasNaturalist()) value = 0;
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
    // Use the same registered collection and effect traversal as other bids.
    for (const auto& mod : lists[index]) {
        if (!mod.CollectionAnalyzer && mod.ModifierId.empty()) return invalid;
        if (!player.external_targets && dynamic_cast<const UnitCombatAnalyzer*>(mod.CollectionAnalyzer)) return invalid;
    }
    const auto modifiers = ModifierValue(analysis, lists[index], changes);
    if (modifiers == invalid) return invalid;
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
    if (type == ResourceTypes{-1}) return {};
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing resource definitions");
    const Index resource = static_cast<Index>(type);
    const auto& definition = required(Definitions::GetResourceDefinitions().At(resource));
    const auto& stock = required(player.GetResources());
    const auto available = q8(stock.GetAvailableResourceAmount(resource, true));
    if (Definition::Utility::IsResourceLuxury(definition)) {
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
            const auto& city = required(list.Slots().Find(ranked[i].id));
            amenities = add(amenities, AmenityValue(player, city, 1, discountRate, startTurn, endTurn).raw);
        }
        return price(amenities);
    }
    if (!Definition::Utility::IsResourceStrategic(definition)) return {};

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
    for (const auto& [id, item] : work->Roster().GetList()) {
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
        if (index == type || !work->Roster().CanEverZone(index) || work->GetNumDistrictsOfType(index, false, true)) continue;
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
            const auto covered = std::ranges::any_of(work->Roster().GetList(), [&](const auto& entry) {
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
    if (player.GetCulture()->IsDistrictCultureBombTrigger(work->Roster(), static_cast<int>(district))) {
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

namespace {
int weaponCount(const Player::Instance& player) {
    if (player.m_pkWMDs) return player.GetWMDs().GetAllWMDCounts();
    int own = 0;
    if (const auto* upkeep = player.active_upkeep())
        for (const auto& entry : upkeep->gold.wmds) own = add(own, entry.count);
    return own;
}

bool valuationAtWar(const Game::DiplomaticRelations* world, const Player::Instance& actor, int id) {
    if (world && world->valid(actor.GetID()) && world->valid(id))
        return world->IsAtWar(actor.GetID(), id);
    const auto* relations = actor.GetDiplomacy();
    return relations && relations->at_war.at(id);
}

} // namespace

// Linux XP2 RVA 0x21cd4b0
GameCore::FixedPoint ValueManager::Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored) {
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
    if (emergency->GetTarget() == owner.GetID()) {
        const int ours = strength(required(game->GetPlayer(emergency->GetTarget())));
        ignoreFavored = true;
        if (!definition->hostile.value_or(false)) return FixedPoint{100};
        if (active) return {};
        if (ours > add(others, others)) return FixedPoint{-1};
        return FixedPoint{ours > others ? -50 : -1000};
    }

    const int targetId = emergency->GetTarget();
    const auto& other = required(game->GetPlayer(targetId));
    const bool hostile = definition->hostile.value_or(true);
    const int comparison = strength(hostile ? other : owner);
    if (!comparison) return FixedPoint{1000};
    const FixedPoint denominator{comparison};
    if (!denominator.raw) return invalid;
    const auto* world = DiplomaticRelationsFor(owner);
    if (!world) world = manager->diplomatic_relations;
    const auto atWar = [world](const Player::Instance& actor, int id) {
        return valuationAtWar(world, actor, id);
    };
    FixedPoint ours, allies, strongest, previous;
    for (int id : emergency->members) {
        const auto& member = required(game->GetPlayer(id));
        const FixedPoint power{strength(member)};
        FixedPoint commitment{0.5f};
        if (active) {
            commitment = 1;
        } else {
            const auto* diplomacy = member.GetDiplomacy();
            if (!diplomacy || (!hostile && !world)) return invalid;
            if (hostile ? atWar(member, targetId) : diplomacy->HasAllied(targetId, *world))
                commitment *= FixedPoint{1.8f};
            else if (diplomacy->HasDenounced(targetId) || (!hostile && diplomacy->HasDeclaredFriendship(targetId, *world)))
                commitment *= FixedPoint{1.2f};
        }
        float fronts = 1.0f;
        for (int enemy : game->GetAliveIDs()) {
            if (enemy == id || enemy == targetId || !atWar(member, enemy)) continue;
            fronts += game->IsMajor(enemy) ? 1.0f : 0.25f;
        }
        const auto share = (power / denominator) * FixedPoint{0.5f} * commitment / FixedPoint{fronts};
        if (id == owner.GetID()) {
            ours = share;
        } else {
            // XP2 saves the previous maximum only when a new maximum arrives.
            if (share > strongest) {
                previous = strongest;
                strongest = share;
            }
            allies += share;
        }
    }
    const auto surplus = ours > previous ? allies - strongest : allies + ours - previous - strongest;
    if (surplus > FixedPoint{1.5f}) return FixedPoint{1000};

    const City::Instance* city = nullptr;
    if (hostile) {
        const auto plots = emergency->GetData(0);
        if (!plots.empty()) {
            if (manager->city_at) city = manager->city_at(plots.front());
            else if (game->map_instance) city = City::CManager{*game->map_instance}.GetCityAt(plots.front());
            else return invalid;
        } else if (other.roster) {
            city = Simulation::Elimination::World::GetCapitalCity(other, other.roster->player.world.cities, targetId);
        } else if (manager->capital_plot && manager->city_at) {
            if (auto plot = manager->capital_plot(targetId)) city = manager->city_at(*plot);
        } else if (!other.city_order.empty()) return invalid;
    }
    FixedPoint local;
    if (city) {
        ignoreFavored = city->GetOwner() == owner.GetID() ||
            Simulation::CityTransfer::GetOwnerBeforeOccupation(*city) == owner.GetID() ||
            Simulation::CityTransfer::GetOriginalOwner(*city) == owner.GetID();
        if (!owner.external_targets || !game->visibility) return invalid;
        const auto& knowledge = owner.GetTargets().GetKnowledgeBase();
        CivKnowledge::ArmyInfo army;
        if (owner.GetVisibility(*game->visibility).IsRevealed(city->GetLocation())) {
            const int range = add(endTurn, multiply(startTurn, -1)) / 2;
            const int nearby = knowledge.GetArmyAt(PlayerTypes{owner.GetID()}, city->GetLocation(), unsigned(range),
                                                   army, 0, 2, false);
            local = FixedPoint{nearby} / denominator;
        } else {
            FixedPoint best;
            for (const auto& known : knowledge.GetKnownCities()) {
                if (int(known.GetOwner()) != targetId) continue;
                const FixedPoint nearby{knowledge.GetArmyAt(PlayerTypes{targetId}, known.GetLocation(), 3, army, 0, 2, false)};
                if (nearby > best && CityCaptureValue(known.GetId(), discountRate, owner, false, true).raw > 0)
                    best = nearby;
            }
            local = allies * FixedPoint{0.5f} * best / denominator;
        }
    }
    const auto* stats = owner.GetStats();
    const auto* diplomacy = owner.GetDiplomacy();
    if (!stats || !diplomacy) return invalid;
    const bool nuclear = stats->GetOtherPlayerKnownWMDCount(int(target)) > 0 ||
                         diplomacy->NukesUsedAgainstMe(int(target)) > 0;
    const int weapons = weaponCount(owner);
    local = std::max(local, ours);
    if (nuclear && weapons <= 0 && local + allies < FixedPoint{0.7f} && !ignoreFavored)
        return FixedPoint{-1000};

    if (!owner.m_pkDiplomaticAi || owner.GetDiplomaticAI().GetPlayer() != &owner || !owner.external_targets)
        return invalid;
    const auto& ai = owner.GetDiplomaticAI();
    auto threat = ai.GetThreatValue(PlayerTypes{targetId});
    auto war = Value(WarTypes{-1}, discountRate, startTurn, owner, PlayerTypes{targetId}, false);
    war *= FixedPoint{war.raw > 0 ? 1.5f : 0.5f};
    if (atWar(owner, targetId)) {
        war = std::max(war.AsFloat() * 1.8f, 0.0f);
        threat *= FixedPoint{1.8f};
    } else if (diplomacy->HasDenounced(targetId)) {
        if (war.raw > 0) war *= FixedPoint{1.2f};
        threat *= FixedPoint{1.2f};
    }
    FixedPoint memberThreat;
    for (int id : emergency->members) {
        const auto& member = required(game->GetPlayer(id));
        const auto* relations = member.GetDiplomacy();
        if (!relations) return invalid;
        FixedPoint weight{0.5f};
        if (atWar(member, targetId)) weight *= FixedPoint{1.8f};
        else if (relations->HasDenounced(targetId)) weight *= FixedPoint{1.2f};
        weight *= allies + ours;
        weight = active ? 1.0f : std::min(weight.AsFloat(), 1.0f);
        memberThreat += ai.GetThreatValue(PlayerTypes{id}) * weight;
        if (atWar(member, owner.GetID()))
            war += -Value(WarTypes{-1}, discountRate, startTurn, owner, PlayerTypes{id}, false) * weight;
    }
    auto value = (local + allies) * (threat - memberThreat);
    if (!hostile) return value * FixedPoint{-1};
    value += war;
    if (ignoreFavored) value = std::max(value, FixedPoint{10});
    if (active && city) {
        for (const auto& known : owner.GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (!(known.GetId() == city->GetComponentID())) continue;
            value += CityValue(known, &owner);
            if (ignoreFavored) value *= FixedPoint{2};
        }
    }
    return value;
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
    auto value = CityValue(*target, &player);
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
FixedPoint ValueManager::CityValue(const CityKnowledge& cityKnowledge, const Player::Instance* player) {
    const auto* map = player && player->game ? player->game->map_instance : Context::Globals::GetMap();
    const auto& builder = required(map).GetImprovementBuilder();
    const auto& definitions = builder.yields.defs;
    // City queues share the building catalog. A transferred city can already
    // have a different component ID when the war score reads this observation.
    const auto& pressure = player ? player->roster->player.world.pressure : required(builder.game.identities);
    if (player) {
        const auto& cities = required(player->GetCities()).GetList();
        const auto* production = cities.empty() ? nullptr : cities.begin()->second.GetBuildQueue().effects.buildings;
        if (production) return definitions.CityValue(cityKnowledge, player, production->definitions, pressure);
    }
    for (const auto& [owner, cities] : builder.game.players) {
        for (const auto& [id, city] : cities.GetList()) {
            if (const auto* production = city.GetBuildQueue().effects.buildings)
                return definitions.CityValue(cityKnowledge, player, production->definitions, pressure);
        }
    }
    return definitions.CityValue(cityKnowledge, player, {}, pressure);
}

FixedPointT<8> ValueManager::CityValue(const GameCore::AI::CityKnowledge& city, const GameCore::Player::Instance* player, std::span<const Simulation::BuildingDefinition> buildings, const Simulation::Identity::Context& identities) const {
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
        if (Context::Globals::GetContext() && Context::Globals::GetDefinitions() &&
            Definitions::GetYieldDefinitions().At(unsigned(type))) {
            total = add(total, NormalizeYields(FixedPoint::FromRaw(amount), yield, player).raw);
        } else {
            std::optional<Index> bonus;
            if (player && player->grand_strategic_ai) bonus = player->GetGrandStrategicAI().YieldBonus(yield).raw;
            total = add(total, NormalizeYields(amount, type, bonus));
        }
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
            Simulation::ResourceCity source{};
            source.live = &city.GetResources();
            const auto percent = source.GetExtraAccumulationTerrainModifier(tile.terrain);
            const FixedPoint factor{1.0f + percent * 0.01f};
            if (usage && usage->IsAccumulate()) {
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
            (target.TargetType != indices.tactics.TARGET_CIVILIAN && target.TargetType != indices.tactics.TARGET_NEUTRAL_CIVILIAN))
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
    if (cities.size() > 1)
        Simulation::Detail::AslSort<FixedPoint>({cities.data(), cities.size()}, cities.size(), std::less<FixedPoint>{});
    int divisor = int(cities.size()) + 1;
    for (const auto capture : cities) {
        if (capture.raw >= 0) value += capture / FixedPoint{divisor};
        --divisor;
    }

    const auto* diplomacy = player.GetDiplomacy();
    const auto atWar = [world = DiplomaticRelationsFor(player)](const Player::Instance& actor, int id) {
        return valuationAtWar(world, actor, id);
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
        else if (score.raw < 0 && score.Abs() > value) value = std::min(value, FixedPoint{});
    }
    const auto* stats = player.GetStats();
    const int known = stats ? stats->GetOtherPlayerKnownWMDCount(int(opponent)) : 0;
    const int own = weaponCount(player);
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
