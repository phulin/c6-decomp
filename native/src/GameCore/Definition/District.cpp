#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/District.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fcccf0
uint32 GameCore::Definition::District::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe24f0
bool GameCore::Definition::District::IsOnePerCity() const {
    return m_OnePerCity;
}

// Linux XP2 RVA 0x1fe2500
bool GameCore::Definition::District::IsInternalOnly() const {
    return m_InternalOnly;
}

// Linux XP2 RVA 0x1fe2af0
bool GameCore::Definition::District::IsRequiresPopulation() const {
    return m_RequiresPopulation;
}

// Linux XP2 RVA 0x1fe5b80
uint32 GameCore::Definition::District::GetTypeHash() const {
    return m_DistrictTypeHash;
}

// Linux XP2 RVA 0x2003810
int32 GameCore::Definition::District::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x200dd20
uint32 GameCore::Definition::District::GetMilitaryDomainHash() const {
    return m_MilitaryDomainHash;
}

// Linux XP2 RVA 0x20e08d0
int32 GameCore::Definition::District::GetPlunderAmount() const {
    return m_PlunderAmount;
}

// Linux XP2 RVA 0x21127d0
int32 GameCore::Definition::District::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21d56f0
uint32 GameCore::Definition::District::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}

// Linux XP2 RVA 0x21d5710
bool GameCore::Definition::District::IsCoast() const {
    return m_Coast;
}

// Linux XP2 RVA 0x21d58d0
bool GameCore::Definition::District::IsAqueduct() const {
    return m_Aqueduct;
}

// Linux XP2 RVA 0x21d5910
int32 GameCore::Definition::District::GetMaintenance() const {
    return m_Maintenance;
}

// Linux XP2 RVA 0x21d5970
int32 GameCore::Definition::District::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x222e6c0
void GameCore::Definition::District::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222e6d0
void GameCore::Definition::District::SetIsAdjacentToLand(bool adjacentToLand) {
    this->m_AdjacentToLand = adjacentToLand;
}

// Linux XP2 RVA 0x222e6f0
void GameCore::Definition::District::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}

// Linux XP2 RVA 0x222e700
void GameCore::Definition::District::SetIsAllowsHolyCity(bool allowsHolyCity) {
    this->m_AllowsHolyCity = allowsHolyCity;
}

// Linux XP2 RVA 0x222e720
void GameCore::Definition::District::SetAppeal(int32 appeal) {
    this->m_Appeal = appeal;
}

// Linux XP2 RVA 0x222e730
void GameCore::Definition::District::SetIsAqueduct(bool aqueduct) {
    this->m_Aqueduct = aqueduct;
}

// Linux XP2 RVA 0x222e750
void GameCore::Definition::District::SetIsCanAttack(bool canAttack) {
    this->m_CanAttack = canAttack;
}

// Linux XP2 RVA 0x222e770
void GameCore::Definition::District::SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) {
    this->m_CaptureRemovesBuildings = captureRemovesBuildings;
}

// Linux XP2 RVA 0x222e790
void GameCore::Definition::District::SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) {
    this->m_CaptureRemovesCityDefenses = captureRemovesCityDefenses;
}

// Linux XP2 RVA 0x222e7b0
void GameCore::Definition::District::SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) {
    this->m_CaptureRemovesDistrict = captureRemovesDistrict;
}

// Linux XP2 RVA 0x222e7e0
void GameCore::Definition::District::SetIsCityCenter(bool cityCenter) {
    this->m_CityCenter = cityCenter;
}

// Linux XP2 RVA 0x222e800
void GameCore::Definition::District::SetCityStrengthModifier(int32 cityStrengthModifier) {
    this->m_CityStrengthModifier = cityStrengthModifier;
}

// Linux XP2 RVA 0x222e810
void GameCore::Definition::District::SetIsCoast(bool coast) {
    this->m_Coast = coast;
}

// Linux XP2 RVA 0x222e830
void GameCore::Definition::District::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x222e840
void GameCore::Definition::District::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}

// Linux XP2 RVA 0x222e850
void GameCore::Definition::District::SetEntertainment(int32 entertainment) {
    this->m_Entertainment = entertainment;
}

// Linux XP2 RVA 0x222e860
void GameCore::Definition::District::SetIsFreeEmbark(bool freeEmbark) {
    this->m_FreeEmbark = freeEmbark;
}

// Linux XP2 RVA 0x222e890
void GameCore::Definition::District::SetHousing(int32 housing) {
    this->m_Housing = housing;
}

// Linux XP2 RVA 0x222e8a0
void GameCore::Definition::District::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}

// Linux XP2 RVA 0x222e8c0
void GameCore::Definition::District::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}

// Linux XP2 RVA 0x222e8d0
void GameCore::Definition::District::SetMaxPerPlayer(float maxPerPlayer) {
    this->m_MaxPerPlayer = maxPerPlayer;
}

// Linux XP2 RVA 0x222e8e0
void GameCore::Definition::District::SetIsNoAdjacentCity(bool noAdjacentCity) {
    this->m_NoAdjacentCity = noAdjacentCity;
}

