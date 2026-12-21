#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Building.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fccc60
uint32 GameCore::Definition::Building::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2990
bool GameCore::Definition::Building::IsIsWonder() const {
    return m_IsWonder;
}

// Linux XP2 RVA 0x1fe29a0
bool GameCore::Definition::Building::IsRequiresPlacement() const {
    return m_RequiresPlacement;
}

// Linux XP2 RVA 0x1fe2ac0
int32 GameCore::Definition::Building::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}

// Linux XP2 RVA 0x1fe2ad0
int32 GameCore::Definition::Building::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}

// Linux XP2 RVA 0x1fe4c50
int32 GameCore::Definition::Building::GetDefenseModifier() const {
    return m_DefenseModifier;
}

// Linux XP2 RVA 0x1fe51b0
int32 GameCore::Definition::Building::GetOuterDefenseStrength() const {
    return m_OuterDefenseStrength;
}

// Linux XP2 RVA 0x1fe51c0
bool GameCore::Definition::Building::IsMustPurchase() const {
    return m_MustPurchase;
}

// Linux XP2 RVA 0x1fe5b70
uint32 GameCore::Definition::Building::GetTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2003800
int32 GameCore::Definition::Building::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x200dd40
uint32 GameCore::Definition::Building::GetPurchaseYieldHash() const {
    return m_PurchaseYieldHash;
}

// Linux XP2 RVA 0x20a1260
uint32 GameCore::Definition::Building::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2112770
int32 GameCore::Definition::Building::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21d5360
int32 GameCore::Definition::Building::GetMaintenance() const {
    return m_Maintenance;
}

// Linux XP2 RVA 0x21d5370
int32 GameCore::Definition::Building::GetEntertainment() const {
    return m_Entertainment;
}

// Linux XP2 RVA 0x21d5380
int32 GameCore::Definition::Building::GetRegionalRange() const {
    return m_RegionalRange;
}

// Linux XP2 RVA 0x21d5460
int32 GameCore::Definition::Building::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x21e3a80
bool GameCore::Definition::Building::IsEnabledByReligion() const {
    return m_EnabledByReligion;
}

// Linux XP2 RVA 0x2224980
void GameCore::Definition::Building::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2224990
void GameCore::Definition::Building::SetIsAdjacentCapital(bool adjacentCapital) {
    this->m_AdjacentCapital = adjacentCapital;
}

// Linux XP2 RVA 0x22249b0
void GameCore::Definition::Building::SetIsAdjacentToMountain(bool adjacentToMountain) {
    this->m_AdjacentToMountain = adjacentToMountain;
}

// Linux XP2 RVA 0x22249d0
void GameCore::Definition::Building::SetIsAllowsHolyCity(bool allowsHolyCity) {
    this->m_AllowsHolyCity = allowsHolyCity;
}

// Linux XP2 RVA 0x22249f0
void GameCore::Definition::Building::SetIsCapital(bool capital) {
    this->m_Capital = capital;
}

// Linux XP2 RVA 0x2224a50
void GameCore::Definition::Building::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2224a60
void GameCore::Definition::Building::SetDefenseModifier(int32 defenseModifier) {
    this->m_DefenseModifier = defenseModifier;
}

// Linux XP2 RVA 0x2224a70
void GameCore::Definition::Building::SetIsEnabledByReligion(bool enabledByReligion) {
    this->m_EnabledByReligion = enabledByReligion;
}

// Linux XP2 RVA 0x2224a90
void GameCore::Definition::Building::SetEntertainment(int32 entertainment) {
    this->m_Entertainment = entertainment;
}

// Linux XP2 RVA 0x2224aa0
void GameCore::Definition::Building::SetGrantFortification(int32 grantFortification) {
    this->m_GrantFortification = grantFortification;
}

// Linux XP2 RVA 0x2224ab0
void GameCore::Definition::Building::SetHousing(int32 housing) {
    this->m_Housing = housing;
}

// Linux XP2 RVA 0x2224ac0
void GameCore::Definition::Building::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}

// Linux XP2 RVA 0x2224ae0
void GameCore::Definition::Building::SetIsIsWonder(bool isWonder) {
    this->m_IsWonder = isWonder;
}

// Linux XP2 RVA 0x2224b00
void GameCore::Definition::Building::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}

