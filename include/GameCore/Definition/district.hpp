#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District : public IProperties {
    std::int32_t m_DatabaseRowId{};

public:
    std::int32_t m_Appeal{};
    std::int32_t m_TravelTime{};
    bool m_CanAttack{};
    std::optional<bool> m_ZOC{};
    District_CitizenGreatPersonPointReferenceCollection m_CitizenGreatPersonPointsReference{};
    District_GreatPersonPointReferenceCollection m_GreatPersonPointsReference{};
    ProjectReferenceCollection m_ProjectCollection{};
    StartingBuildingReferenceCollection m_StartingBuildingCollection{};
    District_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges{};

    // Linux XP2 RVA 0x22c2b60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222e6d0
    void SetIsAdjacentToLand(bool adjacentToLand) { m_AdjacentToLand = adjacentToLand; }
    // Linux XP2 RVA 0x222e6f0
    void SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }
    // Linux XP2 RVA 0x222e700
    void SetIsAllowsHolyCity(bool allowsHolyCity) { m_AllowsHolyCity = allowsHolyCity; }
    // Linux XP2 RVA 0x222e720
    void SetAppeal(std::int32_t appeal) { m_Appeal = appeal; }
    // Linux XP2 RVA 0x222e730
    void SetIsAqueduct(bool aqueduct) { m_Aqueduct = aqueduct; }
    // Linux XP2 RVA 0x222e750
    void SetIsCanAttack(bool canAttack) { m_CanAttack = canAttack; }
    // Linux XP2 RVA 0x222e770
    void SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) { m_CaptureRemovesBuildings = captureRemovesBuildings; }
    // Linux XP2 RVA 0x222e790
    void SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) { m_CaptureRemovesCityDefenses = captureRemovesCityDefenses; }
    // Linux XP2 RVA 0x222e7b0
    void SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) { m_CaptureRemovesDistrict = captureRemovesDistrict; }
    // Linux XP2 RVA 0x222e7d0
    void SetCitizenSlots(const std::optional<std::int32_t>& citizenSlots) { m_CitizenSlots = citizenSlots; }
    // Linux XP2 RVA 0x222e7e0
    void SetIsCityCenter(bool cityCenter) { m_CityCenter = cityCenter; }
    // Linux XP2 RVA 0x222e800
    void SetCityStrengthModifier(std::int32_t cityStrengthModifier) { m_CityStrengthModifier = cityStrengthModifier; }
    // Linux XP2 RVA 0x222e810
    void SetIsCoast(bool coast) { m_Coast = coast; }
    // Linux XP2 RVA 0x222e830
    void SetCost(std::int32_t cost) { m_Cost = cost; }
    // Linux XP2 RVA 0x222e840
    void SetCostProgressionParam1(std::int32_t costProgressionParam1) { m_CostProgressionParam1 = costProgressionParam1; }
    // Linux XP2 RVA 0x222e850
    void SetEntertainment(std::int32_t entertainment) { m_Entertainment = entertainment; }
    // Linux XP2 RVA 0x222e860
    void SetIsFreeEmbark(bool freeEmbark) { m_FreeEmbark = freeEmbark; }
    // Linux XP2 RVA 0x222e880
    void SetHitPoints(const std::optional<std::int32_t>& hitPoints) { m_HitPoints = hitPoints; }
    // Linux XP2 RVA 0x222e890
    void SetHousing(std::int32_t housing) { m_Housing = housing; }
    // Linux XP2 RVA 0x222e8a0
    void SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }
    // Linux XP2 RVA 0x222e8c0
    void SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }
    // Linux XP2 RVA 0x222e8d0
    void SetMaxPerPlayer(float maxPerPlayer) { m_MaxPerPlayer = maxPerPlayer; }
    // Linux XP2 RVA 0x222e8e0
    void SetIsNoAdjacentCity(bool noAdjacentCity) { m_NoAdjacentCity = noAdjacentCity; }
    // Linux XP2 RVA 0x222e900
    void SetIsOnePerCity(bool onePerCity) { m_OnePerCity = onePerCity; }
    // Linux XP2 RVA 0x222e920
    void SetPlunderAmount(std::int32_t plunderAmount) { m_PlunderAmount = plunderAmount; }
    // Linux XP2 RVA 0x222e930
    void SetIsRequiresPlacement(bool requiresPlacement) { m_RequiresPlacement = requiresPlacement; }
    // Linux XP2 RVA 0x222e950
    void SetIsRequiresPopulation(bool requiresPopulation) { m_RequiresPopulation = requiresPopulation; }
    // Linux XP2 RVA 0x222e970
    void SetIsTradeEmbark(bool tradeEmbark) { m_TradeEmbark = tradeEmbark; }
    // Linux XP2 RVA 0x222e990
    void SetTravelTime(std::int32_t travelTime) { m_TravelTime = travelTime; }
    // Linux XP2 RVA 0x26f91a0
    [[nodiscard]] std::optional<bool> IsZOC() const { return m_ZOC; }
    // Linux XP2 RVA 0x222e9a0
    void SetIsZOC(const std::optional<bool>& zOC) { m_ZOC = zOC; }
    // Linux XP2 RVA 0x228d4d0
    void SetAdjacencyAppealYieldChanges(Adjacent_AppealYieldChangeReferenceCollection&& adjacencyAppealYieldChanges) { m_AdjacencyAppealYieldChanges = std::move(adjacencyAppealYieldChanges); }
    // Linux XP2 RVA 0x228dbd0
    void SetAppealHousingChangeReference(AppealHousingChangeReferenceCollection&& appealHousingChangeReference) { m_AppealHousingChangeReference = std::move(appealHousingChangeReference); }
    // Linux XP2 RVA 0x228dc90
    void SetBuildingCollectionReference(BuildingReferenceCollection&& buildingCollectionReference) { m_BuildingCollectionReference = std::move(buildingCollectionReference); }
    // Linux XP2 RVA 0x228df80
    void SetCitizenGreatPersonPointsReference(District_CitizenGreatPersonPointReferenceCollection&& citizenGreatPersonPointsReference) { m_CitizenGreatPersonPointsReference = std::move(citizenGreatPersonPointsReference); }
    // Linux XP2 RVA 0x228e300
    void SetCitizenYieldChangesReference(District_CitizenYieldChangeReferenceCollection&& citizenYieldChangesReference) { m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference); }
    // Linux XP2 RVA 0x228e680
    void SetExclusionReference(ExcludedDistrictReferenceCollection&& exclusionReference) { m_ExclusionReference = std::move(exclusionReference); }
    // Linux XP2 RVA 0x21d5920
    [[nodiscard]] const District_GreatPersonPointReferenceCollection& GetGreatPersonPointsReference() const { return m_GreatPersonPointsReference; }
    // Linux XP2 RVA 0x228ea00
    void SetGreatPersonPointsReference(District_GreatPersonPointReferenceCollection&& greatPersonPointsReference) { m_GreatPersonPointsReference = std::move(greatPersonPointsReference); }
    // Linux XP2 RVA 0x228ed80
    void SetMutuallyExclusiveDistrictReference(MutuallyExclusiveDistrictReferenceCollection&& mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = std::move(mutuallyExclusiveDistrictReference); }
    // Linux XP2 RVA 0x228ee40
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x228ee70
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x21d5a50
    [[nodiscard]] const ProjectReferenceCollection& GetProjectCollection() const { return m_ProjectCollection; }
    // Linux XP2 RVA 0x228f100
    void SetProjectCollection(ProjectReferenceCollection&& projectCollection) { m_ProjectCollection = std::move(projectCollection); }
    // Linux XP2 RVA 0x228f480
    void SetReplacedByCollection(DistrictReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }
    // Linux XP2 RVA 0x228f540
    void SetReplacesCollection(DistrictReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }
    // Linux XP2 RVA 0x228f570
    void SetRequiredFeatures(FeatureReferenceCollection&& requiredFeatures) { m_RequiredFeatures = std::move(requiredFeatures); }
    // Linux XP2 RVA 0x228f5a0
    void SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }
    // Linux XP2 RVA 0x228f890
    void SetTradeRouteYieldChanges(District_TradeRouteYieldReferenceCollection&& tradeRouteYieldChanges) { m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges); }
    // Linux XP2 RVA 0x228f950
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }
    // Linux XP2 RVA 0x228f980
    void SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }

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
    int32_t GetDatabaseRowId() const;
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
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227ad20
    // XP2 declaration 0x227ae70
    void Destruct();
    void SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x231ba30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x284bfb0
    const char * GetName() const;
    // XP2 declaration 0x2a81250
    const char * GetPrereqCivic() const;
};
}
