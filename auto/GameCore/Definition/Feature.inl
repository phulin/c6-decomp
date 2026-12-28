#pragma once
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/FeatureHash.inl"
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
inline void Feature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Feature::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Feature::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetTypeName() const {
    return m_FeatureType.c_str();
}
}
namespace GameCore::Definition {
inline bool Feature::IsAddsFreshWater() const {
    return m_AddsFreshWater;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsAddsFreshWater(bool addsFreshWater) {
    m_AddsFreshWater = addsFreshWater;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsAdjacent(bool adjacent) {
    m_Adjacent = adjacent;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}
}
namespace GameCore::Definition {
inline void Feature::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetAppeal() const {
    return m_Appeal;
}
}
namespace GameCore::Definition {
inline void Feature::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}
}
namespace GameCore::Definition {
inline bool Feature::IsCoast() const {
    return m_Coast;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsCoast(bool coast) {
    m_Coast = coast;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetCustomPlacement() const {
    return m_CustomPlacement.IsValid() ? m_CustomPlacement.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDangerValue() const {
    return m_DangerValue;
}
}
namespace GameCore::Definition {
inline void Feature::SetDangerValue(int32 dangerValue) {
    m_DangerValue = dangerValue;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDefenseModifier() const {
    return m_DefenseModifier;
}
}
namespace GameCore::Definition {
inline void Feature::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}
}
namespace GameCore::Definition {
inline bool Feature::IsDoubleAdjacentTerrainYield() const {
    return m_DoubleAdjacentTerrainYield;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield) {
    m_DoubleAdjacentTerrainYield = doubleAdjacentTerrainYield;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetFeatureType() const {
    return m_FeatureType.c_str();
}
}
namespace GameCore::Definition {
inline void Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline bool Feature::IsFollowRulesInWB() const {
    return m_FollowRulesInWB;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsFollowRulesInWB(bool followRulesInWB) {
    m_FollowRulesInWB = followRulesInWB;
}
}
namespace GameCore::Definition {
inline bool Feature::IsForest() const {
    return m_Forest;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsForest(bool forest) {
    m_Forest = forest;
}
}
namespace GameCore::Definition {
inline bool Feature::IsImpassable() const {
    return m_Impassable;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}
}
namespace GameCore::Definition {
inline bool Feature::IsLake() const {
    return m_Lake;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsLake(bool lake) {
    m_Lake = lake;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMaxDistanceLand() const {
    return m_MaxDistanceLand;
}
}
namespace GameCore::Definition {
inline void Feature::SetMaxDistanceLand(int32 maxDistanceLand) {
    m_MaxDistanceLand = maxDistanceLand;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMinDistanceLand() const {
    return m_MinDistanceLand;
}
}
namespace GameCore::Definition {
inline void Feature::SetMinDistanceLand(int32 minDistanceLand) {
    m_MinDistanceLand = minDistanceLand;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMinDistanceNW() const {
    return m_MinDistanceNW;
}
}
namespace GameCore::Definition {
inline void Feature::SetMinDistanceNW(int32 minDistanceNW) {
    m_MinDistanceNW = minDistanceNW;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMovementChange() const {
    return m_MovementChange;
}
}
namespace GameCore::Definition {
inline void Feature::SetMovementChange(int32 movementChange) {
    m_MovementChange = movementChange;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Feature::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNaturalWonder(bool naturalWonder) {
    m_NaturalWonder = naturalWonder;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoAdjacentFeatures() const {
    return m_NoAdjacentFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoAdjacentFeatures(bool noAdjacentFeatures) {
    m_NoAdjacentFeatures = noAdjacentFeatures;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoCoast() const {
    return m_NoCoast;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoCoast(bool noCoast) {
    m_NoCoast = noCoast;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoResource() const {
    return m_NoResource;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoResource(bool noResource) {
    m_NoResource = noResource;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoRiver() const {
    return m_NoRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNotCliff(bool notCliff) {
    m_NotCliff = notCliff;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNotNearFeature(bool notNearFeature) {
    m_NotNearFeature = notNearFeature;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsRemovable(bool removable) {
    m_Removable = removable;
}
}
namespace GameCore::Definition {
inline bool Feature::IsRequiresRiver() const {
    return m_RequiresRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}
}
namespace GameCore::Definition {
inline bool Feature::IsSettlement() const {
    return m_Settlement;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsSettlement(bool settlement) {
    m_Settlement = settlement;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}
}
namespace GameCore::Definition {
inline void Feature::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetTiles() const {
    return m_Tiles;
}
}
namespace GameCore::Definition {
inline void Feature::SetTiles(int32 tiles) {
    m_Tiles = tiles;
}
}
namespace GameCore::Definition {
inline const Civic * Feature::GetAddCivicReference() const {
    return m_AddCivicReference;
}
}
namespace GameCore::Definition {
inline void Feature::SetAddCivicReference(const Civic * addCivicReference) {
    m_AddCivicReference = addCivicReference;
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Feature::GetAdjacentFeatures() const {
    return m_AdjacentFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentFeatures(FeatureReferenceCollection && adjacentFeatures) {
    m_AdjacentFeatures = std::move(adjacentFeatures);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetAdjacentTerrains() const {
    return m_AdjacentTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentTerrains(TerrainReferenceCollection && adjacentTerrains) {
    m_AdjacentTerrains = std::move(adjacentTerrains);
}
}
namespace GameCore::Definition {
inline const Feature_AdjacentYieldReferenceCollection & Feature::GetAdjacentYields() const {
    return m_AdjacentYields;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentYields(Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    m_AdjacentYields = std::move(adjacentYields);
}
}
namespace GameCore::Definition {
inline void Feature::SetFeatureRemoveCollection(Feature_RemoveReferenceCollection && featureRemoveCollection) {
    m_FeatureRemoveCollection = std::move(featureRemoveCollection);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetNotAdjacentTerrains() const {
    return m_NotAdjacentTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetNotAdjacentTerrains(TerrainReferenceCollection && notAdjacentTerrains) {
    m_NotAdjacentTerrains = std::move(notAdjacentTerrains);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Feature::GetNotNearFeatures() const {
    return m_NotNearFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetNotNearFeatures(FeatureReferenceCollection && notNearFeatures) {
    m_NotNearFeatures = std::move(notNearFeatures);
}
}
namespace GameCore::Definition {
inline void Feature::SetRemoveTechReference(const Technology * removeTechReference) {
    m_RemoveTechReference = removeTechReference;
}
}
namespace GameCore::Definition {
inline void Feature::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection);
}
}
namespace GameCore::Definition {
inline const Feature_UnitMovementReferenceCollection & Feature::GetUnitMovements() const {
    return m_UnitMovements;
}
}
namespace GameCore::Definition {
inline void Feature::SetUnitMovements(Feature_UnitMovementReferenceCollection && unitMovements) {
    m_UnitMovements = std::move(unitMovements);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Feature_YieldChangeReferenceCollection & Feature::GetYieldChanges() const {
    return m_YieldChanges;
}
}
namespace GameCore::Definition {
inline void Feature::SetYieldChanges(Feature_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}
