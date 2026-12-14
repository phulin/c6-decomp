#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityBuildQueue1.hpp"

namespace xp2::GameCore::Exports {

class CityBuildQueue : public GameCore::Interfaces::ICityBuildQueue1 {
public:
    // XP2 declaration 0x2c7a550
    static void operator delete(void * p);
    // XP2 declaration 0x2c7a560
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7a570
    CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue);
    // XP2 declaration 0x2c7a5b0
    CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue);
    // XP2 declaration 0x2c7a5f0
    ~CityBuildQueue();
    // XP2 declaration 0x2c7a600
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7a660
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7a670
    virtual bool CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2c7a6e0
    virtual int GetProductionYield() const;
    // XP2 declaration 0x2c7a720
    virtual int GetTurnsLeft() const;
    // XP2 declaration 0x2c7a740
    virtual int GetTurnsLeft(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7a760
    virtual bool HasProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7a780
    virtual bool HasProductionProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2c7a7a0
    virtual bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7a7c0
    virtual bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c7a7e0
    virtual bool HasProductionProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2c7a800
    virtual int GetPercentComplete(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7a820
    virtual int GetPercentComplete(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2c7a840
    virtual int GetPercentComplete(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7a860
    virtual int GetPercentComplete(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c7a880
    virtual int GetPercentComplete(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2c7a8a0
    virtual int GetProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7a8c0
    virtual int GetProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2c7a8e0
    virtual int GetProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7a900
    virtual int GetProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c7a920
    virtual int GetProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2c7a940
    virtual unsigned int GetCurrentProductionTypeHash() const;
    // XP2 declaration 0x2c7a960
    virtual GameCore::BuildingTypes GetCurrentProductionBuilding() const;
    // XP2 declaration 0x2c7a980
    virtual GameCore::DistrictTypes GetCurrentProductionDistrict() const;
    // XP2 declaration 0x2c7a9a0
    virtual GameCore::UnitTypes GetCurrentProductionUnit() const;
    // XP2 declaration 0x2c7a9c0
    virtual GameCore::ProjectTypes GetCurrentProductionProject() const;
    // XP2 declaration 0x2c7a9e0
    virtual bool HasBeenPlaced(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7aa00
    virtual bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7aa20
    virtual bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c7aa40
    virtual int GetConstructionPlot(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2c7aa60
    virtual int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7aa80
    virtual int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c7aaa0
    // DWARF: virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::CityBuildQueue::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c7aab0
    // DWARF: virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::CityBuildQueue::Reflection::Variants1"> * pkData, bool bOnlyChanged);
    // XP2 declaration 0x2c7aac0
    virtual unsigned int GetConstructionLocationListSize() const;
    // XP2 declaration 0x2c7aae0
    virtual unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ab00
    virtual unsigned int GetUnitListSize() const;
    // XP2 declaration 0x2c7ab20
    virtual void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ab40
    virtual void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ab60
    virtual unsigned int GetBuildingListSize() const;
    // XP2 declaration 0x2c7ab80
    virtual void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7aba0
    virtual void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7abc0
    virtual unsigned int GetDistrictListSize() const;
    // XP2 declaration 0x2c7abe0
    virtual void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ac00
    virtual void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ac20
    virtual unsigned int GetProjectListSize() const;
    // XP2 declaration 0x2c7ac40
    virtual void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7ac60
    virtual void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const;
protected:
    // XP2 declaration 0x2c7acc0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7acd0
    unsigned int DecrementReference();
private:
    GameCore::City::BuildQueue * m_pkBuildQueue;  // 0x8
    const GameCore::Cache::City::BuildQueue * m_pkCacheBuildQueue;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
