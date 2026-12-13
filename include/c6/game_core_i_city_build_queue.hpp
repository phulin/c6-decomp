#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityBuildQueue1
namespace GameCore::Interfaces {
class ICityBuildQueue1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7ac80
    ICityBuildQueue1();
    // XP2 declaration 0x2c7aca0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanProduce(GameCore::HashID, bool, const GameCore::PlotCoord &, Data::TypedVariantMap *) const = 0;  // virtual slot 2
    // No separate body
    virtual int GetProductionYield() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTurnsLeft() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetTurnsLeft(GameCore::HashID) const = 0;  // virtual slot 5
    // No separate body
    virtual bool HasProductionProgress(GameCore::HashID) const = 0;  // virtual slot 6
    // No separate body
    virtual bool HasProductionProgress(GameCore::UnitTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual bool HasProductionProgress(GameCore::BuildingTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual bool HasProductionProgress(GameCore::DistrictTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual bool HasProductionProgress(GameCore::ProjectTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual bool HasBeenPlaced(GameCore::HashID) const = 0;  // virtual slot 11
    // No separate body
    virtual bool HasBeenPlaced(GameCore::BuildingTypes) const = 0;  // virtual slot 12
    // No separate body
    virtual bool HasBeenPlaced(GameCore::DistrictTypes) const = 0;  // virtual slot 13
    // No separate body
    virtual int GetConstructionPlot(GameCore::HashID) const = 0;  // virtual slot 14
    // No separate body
    virtual int GetConstructionPlot(GameCore::BuildingTypes) const = 0;  // virtual slot 15
    // No separate body
    virtual int GetConstructionPlot(GameCore::DistrictTypes) const = 0;  // virtual slot 16
    // No separate body
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 *) = 0;  // virtual slot 17
    // No separate body
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 *, bool) = 0;  // virtual slot 18
    // No separate body
    virtual uint GetConstructionLocationListSize() const = 0;  // virtual slot 19
    // No separate body
    virtual uint GetConstructionLocationList(short *, uint) const = 0;  // virtual slot 20
    // No separate body
    virtual int GetPercentComplete(GameCore::HashID) const = 0;  // virtual slot 21
    // No separate body
    virtual int GetPercentComplete(GameCore::UnitTypes) const = 0;  // virtual slot 22
    // No separate body
    virtual int GetPercentComplete(GameCore::BuildingTypes) const = 0;  // virtual slot 23
    // No separate body
    virtual int GetPercentComplete(GameCore::DistrictTypes) const = 0;  // virtual slot 24
    // No separate body
    virtual int GetPercentComplete(GameCore::ProjectTypes) const = 0;  // virtual slot 25
    // No separate body
    virtual int GetProgress(GameCore::HashID) const = 0;  // virtual slot 26
    // No separate body
    virtual int GetProgress(GameCore::UnitTypes) const = 0;  // virtual slot 27
    // No separate body
    virtual int GetProgress(GameCore::BuildingTypes) const = 0;  // virtual slot 28
    // No separate body
    virtual int GetProgress(GameCore::DistrictTypes) const = 0;  // virtual slot 29
    // No separate body
    virtual int GetProgress(GameCore::ProjectTypes) const = 0;  // virtual slot 30
    // No separate body
    virtual uint GetCurrentProductionTypeHash() const = 0;  // virtual slot 31
    // No separate body
    virtual GameCore::BuildingTypes GetCurrentProductionBuilding() const = 0;  // virtual slot 32
    // No separate body
    virtual GameCore::DistrictTypes GetCurrentProductionDistrict() const = 0;  // virtual slot 33
    // No separate body
    virtual GameCore::UnitTypes GetCurrentProductionUnit() const = 0;  // virtual slot 34
    // No separate body
    virtual GameCore::ProjectTypes GetCurrentProductionProject() const = 0;  // virtual slot 35
    // No separate body
    virtual uint GetUnitListSize() const = 0;  // virtual slot 36
    // No separate body
    virtual void GetUnitsProgress(int *, uint) const = 0;  // virtual slot 37
    // No separate body
    virtual void GetUnitsCost(int *, uint) const = 0;  // virtual slot 38
    // No separate body
    virtual uint GetBuildingListSize() const = 0;  // virtual slot 39
    // No separate body
    virtual void GetBuildingsProgress(int *, uint) const = 0;  // virtual slot 40
    // No separate body
    virtual void GetBuildingsCost(int *, uint) const = 0;  // virtual slot 41
    // No separate body
    virtual uint GetDistrictListSize() const = 0;  // virtual slot 42
    // No separate body
    virtual void GetDistrictsProgress(int *, uint) const = 0;  // virtual slot 43
    // No separate body
    virtual void GetDistrictsCost(int *, uint) const = 0;  // virtual slot 44
    // No separate body
    virtual uint GetProjectListSize() const = 0;  // virtual slot 45
    // No separate body
    virtual void GetProjectsProgress(int *, uint) const = 0;  // virtual slot 46
    // No separate body
    virtual void GetProjectsCost(int *, uint) const = 0;  // virtual slot 47
};
}
#endif // XP2 scaffold
