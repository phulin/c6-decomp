#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/City/BuildQueueType.hpp"

namespace GameCore::CityBuildQueue::Reflection {
struct Variants1 {};
}

namespace GameCore::Cache::City {

using BuildQueueType = GameCore::City::BuildQueueType;

class BuildQueue {
    friend class GameCore::Cache::CityBuildQueue::EventStream::Manager;
public:
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>;
    using ConstructionLocationArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>>;
    using ProductionCostArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    using ProductionProgressArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;

    class Values {
    public:
        Values();
        BuildQueue::Values & operator=(const BuildQueue::Values &);
        ~Values();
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
        GameCore::CityBuildQueue::Reflection::Variants1 m_kVariants;  // 0x28
        ConstructionLocationArray m_aiConstructionLoc;  // 0x30
        ProductionProgressArray m_aiUnitProgress;  // 0x48
        ProductionProgressArray m_aiBuildingProgress;  // 0x60
        ProductionProgressArray m_aiDistrictProgress;  // 0x78
        ProductionProgressArray m_aiProjectProgress;  // 0x90
        ProductionCostArray m_aiUnitCost;  // 0xa8
        ProductionCostArray m_aiUnitCorpsCost;  // 0xc0
        ProductionCostArray m_aiUnitArmyCost;  // 0xd8
        ProductionCostArray m_aiUnitResourceCost;  // 0xf0
        ProductionCostArray m_aiUnitCorpsResourceCost;  // 0x108
        ProductionCostArray m_aiUnitArmyResourceCost;  // 0x120
        ProductionCostArray m_aiBuildingCost;  // 0x138
        ProductionCostArray m_aiDistrictCost;  // 0x150
        ProductionCostArray m_aiProjectCost;  // 0x168
        GameCore::Cache::City::BuildQueueType m_kQueue;  // 0x180
    };

    BuildQueue(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects);
    void Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // DWARF: static void Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues);
    static void Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const Values & kValues);
    // DWARF: static void Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues);
    static void Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, Values & kValues);
public:
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    const GameCore::Cache::City::BuildQueueNode * GetAt(unsigned int uiIndex) const;
    unsigned int GetSize() const;
    GameCore::Cache::City::Instance * GetCity() const;
    int GetProductionYield() const;
    // XP2 declaration 0x2709e60
    int GetProductionProgress(GameCore::HashID eProductionHash) const;
    int GetUnitProgress(GameCore::UnitTypes eUnit) const;
    int GetDistrictProgress(GameCore::DistrictTypes eDistrict) const;
    int GetBuildingProgress(GameCore::BuildingTypes eBuilding) const;
    int GetProjectProgress(GameCore::ProjectTypes eProject) const;
    int GetUnitCost(GameCore::UnitTypes eUnit) const;
    int GetUnitCorpsCost(GameCore::UnitTypes eUnit) const;
    int GetUnitArmyCost(GameCore::UnitTypes eUnit) const;
    int GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    int GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const;
    int GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const;
    int GetBuildingCost(GameCore::BuildingTypes eBuilding) const;
    int GetDistrictCost(GameCore::DistrictTypes eDistrict) const;
    int GetProjectCost(GameCore::ProjectTypes eProject) const;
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
    uint32_t GetCurrentProductionTypeModifier() const;
    // XP2 declaration 0x270a360
    // DWARF: bool CanProduce(uint eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, Data::TypedVariantMap * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x270a400
    bool CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a480
    // DWARF: bool CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a530
    // DWARF: bool CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(unsigned int eProductionHash, const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a600
    // DWARF: bool CanProduce(const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a650
    // DWARF: bool CanProduce(const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    bool CanProduce(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a6c0
    int GetTurnsLeft() const;
    // XP2 declaration 0x270a730
    int GetTurnsLeft(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270a810
    int GetTurnsLeft(GameCore::HashID eProductionHash, unsigned int eTypeModifier) const;
    // XP2 declaration 0x270a900
    bool HasProductionProgress(GameCore::HashID eProductionHash) const;
    bool HasProductionProgress(GameCore::UnitTypes eUnit) const;
    bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;
    bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;
    bool HasProductionProgress(GameCore::ProjectTypes eProject) const;
    bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270aaa0
    bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270aae0
    int GetConstructionPlot(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270ab80
    bool HasBeenPlaced(GameCore::HashID eProductionHash) const;
    int NumEntries(GameCore::UnitTypes eUnit) const;
    int NumEntries(GameCore::BuildingTypes eBuilding) const;
    int NumEntries(GameCore::DistrictTypes eDistrict) const;
    int NumEntries(GameCore::ProjectTypes eProject) const;
    int NumEntries(GameCore::HashID eProductionHash) const;
    int GetNumConstructionsAtLocation(int iPlotIndex) const;
    // DWARF: void GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const;
    void GetConstructionsAtLocation(int iPlotIndex, BuildingTypeArray & kBuildings) const;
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
    int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270b1e0
    int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;
    unsigned int GetConstructionLocationListSize() const;
    unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const;
    unsigned int GetUnitListSize() const;
    void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsCorpsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsArmyCost(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsCorpsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetUnitsArmyResourceCost(int * pkBuffer, unsigned int uiBufferSize) const;
    unsigned int GetBuildingListSize() const;
    void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    unsigned int GetDistrictListSize() const;
    void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    unsigned int GetProjectListSize() const;
    void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    ~BuildQueue();
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


static_assert(offsetof(BuildQueue::Values, m_kQueue) == 0x180);
static_assert(offsetof(BuildQueue::Values, m_aiUnitCost) == 0xa8);
static_assert(offsetof(BuildQueue::Values, m_aiProjectCost) == 0x168);

} // namespace GameCore::Cache::City
