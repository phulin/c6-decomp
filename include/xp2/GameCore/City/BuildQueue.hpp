#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/BuildQueueType.hpp"

namespace xp2::GameCore::City {

class BuildQueue : private GameCore::City::BuildQueueType {
public:
    class ProgressUpdateParameters;
    // XP2 declaration 0x285ce10
    void RestoreVisualState();
    // XP2 declaration 0x285ce20
    void RestoreVisibility();
    // XP2 declaration 0x285ce30
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
protected:
    // XP2 declaration 0x285d290
    unsigned int GetConstructionLocationListSize() const;
    // XP2 declaration 0x285d2a0
    unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d300
    unsigned int GetUnitListSize() const;
    // XP2 declaration 0x285d310
    void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d370
    void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d3d0
    void GetUnitsCorpsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d430
    void GetUnitsArmyCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d490
    void GetUnitsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d510
    void GetUnitsCorpsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d5a0
    void GetUnitsArmyResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d630
    unsigned int GetBuildingListSize() const;
    // XP2 declaration 0x285d640
    void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d6a0
    void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d700
    unsigned int GetDistrictListSize() const;
    // XP2 declaration 0x285d710
    void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d770
    void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d7d0
    unsigned int GetProjectListSize() const;
    // XP2 declaration 0x285d7e0
    void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x285d840
    void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const;
private:
    xp2::Type<"const uint"> CITY_BUILD_QUEUE_LOG;
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x1e8
    GameCore::YieldTypes m_eYield;  // 0x1f0
    GameCore::FixedPoint m_xProductionOverflow;  // 0x1f4
    GameCore::FixedPoint m_xProductionSalvage;  // 0x1f8
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_abFeaturesValidWonders;  // 0x200
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axBuildingProgress;  // 0x218
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axUnitProgress;  // 0x230
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axDistrictProgress;  // 0x248
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axProjectProgress;  // 0x260
    xp2::Type<"GameCore::City::BuildQueue::PlotIndexVector"> m_aiZoningPlot;  // 0x278
    xp2::Type<"GameCore::City::BuildQueue::PlotIndexVector"> m_aiConstructionPlot;  // 0x290
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axBuildingProductionMultiplier;  // 0x2a8
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axUnitProductionMultiplier;  // 0x2c0
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axDistrictProductionMultiplier;  // 0x2d8
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axProjectProductionMultiplier;  // 0x2f0
    GameCore::FixedPoint m_xWonderProductionMultiplier;  // 0x308
    GameCore::FixedPoint m_xRiverWonderProductionMultiplier;  // 0x30c
    GameCore::FixedPoint m_xRiverDistrictProductionMultiplier;  // 0x310
    GameCore::FixedPoint m_xBuildingProductionModifier;  // 0x314
    GameCore::FixedPoint m_xBuildingNonWonderProductionModifier;  // 0x318
    GameCore::FixedPoint m_xCityUnitProductionModifier;  // 0x31c
    GameCore::FixedPoint m_xDistrictProductionModifier;  // 0x320
    GameCore::FixedPoint m_xAdjacentCityRiverBuildingProductionMultiplier;  // 0x324
    GameCore::FixedPoint m_xAdjacentCityRiverDistrictProductionMultiplier;  // 0x328
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axDistrictAdjacentNaturalWonderProductionModifier;  // 0x330
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axWonderAdjacentNaturalWonderProductionModifier;  // 0x348
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiExtraUnitCopy;  // 0x360
    GameCore::City::FeatureOverrideList m_aFeatureOverrides;  // 0x378
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axCorpsArmyDiscount;  // 0x390
    unsigned int m_uiPreviousProductionTypeHash;  // 0x3a8
    bool m_bRequiresFrontCheck;  // 0x3ac
    bool m_bIgnoreStrategicResourceRequirements;  // 0x3ad
    GameCore::FixedPoint m_xStrategicResourceRequirementModifier;  // 0x3b0
    GameCore::City::DistrictBuildingProductionModifierList m_aDistrictBuildingProductionModifiers;  // 0x3b8
};

class BuildQueue::ProgressUpdateParameters {
public:
    // XP2 declaration 0x285f5d0
    ~ProgressUpdateParameters();
private:
    GameCore::FixedPoint xProgress;  // 0x0
    GameCore::FixedPoint xCurrentProgress;  // 0x4
    GameCore::FixedPoint xTotalBonuses;  // 0x8
    String::Basic itemBeingBuilt;  // 0x10
};

} // namespace xp2::GameCore::City
