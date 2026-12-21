#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Improvement.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fccd10
uint32 GameCore::Definition::Improvement::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe5b50
uint32 GameCore::Definition::Improvement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x1ffbfc0
uint32 GameCore::Definition::Improvement::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x20e09a0
int32 GameCore::Definition::Improvement::GetPlunderAmount() const {
    return m_PlunderAmount;
}

// Linux XP2 RVA 0x21d5e20
int32 GameCore::Definition::Improvement::GetYieldFromAppealPercent() const {
    return m_YieldFromAppealPercent;
}

// Linux XP2 RVA 0x21d5e80
int32 GameCore::Definition::Improvement::GetDefenseModifier() const {
    return m_DefenseModifier;
}

// Linux XP2 RVA 0x21d5e90
int32 GameCore::Definition::Improvement::GetGrantFortification() const {
    return m_GrantFortification;
}

// Linux XP2 RVA 0x223a2e0
void GameCore::Definition::Improvement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223a2f0
void GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    this->m_AdjacentSeaResource = adjacentSeaResource;
}

// Linux XP2 RVA 0x223a310
void GameCore::Definition::Improvement::SetIsAdjacentToLand(bool adjacentToLand) {
    this->m_AdjacentToLand = adjacentToLand;
}

// Linux XP2 RVA 0x223a330
void GameCore::Definition::Improvement::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}

// Linux XP2 RVA 0x223a340
void GameCore::Definition::Improvement::SetAppeal(int32 appeal) {
    this->m_Appeal = appeal;
}

// Linux XP2 RVA 0x223a350
void GameCore::Definition::Improvement::SetIsBarbarianCamp(bool barbarianCamp) {
    this->m_BarbarianCamp = barbarianCamp;
}

// Linux XP2 RVA 0x223a370
void GameCore::Definition::Improvement::SetIsBuildable(bool buildable) {
    this->m_Buildable = buildable;
}

// Linux XP2 RVA 0x223a390
void GameCore::Definition::Improvement::SetIsBuildInLine(bool buildInLine) {
    this->m_BuildInLine = buildInLine;
}

// Linux XP2 RVA 0x223a3b0
void GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) {
    this->m_BuildOnFrontier = buildOnFrontier;
}

// Linux XP2 RVA 0x223a3d0
void GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) {
    this->m_CanBuildOutsideTerritory = canBuildOutsideTerritory;
}

// Linux XP2 RVA 0x223a3f0
void GameCore::Definition::Improvement::SetIsCapturable(bool capturable) {
    this->m_Capturable = capturable;
}

// Linux XP2 RVA 0x223a410
void GameCore::Definition::Improvement::SetIsCoast(bool coast) {
    this->m_Coast = coast;
}

// Linux XP2 RVA 0x223a430
void GameCore::Definition::Improvement::SetDefenseModifier(int32 defenseModifier) {
    this->m_DefenseModifier = defenseModifier;
}

// Linux XP2 RVA 0x223a440
void GameCore::Definition::Improvement::SetDispersalGold(int32 dispersalGold) {
    this->m_DispersalGold = dispersalGold;
}

// Linux XP2 RVA 0x223a450
void GameCore::Definition::Improvement::SetIsEnforceTerrain(bool enforceTerrain) {
    this->m_EnforceTerrain = enforceTerrain;
}

// Linux XP2 RVA 0x223a470
void GameCore::Definition::Improvement::SetIsGoody(bool goody) {
    this->m_Goody = goody;
}

// Linux XP2 RVA 0x223a490
void GameCore::Definition::Improvement::SetIsGoodyNotify(bool goodyNotify) {
    this->m_GoodyNotify = goodyNotify;
}

// Linux XP2 RVA 0x223a4c0
void GameCore::Definition::Improvement::SetGrantFortification(int32 grantFortification) {
    this->m_GrantFortification = grantFortification;
}

// Linux XP2 RVA 0x223a4d0
void GameCore::Definition::Improvement::SetHousing(int32 housing) {
    this->m_Housing = housing;
}

// Linux XP2 RVA 0x223a4f0
void GameCore::Definition::Improvement::SetMovementChange(int32 movementChange) {
    this->m_MovementChange = movementChange;
}

// Linux XP2 RVA 0x223a500
void GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) {
    this->m_NoAdjacentSpecialtyDistrict = noAdjacentSpecialtyDistrict;
}

// Linux XP2 RVA 0x223a520
void GameCore::Definition::Improvement::SetIsOnePerCity(bool onePerCity) {
    this->m_OnePerCity = onePerCity;
}

// Linux XP2 RVA 0x223a540
void GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) {
    this->m_OnlyOpenBorders = onlyOpenBorders;
}

