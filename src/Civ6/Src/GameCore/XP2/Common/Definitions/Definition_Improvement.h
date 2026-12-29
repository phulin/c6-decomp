#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DomainHash;
    uint32 m_ImprovementTypeHash;
    uint32 m_PlunderTypeHash;
    uint32 m_ImprovementOnRemoveHash;
    uint32 m_YieldFromAppealHash;
    int32 m_AirSlots;
    int32 m_Appeal;
    int32 m_DefenseModifier;
    int32 m_DispersalGold;
    int32 m_GrantFortification;
    int32 m_Housing;
    int32 m_MovementChange;
    int32 m_PlunderAmount;
    int32 m_ReligiousUnitHealRate;
    int32 m_RequiresRiver;
    int32 m_TilesRequired;
    int32 m_ValidAdjacentTerrainAmount;
    int32 m_WeaponSlots;
    int32 m_YieldFromAppealPercent;
    GameCore::Optional<int> m_GoodyRange;
    GameCore::Optional<int> m_MinimumAppeal;
    GameCore::Optional<int> m_TilesPerGoody;
    ::String::Basic m_Domain;
    ::String::Basic m_Icon;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_Name;
    ::String::Basic m_PlunderType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ImprovementOnRemove;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_YieldFromAppeal;
    bool m_AdjacentSeaResource : 1;
    bool m_AdjacentToLand : 1;
    bool m_BarbarianCamp : 1;
    bool m_Buildable : 1;
    bool m_BuildInLine : 1;
    bool m_BuildOnFrontier : 1;
    bool m_CanBuildOutsideTerritory : 1;
    bool m_Capturable : 1;
    bool m_Coast : 1;
    bool m_EnforceTerrain : 1;
    bool m_Goody : 1;
    bool m_GoodyNotify : 1;
    bool m_NoAdjacentSpecialtyDistrict : 1;
    bool m_OnePerCity : 1;
    bool m_OnlyOpenBorders : 1;
    bool m_Removable : 1;
    bool m_RemoveOnEntry : 1;
    bool m_RequiresAdjacentBonusOrLuxury : 1;
    bool m_RequiresAdjacentLuxury : 1;
    bool m_SameAdjacentValid : 1;
    bool m_Workable : 1;
    GameCore::Definition::Improvement_AdjacencyReferenceCollection m_AdjacencyYieldChanges;
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_BonusYieldChanges;
    GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection m_InvalidAdjacentFeature;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    GameCore::Definition::Improvement_TourismReferenceCollection m_TourismCollection;
    const GameCore::Definition::Trait * m_TraitReference;
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection m_ValidAdjacentResources;
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection m_ValidAdjacentTerrains;
    GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection m_ValidBuildUnits;
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;
    GameCore::Definition::Improvement_ValidResourceReferenceCollection m_ValidResources;
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;
    GameCore::Definition::Improvement_YieldChangeReferenceCollection m_YieldChanges;
    const GameCore::Definition::Yield * m_YieldFromAppealReference;
