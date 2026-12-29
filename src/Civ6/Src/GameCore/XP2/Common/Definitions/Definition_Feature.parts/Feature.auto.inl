#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
