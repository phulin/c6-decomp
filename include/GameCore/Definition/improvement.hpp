#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement : public IProperties {
public:
    bool m_AdjacentSeaResource{};

    // Linux XP2 RVA 0x2a3e1e0
    [[nodiscard]] bool IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }

    std::optional<std::int32_t> m_MinimumAppeal{};
    std::string m_ImprovementType{};
    std::string m_Name{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    bool m_CanBuildOutsideTerritory{};
    bool m_Capturable{};
    bool m_BuildOnFrontier{};
    bool m_BuildInLine{};
    bool m_AdjacentToLand{};
    bool m_Buildable{};
    bool m_OnePerCity{};
    bool m_OnlyOpenBorders{};
    bool m_Coast{};
    bool m_NoAdjacentSpecialtyDistrict{};
    bool m_EnforceTerrain{};
    bool m_GoodyNotify{};
    bool m_Workable{};
    bool m_SameAdjacentValid{};
    bool m_RequiresAdjacentBonusOrLuxury{};
    bool m_RequiresAdjacentLuxury{};
    DefinitionReferenceCollection<Improvement_Adjacency> m_AdjacencyYieldChanges{};
    DefinitionReferenceCollection<Improvement_BonusYieldChange> m_BonusYieldChanges{};
    DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature> m_InvalidAdjacentFeature{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<Improvement_ValidAdjacentResource> m_ValidAdjacentResources{};
    DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain> m_ValidAdjacentTerrains{};
    DefinitionReferenceCollection<Improvement_ValidBuildUnit> m_ValidBuildUnits{};
    DefinitionReferenceCollection<Feature> m_ValidFeatures{};
    DefinitionReferenceCollection<Improvement_ValidResource> m_ValidResources{};
    DefinitionReferenceCollection<Terrain> m_ValidTerrains{};
    DefinitionReferenceCollection<Improvement_YieldChange> m_YieldChanges{};
    const Yield* m_YieldFromAppealReference{};

    // Linux XP2 RVA 0x21d5dc0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_Adjacency>& GetAdjacencyYieldChanges() const { return m_AdjacencyYieldChanges; }
    // Linux XP2 RVA 0x2a414c0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_BonusYieldChange>& GetBonusYieldChanges() const { return m_BonusYieldChanges; }
    // Linux XP2 RVA 0x20f3fc0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }
    // Linux XP2 RVA 0x2a3e0a0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature>& GetInvalidAdjacentFeature() const { return m_InvalidAdjacentFeature; }
    // Linux XP2 RVA 0x2a3e020
    [[nodiscard]] std::optional<std::int32_t> GetMinimumAppeal() const { return m_MinimumAppeal; }
    // Linux XP2 RVA 0x242fe60
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2a81220
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2630
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x26d1580
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2620
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x29f24d0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x20e2c30
    [[nodiscard]] const char* GetTypeName() const { return m_ImprovementType.c_str(); }
    // Linux XP2 RVA 0x2a3e1c0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidAdjacentResource>& GetValidAdjacentResources() const { return m_ValidAdjacentResources; }
    // Linux XP2 RVA 0x2a3e080
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain>& GetValidAdjacentTerrains() const { return m_ValidAdjacentTerrains; }
    // Linux XP2 RVA 0x21d5ea0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidBuildUnit>& GetValidBuildUnits() const { return m_ValidBuildUnits; }
    // Linux XP2 RVA 0x21d5fa0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetValidFeatures() const { return m_ValidFeatures; }
    // Linux XP2 RVA 0x21d5f40
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidResource>& GetValidResources() const { return m_ValidResources; }
    // Linux XP2 RVA 0x2a3e0d0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& GetValidTerrains() const { return m_ValidTerrains; }
    // Linux XP2 RVA 0x21d5d70
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_YieldChange>& GetYieldChanges() const { return m_YieldChanges; }
    // Linux XP2 RVA 0x21d5e10
    [[nodiscard]] const Yield* GetYieldFromAppealReference() const { return m_YieldFromAppealReference; }
    // Linux XP2 RVA 0x2a3e070
    [[nodiscard]] bool IsAdjacentToLand() const { return m_AdjacentToLand; }
    // Linux XP2 RVA 0x2a3dff0
    [[nodiscard]] bool IsBuildInLine() const { return m_BuildInLine; }
    // Linux XP2 RVA 0x2a3dfe0
    [[nodiscard]] bool IsBuildOnFrontier() const { return m_BuildOnFrontier; }
    // Linux XP2 RVA 0x2a3e110
    [[nodiscard]] bool IsBuildable() const { return m_Buildable; }
    // Linux XP2 RVA 0x26d4490
    [[nodiscard]] bool IsCanBuildOutsideTerritory() const { return m_CanBuildOutsideTerritory; }
    // Linux XP2 RVA 0x2882f10
    [[nodiscard]] bool IsCapturable() const { return m_Capturable; }
    // Linux XP2 RVA 0x2a3e040
    [[nodiscard]] bool IsCoast() const { return m_Coast; }
    // Linux XP2 RVA 0x2a3e0c0
    [[nodiscard]] bool IsEnforceTerrain() const { return m_EnforceTerrain; }
    // Linux XP2 RVA 0x2bcae50
    [[nodiscard]] bool IsGoodyNotify() const { return m_GoodyNotify; }
    // Linux XP2 RVA 0x2a3e050
    [[nodiscard]] bool IsNoAdjacentSpecialtyDistrict() const { return m_NoAdjacentSpecialtyDistrict; }
    // Linux XP2 RVA 0x2882f00
    [[nodiscard]] bool IsOnePerCity() const { return m_OnePerCity; }
    // Linux XP2 RVA 0x2a3dfd0
    [[nodiscard]] bool IsOnlyOpenBorders() const { return m_OnlyOpenBorders; }
    // Linux XP2 RVA 0x2a3e1f0
    [[nodiscard]] bool IsRequiresAdjacentBonusOrLuxury() const { return m_RequiresAdjacentBonusOrLuxury; }
    // Linux XP2 RVA 0x2a3e200
    [[nodiscard]] bool IsRequiresAdjacentLuxury() const { return m_RequiresAdjacentLuxury; }
    // Linux XP2 RVA 0x2a3dfc0
    [[nodiscard]] bool IsSameAdjacentValid() const { return m_SameAdjacentValid; }
    // Linux XP2 RVA 0x2870f90
    [[nodiscard]] bool IsWorkable() const { return m_Workable; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DomainHash{};
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_PlunderTypeHash{};
    std::uint32_t m_YieldFromAppealHash{};
    std::int32_t m_DefenseModifier{};
    std::int32_t m_GrantFortification{};
    std::int32_t m_MovementChange{};
    std::int32_t m_PlunderAmount{};
    std::int32_t m_ReligiousUnitHealRate{};
    std::int32_t m_RequiresRiver{};
    std::int32_t m_ValidAdjacentTerrainAmount{};
    std::int32_t m_YieldFromAppealPercent{};

    // Linux XP2 RVA 0x1fccd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21d5e80
    [[nodiscard]] std::int32_t GetDefenseModifier() const { return m_DefenseModifier; }
    // Linux XP2 RVA 0x2a3e060
    [[nodiscard]] std::uint32_t GetDomainHash() const { return m_DomainHash; }
    // Linux XP2 RVA 0x21d5e90
    [[nodiscard]] std::int32_t GetGrantFortification() const { return m_GrantFortification; }
    // Linux XP2 RVA 0x1fe5b50
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2bcad80
    [[nodiscard]] std::int32_t GetMovementChange() const { return m_MovementChange; }
    // Linux XP2 RVA 0x20e09a0
    [[nodiscard]] std::int32_t GetPlunderAmount() const { return m_PlunderAmount; }
    // Linux XP2 RVA 0x28e0b50
    [[nodiscard]] std::uint32_t GetPlunderTypeHash() const { return m_PlunderTypeHash; }
    // Linux XP2 RVA 0x2bf5620
    [[nodiscard]] std::int32_t GetReligiousUnitHealRate() const { return m_ReligiousUnitHealRate; }
    // Linux XP2 RVA 0x2a3e010
    [[nodiscard]] std::int32_t GetRequiresRiver() const { return m_RequiresRiver; }
    // Linux XP2 RVA 0x1ffbfc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2a3e470
    [[nodiscard]] std::int32_t GetValidAdjacentTerrainAmount() const { return m_ValidAdjacentTerrainAmount; }
    // Linux XP2 RVA 0x2bf6a60
    [[nodiscard]] std::uint32_t GetYieldFromAppealHash() const { return m_YieldFromAppealHash; }
    // Linux XP2 RVA 0x21d5e20
    [[nodiscard]] std::int32_t GetYieldFromAppealPercent() const { return m_YieldFromAppealPercent; }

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
    static void Construct();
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
    void SetGoodyRange(const ::xp2::Type<"GameCore::Optional<int>"> & goodyRange);
    // XP2 declaration 0x223a4c0
    void SetGrantFortification(int32_t grantFortification);
    // XP2 declaration 0x223a4d0
    void SetHousing(int32_t housing);
    // XP2 declaration 0x223a4e0
    // DWARF: void SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal);
    void SetMinimumAppeal(const ::xp2::Type<"GameCore::Optional<int>"> & minimumAppeal);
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
    void SetTilesPerGoody(const ::xp2::Type<"GameCore::Optional<int>"> & tilesPerGoody);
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
    void Destruct();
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
};
}