public:
    // XP2 declaration 0x223a0a0
    Improvement() = default;
    // Linux XP2 RVA 0x227d350 (implicit ~Improvement)
    // Linux XP2 RVA 0x227d480 (deleting ~Improvement)

    Improvement(const GameCore::Definition::Improvement &);
    Improvement(GameCore::Definition::Improvement &&);
    GameCore::Definition::Improvement & operator=(const GameCore::Definition::Improvement &);
    GameCore::Definition::Improvement & operator=(GameCore::Definition::Improvement &&);
    // XP2 declaration 0x2282070
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223a2e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccd10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd8a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1ffbfc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c30
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e1e0
    bool IsAdjacentSeaResource() const;
    // XP2 declaration 0x223a2f0
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    // XP2 declaration 0x2a3e070
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x223a310
    void SetIsAdjacentToLand(bool adjacentToLand);
    // XP2 declaration 0x26b11a0
    int32 GetAirSlots() const;
    // XP2 declaration 0x223a330
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x2bd3e20
    int32 GetAppeal() const;
    // XP2 declaration 0x223a340
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x28325a0
    bool IsBarbarianCamp() const;
    // XP2 declaration 0x223a350
    void SetIsBarbarianCamp(bool barbarianCamp);
    // XP2 declaration 0x2a3e110
    bool IsBuildable() const;
    // XP2 declaration 0x223a370
    void SetIsBuildable(bool buildable);
    // XP2 declaration 0x2a3dff0
    bool IsBuildInLine() const;
    // XP2 declaration 0x223a390
    void SetIsBuildInLine(bool buildInLine);
    // XP2 declaration 0x2a3dfe0
    bool IsBuildOnFrontier() const;
    // XP2 declaration 0x223a3b0
    void SetIsBuildOnFrontier(bool buildOnFrontier);
    // XP2 declaration 0x26d4490
    bool IsCanBuildOutsideTerritory() const;
    // XP2 declaration 0x223a3d0
    void SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory);
    // XP2 declaration 0x2882f10
    bool IsCapturable() const;
    // XP2 declaration 0x223a3f0
    void SetIsCapturable(bool capturable);
    // XP2 declaration 0x2a3e040
    bool IsCoast() const;
    // XP2 declaration 0x223a410
    void SetIsCoast(bool coast);
    // XP2 declaration 0x21d5e80
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x223a430
    void SetDefenseModifier(int32 defenseModifier);
    const char * GetDescription() const;
    // XP2 declaration 0x21ff060
    void SetDescription(const char * description);
    // XP2 declaration 0x263dac0
    int32 GetDispersalGold() const;
    // XP2 declaration 0x223a440
    void SetDispersalGold(int32 dispersalGold);
    const char * GetDomain() const;
    // XP2 declaration 0x2a3e060
    uint32 GetDomainHash() const;
    // XP2 declaration 0x21ff0d0
    void SetDomain(const char * domain);
    // XP2 declaration 0x2a3e0c0
    bool IsEnforceTerrain() const;
    // XP2 declaration 0x223a450
    void SetIsEnforceTerrain(bool enforceTerrain);
    // XP2 declaration 0x263d310
    bool IsGoody() const;
    // XP2 declaration 0x223a470
    void SetIsGoody(bool goody);
    // XP2 declaration 0x2bcae50
    bool IsGoodyNotify() const;
    // XP2 declaration 0x223a490
    void SetIsGoodyNotify(bool goodyNotify);
    GameCore::Optional<int> GetGoodyRange() const;
    // XP2 declaration 0x223a4b0
    void SetGoodyRange(const GameCore::Optional<int> & goodyRange);
    // XP2 declaration 0x21d5e90
    int32 GetGrantFortification() const;
    // XP2 declaration 0x223a4c0
    void SetGrantFortification(int32 grantFortification);
    // XP2 declaration 0x21d5ee0
    int32 GetHousing() const;
    // XP2 declaration 0x223a4d0
    void SetHousing(int32 housing);
    const char * GetIcon() const;
    // XP2 declaration 0x21ff110
    void SetIcon(const char * icon);
    const char * GetImprovementOnRemove() const;
    // XP2 declaration 0x263d1d0
    uint32 GetImprovementOnRemoveHash() const;
    // XP2 declaration 0x21ff130
    void SetImprovementOnRemove(const char * improvementOnRemove);
    // XP2 declaration 0x20f3fc0
    const char * GetImprovementType() const;
    // XP2 declaration 0x1fe5b50
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x21ff1b0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e020
    GameCore::Optional<int> GetMinimumAppeal() const;
    // XP2 declaration 0x223a4e0
    void SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal);
    // XP2 declaration 0x2bcad80
    int32 GetMovementChange() const;
    // XP2 declaration 0x223a4f0
    void SetMovementChange(int32 movementChange);
    // XP2 declaration 0x242fe60
    const char * GetName() const;
    // XP2 declaration 0x21ff1f0
    void SetName(const char * name);
    // XP2 declaration 0x2a3e050
    bool IsNoAdjacentSpecialtyDistrict() const;
    // XP2 declaration 0x223a500
    void SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict);
    // XP2 declaration 0x2882f00
    bool IsOnePerCity() const;
    // XP2 declaration 0x223a520
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x2a3dfd0
    bool IsOnlyOpenBorders() const;
    // XP2 declaration 0x223a540
    void SetIsOnlyOpenBorders(bool onlyOpenBorders);
    // XP2 declaration 0x20e09a0
    int32 GetPlunderAmount() const;
    // XP2 declaration 0x223a560
    void SetPlunderAmount(int32 plunderAmount);
    const char * GetPlunderType() const;
    // XP2 declaration 0x28e0b50
    uint32 GetPlunderTypeHash() const;
    // XP2 declaration 0x21ff210
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x2a81220
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21ff250
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x26d1580
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ff2c0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2bf5620
    int32 GetReligiousUnitHealRate() const;
    // XP2 declaration 0x223a570
    void SetReligiousUnitHealRate(int32 religiousUnitHealRate);
    // XP2 declaration 0x2a3e290
    bool IsRemovable() const;
    // XP2 declaration 0x223a580
    void SetIsRemovable(bool removable);
    // XP2 declaration 0x2bec0e0
    bool IsRemoveOnEntry() const;
    // XP2 declaration 0x223a5a0
    void SetIsRemoveOnEntry(bool removeOnEntry);
    // XP2 declaration 0x2a3e1f0
    bool IsRequiresAdjacentBonusOrLuxury() const;
    // XP2 declaration 0x223a5c0
    void SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury);
    // XP2 declaration 0x2a3e200
    bool IsRequiresAdjacentLuxury() const;
    // XP2 declaration 0x223a5e0
    void SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury);
    // XP2 declaration 0x2a3e010
    int32 GetRequiresRiver() const;
    // XP2 declaration 0x223a600
    void SetRequiresRiver(int32 requiresRiver);
    // XP2 declaration 0x2a3dfc0
    bool IsSameAdjacentValid() const;
    // XP2 declaration 0x223a610
    void SetIsSameAdjacentValid(bool sameAdjacentValid);
    GameCore::Optional<int> GetTilesPerGoody() const;
    // XP2 declaration 0x223a630
    void SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody);
    // XP2 declaration 0x21d5ef0
    int32 GetTilesRequired() const;
    // XP2 declaration 0x223a640
    void SetTilesRequired(int32 tilesRequired);
    const char * GetTraitType() const;
    // XP2 declaration 0x21ff330
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a3e470
    int32 GetValidAdjacentTerrainAmount() const;
    // XP2 declaration 0x223a650
    void SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount);
    // XP2 declaration 0x281fc20
    int32 GetWeaponSlots() const;
    // XP2 declaration 0x223a660
    void SetWeaponSlots(int32 weaponSlots);
    // XP2 declaration 0x2870f90
    bool IsWorkable() const;
    // XP2 declaration 0x223a670
    void SetIsWorkable(bool workable);
    const char * GetYieldFromAppeal() const;
    // XP2 declaration 0x2bf6a60
    uint32 GetYieldFromAppealHash() const;
    // XP2 declaration 0x21ff3a0
    void SetYieldFromAppeal(const char * yieldFromAppeal);
    // XP2 declaration 0x21d5e20
    int32 GetYieldFromAppealPercent() const;
    // XP2 declaration 0x223a690
    void SetYieldFromAppealPercent(int32 yieldFromAppealPercent);
    // XP2 declaration 0x21d5dc0
    const GameCore::Definition::Improvement_AdjacencyReferenceCollection & GetAdjacencyYieldChanges() const;
    // XP2 declaration 0x2296f70
    void SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x2a414c0
    const GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection & GetBonusYieldChanges() const;
    // XP2 declaration 0x22972f0
    void SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
    // XP2 declaration 0x2a3e0a0
    const GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection & GetInvalidAdjacentFeature() const;
    // XP2 declaration 0x2297670
    void SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
    // XP2 declaration 0x1fe2630
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2297730
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2620
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2297760
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d5e30
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetTourismCollection() const;
    // XP2 declaration 0x2297790
    void SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
    // XP2 declaration 0x29f24d0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x22977c0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2a3e1c0
    const GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection & GetValidAdjacentResources() const;
    // XP2 declaration 0x2297ab0
    void SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
    // XP2 declaration 0x2a3e080
    const GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection & GetValidAdjacentTerrains() const;
    // XP2 declaration 0x2297e30
    void SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
    // XP2 declaration 0x21d5ea0
    const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & GetValidBuildUnits() const;
    // XP2 declaration 0x22981b0
    void SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x21d5fa0
    const GameCore::Definition::FeatureReferenceCollection & GetValidFeatures() const;
    // XP2 declaration 0x2298270
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x21d5f40
    const GameCore::Definition::Improvement_ValidResourceReferenceCollection & GetValidResources() const;
    // XP2 declaration 0x2298560
    void SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
    // XP2 declaration 0x2a3e0d0
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x2298620
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d5d70
    const GameCore::Definition::Improvement_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2298910
    void SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x21d5e10
    const GameCore::Definition::Yield * GetYieldFromAppealReference() const;
    // XP2 declaration 0x22989d0
    void SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference);
    // XP2 declaration 0x231ca30
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }

