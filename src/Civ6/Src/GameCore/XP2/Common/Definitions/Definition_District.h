#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class District final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CostProgressionModelHash;
    uint32 m_DistrictTypeHash;
    uint32 m_MilitaryDomainHash;
    uint32 m_PlunderTypeHash;
    int32 m_AirSlots;
    int32 m_Appeal;
    int32 m_CityStrengthModifier;
    int32 m_Cost;
    int32 m_CostProgressionParam1;
    int32 m_Entertainment;
    int32 m_Housing;
    int32 m_Maintenance;
    int32 m_PlunderAmount;
    int32 m_TravelTime;
    GameCore::Optional<int> m_CitizenSlots;
    GameCore::Optional<int> m_HitPoints;
    float m_MaxPerPlayer;
    ::String::Basic m_CostProgressionModel;
    ::String::Basic m_DistrictType;
    ::String::Basic m_MilitaryDomain;
    ::String::Basic m_Name;
    ::String::Basic m_PlunderType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    bool m_AdjacentToLand : 1;
    bool m_AllowsHolyCity : 1;
    bool m_Aqueduct : 1;
    bool m_CanAttack : 1;
    bool m_CaptureRemovesBuildings : 1;
    bool m_CaptureRemovesCityDefenses : 1;
    bool m_CaptureRemovesDistrict : 1;
    bool m_CityCenter : 1;
    bool m_Coast : 1;
    bool m_FreeEmbark : 1;
    bool m_InternalOnly : 1;
    bool m_NoAdjacentCity : 1;
    bool m_OnePerCity : 1;
    bool m_RequiresPlacement : 1;
    bool m_RequiresPopulation : 1;
    bool m_TradeEmbark : 1;
    GameCore::Optional<bool> m_ZOC;
    GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection m_AdjacencyAppealYieldChanges;
    GameCore::Definition::District_AdjacencyReferenceCollection m_AdjacencyYieldChanges;
    GameCore::Definition::AppealHousingChangeReferenceCollection m_AppealHousingChangeReference;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;
    GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection m_CitizenGreatPersonPointsReference;
    GameCore::Definition::District_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;
    GameCore::Definition::ExcludedDistrictReferenceCollection m_ExclusionReference;
    GameCore::Definition::District_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;
    GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection m_MutuallyExclusiveDistrictReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    GameCore::Definition::ProjectReferenceCollection m_ProjectCollection;
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacedByCollection;
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacesCollection;
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;
    GameCore::Definition::District_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges;
    const GameCore::Definition::Trait * m_TraitReference;
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;
public:
    // XP2 declaration 0x222e470
    District() = default;
    // Linux XP2 RVA 0x227ad20 (implicit ~District)
    // Linux XP2 RVA 0x227ae70 (deleting ~District)

    District(const GameCore::Definition::District &);
    District(GameCore::Definition::District &&);
    GameCore::Definition::District & operator=(const GameCore::Definition::District &);
    GameCore::Definition::District & operator=(GameCore::Definition::District &&);
    // XP2 declaration 0x21127d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222e6c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fcccf0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c2b60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe5b80
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c10
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e280
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x222e6d0
    void SetIsAdjacentToLand(bool adjacentToLand);
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21f4860
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2849be0
    int32 GetAirSlots() const;
    // XP2 declaration 0x222e6f0
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x2883220
    bool IsAllowsHolyCity() const;
    // XP2 declaration 0x222e700
    void SetIsAllowsHolyCity(bool allowsHolyCity);
    // XP2 declaration 0x21d58e0
    int32 GetAppeal() const;
    // XP2 declaration 0x222e720
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x21d58d0
    bool IsAqueduct() const;
    // XP2 declaration 0x222e730
    void SetIsAqueduct(bool aqueduct);
    bool IsCanAttack() const;
    // XP2 declaration 0x222e750
    void SetIsCanAttack(bool canAttack);
    // XP2 declaration 0x28e1180
    bool IsCaptureRemovesBuildings() const;
    // XP2 declaration 0x222e770
    void SetIsCaptureRemovesBuildings(bool captureRemovesBuildings);
    // XP2 declaration 0x28e11a0
    bool IsCaptureRemovesCityDefenses() const;
    // XP2 declaration 0x222e790
    void SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses);
    // XP2 declaration 0x28bcf20
    bool IsCaptureRemovesDistrict() const;
    // XP2 declaration 0x222e7b0
    void SetIsCaptureRemovesDistrict(bool captureRemovesDistrict);
    // XP2 declaration 0x2870fa0
    GameCore::Optional<int> GetCitizenSlots() const;
    // XP2 declaration 0x222e7d0
    void SetCitizenSlots(const GameCore::Optional<int> & citizenSlots);
    // XP2 declaration 0x20a1000
    bool IsCityCenter() const;
    // XP2 declaration 0x222e7e0
    void SetIsCityCenter(bool cityCenter);
    // XP2 declaration 0x2921a80
    int32 GetCityStrengthModifier() const;
    // XP2 declaration 0x222e800
    void SetCityStrengthModifier(int32 cityStrengthModifier);
    // XP2 declaration 0x21d5710
    bool IsCoast() const;
    // XP2 declaration 0x222e810
    void SetIsCoast(bool coast);
    // XP2 declaration 0x2003810
    int32 GetCost() const;
    // XP2 declaration 0x222e830
    void SetCost(int32 cost);
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x2ae42f0
    uint32 GetCostProgressionModelHash() const;
    // XP2 declaration 0x21f48d0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x2ae4300
    int32 GetCostProgressionParam1() const;
    // XP2 declaration 0x222e840
    void SetCostProgressionParam1(int32 costProgressionParam1);
    const char * GetDescription() const;
    // XP2 declaration 0x21f4910
    void SetDescription(const char * description);
    // XP2 declaration 0x200dcb0
    const char * GetDistrictType() const;
    // XP2 declaration 0x21d56f0
    uint32 GetDistrictTypeHash() const;
    // XP2 declaration 0x21f4980
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x284bfa0
    int32 GetEntertainment() const;
    // XP2 declaration 0x222e850
    void SetEntertainment(int32 entertainment);
    // XP2 declaration 0x2beefb0
    bool IsFreeEmbark() const;
    // XP2 declaration 0x222e860
    void SetIsFreeEmbark(bool freeEmbark);
    // XP2 declaration 0x1fe4c70
    GameCore::Optional<int> GetHitPoints() const;
    // XP2 declaration 0x222e880
    void SetHitPoints(const GameCore::Optional<int> & hitPoints);
    // XP2 declaration 0x21d5970
    int32 GetHousing() const;
    // XP2 declaration 0x222e890
    void SetHousing(int32 housing);
    // XP2 declaration 0x1fe2500
    bool IsInternalOnly() const;
    // XP2 declaration 0x222e8a0
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x21d5910
    int32 GetMaintenance() const;
    // XP2 declaration 0x222e8c0
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x285fd10
    float GetMaxPerPlayer() const;
    // XP2 declaration 0x222e8d0
    void SetMaxPerPlayer(float maxPerPlayer);
    // XP2 declaration 0x21d58f0
    const char * GetMilitaryDomain() const;
    // XP2 declaration 0x200dd20
    uint32 GetMilitaryDomainHash() const;
    // XP2 declaration 0x21f49c0
    void SetMilitaryDomain(const char * militaryDomain);
    // XP2 declaration 0x284bfb0
    const char * GetName() const;
    // XP2 declaration 0x21f4a00
    void SetName(const char * name);
    // XP2 declaration 0x26ad830
    bool IsNoAdjacentCity() const;
    // XP2 declaration 0x222e8e0
    void SetIsNoAdjacentCity(bool noAdjacentCity);
    // XP2 declaration 0x1fe24f0
    bool IsOnePerCity() const;
    // XP2 declaration 0x222e900
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x20e08d0
    int32 GetPlunderAmount() const;
    // XP2 declaration 0x222e920
    void SetPlunderAmount(int32 plunderAmount);
    const char * GetPlunderType() const;
    // XP2 declaration 0x28e0b40
    uint32 GetPlunderTypeHash() const;
    // XP2 declaration 0x21f4a20
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x2a81250
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21f4a60
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2b8e800
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21f4ad0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x28601b0
    bool IsRequiresPlacement() const;
    // XP2 declaration 0x222e930
    void SetIsRequiresPlacement(bool requiresPlacement);
    // XP2 declaration 0x1fe2af0
    bool IsRequiresPopulation() const;
    // XP2 declaration 0x222e950
    void SetIsRequiresPopulation(bool requiresPopulation);
    // XP2 declaration 0x2c10d70
    bool IsTradeEmbark() const;
    // XP2 declaration 0x222e970
    void SetIsTradeEmbark(bool tradeEmbark);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f4b40
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2704970
    int32 GetTravelTime() const;
    // XP2 declaration 0x222e990
    void SetTravelTime(int32 travelTime);
    // XP2 declaration 0x26f91a0
    GameCore::Optional<bool> IsZOC() const;
    // XP2 declaration 0x222e9a0
    void SetIsZOC(const GameCore::Optional<bool> & zOC);
    // XP2 declaration 0x2bf6ae0
    const GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection & GetAdjacencyAppealYieldChanges() const;
    // XP2 declaration 0x228d4d0
    void SetAdjacencyAppealYieldChanges(GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
    // XP2 declaration 0x21d57f0
    const GameCore::Definition::District_AdjacencyReferenceCollection & GetAdjacencyYieldChanges() const;
    // XP2 declaration 0x228d850
    void SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x288c6d0
    const GameCore::Definition::AppealHousingChangeReferenceCollection & GetAppealHousingChangeReference() const;
    // XP2 declaration 0x228dbd0
    void SetAppealHousingChangeReference(GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
    // XP2 declaration 0x20dd970
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x228dc90
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    const GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection & GetCitizenGreatPersonPointsReference() const;
    // XP2 declaration 0x228df80
    void SetCitizenGreatPersonPointsReference(GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
    // XP2 declaration 0x2bf6910
    const GameCore::Definition::District_CitizenYieldChangeReferenceCollection & GetCitizenYieldChangesReference() const;
    // XP2 declaration 0x228e300
    void SetCitizenYieldChangesReference(GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
    // XP2 declaration 0x2ae47f0
    const GameCore::Definition::ExcludedDistrictReferenceCollection & GetExclusionReference() const;
    // XP2 declaration 0x228e680
    void SetExclusionReference(GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
    // XP2 declaration 0x21d5920
    const GameCore::Definition::District_GreatPersonPointReferenceCollection & GetGreatPersonPointsReference() const;
    // XP2 declaration 0x228ea00
    void SetGreatPersonPointsReference(GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    // XP2 declaration 0x285fca0
    const GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection & GetMutuallyExclusiveDistrictReference() const;
    // XP2 declaration 0x228ed80
    void SetMutuallyExclusiveDistrictReference(GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x1fe2570
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x228ee40
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2550
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x228ee70
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d5a50
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x228f100
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x20f3280
    const GameCore::Definition::DistrictReplaceReferenceCollection & GetReplacedByCollection() const;
    // XP2 declaration 0x228f480
    void SetReplacedByCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x20dd920
    const GameCore::Definition::DistrictReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x228f540
    void SetReplacesCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x21d5a90
    const GameCore::Definition::FeatureReferenceCollection & GetRequiredFeatures() const;
    // XP2 declaration 0x228f570
    void SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
    const GameCore::Definition::StartingBuildingReferenceCollection & GetStartingBuildingCollection() const;
    // XP2 declaration 0x228f5a0
    void SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
    const GameCore::Definition::District_TradeRouteYieldReferenceCollection & GetTradeRouteYieldChanges() const;
    // XP2 declaration 0x228f890
    void SetTradeRouteYieldChanges(GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x20a0ff0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x228f950
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2a3e2a0
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x228f980
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x231ba30
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

namespace GameCore::Definition {

class DistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f4bb0
    static GameCore::Definition::District * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f51d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f51e0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d5910
inline int32 District::GetMaintenance() const {
    return m_Maintenance;
}

// Linux XP2 RVA 0x1fcccf0
inline uint32 District::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2500
inline bool District::IsInternalOnly() const {
    return m_InternalOnly;
}

// Linux XP2 RVA 0x2704970
inline int32 District::GetTravelTime() const {
    return m_TravelTime;
}

// Linux XP2 RVA 0x20a0ff0
inline const GameCore::Definition::Trait * District::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x20a1000
inline bool District::IsCityCenter() const { return m_CityCenter; }

} // namespace GameCore::Definition

// Linux XP2 RVA 0x1fe5b80
inline uint32 GameCore::Definition::District::GetTypeHash() const {
    return m_DistrictTypeHash;
}

// Linux XP2 RVA 0x1fe24f0
inline bool GameCore::Definition::District::IsOnePerCity() const {
    return m_OnePerCity;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d57f0
inline const District_AdjacencyReferenceCollection & District::GetAdjacencyYieldChanges() const {
    return m_AdjacencyYieldChanges;
}

// Linux XP2 RVA 0x21d58d0
inline bool District::IsAqueduct() const {
    return m_Aqueduct;
}

// Linux XP2 RVA 0x21d58e0
inline int32 District::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x200dd20
inline uint32 District::GetMilitaryDomainHash() const {
    return m_MilitaryDomainHash;
}

// Linux XP2 RVA 0x20dd970
inline const BuildingReferenceCollection & District::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d5920
inline const District_GreatPersonPointReferenceCollection & District::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}

// Linux XP2 RVA 0x21d5970
inline int32 District::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x21d5a50
inline const ProjectReferenceCollection & District::GetProjectCollection() const {
    return m_ProjectCollection;
}

// Linux XP2 RVA 0x284bfa0
inline int32 District::GetEntertainment() const {
    return m_Entertainment;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x2883220
inline bool District::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

// Linux XP2 RVA 0x20dd920
inline const DistrictReplaceReferenceCollection & District::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x28bcf20
inline bool District::IsCaptureRemovesDistrict() const {
    return m_CaptureRemovesDistrict;
}

// Linux XP2 RVA 0x1fe2550
inline const Technology * District::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2570
inline const Civic * District::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f51f0
void ResolveReferences_DistrictAdjacencyAppealYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::Adjacent_AppealYieldChangeCollection & adjacent_AppealYieldChangeDefinitions);
// XP2 declaration 0x21f5200
void ResolveReferences_DistrictAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::District_AdjacencyCollection & district_AdjacencyDefinitions);
// XP2 declaration 0x21f5210
void ResolveReferences_DistrictAppealHousingChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::AppealHousingChangeCollection & appealHousingChangeDefinitions);
// XP2 declaration 0x21f5220
void ResolveReferences_DistrictBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21f5230
void ResolveReferences_DistrictCitizenGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::District_CitizenGreatPersonPointCollection & district_CitizenGreatPersonPointDefinitions);
// XP2 declaration 0x21f5240
void ResolveReferences_DistrictCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::District_CitizenYieldChangeCollection & district_CitizenYieldChangeDefinitions);
// XP2 declaration 0x21f5250
void ResolveReferences_DistrictExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::ExcludedDistrictCollection & excludedDistrictDefinitions);
// XP2 declaration 0x21f5260
void ResolveReferences_DistrictGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::District_GreatPersonPointCollection & district_GreatPersonPointDefinitions);
// XP2 declaration 0x21f5270
void ResolveReferences_DistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::MutuallyExclusiveDistrictCollection & mutuallyExclusiveDistrictDefinitions);
// XP2 declaration 0x21f5280
void ResolveReferences_DistrictPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f5290
void ResolveReferences_DistrictPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21f52a0
void ResolveReferences_DistrictProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::ProjectCollection & projectDefinitions);
// XP2 declaration 0x21f52b0
void ResolveReferences_DistrictReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::DistrictReplaceCollection & districtReplaceDefinitions);
// XP2 declaration 0x21f52c0
void ResolveReferences_DistrictReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::DistrictReplaceCollection & districtReplaceDefinitions);
// XP2 declaration 0x21f52d0
void ResolveReferences_DistrictRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21f52e0
void ResolveReferences_DistrictStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::StartingBuildingCollection & startingBuildingDefinitions);
// XP2 declaration 0x21f52f0
void ResolveReferences_DistrictTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::District_TradeRouteYieldCollection & district_TradeRouteYieldDefinitions);
// XP2 declaration 0x21f5300
void ResolveReferences_DistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::TraitCollection & traitDefinitions);
// XP2 declaration 0x21f5310
void ResolveReferences_DistrictValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & district, const GameCore::Definition::TerrainCollection & terrainDefinitions);

} // namespace GameCore::Definition