// Linux XP2 RVA 0x223a560
void GameCore::Definition::Improvement::SetPlunderAmount(int32 plunderAmount) {
    this->m_PlunderAmount = plunderAmount;
}

// Linux XP2 RVA 0x223a570
void GameCore::Definition::Improvement::SetReligiousUnitHealRate(int32 religiousUnitHealRate) {
    this->m_ReligiousUnitHealRate = religiousUnitHealRate;
}

// Linux XP2 RVA 0x223a580
void GameCore::Definition::Improvement::SetIsRemovable(bool removable) {
    this->m_Removable = removable;
}

// Linux XP2 RVA 0x223a5a0
void GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool removeOnEntry) {
    this->m_RemoveOnEntry = removeOnEntry;
}

// Linux XP2 RVA 0x223a5c0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) {
    this->m_RequiresAdjacentBonusOrLuxury = requiresAdjacentBonusOrLuxury;
}

// Linux XP2 RVA 0x223a5e0
void GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) {
    this->m_RequiresAdjacentLuxury = requiresAdjacentLuxury;
}

// Linux XP2 RVA 0x223a600
void GameCore::Definition::Improvement::SetRequiresRiver(int32 requiresRiver) {
    this->m_RequiresRiver = requiresRiver;
}

// Linux XP2 RVA 0x223a610
void GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) {
    this->m_SameAdjacentValid = sameAdjacentValid;
}

// Linux XP2 RVA 0x223a640
void GameCore::Definition::Improvement::SetTilesRequired(int32 tilesRequired) {
    this->m_TilesRequired = tilesRequired;
}

// Linux XP2 RVA 0x223a650
void GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount) {
    this->m_ValidAdjacentTerrainAmount = validAdjacentTerrainAmount;
}

// Linux XP2 RVA 0x223a660
void GameCore::Definition::Improvement::SetWeaponSlots(int32 weaponSlots) {
    this->m_WeaponSlots = weaponSlots;
}

// Linux XP2 RVA 0x223a670
void GameCore::Definition::Improvement::SetIsWorkable(bool workable) {
    this->m_Workable = workable;
}

// Linux XP2 RVA 0x223a690
void GameCore::Definition::Improvement::SetYieldFromAppealPercent(int32 yieldFromAppealPercent) {
    this->m_YieldFromAppealPercent = yieldFromAppealPercent;
}

// Linux XP2 RVA 0x2282070
int32 GameCore::Definition::Improvement::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dd8a0
void GameCore::Definition::Improvement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x26d4490
bool GameCore::Definition::Improvement::IsCanBuildOutsideTerritory() const {
    return m_CanBuildOutsideTerritory;
}

// Linux XP2 RVA 0x281fc20
int32 GameCore::Definition::Improvement::GetWeaponSlots() const {
    return m_WeaponSlots;
}

// Linux XP2 RVA 0x2870f90
bool GameCore::Definition::Improvement::IsWorkable() const {
    return m_Workable;
}

// Linux XP2 RVA 0x2882f00
bool GameCore::Definition::Improvement::IsOnePerCity() const {
    return m_OnePerCity;
}

// Linux XP2 RVA 0x28e0b50
uint32 GameCore::Definition::Improvement::GetPlunderTypeHash() const {
    return m_PlunderTypeHash;
}

// Linux XP2 RVA 0x2a3dfc0
bool GameCore::Definition::Improvement::IsSameAdjacentValid() const {
    return m_SameAdjacentValid;
}

// Linux XP2 RVA 0x2a3dfd0
bool GameCore::Definition::Improvement::IsOnlyOpenBorders() const {
    return m_OnlyOpenBorders;
}

// Linux XP2 RVA 0x2a3dfe0
bool GameCore::Definition::Improvement::IsBuildOnFrontier() const {
    return m_BuildOnFrontier;
}

// Linux XP2 RVA 0x2a3dff0
bool GameCore::Definition::Improvement::IsBuildInLine() const {
    return m_BuildInLine;
}

// Linux XP2 RVA 0x2a3e010
int32 GameCore::Definition::Improvement::GetRequiresRiver() const {
    return m_RequiresRiver;
}

// Linux XP2 RVA 0x2a3e040
bool GameCore::Definition::Improvement::IsCoast() const {
    return m_Coast;
}

// Linux XP2 RVA 0x2a3e050
bool GameCore::Definition::Improvement::IsNoAdjacentSpecialtyDistrict() const {
    return m_NoAdjacentSpecialtyDistrict;
}

// Linux XP2 RVA 0x2a3e060
uint32 GameCore::Definition::Improvement::GetDomainHash() const {
    return m_DomainHash;
}

// Linux XP2 RVA 0x2a3e070
bool GameCore::Definition::Improvement::IsAdjacentToLand() const {
    return m_AdjacentToLand;
}