namespace GameCore::Definition {

class ImprovementCollectionBuilder {
public:
    // XP2 declaration 0x21ff420
    static GameCore::Definition::Improvement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffb50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffb60
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fccd10
inline uint32 Improvement::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21d5f40
inline const Improvement_ValidResourceReferenceCollection & Improvement::GetValidResources() const {
    return m_ValidResources;
}

// Linux XP2 RVA 0x1fe2620
inline const GameCore::Definition::Technology * Improvement::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2630
inline const GameCore::Definition::Civic * Improvement::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x21d5ea0
inline const Improvement_ValidBuildUnitReferenceCollection & Improvement::GetValidBuildUnits() const {
    return m_ValidBuildUnits;
}

// Linux XP2 RVA 0x21d5ef0
inline int32 Improvement::GetTilesRequired() const {
    return m_TilesRequired;
}

// Linux XP2 RVA 0x26b11a0
inline int32 Improvement::GetAirSlots() const {
    return m_AirSlots;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x21d5e80
inline int32 GameCore::Definition::Improvement::GetDefenseModifier() const {
    return m_DefenseModifier;
}

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

// Linux XP2 RVA 0x1ffbfc0
inline uint32 GameCore::Definition::Improvement::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d4490
inline bool Improvement::IsCanBuildOutsideTerritory() const {
    return m_CanBuildOutsideTerritory;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x1fe5b50
inline uint32 GameCore::Definition::Improvement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5fa0
inline const FeatureReferenceCollection & Improvement::GetValidFeatures() const {
    return m_ValidFeatures;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21ffb70
void ResolveReferences_ImprovementAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_AdjacencyCollection & improvement_AdjacencyDefinitions);
// XP2 declaration 0x21ffb80
void ResolveReferences_ImprovementBonusYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChangeDefinitions);
// XP2 declaration 0x21ffb90
void ResolveReferences_ImprovementInvalidAdjacentFeature(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & improvement_InvalidAdjacentFeatureDefinitions);
// XP2 declaration 0x21ffba0
void ResolveReferences_ImprovementPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21ffbb0
void ResolveReferences_ImprovementPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21ffbc0
void ResolveReferences_ImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_TourismCollection & improvement_TourismDefinitions);
// XP2 declaration 0x21ffbd0
void ResolveReferences_ImprovementTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::TraitCollection & traitDefinitions);
// XP2 declaration 0x21ffbe0
void ResolveReferences_ImprovementValidAdjacentResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & improvement_ValidAdjacentResourceDefinitions);
// XP2 declaration 0x21ffbf0
void ResolveReferences_ImprovementValidAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & improvement_ValidAdjacentTerrainDefinitions);
// XP2 declaration 0x21ffc00
void ResolveReferences_ImprovementValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_ValidBuildUnitCollection & improvement_ValidBuildUnitDefinitions);
// XP2 declaration 0x21ffc10
void ResolveReferences_ImprovementValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21ffc20
void ResolveReferences_ImprovementValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_ValidResourceCollection & improvement_ValidResourceDefinitions);
// XP2 declaration 0x21ffc30
void ResolveReferences_ImprovementValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21ffc40
void ResolveReferences_ImprovementYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::Improvement_YieldChangeCollection & improvement_YieldChangeDefinitions);
// XP2 declaration 0x21ffc50
void ResolveReferences_ImprovementYieldFromAppealReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & improvement, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