// Linux XP2 RVA 0x222e900
void GameCore::Definition::District::SetIsOnePerCity(bool onePerCity) {
    this->m_OnePerCity = onePerCity;
}

// Linux XP2 RVA 0x222e920
void GameCore::Definition::District::SetPlunderAmount(int32 plunderAmount) {
    this->m_PlunderAmount = plunderAmount;
}

// Linux XP2 RVA 0x222e930
void GameCore::Definition::District::SetIsRequiresPlacement(bool requiresPlacement) {
    this->m_RequiresPlacement = requiresPlacement;
}

// Linux XP2 RVA 0x222e950
void GameCore::Definition::District::SetIsRequiresPopulation(bool requiresPopulation) {
    this->m_RequiresPopulation = requiresPopulation;
}

// Linux XP2 RVA 0x222e970
void GameCore::Definition::District::SetIsTradeEmbark(bool tradeEmbark) {
    this->m_TradeEmbark = tradeEmbark;
}

// Linux XP2 RVA 0x222e990
void GameCore::Definition::District::SetTravelTime(int32 travelTime) {
    this->m_TravelTime = travelTime;
}

// Linux XP2 RVA 0x22c2b60
void GameCore::Definition::District::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x26ad830
bool GameCore::Definition::District::IsNoAdjacentCity() const {
    return m_NoAdjacentCity;
}

// Linux XP2 RVA 0x2849be0
int32 GameCore::Definition::District::GetAirSlots() const {
    return m_AirSlots;
}

// Linux XP2 RVA 0x284bfa0
int32 GameCore::Definition::District::GetEntertainment() const {
    return m_Entertainment;
}

// Linux XP2 RVA 0x285fd10
float GameCore::Definition::District::GetMaxPerPlayer() const {
    return m_MaxPerPlayer;
}

// Linux XP2 RVA 0x28601b0
bool GameCore::Definition::District::IsRequiresPlacement() const {
    return m_RequiresPlacement;
}

// Linux XP2 RVA 0x2883220
bool GameCore::Definition::District::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

// Linux XP2 RVA 0x28bcf20
bool GameCore::Definition::District::IsCaptureRemovesDistrict() const {
    return m_CaptureRemovesDistrict;
}

// Linux XP2 RVA 0x28e0b40
uint32 GameCore::Definition::District::GetPlunderTypeHash() const {
    return m_PlunderTypeHash;
}

// Linux XP2 RVA 0x28e1180
bool GameCore::Definition::District::IsCaptureRemovesBuildings() const {
    return m_CaptureRemovesBuildings;
}

// Linux XP2 RVA 0x28e11a0
bool GameCore::Definition::District::IsCaptureRemovesCityDefenses() const {
    return m_CaptureRemovesCityDefenses;
}

// Linux XP2 RVA 0x2921a80
int32 GameCore::Definition::District::GetCityStrengthModifier() const {
    return m_CityStrengthModifier;
}

// Linux XP2 RVA 0x2ae42f0
uint32 GameCore::Definition::District::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}

// Linux XP2 RVA 0x2ae4300
int32 GameCore::Definition::District::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}

// Linux XP2 RVA 0x2beefb0
bool GameCore::Definition::District::IsFreeEmbark() const {
    return m_FreeEmbark;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2550
const GameCore::Definition::Technology * District::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2570
const GameCore::Definition::Civic * District::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x200dcb0
const char * District::GetDistrictType() const { return m_DistrictType.c_str(); }

// Linux XP2 RVA 0x20a0ff0
const GameCore::Definition::Trait * District::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x20a1000
bool District::IsCityCenter() const { return m_CityCenter; }

// Linux XP2 RVA 0x20e2c10
const char * District::GetTypeName() const { return m_DistrictType.c_str(); }

// Linux XP2 RVA 0x21d58f0
const char * District::GetMilitaryDomain() const { return m_MilitaryDomain.c_str(); }

// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x21f48d0
void District::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f4980
void District::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f49c0
void District::SetMilitaryDomain(const char * militaryDomain) {
    if (militaryDomain) {
        m_MilitaryDomain = militaryDomain;
        m_MilitaryDomainHash = GameCore::Utilities::MakeHash(militaryDomain);
    } else {
        m_MilitaryDomain.Empty();
        m_MilitaryDomainHash = 0;
    }
}

// Linux XP2 RVA 0x21f4a00
void District::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f4a20
void District::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x228ee40
void District::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x228ee70
void District::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x228f950
void District::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231ba30
void District::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x284bfb0
const char * District::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a3e280
bool District::IsAdjacentToLand() const { return m_AdjacentToLand; }

// Linux XP2 RVA 0x2a81250
const char * District::GetPrereqCivic() const {
    return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2b8e800
const char * District::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2c10d70
bool District::IsTradeEmbark() const { return m_TradeEmbark; }

// Linux XP2 RVA 0x222e470
District::District() = default;

// Linux XP2 RVA 0x227ad20
// Linux XP2 RVA 0x227ae70
District::~District() = default;

// Linux XP2 RVA 0x21d58e0
int32 District::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x2870fa0
GameCore::Optional<int> District::GetCitizenSlots() const {
    return m_CitizenSlots;
}

// Linux XP2 RVA 0x222e7d0
void District::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    m_CitizenSlots = citizenSlots;
}

// Linux XP2 RVA 0x1fe4c70
GameCore::Optional<int> District::GetHitPoints() const {
    return m_HitPoints;
}

// Linux XP2 RVA 0x222e880
void District::SetHitPoints(const GameCore::Optional<int> & hitPoints) {
    m_HitPoints = hitPoints;
}

// Linux XP2 RVA 0x2704970
int32 District::GetTravelTime() const {
    return m_TravelTime;
}

// Linux XP2 RVA 0x26f91a0
GameCore::Optional<bool> District::IsZOC() const {
    return m_ZOC;
}

// Linux XP2 RVA 0x222e9a0
void District::SetIsZOC(const GameCore::Optional<bool> & zOC) {
    m_ZOC = zOC;
}

// Linux XP2 RVA 0x2bf6ae0
const Adjacent_AppealYieldChangeReferenceCollection & District::GetAdjacencyAppealYieldChanges() const {
    return m_AdjacencyAppealYieldChanges;
}

// Linux XP2 RVA 0x228d4d0
void District::SetAdjacencyAppealYieldChanges(Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    m_AdjacencyAppealYieldChanges = std::move(adjacencyAppealYieldChanges);
}

// Linux XP2 RVA 0x21d57f0
const District_AdjacencyReferenceCollection & District::GetAdjacencyYieldChanges() const {
    return m_AdjacencyYieldChanges;
}

// Linux XP2 RVA 0x228d850
void District::SetAdjacencyYieldChanges(District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges);
}

