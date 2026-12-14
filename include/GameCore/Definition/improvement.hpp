#pragma once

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

};
}