// Linux XP2 RVA 0x2a3e0c0
bool GameCore::Definition::Improvement::IsEnforceTerrain() const {
    return m_EnforceTerrain;
}

// Linux XP2 RVA 0x2a3e110
bool GameCore::Definition::Improvement::IsBuildable() const {
    return m_Buildable;
}

// Linux XP2 RVA 0x2a3e1f0
bool GameCore::Definition::Improvement::IsRequiresAdjacentBonusOrLuxury() const {
    return m_RequiresAdjacentBonusOrLuxury;
}

// Linux XP2 RVA 0x2a3e200
bool GameCore::Definition::Improvement::IsRequiresAdjacentLuxury() const {
    return m_RequiresAdjacentLuxury;
}

// Linux XP2 RVA 0x2a3e470
int32 GameCore::Definition::Improvement::GetValidAdjacentTerrainAmount() const {
    return m_ValidAdjacentTerrainAmount;
}

// Linux XP2 RVA 0x2bcad80
int32 GameCore::Definition::Improvement::GetMovementChange() const {
    return m_MovementChange;
}

// Linux XP2 RVA 0x2bcae50
bool GameCore::Definition::Improvement::IsGoodyNotify() const {
    return m_GoodyNotify;
}

// Linux XP2 RVA 0x2bf5620
int32 GameCore::Definition::Improvement::GetReligiousUnitHealRate() const {
    return m_ReligiousUnitHealRate;
}

// Linux XP2 RVA 0x2bf6a60
uint32 GameCore::Definition::Improvement::GetYieldFromAppealHash() const {
    return m_YieldFromAppealHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2620
const GameCore::Definition::Technology * Improvement::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2630
const GameCore::Definition::Civic * Improvement::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x20e2c30
const char * Improvement::GetTypeName() const { return m_ImprovementType.c_str(); }

// Linux XP2 RVA 0x20f3fc0
const char * Improvement::GetImprovementType() const { return m_ImprovementType.c_str(); }

// Linux XP2 RVA 0x21d5e10
const GameCore::Definition::Yield * Improvement::GetYieldFromAppealReference() const { return m_YieldFromAppealReference; }

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}

// Linux XP2 RVA 0x21ff110
void Improvement::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    if (improvementOnRemove) m_ImprovementOnRemove = improvementOnRemove;
    else m_ImprovementOnRemove.Clear();
    m_ImprovementOnRemoveHash = improvementOnRemove ? GameCore::Utilities::MakeHash(improvementOnRemove) : 0;
}

// Linux XP2 RVA 0x21ff1b0
void Improvement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff1f0
void Improvement::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    if (yieldFromAppeal) m_YieldFromAppeal = yieldFromAppeal;
    else m_YieldFromAppeal.Clear();
    m_YieldFromAppealHash = yieldFromAppeal ? GameCore::Utilities::MakeHash(yieldFromAppeal) : 0;
}

// Linux XP2 RVA 0x2297730
void Improvement::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2297760
void Improvement::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x22977c0
void Improvement::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x22989d0
void Improvement::SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference) { m_YieldFromAppealReference = yieldFromAppealReference; }

// Linux XP2 RVA 0x231ca30
void Improvement::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x242fe60
const char * Improvement::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x26d1580
const char * Improvement::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2882f10
bool Improvement::IsCapturable() const { return m_Capturable; }

// Linux XP2 RVA 0x29f24d0
const GameCore::Definition::Trait * Improvement::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2a3e1e0
bool Improvement::IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }

// Linux XP2 RVA 0x2a81220
const char * Improvement::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x223a0a0
Improvement::Improvement() = default;

// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480
Improvement::~Improvement() = default;

// Linux XP2 RVA 0x26b11a0
int32 Improvement::GetAirSlots() const {
    return m_AirSlots;
}

// Linux XP2 RVA 0x2bd3e20
int32 Improvement::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x28325a0
bool Improvement::IsBarbarianCamp() const {
    return m_BarbarianCamp;
}

// Linux XP2 RVA 0x263dac0
int32 Improvement::GetDispersalGold() const {
    return m_DispersalGold;
}

// Linux XP2 RVA 0x263d310
bool Improvement::IsGoody() const {
    return m_Goody;
}

// Linux XP2 RVA 0x223a4b0
void Improvement::SetGoodyRange(const GameCore::Optional<int> & goodyRange) {
    m_GoodyRange = goodyRange;
}

// Linux XP2 RVA 0x21d5ee0
int32 Improvement::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x263d1d0
uint32 Improvement::GetImprovementOnRemoveHash() const {
    return m_ImprovementOnRemoveHash;
}

