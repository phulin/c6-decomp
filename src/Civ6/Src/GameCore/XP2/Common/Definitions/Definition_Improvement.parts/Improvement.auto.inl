#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Improvement::GetPlunderAmount() const {
    return m_PlunderAmount;
}
inline int32 GameCore::Definition::Improvement::GetYieldFromAppealPercent() const {
    return m_YieldFromAppealPercent;
}
inline int32 GameCore::Definition::Improvement::GetGrantFortification() const {
    return m_GrantFortification;
}
inline void GameCore::Definition::Improvement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    this->m_AdjacentSeaResource = adjacentSeaResource;
}
inline void GameCore::Definition::Improvement::SetIsAdjacentToLand(bool adjacentToLand) {
    this->m_AdjacentToLand = adjacentToLand;
}
inline void GameCore::Definition::Improvement::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}
inline void GameCore::Definition::Improvement::SetAppeal(int32 appeal) {
    this->m_Appeal = appeal;
}
inline void GameCore::Definition::Improvement::SetIsBarbarianCamp(bool barbarianCamp) {
    this->m_BarbarianCamp = barbarianCamp;
}
inline void GameCore::Definition::Improvement::SetIsBuildable(bool buildable) {
    this->m_Buildable = buildable;
}
inline void GameCore::Definition::Improvement::SetIsBuildInLine(bool buildInLine) {
    this->m_BuildInLine = buildInLine;
}
inline void GameCore::Definition::Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) {
    this->m_BuildOnFrontier = buildOnFrontier;
}
inline void GameCore::Definition::Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) {
    this->m_CanBuildOutsideTerritory = canBuildOutsideTerritory;
}
inline void GameCore::Definition::Improvement::SetIsCapturable(bool capturable) {
    this->m_Capturable = capturable;
}
inline void GameCore::Definition::Improvement::SetIsCoast(bool coast) {
    this->m_Coast = coast;
}
inline void GameCore::Definition::Improvement::SetDefenseModifier(int32 defenseModifier) {
    this->m_DefenseModifier = defenseModifier;
}
inline void GameCore::Definition::Improvement::SetDispersalGold(int32 dispersalGold) {
    this->m_DispersalGold = dispersalGold;
}
inline void GameCore::Definition::Improvement::SetIsEnforceTerrain(bool enforceTerrain) {
    this->m_EnforceTerrain = enforceTerrain;
}
inline void GameCore::Definition::Improvement::SetIsGoody(bool goody) {
    this->m_Goody = goody;
}
inline void GameCore::Definition::Improvement::SetIsGoodyNotify(bool goodyNotify) {
    this->m_GoodyNotify = goodyNotify;
}
inline void GameCore::Definition::Improvement::SetGrantFortification(int32 grantFortification) {
    this->m_GrantFortification = grantFortification;
}
inline void GameCore::Definition::Improvement::SetHousing(int32 housing) {
    this->m_Housing = housing;
}
inline void GameCore::Definition::Improvement::SetMovementChange(int32 movementChange) {
    this->m_MovementChange = movementChange;
}
inline void GameCore::Definition::Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) {
    this->m_NoAdjacentSpecialtyDistrict = noAdjacentSpecialtyDistrict;
}
inline void GameCore::Definition::Improvement::SetIsOnePerCity(bool onePerCity) {
    this->m_OnePerCity = onePerCity;
}
inline void GameCore::Definition::Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) {
    this->m_OnlyOpenBorders = onlyOpenBorders;
}
inline void GameCore::Definition::Improvement::SetPlunderAmount(int32 plunderAmount) {
    this->m_PlunderAmount = plunderAmount;
}
inline void GameCore::Definition::Improvement::SetReligiousUnitHealRate(int32 religiousUnitHealRate) {
    this->m_ReligiousUnitHealRate = religiousUnitHealRate;
}
inline void GameCore::Definition::Improvement::SetIsRemovable(bool removable) {
    this->m_Removable = removable;
}
inline void GameCore::Definition::Improvement::SetIsRemoveOnEntry(bool removeOnEntry) {
    this->m_RemoveOnEntry = removeOnEntry;
}
inline void GameCore::Definition::Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) {
    this->m_RequiresAdjacentBonusOrLuxury = requiresAdjacentBonusOrLuxury;
}
inline void GameCore::Definition::Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) {
    this->m_RequiresAdjacentLuxury = requiresAdjacentLuxury;
}
inline void GameCore::Definition::Improvement::SetRequiresRiver(int32 requiresRiver) {
    this->m_RequiresRiver = requiresRiver;
}
inline void GameCore::Definition::Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) {
    this->m_SameAdjacentValid = sameAdjacentValid;
}
inline void GameCore::Definition::Improvement::SetTilesRequired(int32 tilesRequired) {
    this->m_TilesRequired = tilesRequired;
}
inline void GameCore::Definition::Improvement::SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount) {
    this->m_ValidAdjacentTerrainAmount = validAdjacentTerrainAmount;
}
inline void GameCore::Definition::Improvement::SetWeaponSlots(int32 weaponSlots) {
    this->m_WeaponSlots = weaponSlots;
}
inline void GameCore::Definition::Improvement::SetIsWorkable(bool workable) {
    this->m_Workable = workable;
}
inline void GameCore::Definition::Improvement::SetYieldFromAppealPercent(int32 yieldFromAppealPercent) {
    this->m_YieldFromAppealPercent = yieldFromAppealPercent;
}
inline int32 GameCore::Definition::Improvement::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Improvement::GetWeaponSlots() const {
    return m_WeaponSlots;
}
inline bool GameCore::Definition::Improvement::IsWorkable() const {
    return m_Workable;
}
inline bool GameCore::Definition::Improvement::IsOnePerCity() const {
    return m_OnePerCity;
}
inline uint32 GameCore::Definition::Improvement::GetPlunderTypeHash() const {
    return m_PlunderTypeHash;
}
inline bool GameCore::Definition::Improvement::IsSameAdjacentValid() const {
    return m_SameAdjacentValid;
}
inline bool GameCore::Definition::Improvement::IsOnlyOpenBorders() const {
    return m_OnlyOpenBorders;
}
inline bool GameCore::Definition::Improvement::IsBuildOnFrontier() const {
    return m_BuildOnFrontier;
}
inline bool GameCore::Definition::Improvement::IsBuildInLine() const {
    return m_BuildInLine;
}
inline int32 GameCore::Definition::Improvement::GetRequiresRiver() const {
    return m_RequiresRiver;
}
inline bool GameCore::Definition::Improvement::IsCoast() const {
    return m_Coast;
}
inline bool GameCore::Definition::Improvement::IsNoAdjacentSpecialtyDistrict() const {
    return m_NoAdjacentSpecialtyDistrict;
}
inline uint32 GameCore::Definition::Improvement::GetDomainHash() const {
    return m_DomainHash;
}
inline bool GameCore::Definition::Improvement::IsAdjacentToLand() const {
    return m_AdjacentToLand;
}
inline bool GameCore::Definition::Improvement::IsEnforceTerrain() const {
    return m_EnforceTerrain;
}
inline bool GameCore::Definition::Improvement::IsBuildable() const {
    return m_Buildable;
}
inline bool GameCore::Definition::Improvement::IsRequiresAdjacentBonusOrLuxury() const {
    return m_RequiresAdjacentBonusOrLuxury;
}
inline bool GameCore::Definition::Improvement::IsRequiresAdjacentLuxury() const {
    return m_RequiresAdjacentLuxury;
}
inline int32 GameCore::Definition::Improvement::GetValidAdjacentTerrainAmount() const {
    return m_ValidAdjacentTerrainAmount;
}
inline int32 GameCore::Definition::Improvement::GetMovementChange() const {
    return m_MovementChange;
}
inline bool GameCore::Definition::Improvement::IsGoodyNotify() const {
    return m_GoodyNotify;
}
inline int32 GameCore::Definition::Improvement::GetReligiousUnitHealRate() const {
    return m_ReligiousUnitHealRate;
}
inline uint32 GameCore::Definition::Improvement::GetYieldFromAppealHash() const {
    return m_YieldFromAppealHash;
}
namespace GameCore::Definition {
inline const char * Improvement::GetTypeName() const { return m_ImprovementType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Improvement::GetImprovementType() const { return m_ImprovementType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Improvement::GetYieldFromAppealReference() const { return m_YieldFromAppealReference; }
}
namespace GameCore::Definition {
inline void Improvement::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Improvement::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}
}
namespace GameCore::Definition {
inline void Improvement::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Improvement::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void Improvement::SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference) { m_YieldFromAppealReference = yieldFromAppealReference; }
}
namespace GameCore::Definition {
inline void Improvement::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Improvement::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Improvement::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool Improvement::IsCapturable() const { return m_Capturable; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * Improvement::GetTraitReference() const { return m_TraitReference; }
}
namespace GameCore::Definition {
inline bool Improvement::IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }
}
namespace GameCore::Definition {
inline const char * Improvement::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline int32 Improvement::GetAppeal() const {
    return m_Appeal;
}
}
namespace GameCore::Definition {
inline bool Improvement::IsBarbarianCamp() const {
    return m_BarbarianCamp;
}
}
namespace GameCore::Definition {
inline int32 Improvement::GetDispersalGold() const {
    return m_DispersalGold;
}
}
namespace GameCore::Definition {
inline bool Improvement::IsGoody() const {
    return m_Goody;
}
}
namespace GameCore::Definition {
inline void Improvement::SetGoodyRange(const GameCore::Optional<int> & goodyRange) {
    m_GoodyRange = goodyRange;
}
}
namespace GameCore::Definition {
inline int32 Improvement::GetHousing() const {
    return m_Housing;
}
}
namespace GameCore::Definition {
inline uint32 Improvement::GetImprovementOnRemoveHash() const {
    return m_ImprovementOnRemoveHash;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Improvement::GetMinimumAppeal() const {
    return m_MinimumAppeal;
}
}
namespace GameCore::Definition {
inline void Improvement::SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal) {
    m_MinimumAppeal = minimumAppeal;
}
}
namespace GameCore::Definition {
inline bool Improvement::IsRemovable() const {
    return m_Removable;
}
}
namespace GameCore::Definition {
inline bool Improvement::IsRemoveOnEntry() const {
    return m_RemoveOnEntry;
}
}
namespace GameCore::Definition {
inline void Improvement::SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody) {
    m_TilesPerGoody = tilesPerGoody;
}
}
namespace GameCore::Definition {
inline const Improvement_AdjacencyReferenceCollection & Improvement::GetAdjacencyYieldChanges() const {
    return m_AdjacencyYieldChanges;
}
}
namespace GameCore::Definition {
inline void Improvement::SetAdjacencyYieldChanges(Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges);
}
}
namespace GameCore::Definition {
inline const Improvement_BonusYieldChangeReferenceCollection & Improvement::GetBonusYieldChanges() const {
    return m_BonusYieldChanges;
}
}
namespace GameCore::Definition {
inline void Improvement::SetBonusYieldChanges(Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    m_BonusYieldChanges = std::move(bonusYieldChanges);
}
}
namespace GameCore::Definition {
inline const Improvement_InvalidAdjacentFeatureReferenceCollection & Improvement::GetInvalidAdjacentFeature() const {
    return m_InvalidAdjacentFeature;
}
}
namespace GameCore::Definition {
inline void Improvement::SetInvalidAdjacentFeature(Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    m_InvalidAdjacentFeature = std::move(invalidAdjacentFeature);
}
}
namespace GameCore::Definition {
inline const Improvement_TourismReferenceCollection & Improvement::GetTourismCollection() const {
    return m_TourismCollection;
}
}
namespace GameCore::Definition {
inline void Improvement::SetTourismCollection(Improvement_TourismReferenceCollection && tourismCollection) {
    m_TourismCollection = std::move(tourismCollection);
}
}
namespace GameCore::Definition {
inline const Improvement_ValidAdjacentResourceReferenceCollection & Improvement::GetValidAdjacentResources() const {
    return m_ValidAdjacentResources;
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidAdjacentResources(Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    m_ValidAdjacentResources = std::move(validAdjacentResources);
}
}
namespace GameCore::Definition {
inline const Improvement_ValidAdjacentTerrainReferenceCollection & Improvement::GetValidAdjacentTerrains() const {
    return m_ValidAdjacentTerrains;
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidAdjacentTerrains(Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    m_ValidAdjacentTerrains = std::move(validAdjacentTerrains);
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidBuildUnits(Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    m_ValidBuildUnits = std::move(validBuildUnits);
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidFeatures(FeatureReferenceCollection && validFeatures) {
    m_ValidFeatures = std::move(validFeatures);
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidResources(Improvement_ValidResourceReferenceCollection && validResources) {
    m_ValidResources = std::move(validResources);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Improvement::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Improvement::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Improvement_YieldChangeReferenceCollection & Improvement::GetYieldChanges() const {
    return m_YieldChanges;
}
}
namespace GameCore::Definition {
inline void Improvement::SetYieldChanges(Improvement_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}