// Linux XP2 RVA 0x288c6d0
const AppealHousingChangeReferenceCollection & District::GetAppealHousingChangeReference() const {
    return m_AppealHousingChangeReference;
}

// Linux XP2 RVA 0x228dbd0
void District::SetAppealHousingChangeReference(AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    m_AppealHousingChangeReference = std::move(appealHousingChangeReference);
}

// Linux XP2 RVA 0x20dd970
const BuildingReferenceCollection & District::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x228dc90
void District::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}

// Linux XP2 RVA 0x228df80
void District::SetCitizenGreatPersonPointsReference(District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    m_CitizenGreatPersonPointsReference = std::move(citizenGreatPersonPointsReference);
}

// Linux XP2 RVA 0x2bf6910
const District_CitizenYieldChangeReferenceCollection & District::GetCitizenYieldChangesReference() const {
    return m_CitizenYieldChangesReference;
}

// Linux XP2 RVA 0x228e300
void District::SetCitizenYieldChangesReference(District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference);
}

// Linux XP2 RVA 0x2ae47f0
const ExcludedDistrictReferenceCollection & District::GetExclusionReference() const {
    return m_ExclusionReference;
}

// Linux XP2 RVA 0x228e680
void District::SetExclusionReference(ExcludedDistrictReferenceCollection && exclusionReference) {
    m_ExclusionReference = std::move(exclusionReference);
}

// Linux XP2 RVA 0x21d5920
const District_GreatPersonPointReferenceCollection & District::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}

// Linux XP2 RVA 0x228ea00
void District::SetGreatPersonPointsReference(District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}

// Linux XP2 RVA 0x285fca0
const MutuallyExclusiveDistrictReferenceCollection & District::GetMutuallyExclusiveDistrictReference() const {
    return m_MutuallyExclusiveDistrictReference;
}

// Linux XP2 RVA 0x228ed80
void District::SetMutuallyExclusiveDistrictReference(MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    m_MutuallyExclusiveDistrictReference = std::move(mutuallyExclusiveDistrictReference);
}

// Linux XP2 RVA 0x21d5a50
const ProjectReferenceCollection & District::GetProjectCollection() const {
    return m_ProjectCollection;
}

// Linux XP2 RVA 0x228f100
void District::SetProjectCollection(ProjectReferenceCollection && projectCollection) {
    m_ProjectCollection = std::move(projectCollection);
}

// Linux XP2 RVA 0x20f3280
const DistrictReplaceReferenceCollection & District::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}

// Linux XP2 RVA 0x228f480
void District::SetReplacedByCollection(DistrictReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}

// Linux XP2 RVA 0x20dd920
const DistrictReplaceReferenceCollection & District::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x228f540
void District::SetReplacesCollection(DistrictReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}

// Linux XP2 RVA 0x21d5a90
const FeatureReferenceCollection & District::GetRequiredFeatures() const {
    return m_RequiredFeatures;
}

// Linux XP2 RVA 0x228f570
void District::SetRequiredFeatures(FeatureReferenceCollection && requiredFeatures) {
    m_RequiredFeatures = std::move(requiredFeatures);
}

// Linux XP2 RVA 0x228f5a0
void District::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}

// Linux XP2 RVA 0x228f890
void District::SetTradeRouteYieldChanges(District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges);
}

// Linux XP2 RVA 0x2a3e2a0
const TerrainReferenceCollection & District::GetValidTerrains() const {
    return m_ValidTerrains;
}

// Linux XP2 RVA 0x228f980
void District::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}

} // namespace GameCore::Definition
