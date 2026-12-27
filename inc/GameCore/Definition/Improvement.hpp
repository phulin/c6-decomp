#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/FeatureReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_AdjacencyReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_TourismReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidResourceReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/TerrainReferenceCollection.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    // XP2 declaration 0x227d350
    // XP2 declaration 0x227d480
    virtual ~Improvement();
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
