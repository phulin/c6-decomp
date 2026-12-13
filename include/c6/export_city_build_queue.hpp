#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityBuildQueue
namespace GameCore::Exports {
class CityBuildQueue : public GameCore::Interfaces::ICityBuildQueue1 {
public:
    // XP2 declaration 0x2c7a570
    CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue);
    // XP2 declaration 0x2c7a5b0
    CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue);
    // XP2 declaration 0x2c7a5f0
    ~CityBuildQueue();
    // XP2 declaration 0x2c7a600
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7a670
    virtual bool CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const;  // virtual slot 2
    // XP2 declaration 0x2c7a6e0
    virtual int GetProductionYield() const;  // virtual slot 3
    // XP2 declaration 0x2c7a720
    virtual int GetTurnsLeft() const;  // virtual slot 4
    // XP2 declaration 0x2c7a740
    virtual int GetTurnsLeft(GameCore::HashID eProductionHash) const;  // virtual slot 5
    // XP2 declaration 0x2c7a760
    virtual bool HasProductionProgress(GameCore::HashID eProductionHash) const;  // virtual slot 6
    // XP2 declaration 0x2c7a9e0
    virtual bool HasBeenPlaced(GameCore::HashID eProductionHash) const;  // virtual slot 11
    // XP2 declaration 0x2c7aa00
    virtual bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;  // virtual slot 12
    // XP2 declaration 0x2c7aa20
    virtual bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;  // virtual slot 13
    // XP2 declaration 0x2c7aa40
    virtual int GetConstructionPlot(GameCore::HashID eProductionHash) const;  // virtual slot 14
    // XP2 declaration 0x2c7aa60
    virtual int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;  // virtual slot 15
    // XP2 declaration 0x2c7aa80
    virtual int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;  // virtual slot 16
    // XP2 declaration 0x2c7a780
    virtual bool HasProductionProgress(GameCore::UnitTypes eUnit) const;  // virtual slot 7
    // XP2 declaration 0x2c7a7a0
    virtual bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;  // virtual slot 8
    // XP2 declaration 0x2c7a7c0
    virtual bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;  // virtual slot 9
    // XP2 declaration 0x2c7a7e0
    virtual bool HasProductionProgress(GameCore::ProjectTypes eProject) const;  // virtual slot 10
    // XP2 declaration 0x2c7a800
    virtual int GetPercentComplete(GameCore::HashID eProductionHash) const;  // virtual slot 21
    // XP2 declaration 0x2c7a820
    virtual int GetPercentComplete(GameCore::UnitTypes eUnit) const;  // virtual slot 22
    // XP2 declaration 0x2c7a840
    virtual int GetPercentComplete(GameCore::BuildingTypes eBuilding) const;  // virtual slot 23
    // XP2 declaration 0x2c7a860
    virtual int GetPercentComplete(GameCore::DistrictTypes eDistrict) const;  // virtual slot 24
    // XP2 declaration 0x2c7a880
    virtual int GetPercentComplete(GameCore::ProjectTypes eProject) const;  // virtual slot 25
    // XP2 declaration 0x2c7a8a0
    virtual int GetProgress(GameCore::HashID eProductionHash) const;  // virtual slot 26
    // XP2 declaration 0x2c7a8c0
    virtual int GetProgress(GameCore::UnitTypes eUnit) const;  // virtual slot 27
    // XP2 declaration 0x2c7a8e0
    virtual int GetProgress(GameCore::BuildingTypes eBuilding) const;  // virtual slot 28
    // XP2 declaration 0x2c7a900
    virtual int GetProgress(GameCore::DistrictTypes eDistrict) const;  // virtual slot 29
    // XP2 declaration 0x2c7a920
    virtual int GetProgress(GameCore::ProjectTypes eProject) const;  // virtual slot 30
    // XP2 declaration 0x2c7a940
    virtual uint GetCurrentProductionTypeHash() const;  // virtual slot 31
    // XP2 declaration 0x2c7a960
    virtual GameCore::BuildingTypes GetCurrentProductionBuilding() const;  // virtual slot 32
    // XP2 declaration 0x2c7a980
    virtual GameCore::DistrictTypes GetCurrentProductionDistrict() const;  // virtual slot 33
    // XP2 declaration 0x2c7a9a0
    virtual GameCore::UnitTypes GetCurrentProductionUnit() const;  // virtual slot 34
    // XP2 declaration 0x2c7a9c0
    virtual GameCore::ProjectTypes GetCurrentProductionProject() const;  // virtual slot 35
    // XP2 declaration 0x2c7aaa0
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 * pkData);  // virtual slot 17
    // XP2 declaration 0x2c7aab0
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 18
    // XP2 declaration 0x2c7aac0
    virtual uint GetConstructionLocationListSize() const;  // virtual slot 19
    // XP2 declaration 0x2c7aae0
    virtual uint GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const;  // virtual slot 20
    // XP2 declaration 0x2c7ab00
    virtual uint GetUnitListSize() const;  // virtual slot 36
    // XP2 declaration 0x2c7ab20
    virtual void GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 37
    // XP2 declaration 0x2c7ab40
    virtual void GetUnitsCost(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 38
    // XP2 declaration 0x2c7ab60
    virtual uint GetBuildingListSize() const;  // virtual slot 39
    // XP2 declaration 0x2c7ab80
    virtual void GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 40
    // XP2 declaration 0x2c7aba0
    virtual void GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 41
    // XP2 declaration 0x2c7abc0
    virtual uint GetDistrictListSize() const;  // virtual slot 42
    // XP2 declaration 0x2c7abe0
    virtual void GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 43
    // XP2 declaration 0x2c7ac00
    virtual void GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 44
    // XP2 declaration 0x2c7ac20
    virtual uint GetProjectListSize() const;  // virtual slot 45
    // XP2 declaration 0x2c7ac40
    virtual void GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 46
    // XP2 declaration 0x2c7ac60
    virtual void GetProjectsCost(int * pkBuffer, uint uiBufferSize) const;  // virtual slot 47
protected:
    GameCore::City::BuildQueue * m_pkBuildQueue;  // offset 0x8
    const GameCore::Cache::City::BuildQueue * m_pkCacheBuildQueue;  // offset 0x10
    // XP2 declaration 0x2c7a660
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7acc0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7acd0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7a550
    static void operator delete(void * p);
    // XP2 declaration 0x2c7a560
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
