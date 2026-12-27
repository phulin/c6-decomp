#pragma once
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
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
