#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class BuildQueue {
public:
    class Values;
    // XP2 declaration 0x27096e0
    BuildQueue(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27096f0
    void Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects);
    // XP2 declaration 0x2709700
    void Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x2709730
    // DWARF: static void Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues);
    static void Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const xp2::Type<"GameCore::Cache::City::BuildQueue::Values"> & kValues);
    // XP2 declaration 0x2709a90
    // DWARF: static void Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues);
    static void Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, xp2::Type<"GameCore::Cache::City::BuildQueue::Values"> & kValues);
public:
    // XP2 declaration 0x2709de0
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2709df0
    const GameCore::Cache::City::BuildQueueNode * GetAt(unsigned int uiIndex) const;
    // XP2 declaration 0x2709e30
    unsigned int GetSize() const;
    // XP2 declaration 0x2709e40
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2709e50
    int GetProductionYield() const;
    // XP2 declaration 0x2709e60
    int GetProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2709f40
    int GetUnitProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2709f60
    int GetDistrictProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2709f80
    int GetBuildingProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2709fa0
    int GetProjectProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2709fc0
    int GetUnitCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2709fe0
    int GetUnitCorpsCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a000
    int GetUnitArmyCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a020
    int GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x270a070
    int GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a090
    int GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a0b0
    int GetBuildingCost(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270a0d0
    int GetDistrictCost(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270a0f0
    int GetProjectCost(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270a110
    uint32_t GetPreviousProductionTypeHash() const;
    // XP2 declaration 0x270a120
    uint32_t GetCurrentProductionTypeHash() const;
    // XP2 declaration 0x270a190
    GameCore::BuildingTypes GetCurrentProductionBuilding() const;
    // XP2 declaration 0x270a200
    GameCore::DistrictTypes GetCurrentProductionDistrict() const;
    // XP2 declaration 0x270a270
    GameCore::UnitTypes GetCurrentProductionUnit() const;
    // XP2 declaration 0x270a2e0
    GameCore::ProjectTypes GetCurrentProductionProject() const;
    // XP2 declaration 0x270a350
    uint32_t GetCurrentProductionTypeModifier() const;
    // XP2 declaration 0x270a360
    // DWARF: bool CanProduce(uint eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, Data::TypedVariantMap * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, xp2::Type<"Data::TypedVariantMap"> * pkResults) const;
    // XP2 declaration 0x270a400
    bool CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a480
    // DWARF: bool CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, const xp2::Type<"Data::TypedVariantMap"> & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a530
    // DWARF: bool CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, const xp2::Type<"Data::TypedVariantMap"> & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a600
    // DWARF: bool CanProduce(const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(const xp2::Type<"Data::TypedVariantMap"> & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a650
    // DWARF: bool CanProduce(const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(const xp2::Type<"Data::TypedVariantMap"> & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a6c0
    int GetTurnsLeft() const;
    // XP2 declaration 0x270a730
    int GetTurnsLeft(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270a810
    int GetTurnsLeft(GameCore::HashID eProductionHash, unsigned int eTypeModifier) const;
    // XP2 declaration 0x270a900
    bool HasProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270a9e0
    bool HasProductionProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270aa00
    bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270aa20
    bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270aa40
    bool HasProductionProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270aa60
    bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270aaa0
    bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270aae0
    int GetConstructionPlot(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270ab80
    bool HasBeenPlaced(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270ab90
    int NumEntries(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270ac10
    int NumEntries(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270ac90
    int NumEntries(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270ad10
    int NumEntries(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270ad90
    int NumEntries(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270aea0
    int GetNumConstructionsAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x270aef0
    // DWARF: void GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const;
    void GetConstructionsAtLocation(int iPlotIndex, xp2::Type<"GameCore::Cache::City::BuildQueue::BuildingTypeArray"> & kBuildings) const;
    // XP2 declaration 0x270af70
    int GetPercentComplete(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270afe0
    int GetPercentComplete(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270b050
    int GetPercentComplete(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270b0c0
    int GetPercentComplete(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270b130
    int GetPercentComplete(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270b1a0
    int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270b1e0
    int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270b210
    unsigned int GetConstructionLocationListSize() const;
    // XP2 declaration 0x270b220
    unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b280
    unsigned int GetUnitListSize() const;
    // XP2 declaration 0x270b290
    void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b2f0
    void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b350
    void GetUnitsCorpsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b3b0
    void GetUnitsArmyCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b410
    void GetUnitsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b470
    void GetUnitsCorpsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b4d0
    void GetUnitsArmyResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b530
    unsigned int GetBuildingListSize() const;
    // XP2 declaration 0x270b540
    void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b5a0
    void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b600
    unsigned int GetDistrictListSize() const;
    // XP2 declaration 0x270b610
    void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b670
    void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b6d0
    unsigned int GetProjectListSize() const;
    // XP2 declaration 0x270b6e0
    void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x270b740
    void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x271b280
    ~BuildQueue();
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::BuildQueue::Values"> m_kValues;  // 0x8
};

class BuildQueue::Values {
public:
    // XP2 declaration 0x270b7a0
    Values();
    // XP2 declaration 0x270b9a0
    BuildQueue::Values & operator=(const BuildQueue::Values &);
    // XP2 declaration 0x270d4e0
    ~Values();
private:
    int m_iProductionYield;  // 0x0
    uint32_t m_uiCurrentProductionTypeHash;  // 0x4
    uint32_t m_uiPreviousProductionTypeHash;  // 0x8
    unsigned int m_uiCurrentProductionTypeModifier;  // 0xc
    GameCore::BuildingTypes m_eCurrentProductionBuilding;  // 0x10
    GameCore::DistrictTypes m_eCurrentProductionDistrict;  // 0x14
    GameCore::UnitTypes m_eCurrentProductionUnit;  // 0x18
    GameCore::ProjectTypes m_eCurrentProductionProject;  // 0x1c
    int m_iCurrentProductionTurnsLeft;  // 0x20
    int m_iCurrentProductionPercentComplete;  // 0x24
    xp2::Type<"GameCore::CityBuildQueue::Reflection::Variants1"> m_kVariants;  // 0x28
    xp2::Type<"GameCore::Cache::City::BuildQueue::ConstructionLocationArray"> m_aiConstructionLoc;  // 0x30
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionProgressArray"> m_aiUnitProgress;  // 0x48
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionProgressArray"> m_aiBuildingProgress;  // 0x60
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionProgressArray"> m_aiDistrictProgress;  // 0x78
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionProgressArray"> m_aiProjectProgress;  // 0x90
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitCost;  // 0xa8
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitCorpsCost;  // 0xc0
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitArmyCost;  // 0xd8
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitResourceCost;  // 0xf0
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitCorpsResourceCost;  // 0x108
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiUnitArmyResourceCost;  // 0x120
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiBuildingCost;  // 0x138
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiDistrictCost;  // 0x150
    xp2::Type<"GameCore::Cache::City::BuildQueue::ProductionCostArray"> m_aiProjectCost;  // 0x168
    GameCore::Cache::City::BuildQueueType m_kQueue;  // 0x180
};

} // namespace xp2::GameCore::Cache::City
