#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::District::IsRequiresPopulation() const {
    return m_RequiresPopulation;
}
inline int32 GameCore::Definition::District::GetCost() const {
    return m_Cost;
}
inline int32 GameCore::Definition::District::GetPlunderAmount() const {
    return m_PlunderAmount;
}
inline int32 GameCore::Definition::District::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::District::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}
inline bool GameCore::Definition::District::IsCoast() const {
    return m_Coast;
}
inline void GameCore::Definition::District::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District::SetIsAdjacentToLand(bool adjacentToLand) {
    this->m_AdjacentToLand = adjacentToLand;
}
inline void GameCore::Definition::District::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}
inline void GameCore::Definition::District::SetIsAllowsHolyCity(bool allowsHolyCity) {
    this->m_AllowsHolyCity = allowsHolyCity;
}
inline void GameCore::Definition::District::SetAppeal(int32 appeal) {
    this->m_Appeal = appeal;
}
inline void GameCore::Definition::District::SetIsAqueduct(bool aqueduct) {
    this->m_Aqueduct = aqueduct;
}
inline void GameCore::Definition::District::SetIsCanAttack(bool canAttack) {
    this->m_CanAttack = canAttack;
}
inline void GameCore::Definition::District::SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) {
    this->m_CaptureRemovesBuildings = captureRemovesBuildings;
}
inline void GameCore::Definition::District::SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) {
    this->m_CaptureRemovesCityDefenses = captureRemovesCityDefenses;
}
inline void GameCore::Definition::District::SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) {
    this->m_CaptureRemovesDistrict = captureRemovesDistrict;
}
inline void GameCore::Definition::District::SetIsCityCenter(bool cityCenter) {
    this->m_CityCenter = cityCenter;
}
inline void GameCore::Definition::District::SetCityStrengthModifier(int32 cityStrengthModifier) {
    this->m_CityStrengthModifier = cityStrengthModifier;
}
inline void GameCore::Definition::District::SetIsCoast(bool coast) {
    this->m_Coast = coast;
}
inline void GameCore::Definition::District::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::District::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}
inline void GameCore::Definition::District::SetEntertainment(int32 entertainment) {
    this->m_Entertainment = entertainment;
}
inline void GameCore::Definition::District::SetIsFreeEmbark(bool freeEmbark) {
    this->m_FreeEmbark = freeEmbark;
}
inline void GameCore::Definition::District::SetHousing(int32 housing) {
    this->m_Housing = housing;
}
inline void GameCore::Definition::District::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}
inline void GameCore::Definition::District::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::District::SetMaxPerPlayer(float maxPerPlayer) {
    this->m_MaxPerPlayer = maxPerPlayer;
}
inline void GameCore::Definition::District::SetIsNoAdjacentCity(bool noAdjacentCity) {
    this->m_NoAdjacentCity = noAdjacentCity;
}
inline void GameCore::Definition::District::SetIsOnePerCity(bool onePerCity) {
    this->m_OnePerCity = onePerCity;
}
inline void GameCore::Definition::District::SetPlunderAmount(int32 plunderAmount) {
    this->m_PlunderAmount = plunderAmount;
}
inline void GameCore::Definition::District::SetIsRequiresPlacement(bool requiresPlacement) {
    this->m_RequiresPlacement = requiresPlacement;
}
inline void GameCore::Definition::District::SetIsRequiresPopulation(bool requiresPopulation) {
    this->m_RequiresPopulation = requiresPopulation;
}
inline void GameCore::Definition::District::SetIsTradeEmbark(bool tradeEmbark) {
    this->m_TradeEmbark = tradeEmbark;
}
inline void GameCore::Definition::District::SetTravelTime(int32 travelTime) {
    this->m_TravelTime = travelTime;
}
inline void GameCore::Definition::District::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::District::IsNoAdjacentCity() const {
    return m_NoAdjacentCity;
}
inline int32 GameCore::Definition::District::GetAirSlots() const {
    return m_AirSlots;
}
inline float GameCore::Definition::District::GetMaxPerPlayer() const {
    return m_MaxPerPlayer;
}
inline bool GameCore::Definition::District::IsRequiresPlacement() const {
    return m_RequiresPlacement;
}
inline uint32 GameCore::Definition::District::GetPlunderTypeHash() const {
    return m_PlunderTypeHash;
}
inline bool GameCore::Definition::District::IsCaptureRemovesBuildings() const {
    return m_CaptureRemovesBuildings;
}
inline bool GameCore::Definition::District::IsCaptureRemovesCityDefenses() const {
    return m_CaptureRemovesCityDefenses;
}
inline int32 GameCore::Definition::District::GetCityStrengthModifier() const {
    return m_CityStrengthModifier;
}
inline uint32 GameCore::Definition::District::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}
inline int32 GameCore::Definition::District::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}
inline bool GameCore::Definition::District::IsFreeEmbark() const {
    return m_FreeEmbark;
}
namespace GameCore::Definition {
inline const char * District::GetDistrictType() const { return m_DistrictType.c_str(); }
}
namespace GameCore::Definition {
inline const char * District::GetTypeName() const { return m_DistrictType.c_str(); }
}
namespace GameCore::Definition {
inline const char * District::GetMilitaryDomain() const { return m_MilitaryDomain.c_str(); }
}
namespace GameCore::Definition {
inline void District::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void District::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void District::SetMilitaryDomain(const char * militaryDomain) {
    if (militaryDomain) {
        m_MilitaryDomain = militaryDomain;
        m_MilitaryDomainHash = GameCore::Utilities::MakeHash(militaryDomain);
    } else {
        m_MilitaryDomain.Empty();
        m_MilitaryDomainHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void District::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void District::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void District::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void District::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void District::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * District::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline bool District::IsAdjacentToLand() const { return m_AdjacentToLand; }
}
namespace GameCore::Definition {
inline const char * District::GetPrereqCivic() const {
    return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * District::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool District::IsTradeEmbark() const { return m_TradeEmbark; }
}
namespace GameCore::Definition {
inline GameCore::Optional<int> District::GetCitizenSlots() const {
    return m_CitizenSlots;
}
}
namespace GameCore::Definition {
inline void District::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    m_CitizenSlots = citizenSlots;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> District::GetHitPoints() const {
    return m_HitPoints;
}
}
namespace GameCore::Definition {
inline void District::SetHitPoints(const GameCore::Optional<int> & hitPoints) {
    m_HitPoints = hitPoints;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> District::IsZOC() const {
    return m_ZOC;
}
}
namespace GameCore::Definition {
inline void District::SetIsZOC(const GameCore::Optional<bool> & zOC) {
    m_ZOC = zOC;
}
}
namespace GameCore::Definition {
inline const Adjacent_AppealYieldChangeReferenceCollection & District::GetAdjacencyAppealYieldChanges() const {
    return m_AdjacencyAppealYieldChanges;
}
}
namespace GameCore::Definition {
inline void District::SetAdjacencyAppealYieldChanges(Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    m_AdjacencyAppealYieldChanges = std::move(adjacencyAppealYieldChanges);
}
}
namespace GameCore::Definition {
inline void District::SetAdjacencyYieldChanges(District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges);
}
}
namespace GameCore::Definition {
inline const AppealHousingChangeReferenceCollection & District::GetAppealHousingChangeReference() const {
    return m_AppealHousingChangeReference;
}
}
namespace GameCore::Definition {
inline void District::SetAppealHousingChangeReference(AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    m_AppealHousingChangeReference = std::move(appealHousingChangeReference);
}
}
namespace GameCore::Definition {
inline void District::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}
}
namespace GameCore::Definition {
inline void District::SetCitizenGreatPersonPointsReference(District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    m_CitizenGreatPersonPointsReference = std::move(citizenGreatPersonPointsReference);
}
}
namespace GameCore::Definition {
inline const District_CitizenYieldChangeReferenceCollection & District::GetCitizenYieldChangesReference() const {
    return m_CitizenYieldChangesReference;
}
}
namespace GameCore::Definition {
inline void District::SetCitizenYieldChangesReference(District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    m_CitizenYieldChangesReference = std::move(citizenYieldChangesReference);
}
}
namespace GameCore::Definition {
inline const ExcludedDistrictReferenceCollection & District::GetExclusionReference() const {
    return m_ExclusionReference;
}
}
namespace GameCore::Definition {
inline void District::SetExclusionReference(ExcludedDistrictReferenceCollection && exclusionReference) {
    m_ExclusionReference = std::move(exclusionReference);
}
}
namespace GameCore::Definition {
inline void District::SetGreatPersonPointsReference(District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}
}
namespace GameCore::Definition {
inline const MutuallyExclusiveDistrictReferenceCollection & District::GetMutuallyExclusiveDistrictReference() const {
    return m_MutuallyExclusiveDistrictReference;
}
}
namespace GameCore::Definition {
inline void District::SetMutuallyExclusiveDistrictReference(MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    m_MutuallyExclusiveDistrictReference = std::move(mutuallyExclusiveDistrictReference);
}
}
namespace GameCore::Definition {
inline void District::SetProjectCollection(ProjectReferenceCollection && projectCollection) {
    m_ProjectCollection = std::move(projectCollection);
}
}
namespace GameCore::Definition {
inline const DistrictReplaceReferenceCollection & District::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}
}
namespace GameCore::Definition {
inline void District::SetReplacedByCollection(DistrictReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}
}
namespace GameCore::Definition {
inline void District::SetReplacesCollection(DistrictReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & District::GetRequiredFeatures() const {
    return m_RequiredFeatures;
}
}
namespace GameCore::Definition {
inline void District::SetRequiredFeatures(FeatureReferenceCollection && requiredFeatures) {
    m_RequiredFeatures = std::move(requiredFeatures);
}
}
namespace GameCore::Definition {
inline void District::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}
}
namespace GameCore::Definition {
inline void District::SetTradeRouteYieldChanges(District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & District::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void District::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
