#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building : public IProperties {
public:
    std::optional<bool> m_Coast{};
    bool m_AdjacentCapital{};
    std::optional<bool> m_UnlocksGovernmentPolicy{};

    // Linux XP2 RVA 0x2a3e340
    [[nodiscard]] std::optional<bool> IsCoast() const { return m_Coast; }
    // Linux XP2 RVA 0x2a3e3b0
    [[nodiscard]] bool IsAdjacentCapital() const { return m_AdjacentCapital; }
    // Linux XP2 RVA 0x2a81050
    [[nodiscard]] std::optional<bool> IsUnlocksGovernmentPolicy() const { return m_UnlocksGovernmentPolicy; }

    std::optional<std::int32_t> m_CitizenSlots{};
    std::optional<std::int32_t> m_OuterDefenseHitPoints{};
    std::string m_BuildingType{};
    std::string m_Name{};
    std::string m_ObsoleteEra{};
    std::optional<std::string> m_CityAdjacentTerrain{};
    std::optional<std::string> m_GovernmentTierRequirement{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqDistrict{};
    std::optional<std::string> m_PrereqTech{};
    bool m_IsWonder{};
    bool m_EnabledByReligion{};
    bool m_InternalOnly{};
    bool m_Capital{};
    bool m_AllowsHolyCity{};
    bool m_MustBeAdjacentLand{};
    bool m_AdjacentToMountain{};
    bool m_RequiresPlacement{};
    bool m_RequiresAdjacentRiver{};
    bool m_RequiresReligion{};
    bool m_RequiresRiver{};
    bool m_MustBeLake{};
    bool m_MustNotBeLake{};
    const District* m_AdjacentDistrictReference{};
    const Improvement* m_AdjacentImprovementReference{};
    const Resource* m_AdjacentResourceReference{};
    DefinitionReferenceCollection<Building_CitizenYieldChange> m_CitizenYieldChangesReference{};
    const Terrain* m_CityAdjacentTerrainReference{};
    DefinitionReferenceCollection<Building_GreatWork> m_GreatWorkCollection{};
    DefinitionReferenceCollection<MutuallyExclusiveBuilding> m_MutuallyExclusiveBuildingReference{};
    DefinitionReferenceCollection<Building> m_PrereqBuildingCollection{};
    const Civic* m_PrereqCivicReference{};
    const District* m_PrereqDistrictReference{};
    const Technology* m_PrereqTechReference{};
    DefinitionReferenceCollection<BuildingReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<BuildingReplace> m_ReplacesCollection{};
    DefinitionReferenceCollection<Feature> m_RequiredFeatures{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<Feature> m_ValidFeatures{};
    DefinitionReferenceCollection<Terrain> m_ValidTerrains{};
    DefinitionReferenceCollection<Building_YieldChange> m_YieldChanges{};
    DefinitionReferenceCollection<Building_YieldDistrictCopy> m_YieldDistrictCopyReference{};

    // Linux XP2 RVA 0x1fe2ae0
    [[nodiscard]] const District* GetAdjacentDistrictReference() const { return m_AdjacentDistrictReference; }
    // Linux XP2 RVA 0x2a3e3c0
    [[nodiscard]] const Improvement* GetAdjacentImprovementReference() const { return m_AdjacentImprovementReference; }
    // Linux XP2 RVA 0x2a3e400
    [[nodiscard]] const Resource* GetAdjacentResourceReference() const { return m_AdjacentResourceReference; }
    // Linux XP2 RVA 0x1fe4af0
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType.c_str(); }
    // Linux XP2 RVA 0x2871030
    [[nodiscard]] std::optional<std::int32_t> GetCitizenSlots() const { return m_CitizenSlots; }
    // Linux XP2 RVA 0x2bf6960
    [[nodiscard]] const DefinitionReferenceCollection<Building_CitizenYieldChange>& GetCitizenYieldChangesReference() const { return m_CitizenYieldChangesReference; }
    // Linux XP2 RVA 0x285fbb0
    [[nodiscard]] const char* GetCityAdjacentTerrain() const { return m_CityAdjacentTerrain ? m_CityAdjacentTerrain->c_str() : nullptr; }
    // Linux XP2 RVA 0x285fbe0
    [[nodiscard]] const Terrain* GetCityAdjacentTerrainReference() const { return m_CityAdjacentTerrainReference; }
    // Linux XP2 RVA 0x285fc20
    [[nodiscard]] const char* GetGovernmentTierRequirement() const { return m_GovernmentTierRequirement ? m_GovernmentTierRequirement->c_str() : nullptr; }
    // Linux XP2 RVA 0x2059730
    [[nodiscard]] const DefinitionReferenceCollection<Building_GreatWork>& GetGreatWorkCollection() const { return m_GreatWorkCollection; }
    // Linux XP2 RVA 0x1fe52f0
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveBuilding>& GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }
    // Linux XP2 RVA 0x21e3a90
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2b2c500
    [[nodiscard]] const char* GetObsoleteEra() const { return m_ObsoleteEra.c_str(); }
    // Linux XP2 RVA 0x21d52c0
    [[nodiscard]] std::optional<std::int32_t> GetOuterDefenseHitPoints() const { return m_OuterDefenseHitPoints; }
    // Linux XP2 RVA 0x1fe2ab0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetPrereqBuildingCollection() const { return m_PrereqBuildingCollection; }
    // Linux XP2 RVA 0x2423c50
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe26f0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x241fe60
    [[nodiscard]] const char* GetPrereqDistrict() const { return m_PrereqDistrict ? m_PrereqDistrict->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2aa0
    [[nodiscard]] const District* GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }
    // Linux XP2 RVA 0x2423c80
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe26e0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x26ac1b0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& GetReplacedByCollection() const { return m_ReplacedByCollection; }
    // Linux XP2 RVA 0x26ac1f0
    [[nodiscard]] const DefinitionReferenceCollection<BuildingReplace>& GetReplacesCollection() const { return m_ReplacesCollection; }
    // Linux XP2 RVA 0x2a3e3d0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetRequiredFeatures() const { return m_RequiredFeatures; }
    // Linux XP2 RVA 0x29ef7a0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x20e2be0
    [[nodiscard]] const char* GetTypeName() const { return m_BuildingType.c_str(); }
    // Linux XP2 RVA 0x21d54b0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetValidFeatures() const { return m_ValidFeatures; }
    // Linux XP2 RVA 0x2a3e3e0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& GetValidTerrains() const { return m_ValidTerrains; }
    // Linux XP2 RVA 0x20dd980
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldChange>& GetYieldChanges() const { return m_YieldChanges; }
    // Linux XP2 RVA 0x2869a40
    [[nodiscard]] const DefinitionReferenceCollection<Building_YieldDistrictCopy>& GetYieldDistrictCopyReference() const { return m_YieldDistrictCopyReference; }
    // Linux XP2 RVA 0x2a3e3a0
    [[nodiscard]] bool IsAdjacentToMountain() const { return m_AdjacentToMountain; }
    // Linux XP2 RVA 0x28c52f0
    [[nodiscard]] bool IsAllowsHolyCity() const { return m_AllowsHolyCity; }
    // Linux XP2 RVA 0x285fb70
    [[nodiscard]] bool IsCapital() const { return m_Capital; }
    // Linux XP2 RVA 0x21e3a80
    [[nodiscard]] bool IsEnabledByReligion() const { return m_EnabledByReligion; }
    // Linux XP2 RVA 0x285fb60
    [[nodiscard]] bool IsInternalOnly() const { return m_InternalOnly; }
    // Linux XP2 RVA 0x1fe2990
    [[nodiscard]] bool IsIsWonder() const { return m_IsWonder; }
    // Linux XP2 RVA 0x2a3e380
    [[nodiscard]] bool IsMustBeAdjacentLand() const { return m_MustBeAdjacentLand; }
    // Linux XP2 RVA 0x2a3e370
    [[nodiscard]] bool IsMustBeLake() const { return m_MustBeLake; }
    // Linux XP2 RVA 0x2a3e390
    [[nodiscard]] bool IsMustNotBeLake() const { return m_MustNotBeLake; }
    // Linux XP2 RVA 0x285fba0
    [[nodiscard]] bool IsRequiresAdjacentRiver() const { return m_RequiresAdjacentRiver; }
    // Linux XP2 RVA 0x1fe29a0
    [[nodiscard]] bool IsRequiresPlacement() const { return m_RequiresPlacement; }
    // Linux XP2 RVA 0x285fc10
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }
    // Linux XP2 RVA 0x2a3e330
    [[nodiscard]] bool IsRequiresRiver() const { return m_RequiresRiver; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_Cost{};
    std::int32_t m_DefenseModifier{};
    std::int32_t m_Entertainment{};
    std::int32_t m_GrantFortification{};
    std::int32_t m_Housing{};
    std::int32_t m_Maintenance{};
    std::int32_t m_MaxPlayerInstances{};
    std::int32_t m_MaxWorldInstances{};
    std::int32_t m_OuterDefenseStrength{};
    std::int32_t m_RegionalRange{};

    // Linux XP2 RVA 0x20a1260
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x1fccc60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2003800
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x1fe4c50
    [[nodiscard]] std::int32_t GetDefenseModifier() const { return m_DefenseModifier; }
    // Linux XP2 RVA 0x21d5370
    [[nodiscard]] std::int32_t GetEntertainment() const { return m_Entertainment; }
    // Linux XP2 RVA 0x2c439f0
    [[nodiscard]] std::int32_t GetGrantFortification() const { return m_GrantFortification; }
    // Linux XP2 RVA 0x21d5460
    [[nodiscard]] std::int32_t GetHousing() const { return m_Housing; }
    // Linux XP2 RVA 0x21d5360
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x1fe2ad0
    [[nodiscard]] std::int32_t GetMaxPlayerInstances() const { return m_MaxPlayerInstances; }
    // Linux XP2 RVA 0x1fe2ac0
    [[nodiscard]] std::int32_t GetMaxWorldInstances() const { return m_MaxWorldInstances; }
    // Linux XP2 RVA 0x1fe51b0
    [[nodiscard]] std::int32_t GetOuterDefenseStrength() const { return m_OuterDefenseStrength; }
    // Linux XP2 RVA 0x21d5380
    [[nodiscard]] std::int32_t GetRegionalRange() const { return m_RegionalRange; }
    // Linux XP2 RVA 0x1fe5b70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

};
}
