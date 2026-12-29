#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Building::GetOuterDefenseStrength() const {
    return m_OuterDefenseStrength;
}
inline uint32 GameCore::Definition::Building::GetPurchaseYieldHash() const {
    return m_PurchaseYieldHash;
}
inline int32 GameCore::Definition::Building::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::Building::IsEnabledByReligion() const {
    return m_EnabledByReligion;
}
inline void GameCore::Definition::Building::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building::SetIsAdjacentCapital(bool adjacentCapital) {
    this->m_AdjacentCapital = adjacentCapital;
}
inline void GameCore::Definition::Building::SetIsAdjacentToMountain(bool adjacentToMountain) {
    this->m_AdjacentToMountain = adjacentToMountain;
}
inline void GameCore::Definition::Building::SetIsAllowsHolyCity(bool allowsHolyCity) {
    this->m_AllowsHolyCity = allowsHolyCity;
}
inline void GameCore::Definition::Building::SetIsCapital(bool capital) {
    this->m_Capital = capital;
}
inline void GameCore::Definition::Building::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Building::SetDefenseModifier(int32 defenseModifier) {
    this->m_DefenseModifier = defenseModifier;
}
inline void GameCore::Definition::Building::SetIsEnabledByReligion(bool enabledByReligion) {
    this->m_EnabledByReligion = enabledByReligion;
}
inline void GameCore::Definition::Building::SetEntertainment(int32 entertainment) {
    this->m_Entertainment = entertainment;
}
inline void GameCore::Definition::Building::SetGrantFortification(int32 grantFortification) {
    this->m_GrantFortification = grantFortification;
}
inline void GameCore::Definition::Building::SetHousing(int32 housing) {
    this->m_Housing = housing;
}
inline void GameCore::Definition::Building::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}
inline void GameCore::Definition::Building::SetIsIsWonder(bool isWonder) {
    this->m_IsWonder = isWonder;
}
inline void GameCore::Definition::Building::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::Building::SetMaxPlayerInstances(int32 maxPlayerInstances) {
    this->m_MaxPlayerInstances = maxPlayerInstances;
}
inline void GameCore::Definition::Building::SetMaxWorldInstances(int32 maxWorldInstances) {
    this->m_MaxWorldInstances = maxWorldInstances;
}
inline void GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) {
    this->m_MustBeAdjacentLand = mustBeAdjacentLand;
}
inline void GameCore::Definition::Building::SetIsMustBeLake(bool mustBeLake) {
    this->m_MustBeLake = mustBeLake;
}
inline void GameCore::Definition::Building::SetIsMustNotBeLake(bool mustNotBeLake) {
    this->m_MustNotBeLake = mustNotBeLake;
}
inline void GameCore::Definition::Building::SetIsMustPurchase(bool mustPurchase) {
    this->m_MustPurchase = mustPurchase;
}
inline void GameCore::Definition::Building::SetOuterDefenseStrength(int32 outerDefenseStrength) {
    this->m_OuterDefenseStrength = outerDefenseStrength;
}
inline void GameCore::Definition::Building::SetRegionalRange(int32 regionalRange) {
    this->m_RegionalRange = regionalRange;
}
inline void GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) {
    this->m_RequiresAdjacentRiver = requiresAdjacentRiver;
}
inline void GameCore::Definition::Building::SetIsRequiresPlacement(bool requiresPlacement) {
    this->m_RequiresPlacement = requiresPlacement;
}
inline void GameCore::Definition::Building::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}
inline void GameCore::Definition::Building::SetIsRequiresRiver(bool requiresRiver) {
    this->m_RequiresRiver = requiresRiver;
}
inline void GameCore::Definition::Building::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Building::IsInternalOnly() const {
    return m_InternalOnly;
}
inline bool GameCore::Definition::Building::IsRequiresAdjacentRiver() const {
    return m_RequiresAdjacentRiver;
}
inline bool GameCore::Definition::Building::IsRequiresReligion() const {
    return m_RequiresReligion;
}
inline bool GameCore::Definition::Building::IsRequiresRiver() const {
    return m_RequiresRiver;
}
inline bool GameCore::Definition::Building::IsMustBeLake() const {
    return m_MustBeLake;
}
inline bool GameCore::Definition::Building::IsMustNotBeLake() const {
    return m_MustNotBeLake;
}
inline bool GameCore::Definition::Building::IsAdjacentToMountain() const {
    return m_AdjacentToMountain;
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * Building::GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetBuildingType() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building::GetPurchaseYieldReference() const { return m_PurchaseYieldReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetTypeName() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Building::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void Building::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Building::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Empty();
}
}
namespace GameCore::Definition {
inline void Building::SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference) { m_AdjacentDistrictReference = adjacentDistrictReference; }
}
namespace GameCore::Definition {
inline void Building::SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference) { m_AdjacentImprovementReference = adjacentImprovementReference; }
}
namespace GameCore::Definition {
inline void Building::SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference) { m_AdjacentResourceReference = adjacentResourceReference; }
}
namespace GameCore::Definition {
inline void Building::SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference) { m_CityAdjacentTerrainReference = cityAdjacentTerrainReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }
}
namespace GameCore::Definition {
inline void Building::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Building::SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference) { m_PurchaseYieldReference = purchaseYieldReference; }
}
namespace GameCore::Definition {
inline void Building::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void Building::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqDistrict() const { return m_PrereqDistrict.IsValid() ? m_PrereqDistrict.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Building::GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain.IsValid() ? m_CityAdjacentTerrain.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Terrain * Building::GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement.IsValid() ? m_GovernmentTierRequirement.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool Building::IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }
}
namespace GameCore::Definition {
inline bool Building::IsAdjacentCapital() const { return m_AdjacentCapital; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Building::GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Resource * Building::GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }
}
namespace GameCore::Definition {
inline const char * Building::GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Building::GetCitizenSlots() const {
    return m_CitizenSlots;
}
}
namespace GameCore::Definition {
inline void Building::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    m_CitizenSlots = citizenSlots;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Building::IsCoast() const {
    return m_Coast;
}
}
namespace GameCore::Definition {
inline void Building::SetIsCoast(const GameCore::Optional<bool> & coast) {
    m_Coast = coast;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Building::GetOuterDefenseHitPoints() const {
    return m_OuterDefenseHitPoints;
}
}
namespace GameCore::Definition {
inline void Building::SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints) {
    m_OuterDefenseHitPoints = outerDefenseHitPoints;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Building::IsUnlocksGovernmentPolicy() const {
    return m_UnlocksGovernmentPolicy;
}
}
namespace GameCore::Definition {
inline void Building::SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy) {
    m_UnlocksGovernmentPolicy = unlocksGovernmentPolicy;
}
}
namespace GameCore::Definition {
inline void Building::SetCitizenYieldChangesReference(Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference);
}
}
namespace GameCore::Definition {
inline void Building::SetDependentBuildingCollection(BuildingReferenceCollection && dependentBuildingCollection) {
    m_DependentBuildingCollection = std::move(dependentBuildingCollection);
}
}
namespace GameCore::Definition {
inline const Building_GreatPersonPointReferenceCollection & Building::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}
}
namespace GameCore::Definition {
inline void Building::SetGreatPersonPointsReference(Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}
}
namespace GameCore::Definition {
inline void Building::SetGreatWorkCollection(Building_GreatWorkReferenceCollection && greatWorkCollection) {
    m_GreatWorkCollection = std::move(greatWorkCollection);
}
}
namespace GameCore::Definition {
inline void Building::SetMutuallyExclusiveBuildingReference(MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    m_MutuallyExclusiveBuildingReference = std::move(mutuallyExclusiveBuildingReference);
}
}
namespace GameCore::Definition {
inline const BuildingReferenceCollection & Building::GetPrereqBuildingCollection() const {
    return m_PrereqBuildingCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetPrereqBuildingCollection(BuildingReferenceCollection && prereqBuildingCollection) {
    m_PrereqBuildingCollection = std::move(prereqBuildingCollection);
}
}
namespace GameCore::Definition {
inline const BuildingReplaceReferenceCollection & Building::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetReplacedByCollection(BuildingReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}
}
namespace GameCore::Definition {
inline void Building::SetReplacesCollection(BuildingReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Building::GetRequiredFeatures() const {
    return m_RequiredFeatures;
}
}
namespace GameCore::Definition {
inline void Building::SetRequiredFeatures(FeatureReferenceCollection && requiredFeatures) {
    m_RequiredFeatures = std::move(requiredFeatures);
}
}
namespace GameCore::Definition {
inline void Building::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}
}
namespace GameCore::Definition {
inline const UnitReferenceCollection & Building::GetUnitsPermittedCollection() const {
    return m_UnitsPermittedCollection;
}
}
namespace GameCore::Definition {
inline void Building::SetUnitsPermittedCollection(UnitReferenceCollection && unitsPermittedCollection) {
    m_UnitsPermittedCollection = std::move(unitsPermittedCollection);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Building::GetValidFeatures() const {
    return m_ValidFeatures;
}
}
namespace GameCore::Definition {
inline void Building::SetValidFeatures(FeatureReferenceCollection && validFeatures) {
    m_ValidFeatures = std::move(validFeatures);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Building::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Building::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Building_YieldChangeReferenceCollection & Building::GetYieldChanges() const {
    return m_YieldChanges;
}
}
namespace GameCore::Definition {
inline void Building::SetYieldChanges(Building_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}
namespace GameCore::Definition {
inline const Building_YieldDistrictCopyReferenceCollection & Building::GetYieldDistrictCopyReference() const {
    return m_YieldDistrictCopyReference;
}
}
namespace GameCore::Definition {
inline void Building::SetYieldDistrictCopyReference(Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    m_YieldDistrictCopyReference = std::move(yieldDistrictCopyReference);
}
}
namespace GameCore::Definition {
inline void Building::SetYieldsPerEra(Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    m_YieldsPerEra = std::move(yieldsPerEra);
}
}
