#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21127d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21d5920
    const GameCore::Definition::District_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x21d5a50
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x21f4860
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x21f48d0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x21f4910
    void SetDescription(const char * description);
    // XP2 declaration 0x21f4980
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f49c0
    void SetMilitaryDomain(const char * militaryDomain);
    // XP2 declaration 0x21f4a00
    void SetName(const char * name);
    // XP2 declaration 0x21f4a20
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x21f4a60
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21f4ad0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21f4b40
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x222e470
    static void Construct();
    // XP2 declaration 0x222e6c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222e6d0
    void SetIsAdjacentToLand(bool adjacentToLand);
    // XP2 declaration 0x222e6f0
    void SetAirSlots(int32_t airSlots);
    // XP2 declaration 0x222e700
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x222e720
    void SetAppeal(int32_t appeal);
    // XP2 declaration 0x222e730
    void SetIsAqueduct(bool aqueduct);
    // XP2 declaration 0x222e750
    void SetIsCanAttack(bool canAttack);
    // XP2 declaration 0x222e770
    void SetIsCaptureRemovesBuildings(bool captureRemovesBuildings);
    // XP2 declaration 0x222e790
    void SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses);
    // XP2 declaration 0x222e7b0
    void SetIsCaptureRemovesDistrict(bool captureRemovesDistrict);
    // XP2 declaration 0x222e7d0
    // DWARF: void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    void SetCitizenSlots(const ::xp2::Type<"GameCore::Optional<int>"> & citizenSlots);
    // XP2 declaration 0x222e7e0
    void SetIsCityCenter(bool cityCenter);
    // XP2 declaration 0x222e800
    void SetCityStrengthModifier(int32_t cityStrengthModifier);
    // XP2 declaration 0x222e810
    void SetIsCoast(bool coast);
    // XP2 declaration 0x222e830
    void SetCost(int32_t cost);
    // XP2 declaration 0x222e840
    void SetCostProgressionParam1(int32_t costProgressionParam1);
    // XP2 declaration 0x222e850
    void SetEntertainment(int32_t entertainment);
    // XP2 declaration 0x222e860
    void SetIsFreeEmbark(bool freeEmbark);
    // XP2 declaration 0x222e880
    // DWARF: void SetHitPoints(const GameCore::Optional<int> & hitPoints);
    void SetHitPoints(const ::xp2::Type<"GameCore::Optional<int>"> & hitPoints);
    // XP2 declaration 0x222e890
    void SetHousing(int32_t housing);
    // XP2 declaration 0x222e8a0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x222e8c0
    void SetMaintenance(int32_t maintenance);
    // XP2 declaration 0x222e8d0
    void SetMaxPerPlayer(float maxPerPlayer);
    // XP2 declaration 0x222e8e0
    void SetIsNoAdjacentCity(bool noAdjacentCity);
    // XP2 declaration 0x222e900
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x222e920
    void SetPlunderAmount(int32_t plunderAmount);
    // XP2 declaration 0x222e930
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x222e950
    void SetIsRequiresPopulation(bool requiresPopulation);
    // XP2 declaration 0x222e970
    void SetIsTradeEmbark(bool tradeEmbark);
    // XP2 declaration 0x222e990
    void SetTravelTime(int32_t travelTime);
    // XP2 declaration 0x222e9a0
    // DWARF: void SetIsZOC(const GameCore::Optional<bool> & zOC);
    void SetIsZOC(const ::xp2::Type<"GameCore::Optional<bool>"> & zOC);
    // XP2 declaration 0x227ad20
    // XP2 declaration 0x227ae70
    void Destruct();
    // XP2 declaration 0x228d4d0
    void SetAdjacencyAppealYieldChanges(GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
    // XP2 declaration 0x228d850
    void SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x228dbd0
    void SetAppealHousingChangeReference(GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
    // XP2 declaration 0x228dc90
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x228df80
    void SetCitizenGreatPersonPointsReference(GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
    // XP2 declaration 0x228e300
    void SetCitizenYieldChangesReference(GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x228e680
    void SetExclusionReference(GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
    // XP2 declaration 0x228ea00
    void SetGreatPersonPointsReference(GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x228ed80
    void SetMutuallyExclusiveDistrictReference(GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x228ee40
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x228ee70
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x228f100
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x228f480
    void SetReplacedByCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x228f540
    void SetReplacesCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x228f570
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    // XP2 declaration 0x228f5a0
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    // XP2 declaration 0x228f890
    void SetTradeRouteYieldChanges(GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x228f950
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x228f980
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x22c2b60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ba30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x26f91a0
    // DWARF: GameCore::Optional<bool> IsZOC() const;
    ::xp2::Type<"GameCore::Optional<bool>"> IsZOC() const;
    // XP2 declaration 0x284bfb0
    const char * GetName() const;
    // XP2 declaration 0x2a81250
    const char * GetPrereqCivic() const;
};
}