// Linux XP2 RVA 0x2a3e020
GameCore::Optional<int> Improvement::GetMinimumAppeal() const {
    return m_MinimumAppeal;
}

// Linux XP2 RVA 0x223a4e0
void Improvement::SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal) {
    m_MinimumAppeal = minimumAppeal;
}

// Linux XP2 RVA 0x2a3e290
bool Improvement::IsRemovable() const {
    return m_Removable;
}

// Linux XP2 RVA 0x2bec0e0
bool Improvement::IsRemoveOnEntry() const {
    return m_RemoveOnEntry;
}

// Linux XP2 RVA 0x223a630
void Improvement::SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody) {
    m_TilesPerGoody = tilesPerGoody;
}

// Linux XP2 RVA 0x21d5ef0
int32 Improvement::GetTilesRequired() const {
    return m_TilesRequired;
}

// Linux XP2 RVA 0x21d5dc0
const Improvement_AdjacencyReferenceCollection & Improvement::GetAdjacencyYieldChanges() const {
    return m_AdjacencyYieldChanges;
}

// Linux XP2 RVA 0x2296f70
void Improvement::SetAdjacencyYieldChanges(Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges);
}

// Linux XP2 RVA 0x2a414c0
const Improvement_BonusYieldChangeReferenceCollection & Improvement::GetBonusYieldChanges() const {
    return m_BonusYieldChanges;
}

// Linux XP2 RVA 0x22972f0
void Improvement::SetBonusYieldChanges(Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    m_BonusYieldChanges = std::move(bonusYieldChanges);
}

// Linux XP2 RVA 0x2a3e0a0
const Improvement_InvalidAdjacentFeatureReferenceCollection & Improvement::GetInvalidAdjacentFeature() const {
    return m_InvalidAdjacentFeature;
}

// Linux XP2 RVA 0x2297670
void Improvement::SetInvalidAdjacentFeature(Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    m_InvalidAdjacentFeature = std::move(invalidAdjacentFeature);
}

// Linux XP2 RVA 0x21d5e30
const Improvement_TourismReferenceCollection & Improvement::GetTourismCollection() const {
    return m_TourismCollection;
}

// Linux XP2 RVA 0x2297790
void Improvement::SetTourismCollection(Improvement_TourismReferenceCollection && tourismCollection) {
    m_TourismCollection = std::move(tourismCollection);
}

// Linux XP2 RVA 0x2a3e1c0
const Improvement_ValidAdjacentResourceReferenceCollection & Improvement::GetValidAdjacentResources() const {
    return m_ValidAdjacentResources;
}

// Linux XP2 RVA 0x2297ab0
void Improvement::SetValidAdjacentResources(Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    m_ValidAdjacentResources = std::move(validAdjacentResources);
}

// Linux XP2 RVA 0x2a3e080
const Improvement_ValidAdjacentTerrainReferenceCollection & Improvement::GetValidAdjacentTerrains() const {
    return m_ValidAdjacentTerrains;
}

// Linux XP2 RVA 0x2297e30
void Improvement::SetValidAdjacentTerrains(Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    m_ValidAdjacentTerrains = std::move(validAdjacentTerrains);
}

// Linux XP2 RVA 0x21d5ea0
const Improvement_ValidBuildUnitReferenceCollection & Improvement::GetValidBuildUnits() const {
    return m_ValidBuildUnits;
}

// Linux XP2 RVA 0x22981b0
void Improvement::SetValidBuildUnits(Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    m_ValidBuildUnits = std::move(validBuildUnits);
}

// Linux XP2 RVA 0x21d5fa0
const FeatureReferenceCollection & Improvement::GetValidFeatures() const {
    return m_ValidFeatures;
}

// Linux XP2 RVA 0x2298270
void Improvement::SetValidFeatures(FeatureReferenceCollection && validFeatures) {
    m_ValidFeatures = std::move(validFeatures);
}

// Linux XP2 RVA 0x21d5f40
const Improvement_ValidResourceReferenceCollection & Improvement::GetValidResources() const {
    return m_ValidResources;
}

// Linux XP2 RVA 0x2298560
void Improvement::SetValidResources(Improvement_ValidResourceReferenceCollection && validResources) {
    m_ValidResources = std::move(validResources);
}

// Linux XP2 RVA 0x2a3e0d0
const TerrainReferenceCollection & Improvement::GetValidTerrains() const {
    return m_ValidTerrains;
}

// Linux XP2 RVA 0x2298620
void Improvement::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}

// Linux XP2 RVA 0x21d5d70
const Improvement_YieldChangeReferenceCollection & Improvement::GetYieldChanges() const {
    return m_YieldChanges;
}

// Linux XP2 RVA 0x2298910
void Improvement::SetYieldChanges(Improvement_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}

} // namespace GameCore::Definition
