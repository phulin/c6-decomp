#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District : public IProperties {

public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CostProgressionModelHash{};
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_MilitaryDomainHash{};
    std::uint32_t m_PlunderTypeHash{};
    std::int32_t m_AirSlots{};
    std::int32_t m_Appeal{};
    std::int32_t m_CityStrengthModifier{};
    std::int32_t m_Cost{};
    std::int32_t m_CostProgressionParam1{};
    std::int32_t m_Entertainment{};
    std::int32_t m_Housing{};
    std::int32_t m_Maintenance{};
    std::int32_t m_PlunderAmount{};
    std::int32_t m_TravelTime{};
    std::optional<std::int32_t> m_CitizenSlots{};
    std::optional<std::int32_t> m_HitPoints{};
    float m_MaxPerPlayer{};
    std::string m_CostProgressionModel{};
    std::string m_DistrictType{};
    std::string m_MilitaryDomain{};
    std::string m_Name{};
    std::string m_PlunderType{};
    std::optional<std::string> m_AdvisorType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_TraitType{};
    bool m_AdjacentToLand{};
    bool m_AllowsHolyCity{};
    bool m_Aqueduct{};
    bool m_CanAttack{};
    bool m_CaptureRemovesBuildings{};
    bool m_CaptureRemovesCityDefenses{};
    bool m_CaptureRemovesDistrict{};
    bool m_CityCenter{};
    bool m_Coast{};
    bool m_FreeEmbark{};
    bool m_InternalOnly{};
    bool m_NoAdjacentCity{};
    bool m_OnePerCity{};
    bool m_RequiresPlacement{};
    bool m_RequiresPopulation{};
    bool m_TradeEmbark{};
    std::optional<bool> m_ZOC{};
    DefinitionReferenceCollection<Adjacent_AppealYieldChange> m_AdjacencyAppealYieldChanges{};
    DefinitionReferenceCollection<District_Adjacency> m_AdjacencyYieldChanges{};
    DefinitionReferenceCollection<AppealHousingChange> m_AppealHousingChangeReference{};
    DefinitionReferenceCollection<Building> m_BuildingCollectionReference{};
    District_CitizenGreatPersonPointReferenceCollection m_CitizenGreatPersonPointsReference{};
    DefinitionReferenceCollection<District_CitizenYieldChange> m_CitizenYieldChangesReference{};
    DefinitionReferenceCollection<ExcludedDistrict> m_ExclusionReference{};
    District_GreatPersonPointReferenceCollection m_GreatPersonPointsReference{};
    DefinitionReferenceCollection<MutuallyExclusiveDistrict> m_MutuallyExclusiveDistrictReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    ProjectReferenceCollection m_ProjectCollection{};
    DefinitionReferenceCollection<DistrictReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<DistrictReplace> m_ReplacesCollection{};
    DefinitionReferenceCollection<Feature> m_RequiredFeatures{};
    StartingBuildingReferenceCollection m_StartingBuildingCollection{};
    District_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<Terrain> m_ValidTerrains{};

    void SetCollectionIndex(std::uint32_t index);
    void SetIsAdjacentToLand(bool adjacentToLand);
    void SetAirSlots(std::int32_t airSlots);
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    void SetAppeal(std::int32_t appeal);
    void SetIsAqueduct(bool aqueduct);
    void SetIsCanAttack(bool canAttack);
    void SetIsCaptureRemovesBuildings(bool captureRemovesBuildings);
    void SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses);
    void SetIsCaptureRemovesDistrict(bool captureRemovesDistrict);
    void SetCitizenSlots(const std::optional<std::int32_t>& citizenSlots);
    void SetIsCityCenter(bool cityCenter);
    void SetCityStrengthModifier(std::int32_t cityStrengthModifier);
    void SetIsCoast(bool coast);
    void SetCost(std::int32_t cost);
    void SetCostProgressionParam1(std::int32_t costProgressionParam1);
    void SetEntertainment(std::int32_t entertainment);
    void SetIsFreeEmbark(bool freeEmbark);
    void SetHitPoints(const std::optional<std::int32_t>& hitPoints);
    void SetHousing(std::int32_t housing);
    void SetIsInternalOnly(bool internalOnly);
    void SetMaintenance(std::int32_t maintenance);
    void SetMaxPerPlayer(float maxPerPlayer);
    void SetIsNoAdjacentCity(bool noAdjacentCity);
    void SetIsOnePerCity(bool onePerCity);
    void SetPlunderAmount(std::int32_t plunderAmount);
    void SetIsRequiresPlacement(bool requiresPlacement);
    void SetIsRequiresPopulation(bool requiresPopulation);
    void SetIsTradeEmbark(bool tradeEmbark);
    void SetTravelTime(std::int32_t travelTime);
    [[nodiscard]] std::optional<bool> IsZOC() const;
    void SetIsZOC(const std::optional<bool>& zOC);
    void SetAdjacencyAppealYieldChanges(Adjacent_AppealYieldChangeReferenceCollection&& adjacencyAppealYieldChanges);
    void SetAppealHousingChangeReference(AppealHousingChangeReferenceCollection&& appealHousingChangeReference);
    void SetBuildingCollectionReference(BuildingReferenceCollection&& buildingCollectionReference);
    void SetCitizenGreatPersonPointsReference(District_CitizenGreatPersonPointReferenceCollection&& citizenGreatPersonPointsReference);
    void SetCitizenYieldChangesReference(District_CitizenYieldChangeReferenceCollection&& citizenYieldChangesReference);
    void SetExclusionReference(ExcludedDistrictReferenceCollection&& exclusionReference);
    [[nodiscard]] const District_GreatPersonPointReferenceCollection& GetGreatPersonPointsReference() const;
    void SetGreatPersonPointsReference(District_GreatPersonPointReferenceCollection&& greatPersonPointsReference);
    void SetMutuallyExclusiveDistrictReference(MutuallyExclusiveDistrictReferenceCollection&& mutuallyExclusiveDistrictReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    [[nodiscard]] const ProjectReferenceCollection& GetProjectCollection() const;
    void SetProjectCollection(ProjectReferenceCollection&& projectCollection);
    void SetReplacedByCollection(DistrictReplaceReferenceCollection&& replacedByCollection);
    void SetReplacesCollection(DistrictReplaceReferenceCollection&& replacesCollection);
    void SetRequiredFeatures(FeatureReferenceCollection&& requiredFeatures);
    void SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection);
    void SetTradeRouteYieldChanges(District_TradeRouteYieldReferenceCollection&& tradeRouteYieldChanges);
    void SetTraitReference(const Trait* traitReference);
    void SetValidTerrains(TerrainReferenceCollection&& validTerrains);

    [[nodiscard]] bool IsAdjacentToLand() const;

    [[nodiscard]] const DefinitionReferenceCollection<Adjacent_AppealYieldChange>& GetAdjacencyAppealYieldChanges() const;
    [[nodiscard]] const DefinitionReferenceCollection<District_Adjacency>& GetAdjacencyYieldChanges() const;
    [[nodiscard]] const DefinitionReferenceCollection<AppealHousingChange>& GetAppealHousingChangeReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetBuildingCollectionReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetCitizenSlots() const;
    [[nodiscard]] const DefinitionReferenceCollection<District_CitizenYieldChange>& GetCitizenYieldChangesReference() const;
    [[nodiscard]] const char* GetDistrictType() const;
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedDistrict>& GetExclusionReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetHitPoints() const;
    [[nodiscard]] float GetMaxPerPlayer() const;
    [[nodiscard]] const char* GetMilitaryDomain() const;
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveDistrict>& GetMutuallyExclusiveDistrictReference() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const char* GetPrereqTech() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& GetReplacedByCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& GetReplacesCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& GetRequiredFeatures() const;
    [[nodiscard]] const Trait* GetTraitReference() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& GetValidTerrains() const;
    [[nodiscard]] bool IsAllowsHolyCity() const;
    [[nodiscard]] bool IsAqueduct() const;
    [[nodiscard]] bool IsCaptureRemovesBuildings() const;
    [[nodiscard]] bool IsCaptureRemovesCityDefenses() const;
    [[nodiscard]] bool IsCaptureRemovesDistrict() const;
    [[nodiscard]] bool IsCityCenter() const;
    [[nodiscard]] bool IsCoast() const;
    [[nodiscard]] bool IsFreeEmbark() const;
    [[nodiscard]] bool IsInternalOnly() const;
    [[nodiscard]] bool IsNoAdjacentCity() const;
    [[nodiscard]] bool IsOnePerCity() const;
    [[nodiscard]] bool IsRequiresPlacement() const;
    [[nodiscard]] bool IsRequiresPopulation() const;
    [[nodiscard]] bool IsTradeEmbark() const;

    [[nodiscard]] std::int32_t GetAirSlots() const;
    [[nodiscard]] std::int32_t GetCityStrengthModifier() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const;
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const;
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const;
    [[nodiscard]] std::int32_t GetEntertainment() const;
    [[nodiscard]] std::int32_t GetHousing() const;
    [[nodiscard]] std::int32_t GetMaintenance() const;
    [[nodiscard]] std::uint32_t GetMilitaryDomainHash() const;
    [[nodiscard]] std::int32_t GetPlunderAmount() const;
    [[nodiscard]] std::uint32_t GetPlunderTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

public:
    int32_t GetDatabaseRowId() const;
    void SetAdvisorType(const char * advisorType);
    void SetCostProgressionModel(const char * costProgressionModel);
    void SetDescription(const char * description);
    void SetDistrictType(const char * districtType);
    void SetMilitaryDomain(const char * militaryDomain);
    void SetName(const char * name);
    void SetPlunderType(const char * plunderType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetTraitType(const char * traitType);
    District();
    void SetDatabaseRowId(int32_t rowId);
    ~District() override;
    void SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
    const char * GetPrereqCivic() const;
};
}
