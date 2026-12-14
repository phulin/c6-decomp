#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d5e30
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetTourismCollection() const;
    // XP2 declaration 0x21ff060
    void SetDescription(const char * description);
    // XP2 declaration 0x21ff0d0
    void SetDomain(const char * domain);
    // XP2 declaration 0x21ff110
    void SetIcon(const char * icon);
    // XP2 declaration 0x21ff130
    void SetImprovementOnRemove(const char * improvementOnRemove);
    // XP2 declaration 0x21ff1b0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ff1f0
    void SetName(const char * name);
    // XP2 declaration 0x21ff210
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x21ff250
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21ff2c0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21ff330
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x21ff3a0
    void SetYieldFromAppeal(const char * yieldFromAppeal);
    // XP2 declaration 0x223a0a0
    Improvement();
    // XP2 declaration 0x223a2e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223a2f0
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    // XP2 declaration 0x223a310
    void SetIsAdjacentToLand(bool adjacentToLand);
    // XP2 declaration 0x223a330
    void SetAirSlots(int32_t airSlots);
    // XP2 declaration 0x223a340
    void SetAppeal(int32_t appeal);
    // XP2 declaration 0x223a350
    void SetIsBarbarianCamp(bool barbarianCamp);
    // XP2 declaration 0x223a370
    void SetIsBuildable(bool buildable);
    // XP2 declaration 0x223a390
    void SetIsBuildInLine(bool buildInLine);
    // XP2 declaration 0x223a3b0
    void SetIsBuildOnFrontier(bool buildOnFrontier);
    // XP2 declaration 0x223a3d0
    void SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory);
    // XP2 declaration 0x223a3f0
    void SetIsCapturable(bool capturable);
    // XP2 declaration 0x223a410
    void SetIsCoast(bool coast);
    // XP2 declaration 0x223a430
    void SetDefenseModifier(int32_t defenseModifier);
    // XP2 declaration 0x223a440
    void SetDispersalGold(int32_t dispersalGold);
    // XP2 declaration 0x223a450
    void SetIsEnforceTerrain(bool enforceTerrain);
    // XP2 declaration 0x223a470
    void SetIsGoody(bool goody);
    // XP2 declaration 0x223a490
    void SetIsGoodyNotify(bool goodyNotify);
    // XP2 declaration 0x223a4b0
    // DWARF: void SetGoodyRange(const GameCore::Optional<int> & goodyRange);
    void SetGoodyRange(const xp2::Type<"GameCore::Optional<int>"> & goodyRange);
    // XP2 declaration 0x223a4c0
    void SetGrantFortification(int32_t grantFortification);
    // XP2 declaration 0x223a4d0
    void SetHousing(int32_t housing);
    // XP2 declaration 0x223a4e0
    // DWARF: void SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal);
    void SetMinimumAppeal(const xp2::Type<"GameCore::Optional<int>"> & minimumAppeal);
    // XP2 declaration 0x223a4f0
    void SetMovementChange(int32_t movementChange);
    // XP2 declaration 0x223a500
    void SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict);
    // XP2 declaration 0x223a520
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x223a540
    void SetIsOnlyOpenBorders(bool onlyOpenBorders);
    // XP2 declaration 0x223a560
    void SetPlunderAmount(int32_t plunderAmount);
    // XP2 declaration 0x223a570
    void SetReligiousUnitHealRate(int32_t religiousUnitHealRate);
    // XP2 declaration 0x223a580
    void SetIsRemovable(bool removable);
    // XP2 declaration 0x223a5a0
    void SetIsRemoveOnEntry(bool removeOnEntry);
    // XP2 declaration 0x223a5c0
    void SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury);
    // XP2 declaration 0x223a5e0
    void SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury);
    // XP2 declaration 0x223a600
    void SetRequiresRiver(int32_t requiresRiver);
    // XP2 declaration 0x223a610
    void SetIsSameAdjacentValid(bool sameAdjacentValid);
    // XP2 declaration 0x223a630
    // DWARF: void SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody);
    void SetTilesPerGoody(const xp2::Type<"GameCore::Optional<int>"> & tilesPerGoody);
    // XP2 declaration 0x223a640
    void SetTilesRequired(int32_t tilesRequired);
    // XP2 declaration 0x223a650
    void SetValidAdjacentTerrainAmount(int32_t validAdjacentTerrainAmount);
    // XP2 declaration 0x223a660
    void SetWeaponSlots(int32_t weaponSlots);
    // XP2 declaration 0x223a670
    void SetIsWorkable(bool workable);
    // XP2 declaration 0x223a690
    void SetYieldFromAppealPercent(int32_t yieldFromAppealPercent);
    // XP2 declaration 0x227d350
    // XP2 declaration 0x227d480
    virtual ~Improvement();
    // XP2 declaration 0x2282070
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296f70
    void SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x22972f0
    void SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
    // XP2 declaration 0x2297670
    void SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
    // XP2 declaration 0x2297730
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2297760
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2297790
    void SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
    // XP2 declaration 0x22977c0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2297ab0
    void SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
    // XP2 declaration 0x2297e30
    void SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
    // XP2 declaration 0x22981b0
    void SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x2298270
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x2298560
    void SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
    // XP2 declaration 0x2298620
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x2298910
    void SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x22989d0
    void SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference);
    // XP2 declaration 0x22dd8a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x281fc20
    int32_t GetWeaponSlots() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DomainHash;  // 0x18
    uint32_t m_ImprovementTypeHash;  // 0x1c
    uint32_t m_PlunderTypeHash;  // 0x20
    uint32_t m_ImprovementOnRemoveHash;  // 0x24
    uint32_t m_YieldFromAppealHash;  // 0x28
    int32_t m_AirSlots;  // 0x2c
    int32_t m_Appeal;  // 0x30
    int32_t m_DefenseModifier;  // 0x34
    int32_t m_DispersalGold;  // 0x38
    int32_t m_GrantFortification;  // 0x3c
    int32_t m_Housing;  // 0x40
    int32_t m_MovementChange;  // 0x44
    int32_t m_PlunderAmount;  // 0x48
    int32_t m_ReligiousUnitHealRate;  // 0x4c
    int32_t m_RequiresRiver;  // 0x50
    int32_t m_TilesRequired;  // 0x54
    int32_t m_ValidAdjacentTerrainAmount;  // 0x58
    int32_t m_WeaponSlots;  // 0x5c
    int32_t m_YieldFromAppealPercent;  // 0x60
    xp2::Type<"GameCore::Optional<int>"> m_GoodyRange;  // 0x64
    xp2::Type<"GameCore::Optional<int>"> m_MinimumAppeal;  // 0x6c
    xp2::Type<"GameCore::Optional<int>"> m_TilesPerGoody;  // 0x74
    String::Basic m_Domain;  // 0x80
    String::Basic m_Icon;  // 0x88
    String::Basic m_ImprovementType;  // 0x90
    String::Basic m_Name;  // 0x98
    String::Basic m_PlunderType;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ImprovementOnRemove;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0xc8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0xd8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0xe8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_YieldFromAppeal;  // 0xf8
    bool m_AdjacentSeaResource;  // 0x108
    bool m_AdjacentToLand;  // 0x108
    bool m_BarbarianCamp;  // 0x108
    bool m_Buildable;  // 0x108
    bool m_BuildInLine;  // 0x108
    bool m_BuildOnFrontier;  // 0x108
    bool m_CanBuildOutsideTerritory;  // 0x108
    bool m_Capturable;  // 0x108
    bool m_Coast;  // 0x109
    bool m_EnforceTerrain;  // 0x109
    bool m_Goody;  // 0x109
    bool m_GoodyNotify;  // 0x109
    bool m_NoAdjacentSpecialtyDistrict;  // 0x109
    bool m_OnePerCity;  // 0x109
    bool m_OnlyOpenBorders;  // 0x109
    bool m_Removable;  // 0x109
    bool m_RemoveOnEntry;  // 0x10a
    bool m_RequiresAdjacentBonusOrLuxury;  // 0x10a
    bool m_RequiresAdjacentLuxury;  // 0x10a
    bool m_SameAdjacentValid;  // 0x10a
    bool m_Workable;  // 0x10a
    GameCore::Definition::Improvement_AdjacencyReferenceCollection m_AdjacencyYieldChanges;  // 0x110
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_BonusYieldChanges;  // 0x128
    GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection m_InvalidAdjacentFeature;  // 0x140
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x158
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x160
    GameCore::Definition::Improvement_TourismReferenceCollection m_TourismCollection;  // 0x168
    const GameCore::Definition::Trait * m_TraitReference;  // 0x180
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection m_ValidAdjacentResources;  // 0x188
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection m_ValidAdjacentTerrains;  // 0x1a0
    GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection m_ValidBuildUnits;  // 0x1b8
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;  // 0x1d0
    GameCore::Definition::Improvement_ValidResourceReferenceCollection m_ValidResources;  // 0x1e8
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // 0x200
    GameCore::Definition::Improvement_YieldChangeReferenceCollection m_YieldChanges;  // 0x218
    const GameCore::Definition::Yield * m_YieldFromAppealReference;  // 0x230
};

} // namespace xp2::GameCore::Definition
