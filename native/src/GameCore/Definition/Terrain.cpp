#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Terrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AdjacencyBonusTypes.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Hex/GridPolicy_Base.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e980
void Terrain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2271ee0
Terrain::Terrain() = default;

// Linux XP2 RVA 0x2280d00
// Linux XP2 RVA 0x2280d70
Terrain::~Terrain() = default;

// Linux XP2 RVA 0x22821c0
int32 Terrain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2271f70
void Terrain::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x20e3240
uint32 Terrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x230b4b0
void Terrain::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x20f4080
uint32 Terrain::GetTypeHash() const {
    return m_TerrainTypeHash;
}

// Linux XP2 RVA 0x20e3230
const char * Terrain::GetTypeName() const {
    return m_TerrainType.c_str();
}

// Linux XP2 RVA 0x2961070
int32 Terrain::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}

// Linux XP2 RVA 0x2271f80
void Terrain::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}

// Linux XP2 RVA 0x2bd3e10
int32 Terrain::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x2271f90
void Terrain::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}

// Linux XP2 RVA 0x2bcad90
int32 Terrain::GetDefenseModifier() const {
    return m_DefenseModifier;
}

// Linux XP2 RVA 0x2271fa0
void Terrain::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}

// Linux XP2 RVA 0x2422b50
bool Terrain::IsHills() const {
    return m_Hills;
}

// Linux XP2 RVA 0x2271fb0
void Terrain::SetIsHills(bool hills) {
    m_Hills = hills;
}

// Linux XP2 RVA 0x2d19d50
bool Terrain::IsImpassable() const {
    return m_Impassable;
}

// Linux XP2 RVA 0x2271fc0
void Terrain::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}

// Linux XP2 RVA 0x2271fd0
void Terrain::SetInfluenceCost(int32 influenceCost) {
    m_InfluenceCost = influenceCost;
}

// Linux XP2 RVA 0x2d61540
bool Terrain::IsMountain() const {
    return m_Mountain;
}

// Linux XP2 RVA 0x2271fe0
void Terrain::SetIsMountain(bool mountain) {
    m_Mountain = mountain;
}

// Linux XP2 RVA 0x2bcad60
int32 Terrain::GetMovementCost() const {
    return m_MovementCost;
}

// Linux XP2 RVA 0x2271ff0
void Terrain::SetMovementCost(int32 movementCost) {
    m_MovementCost = movementCost;
}

// Linux XP2 RVA 0x295ba70
const char * Terrain::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2219be0
void Terrain::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2bcadd0
bool Terrain::IsShallowWater() const {
    return m_ShallowWater;
}

// Linux XP2 RVA 0x2272000
void Terrain::SetIsShallowWater(bool shallowWater) {
    m_ShallowWater = shallowWater;
}

// Linux XP2 RVA 0x2c48130
int32 Terrain::GetSightModifier() const {
    return m_SightModifier;
}

// Linux XP2 RVA 0x2272010
void Terrain::SetSightModifier(int32 sightModifier) {
    m_SightModifier = sightModifier;
}

// Linux XP2 RVA 0x2c48140
int32 Terrain::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}

// Linux XP2 RVA 0x2272020
void Terrain::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}

// Linux XP2 RVA 0x24bf390
const char * Terrain::GetTerrainType() const {
    return m_TerrainType.c_str();
}

// Linux XP2 RVA 0x2bf69d0
uint32 Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}

// Linux XP2 RVA 0x2219c00
void Terrain::SetTerrainType(const char * terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.Empty();
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x2bcadc0
bool Terrain::IsWater() const {
    return m_Water;
}

// Linux XP2 RVA 0x2272030
void Terrain::SetIsWater(bool water) {
    m_Water = water;
}

// Linux XP2 RVA 0x2322840
void Terrain::SetImprovementAdjacentTerrainCollection(Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    m_ImprovementAdjacentTerrainCollection = std::move(improvementAdjacentTerrainCollection);
}

// Linux XP2 RVA 0x2194cd0
const Improvement_ValidTerrainReferenceCollection & Terrain::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x2322b20
void Terrain::SetImprovementCollection(Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}

// Linux XP2 RVA 0x2322be0
void Terrain::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection);
}

// Linux XP2 RVA 0x2427270
const TerrainClassReferenceCollection & Terrain::GetTerrainClasses() const {
    return m_TerrainClasses;
}

// Linux XP2 RVA 0x2322ed0
void Terrain::SetTerrainClasses(TerrainClassReferenceCollection && terrainClasses) {
    m_TerrainClasses = std::move(terrainClasses);
}

// Linux XP2 RVA 0x23231f0
void Terrain::SetValidResources(ResourceReferenceCollection && validResources) {
    m_ValidResources = std::move(validResources);
}

} // namespace GameCore::Definition