// Linux XP2 RVA 0x2224b10
void GameCore::Definition::Building::SetMaxPlayerInstances(int32 maxPlayerInstances) {
    this->m_MaxPlayerInstances = maxPlayerInstances;
}

// Linux XP2 RVA 0x2224b20
void GameCore::Definition::Building::SetMaxWorldInstances(int32 maxWorldInstances) {
    this->m_MaxWorldInstances = maxWorldInstances;
}

// Linux XP2 RVA 0x2224b30
void GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) {
    this->m_MustBeAdjacentLand = mustBeAdjacentLand;
}

// Linux XP2 RVA 0x2224b50
void GameCore::Definition::Building::SetIsMustBeLake(bool mustBeLake) {
    this->m_MustBeLake = mustBeLake;
}

// Linux XP2 RVA 0x2224b70
void GameCore::Definition::Building::SetIsMustNotBeLake(bool mustNotBeLake) {
    this->m_MustNotBeLake = mustNotBeLake;
}

// Linux XP2 RVA 0x2224b90
void GameCore::Definition::Building::SetIsMustPurchase(bool mustPurchase) {
    this->m_MustPurchase = mustPurchase;
}

// Linux XP2 RVA 0x2224bc0
void GameCore::Definition::Building::SetOuterDefenseStrength(int32 outerDefenseStrength) {
    this->m_OuterDefenseStrength = outerDefenseStrength;
}

// Linux XP2 RVA 0x2224bd0
void GameCore::Definition::Building::SetRegionalRange(int32 regionalRange) {
    this->m_RegionalRange = regionalRange;
}

// Linux XP2 RVA 0x2224be0
void GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) {
    this->m_RequiresAdjacentRiver = requiresAdjacentRiver;
}

// Linux XP2 RVA 0x2224c00
void GameCore::Definition::Building::SetIsRequiresPlacement(bool requiresPlacement) {
    this->m_RequiresPlacement = requiresPlacement;
}

// Linux XP2 RVA 0x2224c20
void GameCore::Definition::Building::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}

// Linux XP2 RVA 0x2224c40
void GameCore::Definition::Building::SetIsRequiresRiver(bool requiresRiver) {
    this->m_RequiresRiver = requiresRiver;
}

// Linux XP2 RVA 0x22b09e0
void GameCore::Definition::Building::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285fb60
bool GameCore::Definition::Building::IsInternalOnly() const {
    return m_InternalOnly;
}

// Linux XP2 RVA 0x285fb70
bool GameCore::Definition::Building::IsCapital() const {
    return m_Capital;
}

// Linux XP2 RVA 0x285fba0
bool GameCore::Definition::Building::IsRequiresAdjacentRiver() const {
    return m_RequiresAdjacentRiver;
}

// Linux XP2 RVA 0x285fc10
bool GameCore::Definition::Building::IsRequiresReligion() const {
    return m_RequiresReligion;
}

// Linux XP2 RVA 0x28c52f0
bool GameCore::Definition::Building::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

// Linux XP2 RVA 0x2a3e330
bool GameCore::Definition::Building::IsRequiresRiver() const {
    return m_RequiresRiver;
}

// Linux XP2 RVA 0x2a3e370
bool GameCore::Definition::Building::IsMustBeLake() const {
    return m_MustBeLake;
}

// Linux XP2 RVA 0x2a3e390
bool GameCore::Definition::Building::IsMustNotBeLake() const {
    return m_MustNotBeLake;
}

// Linux XP2 RVA 0x2a3e3a0
bool GameCore::Definition::Building::IsAdjacentToMountain() const {
    return m_AdjacentToMountain;
}

// Linux XP2 RVA 0x2c439f0
int32 GameCore::Definition::Building::GetGrantFortification() const {
    return m_GrantFortification;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe26e0
const GameCore::Definition::Technology * Building::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe26f0
const GameCore::Definition::Civic * Building::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x1fe2aa0
const GameCore::Definition::District * Building::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

// Linux XP2 RVA 0x1fe2ae0
const GameCore::Definition::District * Building::GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }

// Linux XP2 RVA 0x1fe4af0
const char * Building::GetBuildingType() const { return m_BuildingType.c_str(); }

// Linux XP2 RVA 0x1fe51d0
const GameCore::Definition::Yield * Building::GetPurchaseYieldReference() const { return m_PurchaseYieldReference; }

// Linux XP2 RVA 0x20e2be0
const char * Building::GetTypeName() const { return m_BuildingType.c_str(); }

