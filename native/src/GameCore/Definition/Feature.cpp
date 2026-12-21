#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Feature.hpp"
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
#include "GameCore/Definition/Civic.hpp"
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
#include "GameCore/Definition/Technology.hpp"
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

// Linux XP2 RVA 0x231bf00
void Feature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2233700
Feature::Feature() = default;

// Linux XP2 RVA 0x227bce0
// Linux XP2 RVA 0x227bdd0
Feature::~Feature() = default;

// Linux XP2 RVA 0x2281fe0
int32 Feature::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22338a0
void Feature::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x1fe8250
uint32 Feature::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22cac00
void Feature::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x1fe7fb0
uint32 Feature::GetTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x20e32b0
const char * Feature::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x21f8940
void Feature::SetAddCivic(const char * addCivic) {
    if (addCivic) m_AddCivic = ::String::Basic(addCivic);
    else m_AddCivic.Clear();
    m_AddCivicHash = addCivic ? GameCore::Utilities::MakeHash(addCivic) : 0;
}

// Linux XP2 RVA 0x2bcade0
bool Feature::IsAddsFreshWater() const {
    return m_AddsFreshWater;
}

// Linux XP2 RVA 0x22338b0
void Feature::SetIsAddsFreshWater(bool addsFreshWater) {
    m_AddsFreshWater = addsFreshWater;
}

// Linux XP2 RVA 0x22338d0
void Feature::SetIsAdjacent(bool adjacent) {
    m_Adjacent = adjacent;
}

// Linux XP2 RVA 0x2961080
int32 Feature::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}

// Linux XP2 RVA 0x22338f0
void Feature::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}

// Linux XP2 RVA 0x21d6770
int32 Feature::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x2233900
void Feature::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}

// Linux XP2 RVA 0x2d19be0
bool Feature::IsCoast() const {
    return m_Coast;
}

// Linux XP2 RVA 0x2233910
void Feature::SetIsCoast(bool coast) {
    m_Coast = coast;
}

// Linux XP2 RVA 0x2d19cf0
const char * Feature::GetCustomPlacement() const {
    return m_CustomPlacement.IsValid() ? m_CustomPlacement.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21f89c0
void Feature::SetCustomPlacement(const char * customPlacement) {
    if (customPlacement) m_CustomPlacement = ::String::Basic(customPlacement);
    else m_CustomPlacement.Clear();
}

// Linux XP2 RVA 0x2143420
int32 Feature::GetDangerValue() const {
    return m_DangerValue;
}

// Linux XP2 RVA 0x2233930
void Feature::SetDangerValue(int32 dangerValue) {
    m_DangerValue = dangerValue;
}

// Linux XP2 RVA 0x2bcada0
int32 Feature::GetDefenseModifier() const {
    return m_DefenseModifier;
}

// Linux XP2 RVA 0x2233940
void Feature::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}

// Linux XP2 RVA 0x21f8a20
void Feature::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2bf6a00
bool Feature::IsDoubleAdjacentTerrainYield() const {
    return m_DoubleAdjacentTerrainYield;
}

// Linux XP2 RVA 0x2233950
void Feature::SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield) {
    m_DoubleAdjacentTerrainYield = doubleAdjacentTerrainYield;
}

// Linux XP2 RVA 0x1fe6aa0
const char * Feature::GetFeatureType() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x20a11a0
uint32 Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x21f8a80
void Feature::SetFeatureType(const char * featureType) {
    if (featureType) m_FeatureType = featureType;
    else m_FeatureType.Empty();
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2d19bc0
bool Feature::IsFollowRulesInWB() const {
    return m_FollowRulesInWB;
}

// Linux XP2 RVA 0x2233970
void Feature::SetIsFollowRulesInWB(bool followRulesInWB) {
    m_FollowRulesInWB = followRulesInWB;
}

// Linux XP2 RVA 0x2422b60
bool Feature::IsForest() const {
    return m_Forest;
}

// Linux XP2 RVA 0x2233990
void Feature::SetIsForest(bool forest) {
    m_Forest = forest;
}

// Linux XP2 RVA 0x2d19d60
bool Feature::IsImpassable() const {
    return m_Impassable;
}

// Linux XP2 RVA 0x22339b0
void Feature::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}

// Linux XP2 RVA 0x2d19920
bool Feature::IsLake() const {
    return m_Lake;
}

// Linux XP2 RVA 0x22339d0
void Feature::SetIsLake(bool lake) {
    m_Lake = lake;
}

