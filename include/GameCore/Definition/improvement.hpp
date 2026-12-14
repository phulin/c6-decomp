#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement : public IProperties {
public:
    std::optional<std::string> m_Description{};
    std::string m_Domain{};
    std::string m_Icon{};
    std::optional<std::string> m_ImprovementOnRemove{};
    std::uint32_t m_ImprovementOnRemoveHash{};
    std::string m_PlunderType{};
    std::optional<std::string> m_TraitType{};
    std::optional<std::string> m_YieldFromAppeal{};

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_AirSlots{};
    std::int32_t m_Appeal{};
    std::int32_t m_DispersalGold{};
    std::int32_t m_Housing{};
    std::int32_t m_TilesRequired{};
    std::int32_t m_WeaponSlots{};
    std::optional<std::int32_t> m_GoodyRange{};
    std::optional<std::int32_t> m_TilesPerGoody{};
    bool m_BarbarianCamp{};
    bool m_Goody{};
    bool m_Removable{};
    bool m_RemoveOnEntry{};
    Improvement_TourismReferenceCollection m_TourismCollection{};

    // Linux XP2 RVA 0x2282070
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223a2e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dd8a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223a2f0
    void SetIsAdjacentSeaResource(bool adjacentSeaResource) { m_AdjacentSeaResource = adjacentSeaResource; }
    // Linux XP2 RVA 0x223a310
    void SetIsAdjacentToLand(bool adjacentToLand) { m_AdjacentToLand = adjacentToLand; }
    // Linux XP2 RVA 0x223a330
    void SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }
    // Linux XP2 RVA 0x223a340
    void SetAppeal(std::int32_t appeal) { m_Appeal = appeal; }
    // Linux XP2 RVA 0x223a350
    void SetIsBarbarianCamp(bool barbarianCamp) { m_BarbarianCamp = barbarianCamp; }
    // Linux XP2 RVA 0x223a370
    void SetIsBuildable(bool buildable) { m_Buildable = buildable; }
    // Linux XP2 RVA 0x223a390
    void SetIsBuildInLine(bool buildInLine) { m_BuildInLine = buildInLine; }
    // Linux XP2 RVA 0x223a3b0
    void SetIsBuildOnFrontier(bool buildOnFrontier) { m_BuildOnFrontier = buildOnFrontier; }
    // Linux XP2 RVA 0x223a3d0
    void SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) { m_CanBuildOutsideTerritory = canBuildOutsideTerritory; }
    // Linux XP2 RVA 0x223a3f0
    void SetIsCapturable(bool capturable) { m_Capturable = capturable; }
    // Linux XP2 RVA 0x223a410
    void SetIsCoast(bool coast) { m_Coast = coast; }
    // Linux XP2 RVA 0x223a430
    void SetDefenseModifier(std::int32_t defenseModifier) { m_DefenseModifier = defenseModifier; }
    // Linux XP2 RVA 0x223a440
    void SetDispersalGold(std::int32_t dispersalGold) { m_DispersalGold = dispersalGold; }
    // Linux XP2 RVA 0x223a450
    void SetIsEnforceTerrain(bool enforceTerrain) { m_EnforceTerrain = enforceTerrain; }
    // Linux XP2 RVA 0x223a470
    void SetIsGoody(bool goody) { m_Goody = goody; }
    // Linux XP2 RVA 0x223a490
    void SetIsGoodyNotify(bool goodyNotify) { m_GoodyNotify = goodyNotify; }
    // Linux XP2 RVA 0x223a4b0
    void SetGoodyRange(const std::optional<std::int32_t>& goodyRange) { m_GoodyRange = goodyRange; }
    // Linux XP2 RVA 0x223a4c0
    void SetGrantFortification(std::int32_t grantFortification) { m_GrantFortification = grantFortification; }
    // Linux XP2 RVA 0x223a4d0
    void SetHousing(std::int32_t housing) { m_Housing = housing; }
    // Linux XP2 RVA 0x223a4e0
    void SetMinimumAppeal(const std::optional<std::int32_t>& minimumAppeal) { m_MinimumAppeal = minimumAppeal; }
    // Linux XP2 RVA 0x223a4f0
    void SetMovementChange(std::int32_t movementChange) { m_MovementChange = movementChange; }
    // Linux XP2 RVA 0x223a500
    void SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) { m_NoAdjacentSpecialtyDistrict = noAdjacentSpecialtyDistrict; }
    // Linux XP2 RVA 0x223a520
    void SetIsOnePerCity(bool onePerCity) { m_OnePerCity = onePerCity; }
    // Linux XP2 RVA 0x223a540
    void SetIsOnlyOpenBorders(bool onlyOpenBorders) { m_OnlyOpenBorders = onlyOpenBorders; }
    // Linux XP2 RVA 0x223a560
    void SetPlunderAmount(std::int32_t plunderAmount) { m_PlunderAmount = plunderAmount; }
    // Linux XP2 RVA 0x223a570
    void SetReligiousUnitHealRate(std::int32_t religiousUnitHealRate) { m_ReligiousUnitHealRate = religiousUnitHealRate; }
    // Linux XP2 RVA 0x223a580
    void SetIsRemovable(bool removable) { m_Removable = removable; }
    // Linux XP2 RVA 0x223a5a0
    void SetIsRemoveOnEntry(bool removeOnEntry) { m_RemoveOnEntry = removeOnEntry; }
    // Linux XP2 RVA 0x223a5c0
    void SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) { m_RequiresAdjacentBonusOrLuxury = requiresAdjacentBonusOrLuxury; }
    // Linux XP2 RVA 0x223a5e0
    void SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) { m_RequiresAdjacentLuxury = requiresAdjacentLuxury; }
    // Linux XP2 RVA 0x223a600
    void SetRequiresRiver(std::int32_t requiresRiver) { m_RequiresRiver = requiresRiver; }
    // Linux XP2 RVA 0x223a610
    void SetIsSameAdjacentValid(bool sameAdjacentValid) { m_SameAdjacentValid = sameAdjacentValid; }
    // Linux XP2 RVA 0x223a630
    void SetTilesPerGoody(const std::optional<std::int32_t>& tilesPerGoody) { m_TilesPerGoody = tilesPerGoody; }
    // Linux XP2 RVA 0x223a640
    void SetTilesRequired(std::int32_t tilesRequired) { m_TilesRequired = tilesRequired; }
    // Linux XP2 RVA 0x223a650
    void SetValidAdjacentTerrainAmount(std::int32_t validAdjacentTerrainAmount) { m_ValidAdjacentTerrainAmount = validAdjacentTerrainAmount; }
    // Linux XP2 RVA 0x281fc20
    [[nodiscard]] std::int32_t GetWeaponSlots() const { return m_WeaponSlots; }
    // Linux XP2 RVA 0x223a660
    void SetWeaponSlots(std::int32_t weaponSlots) { m_WeaponSlots = weaponSlots; }
    // Linux XP2 RVA 0x223a670
    void SetIsWorkable(bool workable) { m_Workable = workable; }
    // Linux XP2 RVA 0x223a690
    void SetYieldFromAppealPercent(std::int32_t yieldFromAppealPercent) { m_YieldFromAppealPercent = yieldFromAppealPercent; }
    // Linux XP2 RVA 0x2296f70
    void SetAdjacencyYieldChanges(Improvement_AdjacencyReferenceCollection&& adjacencyYieldChanges) { m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges); }
    // Linux XP2 RVA 0x22972f0
    void SetBonusYieldChanges(Improvement_BonusYieldChangeReferenceCollection&& bonusYieldChanges) { m_BonusYieldChanges = std::move(bonusYieldChanges); }
    // Linux XP2 RVA 0x2297670
    void SetInvalidAdjacentFeature(Improvement_InvalidAdjacentFeatureReferenceCollection&& invalidAdjacentFeature) { m_InvalidAdjacentFeature = std::move(invalidAdjacentFeature); }
    // Linux XP2 RVA 0x2297730
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2297760
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x21d5e30
    [[nodiscard]] const Improvement_TourismReferenceCollection& GetTourismCollection() const { return m_TourismCollection; }
    // Linux XP2 RVA 0x2297790
    void SetTourismCollection(Improvement_TourismReferenceCollection&& tourismCollection) { m_TourismCollection = std::move(tourismCollection); }
    // Linux XP2 RVA 0x22977c0
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }
    // Linux XP2 RVA 0x2297ab0
    void SetValidAdjacentResources(Improvement_ValidAdjacentResourceReferenceCollection&& validAdjacentResources) { m_ValidAdjacentResources = std::move(validAdjacentResources); }
    // Linux XP2 RVA 0x2297e30
    void SetValidAdjacentTerrains(Improvement_ValidAdjacentTerrainReferenceCollection&& validAdjacentTerrains) { m_ValidAdjacentTerrains = std::move(validAdjacentTerrains); }
    // Linux XP2 RVA 0x22981b0
    void SetValidBuildUnits(Improvement_ValidBuildUnitReferenceCollection&& validBuildUnits) { m_ValidBuildUnits = std::move(validBuildUnits); }
    // Linux XP2 RVA 0x2298270
    void SetValidFeatures(FeatureReferenceCollection&& validFeatures) { m_ValidFeatures = std::move(validFeatures); }
    // Linux XP2 RVA 0x2298560
    void SetValidResources(Improvement_ValidResourceReferenceCollection&& validResources) { m_ValidResources = std::move(validResources); }
    // Linux XP2 RVA 0x2298620
    void SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }
    // Linux XP2 RVA 0x2298910
    void SetYieldChanges(Improvement_YieldChangeReferenceCollection&& yieldChanges) { m_YieldChanges = std::move(yieldChanges); }
    // Linux XP2 RVA 0x22989d0
    void SetYieldFromAppealReference(const Yield* yieldFromAppealReference) { m_YieldFromAppealReference = yieldFromAppealReference; }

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

    void SetDescription(const char * description);
    void SetDomain(const char * domain);
    void SetIcon(const char * icon);
    void SetImprovementOnRemove(const char * improvementOnRemove);
    void SetImprovementType(const char * improvementType);
    void SetName(const char * name);
    void SetPlunderType(const char * plunderType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetTraitType(const char * traitType);
    void SetYieldFromAppeal(const char * yieldFromAppeal);
    // XP2 declaration 0x223a0a0
    static void Construct();
    // XP2 declaration 0x227d350
    // XP2 declaration 0x227d480
    void Destruct();
    // XP2 declaration 0x231ca30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