// Linux XP2 RVA 0x21e3a90
const char * Building::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.Clear();
    m_AdjacentDistrictHash = adjacentDistrict ? GameCore::Utilities::MakeHash(adjacentDistrict) : 0;
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char * adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.Clear();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x21ec840
void Building::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char * cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char * governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.Clear();
}

// Linux XP2 RVA 0x21ec9d0
void Building::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21ec9f0
void Building::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Empty();
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.Clear();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char * quote) {
    if (quote) m_Quote = quote;
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char * quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.Clear();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x22845f0
void Building::SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference) { m_AdjacentDistrictReference = adjacentDistrictReference; }

// Linux XP2 RVA 0x2284620
void Building::SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference) { m_AdjacentImprovementReference = adjacentImprovementReference; }

// Linux XP2 RVA 0x2284650
void Building::SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference) { m_AdjacentResourceReference = adjacentResourceReference; }

// Linux XP2 RVA 0x2284a00
void Building::SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference) { m_CityAdjacentTerrainReference = cityAdjacentTerrainReference; }

// Linux XP2 RVA 0x2285800
void Building::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2285830
void Building::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }

// Linux XP2 RVA 0x2285860
void Building::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x2285890
void Building::SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference) { m_PurchaseYieldReference = purchaseYieldReference; }

// Linux XP2 RVA 0x2286310
void Building::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231afa0
void Building::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x241fe60
const char * Building::GetPrereqDistrict() const { return m_PrereqDistrict.IsValid() ? m_PrereqDistrict.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2423c50
const char * Building::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2423c80
const char * Building::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x285fbb0
const char * Building::GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain.IsValid() ? m_CityAdjacentTerrain.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x285fbe0
const GameCore::Definition::Terrain * Building::GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }

// Linux XP2 RVA 0x285fc20
const char * Building::GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement.IsValid() ? m_GovernmentTierRequirement.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29ef7a0
const GameCore::Definition::Trait * Building::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2a3e380
bool Building::IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }

// Linux XP2 RVA 0x2a3e3b0
bool Building::IsAdjacentCapital() const { return m_AdjacentCapital; }

// Linux XP2 RVA 0x2a3e3c0
const GameCore::Definition::Improvement * Building::GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }

// Linux XP2 RVA 0x2a3e400
const GameCore::Definition::Resource * Building::GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }

// Linux XP2 RVA 0x2b2c500
const char * Building::GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }

// Linux XP2 RVA 0x2224640
Building::Building() = default;

// Linux XP2 RVA 0x2278f70
// Linux XP2 RVA 0x2279110
Building::~Building() = default;

// Linux XP2 RVA 0x2871030
GameCore::Optional<int> Building::GetCitizenSlots() const {
    return m_CitizenSlots;
}

// Linux XP2 RVA 0x2224a10
void Building::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    m_CitizenSlots = citizenSlots;
}

// Linux XP2 RVA 0x2a3e340
GameCore::Optional<bool> Building::IsCoast() const {
    return m_Coast;
}

// Linux XP2 RVA 0x2224a20
void Building::SetIsCoast(const GameCore::Optional<bool> & coast) {
    m_Coast = coast;
}

// Linux XP2 RVA 0x21d52c0
GameCore::Optional<int> Building::GetOuterDefenseHitPoints() const {
    return m_OuterDefenseHitPoints;
}

// Linux XP2 RVA 0x2224bb0
void Building::SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints) {
    m_OuterDefenseHitPoints = outerDefenseHitPoints;
}

// Linux XP2 RVA 0x2a81050
GameCore::Optional<bool> Building::IsUnlocksGovernmentPolicy() const {
    return m_UnlocksGovernmentPolicy;
}

// Linux XP2 RVA 0x2224c60
void Building::SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy) {
    m_UnlocksGovernmentPolicy = unlocksGovernmentPolicy;
}

// Linux XP2 RVA 0x2bf6960
const Building_CitizenYieldChangeReferenceCollection & Building::GetCitizenYieldChangesReference() const {
    return m_CitizenYieldChangesReference;
}

// Linux XP2 RVA 0x2284940
void Building::SetCitizenYieldChangesReference(Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference);
}

// Linux XP2 RVA 0x1fe5340
const BuildingReferenceCollection & Building::GetDependentBuildingCollection() const {
    return m_DependentBuildingCollection;
}