// Linux XP2 RVA 0x2d19c20
int32 Feature::GetMaxDistanceLand() const {
    return m_MaxDistanceLand;
}

// Linux XP2 RVA 0x22339f0
void Feature::SetMaxDistanceLand(int32 maxDistanceLand) {
    m_MaxDistanceLand = maxDistanceLand;
}

// Linux XP2 RVA 0x2d19c30
int32 Feature::GetMinDistanceLand() const {
    return m_MinDistanceLand;
}

// Linux XP2 RVA 0x2233a00
void Feature::SetMinDistanceLand(int32 minDistanceLand) {
    m_MinDistanceLand = minDistanceLand;
}

// Linux XP2 RVA 0x2d19cc0
int32 Feature::GetMinDistanceNW() const {
    return m_MinDistanceNW;
}

// Linux XP2 RVA 0x2233a10
void Feature::SetMinDistanceNW(int32 minDistanceNW) {
    m_MinDistanceNW = minDistanceNW;
}

// Linux XP2 RVA 0x2bcad70
int32 Feature::GetMovementChange() const {
    return m_MovementChange;
}

// Linux XP2 RVA 0x2233a20
void Feature::SetMovementChange(int32 movementChange) {
    m_MovementChange = movementChange;
}

// Linux XP2 RVA 0x285fc90
const char * Feature::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x21f8ac0
void Feature::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2194af0
bool Feature::IsNaturalWonder() const {
    return m_NaturalWonder;
}

// Linux XP2 RVA 0x2233a30
void Feature::SetIsNaturalWonder(bool naturalWonder) {
    m_NaturalWonder = naturalWonder;
}

// Linux XP2 RVA 0x2d19c10
bool Feature::IsNoAdjacentFeatures() const {
    return m_NoAdjacentFeatures;
}

// Linux XP2 RVA 0x2233a50
void Feature::SetIsNoAdjacentFeatures(bool noAdjacentFeatures) {
    m_NoAdjacentFeatures = noAdjacentFeatures;
}

// Linux XP2 RVA 0x2d19bd0
bool Feature::IsNoCoast() const {
    return m_NoCoast;
}

// Linux XP2 RVA 0x2233a70
void Feature::SetIsNoCoast(bool noCoast) {
    m_NoCoast = noCoast;
}

// Linux XP2 RVA 0x2d0cc30
bool Feature::IsNoResource() const {
    return m_NoResource;
}

// Linux XP2 RVA 0x2233a90
void Feature::SetIsNoResource(bool noResource) {
    m_NoResource = noResource;
}

// Linux XP2 RVA 0x2d19bf0
bool Feature::IsNoRiver() const {
    return m_NoRiver;
}

// Linux XP2 RVA 0x2233ab0
void Feature::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}

// Linux XP2 RVA 0x2233ad0
void Feature::SetIsNotCliff(bool notCliff) {
    m_NotCliff = notCliff;
}

// Linux XP2 RVA 0x2233af0
void Feature::SetIsNotNearFeature(bool notNearFeature) {
    m_NotNearFeature = notNearFeature;
}

// Linux XP2 RVA 0x21f8ae0
void Feature::SetQuote(const char * quote) {
    if (quote) m_Quote = ::String::Basic(quote);
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x21f8b50
void Feature::SetQuoteAudio(const char * quoteAudio) {
    if (quoteAudio) m_QuoteAudio = ::String::Basic(quoteAudio);
    else m_QuoteAudio.Clear();
}

// Linux XP2 RVA 0x1fe25e0
bool Feature::IsRemovable() const {
    return m_Removable;
}

// Linux XP2 RVA 0x2233b10
void Feature::SetIsRemovable(bool removable) {
    m_Removable = removable;
}

// Linux XP2 RVA 0x21f8bc0
void Feature::SetRemoveTech(const char * removeTech) {
    if (removeTech) m_RemoveTech = ::String::Basic(removeTech);
    else m_RemoveTech.Clear();
    m_RemoveTechHash = removeTech ? GameCore::Utilities::MakeHash(removeTech) : 0;
}

// Linux XP2 RVA 0x2d19c00
bool Feature::IsRequiresRiver() const {
    return m_RequiresRiver;
}

// Linux XP2 RVA 0x2233b30
void Feature::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}

// Linux XP2 RVA 0x28bdf10
bool Feature::IsSettlement() const {
    return m_Settlement;
}

// Linux XP2 RVA 0x2233b50
void Feature::SetIsSettlement(bool settlement) {
    m_Settlement = settlement;
}

