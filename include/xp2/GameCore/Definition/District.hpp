#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District : public GameCore::Definition::IProperties {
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
    District();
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
    void SetCitizenSlots(const xp2::Type<"GameCore::Optional<int>"> & citizenSlots);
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
    void SetHitPoints(const xp2::Type<"GameCore::Optional<int>"> & hitPoints);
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
    void SetIsZOC(const xp2::Type<"GameCore::Optional<bool>"> & zOC);
    // XP2 declaration 0x227ad20
    // XP2 declaration 0x227ae70
    virtual ~District();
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
    xp2::Type<"GameCore::Optional<bool>"> IsZOC() const;
    // XP2 declaration 0x284bfb0
    const char * GetName() const;
    // XP2 declaration 0x2a81250
    const char * GetPrereqCivic() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CostProgressionModelHash;  // 0x18
    uint32_t m_DistrictTypeHash;  // 0x1c
    uint32_t m_MilitaryDomainHash;  // 0x20
    uint32_t m_PlunderTypeHash;  // 0x24
    int32_t m_AirSlots;  // 0x28
    int32_t m_Appeal;  // 0x2c
    int32_t m_CityStrengthModifier;  // 0x30
    int32_t m_Cost;  // 0x34
    int32_t m_CostProgressionParam1;  // 0x38
    int32_t m_Entertainment;  // 0x3c
    int32_t m_Housing;  // 0x40
    int32_t m_Maintenance;  // 0x44
    int32_t m_PlunderAmount;  // 0x48
    int32_t m_TravelTime;  // 0x4c
    xp2::Type<"GameCore::Optional<int>"> m_CitizenSlots;  // 0x50
    xp2::Type<"GameCore::Optional<int>"> m_HitPoints;  // 0x58
    float m_MaxPerPlayer;  // 0x60
    String::Basic m_CostProgressionModel;  // 0x68
    String::Basic m_DistrictType;  // 0x70
    String::Basic m_MilitaryDomain;  // 0x78
    String::Basic m_Name;  // 0x80
    String::Basic m_PlunderType;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0xb0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0xc0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0xd0
    bool m_AdjacentToLand;  // 0xe0
    bool m_AllowsHolyCity;  // 0xe0
    bool m_Aqueduct;  // 0xe0
    bool m_CanAttack;  // 0xe0
    bool m_CaptureRemovesBuildings;  // 0xe0
    bool m_CaptureRemovesCityDefenses;  // 0xe0
    bool m_CaptureRemovesDistrict;  // 0xe0
    bool m_CityCenter;  // 0xe0
    bool m_Coast;  // 0xe1
    bool m_FreeEmbark;  // 0xe1
    bool m_InternalOnly;  // 0xe1
    bool m_NoAdjacentCity;  // 0xe1
    bool m_OnePerCity;  // 0xe1
    bool m_RequiresPlacement;  // 0xe1
    bool m_RequiresPopulation;  // 0xe1
    bool m_TradeEmbark;  // 0xe1
    xp2::Type<"GameCore::Optional<bool>"> m_ZOC;  // 0xe2
    GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection m_AdjacencyAppealYieldChanges;  // 0xe8
    GameCore::Definition::District_AdjacencyReferenceCollection m_AdjacencyYieldChanges;  // 0x100
    GameCore::Definition::AppealHousingChangeReferenceCollection m_AppealHousingChangeReference;  // 0x118
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;  // 0x130
    GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection m_CitizenGreatPersonPointsReference;  // 0x148
    GameCore::Definition::District_CitizenYieldChangeReferenceCollection m_CitizenYieldChangesReference;  // 0x160
    GameCore::Definition::ExcludedDistrictReferenceCollection m_ExclusionReference;  // 0x178
    GameCore::Definition::District_GreatPersonPointReferenceCollection m_GreatPersonPointsReference;  // 0x190
    GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection m_MutuallyExclusiveDistrictReference;  // 0x1a8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x1c0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x1c8
    GameCore::Definition::ProjectReferenceCollection m_ProjectCollection;  // 0x1d0
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacedByCollection;  // 0x1e8
    GameCore::Definition::DistrictReplaceReferenceCollection m_ReplacesCollection;  // 0x200
    GameCore::Definition::FeatureReferenceCollection m_RequiredFeatures;  // 0x218
    GameCore::Definition::StartingBuildingReferenceCollection m_StartingBuildingCollection;  // 0x230
    GameCore::Definition::District_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges;  // 0x248
    const GameCore::Definition::Trait * m_TraitReference;  // 0x260
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // 0x268
};

} // namespace xp2::GameCore::Definition
