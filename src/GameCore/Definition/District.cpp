#include "GameCore/Definition/District.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21127d0
int32_t District::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21f48d0
void District::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f4980
void District::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? GameCore::Utilities::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x21f49c0
void District::SetMilitaryDomain(const char* militaryDomain) {
    m_MilitaryDomain = militaryDomain ? militaryDomain : "";
    m_MilitaryDomainHash = militaryDomain ? GameCore::Utilities::MakeHash(militaryDomain) : 0;
}

// Linux XP2 RVA 0x21f4a00
void District::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f4a20
void District::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? GameCore::Utilities::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x222e470
District::District() = default;

// Linux XP2 RVA 0x222e6c0
void District::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x227ad20
// Linux XP2 RVA 0x227ae70
District::~District() = default;

// Linux XP2 RVA 0x228d850
void District::SetAdjacencyYieldChanges(District_AdjacencyReferenceCollection&& values) {
    m_AdjacencyYieldChanges = std::move(values);
}

// Linux XP2 RVA 0x231ba30
void District::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x284bfb0
const char* District::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a81250
const char* District::GetPrereqCivic() const {
    return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22c2b60
    void District::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222e6d0
    void District::SetIsAdjacentToLand(bool adjacentToLand) { m_AdjacentToLand = adjacentToLand; }

    // Linux XP2 RVA 0x222e6f0
    void District::SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }

    // Linux XP2 RVA 0x222e700
    void District::SetIsAllowsHolyCity(bool allowsHolyCity) { m_AllowsHolyCity = allowsHolyCity; }

    // Linux XP2 RVA 0x222e720
    void District::SetAppeal(std::int32_t appeal) { m_Appeal = appeal; }

    // Linux XP2 RVA 0x222e730
    void District::SetIsAqueduct(bool aqueduct) { m_Aqueduct = aqueduct; }

    // Linux XP2 RVA 0x222e750
    void District::SetIsCanAttack(bool canAttack) { m_CanAttack = canAttack; }

    // Linux XP2 RVA 0x222e770
    void District::SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) { m_CaptureRemovesBuildings = captureRemovesBuildings; }

    // Linux XP2 RVA 0x222e790
    void District::SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) { m_CaptureRemovesCityDefenses = captureRemovesCityDefenses; }

    // Linux XP2 RVA 0x222e7b0
    void District::SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) { m_CaptureRemovesDistrict = captureRemovesDistrict; }

    // Linux XP2 RVA 0x222e7d0
    void District::SetCitizenSlots(const std::optional<std::int32_t>& citizenSlots) { m_CitizenSlots = citizenSlots; }

    // Linux XP2 RVA 0x222e7e0
    void District::SetIsCityCenter(bool cityCenter) { m_CityCenter = cityCenter; }

    // Linux XP2 RVA 0x222e800
    void District::SetCityStrengthModifier(std::int32_t cityStrengthModifier) { m_CityStrengthModifier = cityStrengthModifier; }

    // Linux XP2 RVA 0x222e810
    void District::SetIsCoast(bool coast) { m_Coast = coast; }

    // Linux XP2 RVA 0x222e830
    void District::SetCost(std::int32_t cost) { m_Cost = cost; }

    // Linux XP2 RVA 0x222e840
    void District::SetCostProgressionParam1(std::int32_t costProgressionParam1) { m_CostProgressionParam1 = costProgressionParam1; }

    // Linux XP2 RVA 0x222e850
    void District::SetEntertainment(std::int32_t entertainment) { m_Entertainment = entertainment; }

    // Linux XP2 RVA 0x222e860
    void District::SetIsFreeEmbark(bool freeEmbark) { m_FreeEmbark = freeEmbark; }

    // Linux XP2 RVA 0x222e880
    void District::SetHitPoints(const std::optional<std::int32_t>& hitPoints) { m_HitPoints = hitPoints; }

    // Linux XP2 RVA 0x222e890
    void District::SetHousing(std::int32_t housing) { m_Housing = housing; }

    // Linux XP2 RVA 0x222e8a0
    void District::SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }

    // Linux XP2 RVA 0x222e8c0
    void District::SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }

    // Linux XP2 RVA 0x222e8d0
    void District::SetMaxPerPlayer(float maxPerPlayer) { m_MaxPerPlayer = maxPerPlayer; }

    // Linux XP2 RVA 0x222e8e0
    void District::SetIsNoAdjacentCity(bool noAdjacentCity) { m_NoAdjacentCity = noAdjacentCity; }

    // Linux XP2 RVA 0x222e900
    void District::SetIsOnePerCity(bool onePerCity) { m_OnePerCity = onePerCity; }

    // Linux XP2 RVA 0x222e920
    void District::SetPlunderAmount(std::int32_t plunderAmount) { m_PlunderAmount = plunderAmount; }

    // Linux XP2 RVA 0x222e930
    void District::SetIsRequiresPlacement(bool requiresPlacement) { m_RequiresPlacement = requiresPlacement; }

    // Linux XP2 RVA 0x222e950
    void District::SetIsRequiresPopulation(bool requiresPopulation) { m_RequiresPopulation = requiresPopulation; }

    // Linux XP2 RVA 0x222e970
    void District::SetIsTradeEmbark(bool tradeEmbark) { m_TradeEmbark = tradeEmbark; }

    // Linux XP2 RVA 0x222e990
    void District::SetTravelTime(std::int32_t travelTime) { m_TravelTime = travelTime; }

    // Linux XP2 RVA 0x26f91a0
    [[nodiscard]] std::optional<bool> District::IsZOC() const { return m_ZOC; }

    // Linux XP2 RVA 0x222e9a0
    void District::SetIsZOC(const std::optional<bool>& zOC) { m_ZOC = zOC; }

    // Linux XP2 RVA 0x228d4d0
    void District::SetAdjacencyAppealYieldChanges(Adjacent_AppealYieldChangeReferenceCollection&& adjacencyAppealYieldChanges) { m_AdjacencyAppealYieldChanges = std::move(adjacencyAppealYieldChanges); }

    // Linux XP2 RVA 0x228dbd0
    void District::SetAppealHousingChangeReference(AppealHousingChangeReferenceCollection&& appealHousingChangeReference) { m_AppealHousingChangeReference = std::move(appealHousingChangeReference); }

    // Linux XP2 RVA 0x228dc90
    void District::SetBuildingCollectionReference(BuildingReferenceCollection&& buildingCollectionReference) { m_BuildingCollectionReference = std::move(buildingCollectionReference); }

    // Linux XP2 RVA 0x228df80
    void District::SetCitizenGreatPersonPointsReference(District_CitizenGreatPersonPointReferenceCollection&& citizenGreatPersonPointsReference) { m_CitizenGreatPersonPointsReference = std::move(citizenGreatPersonPointsReference); }

    // Linux XP2 RVA 0x228e300
    void District::SetCitizenYieldChangesReference(District_CitizenYieldChangeReferenceCollection&& citizenYieldChangesReference) { m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference); }

    // Linux XP2 RVA 0x228e680
    void District::SetExclusionReference(ExcludedDistrictReferenceCollection&& exclusionReference) { m_ExclusionReference = std::move(exclusionReference); }

    // Linux XP2 RVA 0x21d5920
    [[nodiscard]] const District_GreatPersonPointReferenceCollection& District::GetGreatPersonPointsReference() const { return m_GreatPersonPointsReference; }

    // Linux XP2 RVA 0x228ea00
    void District::SetGreatPersonPointsReference(District_GreatPersonPointReferenceCollection&& greatPersonPointsReference) { m_GreatPersonPointsReference = std::move(greatPersonPointsReference); }

    // Linux XP2 RVA 0x228ed80
    void District::SetMutuallyExclusiveDistrictReference(MutuallyExclusiveDistrictReferenceCollection&& mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = std::move(mutuallyExclusiveDistrictReference); }

    // Linux XP2 RVA 0x228ee40
    void District::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x228ee70
    void District::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x21d5a50
    [[nodiscard]] const ProjectReferenceCollection& District::GetProjectCollection() const { return m_ProjectCollection; }

    // Linux XP2 RVA 0x228f100
    void District::SetProjectCollection(ProjectReferenceCollection&& projectCollection) { m_ProjectCollection = std::move(projectCollection); }

    // Linux XP2 RVA 0x228f480
    void District::SetReplacedByCollection(DistrictReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }

    // Linux XP2 RVA 0x228f540
    void District::SetReplacesCollection(DistrictReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }

    // Linux XP2 RVA 0x228f570
    void District::SetRequiredFeatures(FeatureReferenceCollection&& requiredFeatures) { m_RequiredFeatures = std::move(requiredFeatures); }

    // Linux XP2 RVA 0x228f5a0
    void District::SetStartingBuildingCollection(StartingBuildingReferenceCollection&& startingBuildingCollection) { m_StartingBuildingCollection = std::move(startingBuildingCollection); }

    // Linux XP2 RVA 0x228f890
    void District::SetTradeRouteYieldChanges(District_TradeRouteYieldReferenceCollection&& tradeRouteYieldChanges) { m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges); }

    // Linux XP2 RVA 0x228f950
    void District::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x228f980
    void District::SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }

    // Linux XP2 RVA 0x2a3e280
    [[nodiscard]] bool District::IsAdjacentToLand() const { return m_AdjacentToLand; }

    // Linux XP2 RVA 0x2bf6ae0
    [[nodiscard]] const DefinitionReferenceCollection<Adjacent_AppealYieldChange>& District::GetAdjacencyAppealYieldChanges() const { return m_AdjacencyAppealYieldChanges; }

    // Linux XP2 RVA 0x21d57f0
    [[nodiscard]] const DefinitionReferenceCollection<District_Adjacency>& District::GetAdjacencyYieldChanges() const { return m_AdjacencyYieldChanges; }

    // Linux XP2 RVA 0x288c6d0
    [[nodiscard]] const DefinitionReferenceCollection<AppealHousingChange>& District::GetAppealHousingChangeReference() const { return m_AppealHousingChangeReference; }

    // Linux XP2 RVA 0x20dd970
    [[nodiscard]] const DefinitionReferenceCollection<Building>& District::GetBuildingCollectionReference() const { return m_BuildingCollectionReference; }

    // Linux XP2 RVA 0x2870fa0
    [[nodiscard]] std::optional<std::int32_t> District::GetCitizenSlots() const { return m_CitizenSlots; }

    // Linux XP2 RVA 0x2bf6910
    [[nodiscard]] const DefinitionReferenceCollection<District_CitizenYieldChange>& District::GetCitizenYieldChangesReference() const { return m_CitizenYieldChangesReference; }

    // Linux XP2 RVA 0x200dcb0
    [[nodiscard]] const char* District::GetDistrictType() const { return m_DistrictType.c_str(); }

    // Linux XP2 RVA 0x2ae47f0
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedDistrict>& District::GetExclusionReference() const { return m_ExclusionReference; }

    // Linux XP2 RVA 0x1fe4c70
    [[nodiscard]] std::optional<std::int32_t> District::GetHitPoints() const { return m_HitPoints; }

    // Linux XP2 RVA 0x285fd10
    [[nodiscard]] float District::GetMaxPerPlayer() const { return m_MaxPerPlayer; }

    // Linux XP2 RVA 0x21d58f0
    [[nodiscard]] const char* District::GetMilitaryDomain() const { return m_MilitaryDomain.c_str(); }

    // Linux XP2 RVA 0x285fca0
    [[nodiscard]] const DefinitionReferenceCollection<MutuallyExclusiveDistrict>& District::GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

    // Linux XP2 RVA 0x1fe2570
    [[nodiscard]] const Civic* District::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2b8e800
    [[nodiscard]] const char* District::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2550
    [[nodiscard]] const Technology* District::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x20f3280
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& District::GetReplacedByCollection() const { return m_ReplacedByCollection; }

    // Linux XP2 RVA 0x20dd920
    [[nodiscard]] const DefinitionReferenceCollection<DistrictReplace>& District::GetReplacesCollection() const { return m_ReplacesCollection; }

    // Linux XP2 RVA 0x21d5a90
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& District::GetRequiredFeatures() const { return m_RequiredFeatures; }

    // Linux XP2 RVA 0x20a0ff0
    [[nodiscard]] const Trait* District::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x20e2c10
    [[nodiscard]] const char* District::GetTypeName() const { return m_DistrictType.c_str(); }

    // Linux XP2 RVA 0x2a3e2a0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& District::GetValidTerrains() const { return m_ValidTerrains; }

    // Linux XP2 RVA 0x2883220
    [[nodiscard]] bool District::IsAllowsHolyCity() const { return m_AllowsHolyCity; }

    // Linux XP2 RVA 0x21d58d0
    [[nodiscard]] bool District::IsAqueduct() const { return m_Aqueduct; }

    // Linux XP2 RVA 0x28e1180
    [[nodiscard]] bool District::IsCaptureRemovesBuildings() const { return m_CaptureRemovesBuildings; }

    // Linux XP2 RVA 0x28e11a0
    [[nodiscard]] bool District::IsCaptureRemovesCityDefenses() const { return m_CaptureRemovesCityDefenses; }

    // Linux XP2 RVA 0x28bcf20
    [[nodiscard]] bool District::IsCaptureRemovesDistrict() const { return m_CaptureRemovesDistrict; }

    // Linux XP2 RVA 0x20a1000
    [[nodiscard]] bool District::IsCityCenter() const { return m_CityCenter; }

    // Linux XP2 RVA 0x21d5710
    [[nodiscard]] bool District::IsCoast() const { return m_Coast; }

    // Linux XP2 RVA 0x2beefb0
    [[nodiscard]] bool District::IsFreeEmbark() const { return m_FreeEmbark; }

    // Linux XP2 RVA 0x1fe2500
    [[nodiscard]] bool District::IsInternalOnly() const { return m_InternalOnly; }

    // Linux XP2 RVA 0x26ad830
    [[nodiscard]] bool District::IsNoAdjacentCity() const { return m_NoAdjacentCity; }

    // Linux XP2 RVA 0x1fe24f0
    [[nodiscard]] bool District::IsOnePerCity() const { return m_OnePerCity; }

    // Linux XP2 RVA 0x28601b0
    [[nodiscard]] bool District::IsRequiresPlacement() const { return m_RequiresPlacement; }

    // Linux XP2 RVA 0x1fe2af0
    [[nodiscard]] bool District::IsRequiresPopulation() const { return m_RequiresPopulation; }

    // Linux XP2 RVA 0x2c10d70
    [[nodiscard]] bool District::IsTradeEmbark() const { return m_TradeEmbark; }

    // Linux XP2 RVA 0x2849be0
    [[nodiscard]] std::int32_t District::GetAirSlots() const { return m_AirSlots; }

    // Linux XP2 RVA 0x2921a80
    [[nodiscard]] std::int32_t District::GetCityStrengthModifier() const { return m_CityStrengthModifier; }

    // Linux XP2 RVA 0x1fcccf0
    [[nodiscard]] std::uint32_t District::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2003810
    [[nodiscard]] std::int32_t District::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x2ae42f0
    [[nodiscard]] std::uint32_t District::GetCostProgressionModelHash() const { return m_CostProgressionModelHash; }

    // Linux XP2 RVA 0x2ae4300
    [[nodiscard]] std::int32_t District::GetCostProgressionParam1() const { return m_CostProgressionParam1; }

    // Linux XP2 RVA 0x21d56f0
    [[nodiscard]] std::uint32_t District::GetDistrictTypeHash() const { return m_DistrictTypeHash; }

    // Linux XP2 RVA 0x284bfa0
    [[nodiscard]] std::int32_t District::GetEntertainment() const { return m_Entertainment; }

    // Linux XP2 RVA 0x21d5970
    [[nodiscard]] std::int32_t District::GetHousing() const { return m_Housing; }

    // Linux XP2 RVA 0x21d5910
    [[nodiscard]] std::int32_t District::GetMaintenance() const { return m_Maintenance; }

    // Linux XP2 RVA 0x200dd20
    [[nodiscard]] std::uint32_t District::GetMilitaryDomainHash() const { return m_MilitaryDomainHash; }

    // Linux XP2 RVA 0x20e08d0
    [[nodiscard]] std::int32_t District::GetPlunderAmount() const { return m_PlunderAmount; }

    // Linux XP2 RVA 0x28e0b40
    [[nodiscard]] std::uint32_t District::GetPlunderTypeHash() const { return m_PlunderTypeHash; }

    // Linux XP2 RVA 0x1fe5b80
    [[nodiscard]] std::uint32_t District::GetTypeHash() const { return m_DistrictTypeHash; }

}