// Linux XP2 RVA 0x2c48150
int32 Feature::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}

// Linux XP2 RVA 0x2233b70
void Feature::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}

// Linux XP2 RVA 0x2d19910
int32 Feature::GetTiles() const {
    return m_Tiles;
}

// Linux XP2 RVA 0x2233b80
void Feature::SetTiles(int32 tiles) {
    m_Tiles = tiles;
}

// Linux XP2 RVA 0x2bd3d20
const Civic * Feature::GetAddCivicReference() const {
    return m_AddCivicReference;
}

// Linux XP2 RVA 0x22929d0
void Feature::SetAddCivicReference(const Civic * addCivicReference) {
    m_AddCivicReference = addCivicReference;
}

// Linux XP2 RVA 0x2d19c70
const FeatureReferenceCollection & Feature::GetAdjacentFeatures() const {
    return m_AdjacentFeatures;
}

// Linux XP2 RVA 0x2292a00
void Feature::SetAdjacentFeatures(FeatureReferenceCollection && adjacentFeatures) {
    m_AdjacentFeatures = std::move(adjacentFeatures);
}

// Linux XP2 RVA 0x2d19c40
const TerrainReferenceCollection & Feature::GetAdjacentTerrains() const {
    return m_AdjacentTerrains;
}

// Linux XP2 RVA 0x2292a30
void Feature::SetAdjacentTerrains(TerrainReferenceCollection && adjacentTerrains) {
    m_AdjacentTerrains = std::move(adjacentTerrains);
}

// Linux XP2 RVA 0x2bf6a90
const Feature_AdjacentYieldReferenceCollection & Feature::GetAdjacentYields() const {
    return m_AdjacentYields;
}

// Linux XP2 RVA 0x2292d20
void Feature::SetAdjacentYields(Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    m_AdjacentYields = std::move(adjacentYields);
}

// Linux XP2 RVA 0x21d6780
const Feature_RemoveReferenceCollection & Feature::GetFeatureRemoveCollection() const {
    return m_FeatureRemoveCollection;
}

// Linux XP2 RVA 0x22930a0
void Feature::SetFeatureRemoveCollection(Feature_RemoveReferenceCollection && featureRemoveCollection) {
    m_FeatureRemoveCollection = std::move(featureRemoveCollection);
}

// Linux XP2 RVA 0x2d19c80
const TerrainReferenceCollection & Feature::GetNotAdjacentTerrains() const {
    return m_NotAdjacentTerrains;
}

// Linux XP2 RVA 0x2293160
void Feature::SetNotAdjacentTerrains(TerrainReferenceCollection && notAdjacentTerrains) {
    m_NotAdjacentTerrains = std::move(notAdjacentTerrains);
}

// Linux XP2 RVA 0x2d19ca0
const FeatureReferenceCollection & Feature::GetNotNearFeatures() const {
    return m_NotNearFeatures;
}

// Linux XP2 RVA 0x2293190
void Feature::SetNotNearFeatures(FeatureReferenceCollection && notNearFeatures) {
    m_NotNearFeatures = std::move(notNearFeatures);
}

// Linux XP2 RVA 0x26d1570
const Technology * Feature::GetRemoveTechReference() const {
    return m_RemoveTechReference;
}

// Linux XP2 RVA 0x22931c0
void Feature::SetRemoveTechReference(const Technology * removeTechReference) {
    m_RemoveTechReference = removeTechReference;
}

// Linux XP2 RVA 0x22931f0
void Feature::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection);
}

// Linux XP2 RVA 0x294ad50
const Feature_UnitMovementReferenceCollection & Feature::GetUnitMovements() const {
    return m_UnitMovements;
}

// Linux XP2 RVA 0x22934e0
void Feature::SetUnitMovements(Feature_UnitMovementReferenceCollection && unitMovements) {
    m_UnitMovements = std::move(unitMovements);
}

// Linux XP2 RVA 0x2d19cb0
const TerrainReferenceCollection & Feature::GetValidTerrains() const {
    return m_ValidTerrains;
}

// Linux XP2 RVA 0x22935a0
void Feature::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}

// Linux XP2 RVA 0x21d6720
const Feature_YieldChangeReferenceCollection & Feature::GetYieldChanges() const {
    return m_YieldChanges;
}

// Linux XP2 RVA 0x2293890
void Feature::SetYieldChanges(Feature_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}

} // namespace GameCore::Definition