// Linux XP2 RVA 0x2284c90
void Building::SetDependentBuildingCollection(BuildingReferenceCollection && dependentBuildingCollection) {
    m_DependentBuildingCollection = std::move(dependentBuildingCollection);
}

// Linux XP2 RVA 0x21d5270
const Building_GreatPersonPointReferenceCollection & Building::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}

// Linux XP2 RVA 0x2285010
void Building::SetGreatPersonPointsReference(Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}

// Linux XP2 RVA 0x2059730
const Building_GreatWorkReferenceCollection & Building::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

// Linux XP2 RVA 0x2285390
void Building::SetGreatWorkCollection(Building_GreatWorkReferenceCollection && greatWorkCollection) {
    m_GreatWorkCollection = std::move(greatWorkCollection);
}

// Linux XP2 RVA 0x1fe52f0
const MutuallyExclusiveBuildingReferenceCollection & Building::GetMutuallyExclusiveBuildingReference() const {
    return m_MutuallyExclusiveBuildingReference;
}

// Linux XP2 RVA 0x2285710
void Building::SetMutuallyExclusiveBuildingReference(MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    m_MutuallyExclusiveBuildingReference = std::move(mutuallyExclusiveBuildingReference);
}

// Linux XP2 RVA 0x1fe2ab0
const BuildingReferenceCollection & Building::GetPrereqBuildingCollection() const {
    return m_PrereqBuildingCollection;
}

// Linux XP2 RVA 0x22857d0
void Building::SetPrereqBuildingCollection(BuildingReferenceCollection && prereqBuildingCollection) {
    m_PrereqBuildingCollection = std::move(prereqBuildingCollection);
}

// Linux XP2 RVA 0x26ac1b0
const BuildingReplaceReferenceCollection & Building::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}

// Linux XP2 RVA 0x2285b80
void Building::SetReplacedByCollection(BuildingReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}

// Linux XP2 RVA 0x26ac1f0
const BuildingReplaceReferenceCollection & Building::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x2285c40
void Building::SetReplacesCollection(BuildingReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}

// Linux XP2 RVA 0x2a3e3d0
const FeatureReferenceCollection & Building::GetRequiredFeatures() const {
    return m_RequiredFeatures;
}

// Linux XP2 RVA 0x2285ed0
void Building::SetRequiredFeatures(FeatureReferenceCollection && requiredFeatures) {
    m_RequiredFeatures = std::move(requiredFeatures);
}

// Linux XP2 RVA 0x2286250
void Building::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}

// Linux XP2 RVA 0x21d5450
const UnitReferenceCollection & Building::GetUnitsPermittedCollection() const {
    return m_UnitsPermittedCollection;
}

// Linux XP2 RVA 0x22865a0
void Building::SetUnitsPermittedCollection(UnitReferenceCollection && unitsPermittedCollection) {
    m_UnitsPermittedCollection = std::move(unitsPermittedCollection);
}

// Linux XP2 RVA 0x21d54b0
const FeatureReferenceCollection & Building::GetValidFeatures() const {
    return m_ValidFeatures;
}

// Linux XP2 RVA 0x2286660
void Building::SetValidFeatures(FeatureReferenceCollection && validFeatures) {
    m_ValidFeatures = std::move(validFeatures);
}

// Linux XP2 RVA 0x2a3e3e0
const TerrainReferenceCollection & Building::GetValidTerrains() const {
    return m_ValidTerrains;
}

// Linux XP2 RVA 0x22868f0
void Building::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}

// Linux XP2 RVA 0x20dd980
const Building_YieldChangeReferenceCollection & Building::GetYieldChanges() const {
    return m_YieldChanges;
}

// Linux XP2 RVA 0x2286c70
void Building::SetYieldChanges(Building_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}

// Linux XP2 RVA 0x2869a40
const Building_YieldDistrictCopyReferenceCollection & Building::GetYieldDistrictCopyReference() const {
    return m_YieldDistrictCopyReference;
}

// Linux XP2 RVA 0x2286ff0
void Building::SetYieldDistrictCopyReference(Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    m_YieldDistrictCopyReference = std::move(yieldDistrictCopyReference);
}

// Linux XP2 RVA 0x2287370
void Building::SetYieldsPerEra(Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    m_YieldsPerEra = std::move(yieldsPerEra);
}

} // namespace GameCore::Definition
