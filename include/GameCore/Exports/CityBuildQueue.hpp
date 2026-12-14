#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICityBuildQueue1.hpp"

namespace GameCore::Exports {

class CityBuildQueue : public GameCore::Interfaces::ICityBuildQueue1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue);
    CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue);
    ~CityBuildQueue();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7a670
    bool CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const override;
    // XP2 declaration 0x2c7a6e0
    int GetProductionYield() const override;
    // XP2 declaration 0x2c7a720
    int GetTurnsLeft() const override;
    // XP2 declaration 0x2c7a740
    int GetTurnsLeft(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7a760
    bool HasProductionProgress(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7a780
    bool HasProductionProgress(GameCore::UnitTypes eUnit) const override;
    // XP2 declaration 0x2c7a7a0
    bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7a7c0
    bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const override;
    // XP2 declaration 0x2c7a7e0
    bool HasProductionProgress(GameCore::ProjectTypes eProject) const override;
    // XP2 declaration 0x2c7a800
    int GetPercentComplete(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7a820
    int GetPercentComplete(GameCore::UnitTypes eUnit) const override;
    // XP2 declaration 0x2c7a840
    int GetPercentComplete(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7a860
    int GetPercentComplete(GameCore::DistrictTypes eDistrict) const override;
    // XP2 declaration 0x2c7a880
    int GetPercentComplete(GameCore::ProjectTypes eProject) const override;
    // XP2 declaration 0x2c7a8a0
    int GetProgress(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7a8c0
    int GetProgress(GameCore::UnitTypes eUnit) const override;
    // XP2 declaration 0x2c7a8e0
    int GetProgress(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7a900
    int GetProgress(GameCore::DistrictTypes eDistrict) const override;
    // XP2 declaration 0x2c7a920
    int GetProgress(GameCore::ProjectTypes eProject) const override;
    // XP2 declaration 0x2c7a940
    unsigned int GetCurrentProductionTypeHash() const override;
    // XP2 declaration 0x2c7a960
    GameCore::BuildingTypes GetCurrentProductionBuilding() const override;
    // XP2 declaration 0x2c7a980
    GameCore::DistrictTypes GetCurrentProductionDistrict() const override;
    // XP2 declaration 0x2c7a9a0
    GameCore::UnitTypes GetCurrentProductionUnit() const override;
    // XP2 declaration 0x2c7a9c0
    GameCore::ProjectTypes GetCurrentProductionProject() const override;
    // XP2 declaration 0x2c7a9e0
    bool HasBeenPlaced(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7aa00
    bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7aa20
    bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const override;
    // XP2 declaration 0x2c7aa40
    int GetConstructionPlot(GameCore::HashID eProductionHash) const override;
    // XP2 declaration 0x2c7aa60
    int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7aa80
    int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const override;
    // XP2 declaration 0x2c7aaa0
    // DWARF: virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::CityBuildQueue::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c7aab0
    // DWARF: virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::CityBuildQueue::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
    // XP2 declaration 0x2c7aac0
    unsigned int GetConstructionLocationListSize() const override;
    // XP2 declaration 0x2c7aae0
    unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ab00
    unsigned int GetUnitListSize() const override;
    // XP2 declaration 0x2c7ab20
    void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ab40
    void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ab60
    unsigned int GetBuildingListSize() const override;
    // XP2 declaration 0x2c7ab80
    void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7aba0
    void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7abc0
    unsigned int GetDistrictListSize() const override;
    // XP2 declaration 0x2c7abe0
    void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ac00
    void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ac20
    unsigned int GetProjectListSize() const override;
    // XP2 declaration 0x2c7ac40
    void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7ac60
    void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::BuildQueue * m_pkBuildQueue;  // 0x8
    const GameCore::Cache::City::BuildQueue * m_pkCacheBuildQueue;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
