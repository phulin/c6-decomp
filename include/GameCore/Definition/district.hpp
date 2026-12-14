#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District : public IProperties {
public:
    bool m_AdjacentToLand{};

    // Linux XP2 RVA 0x2a3e280
    [[nodiscard]] bool IsAdjacentToLand() const { return m_AdjacentToLand; }

    std::optional<std::int32_t> m_CitizenSlots{};
    std::optional<std::int32_t> m_HitPoints{};
    float m_MaxPerPlayer{};
    std::string m_DistrictType{};
    std::string m_MilitaryDomain{};
    std::optional<std::string> m_PrereqTech{};
    bool m_CityCenter{};
    bool m_Aqueduct{};
    bool m_AllowsHolyCity{};
    bool m_CaptureRemovesDistrict{};
    bool m_CaptureRemovesBuildings{};
    bool m_CaptureRemovesCityDefenses{};
    bool m_OnePerCity{};
    bool m_InternalOnly{};
    bool m_RequiresPopulation{};
    bool m_Coast{};
    bool m_NoAdjacentCity{};
    bool m_RequiresPlacement{};
    bool m_FreeEmbark{};
    bool m_TradeEmbark{};
    DefinitionReferenceCollection<Adjacent_AppealYieldChange> m_AdjacencyAppealYieldChanges{};
    DefinitionReferenceCollection<District_Adjacency> m_AdjacencyYieldChanges{};
    DefinitionReferenceCollection<AppealHousingChange> m_AppealHousingChangeReference{};
    DefinitionReferenceCollection<Building> m_BuildingCollectionReference{};
    DefinitionReferenceCollection<District_CitizenYieldChange> m_CitizenYieldChangesReference{};
    DefinitionReferenceCollection<ExcludedDistrict> m_ExclusionReference{};
    DefinitionReferenceCollection<MutuallyExclusiveDistrict> m_MutuallyExclusiveDistrictReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    DefinitionReferenceCollection<DistrictReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<DistrictReplace> m_ReplacesCollection{};
    DefinitionReferenceCollection<Feature> m_RequiredFeatures{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<Terrain> m_ValidTerrains{};

    // Linux XP2 RVA 0x2bf6ae0
    [[nodiscard]] const DefinitionReferenceCollection<Adjacent_AppealYieldChange>& GetAdjacencyAppealYieldChanges() const { return m_AdjacencyAppealYieldChanges; }
    // Linux XP2 RVA 0x21d57f0
    [[nodiscard]] const DefinitionReferenceCollection<District_Adjacency>& GetAdjacencyYieldChanges() const { return m_AdjacencyYieldChanges; }
    // Linux XP2 RVA 0x288c6d0
    [[nodiscard]] const DefinitionReferenceCollection<AppealHousingChange>& GetAppealHousingChangeReference() const { return m_AppealHousingChangeReference; }
    // Linux XP2 RVA 0x20dd970
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetBuildingCollectionReference() const { return m_BuildingCollectionReference; }
    // Linux XP2 RVA 0x2870fa0
    [[nodiscard]] std::optional<std::int32_t> GetCitizenSlots() const { return m_CitizenSlots; }
    // Linux XP2 RVA 0x2bf6910
    [[nodiscard]] const DefinitionReferenceCollection<District_CitizenYieldChange>& GetCitizenYieldChangesReference() const { return m_CitizenYieldChangesReference; }
    // Linux XP2 RVA 0x200dcb0
    [[nodiscard]] const char* GetDistrictType() const { return m_DistrictType.c_str(); }
    // Linux XP2 RVA 0x2ae47f0
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedDistrict>& GetExclusionReference() const { return m_ExclusionReference; }
    // Linux XP2 RVA 0x1fe4c70
    [[nodiscard]] std::optional<std::int32_t> GetHitPoints() const { return m_HitPoints; }
    // Linux XP2 RVA 0x285fd10
    [[nodiscard]] float GetMaxPerPlayer() const { return m_MaxPerPlayer; }
    // Linux XP2 RVA 0x21d58f0
    [[nodiscard]] const char* GetMilitaryDomain() const { return m_MilitaryDomain.c_str(); }
    // Linux XP2 RVA 0x285fca0
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveDistrict>& GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }
    // Linux XP2 RVA 0x1fe2570
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2b8e800
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2550
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x20f3280
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& GetReplacedByCollection() const { return m_ReplacedByCollection; }
    // Linux XP2 RVA 0x20dd920
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& GetReplacesCollection() const { return m_ReplacesCollection; }
    // Linux XP2 RVA 0x21d5a90
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetRequiredFeatures() const { return m_RequiredFeatures; }
    // Linux XP2 RVA 0x20a0ff0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x20e2c10
    [[nodiscard]] const char* GetTypeName() const { return m_DistrictType.c_str(); }
    // Linux XP2 RVA 0x2a3e2a0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& GetValidTerrains() const { return m_ValidTerrains; }
    // Linux XP2 RVA 0x2883220
    [[nodiscard]] bool IsAllowsHolyCity() const { return m_AllowsHolyCity; }
    // Linux XP2 RVA 0x21d58d0
    [[nodiscard]] bool IsAqueduct() const { return m_Aqueduct; }
    // Linux XP2 RVA 0x28e1180
    [[nodiscard]] bool IsCaptureRemovesBuildings() const { return m_CaptureRemovesBuildings; }
    // Linux XP2 RVA 0x28e11a0
    [[nodiscard]] bool IsCaptureRemovesCityDefenses() const { return m_CaptureRemovesCityDefenses; }
    // Linux XP2 RVA 0x28bcf20
    [[nodiscard]] bool IsCaptureRemovesDistrict() const { return m_CaptureRemovesDistrict; }
    // Linux XP2 RVA 0x20a1000
    [[nodiscard]] bool IsCityCenter() const { return m_CityCenter; }
    // Linux XP2 RVA 0x21d5710
    [[nodiscard]] bool IsCoast() const { return m_Coast; }
    // Linux XP2 RVA 0x2beefb0
    [[nodiscard]] bool IsFreeEmbark() const { return m_FreeEmbark; }
    // Linux XP2 RVA 0x1fe2500
    [[nodiscard]] bool IsInternalOnly() const { return m_InternalOnly; }
    // Linux XP2 RVA 0x26ad830
    [[nodiscard]] bool IsNoAdjacentCity() const { return m_NoAdjacentCity; }
    // Linux XP2 RVA 0x1fe24f0
    [[nodiscard]] bool IsOnePerCity() const { return m_OnePerCity; }
    // Linux XP2 RVA 0x28601b0
    [[nodiscard]] bool IsRequiresPlacement() const { return m_RequiresPlacement; }
    // Linux XP2 RVA 0x1fe2af0
    [[nodiscard]] bool IsRequiresPopulation() const { return m_RequiresPopulation; }
    // Linux XP2 RVA 0x2c10d70
    [[nodiscard]] bool IsTradeEmbark() const { return m_TradeEmbark; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CostProgressionModelHash{};
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_MilitaryDomainHash{};
    std::uint32_t m_PlunderTypeHash{};
    std::int32_t m_AirSlots{};
    std::int32_t m_CityStrengthModifier{};
    std::int32_t m_Cost{};
    std::int32_t m_CostProgressionParam1{};
    std::int32_t m_Entertainment{};
    std::int32_t m_Housing{};
    std::int32_t m_Maintenance{};
    std::int32_t m_PlunderAmount{};

    // Linux XP2 RVA 0x2849be0
    [[nodiscard]] std::int32_t GetAirSlots() const { return m_AirSlots; }
    // Linux XP2 RVA 0x2921a80
    [[nodiscard]] std::int32_t GetCityStrengthModifier() const { return m_CityStrengthModifier; }
    // Linux XP2 RVA 0x1fcccf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2003810
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2ae42f0
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const { return m_CostProgressionModelHash; }
    // Linux XP2 RVA 0x2ae4300
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const { return m_CostProgressionParam1; }
    // Linux XP2 RVA 0x21d56f0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x284bfa0
    [[nodiscard]] std::int32_t GetEntertainment() const { return m_Entertainment; }
    // Linux XP2 RVA 0x21d5970
    [[nodiscard]] std::int32_t GetHousing() const { return m_Housing; }
    // Linux XP2 RVA 0x21d5910
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x200dd20
    [[nodiscard]] std::uint32_t GetMilitaryDomainHash() const { return m_MilitaryDomainHash; }
    // Linux XP2 RVA 0x20e08d0
    [[nodiscard]] std::int32_t GetPlunderAmount() const { return m_PlunderAmount; }
    // Linux XP2 RVA 0x28e0b40
    [[nodiscard]] std::uint32_t GetPlunderTypeHash() const { return m_PlunderTypeHash; }
    // Linux XP2 RVA 0x1fe5b80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DistrictTypeHash; }

};
}
