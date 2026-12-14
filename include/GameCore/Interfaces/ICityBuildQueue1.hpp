#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::CityBuildQueue::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ICityBuildQueue1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityBuildQueue1();
    static ::Types::GUID GetInterfaceId();

    virtual bool CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const = 0;
    virtual int GetProductionYield() const = 0;
    virtual int GetTurnsLeft() const = 0;
    virtual int GetTurnsLeft(GameCore::HashID eProductionHash) const = 0;
    virtual bool HasProductionProgress(GameCore::HashID eProductionHash) const = 0;
    virtual bool HasProductionProgress(GameCore::UnitTypes eUnit) const = 0;
    virtual bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const = 0;
    virtual bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const = 0;
    virtual bool HasProductionProgress(GameCore::ProjectTypes eProject) const = 0;
    virtual bool HasBeenPlaced(GameCore::HashID eProductionHash) const = 0;
    virtual bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const = 0;
    virtual bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const = 0;
    virtual int GetConstructionPlot(GameCore::HashID eProductionHash) const = 0;
    virtual int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const = 0;
    virtual int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const = 0;
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
    virtual unsigned int GetConstructionLocationListSize() const = 0;
    virtual unsigned int GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual int GetPercentComplete(GameCore::HashID eProductionHash) const = 0;
    virtual int GetPercentComplete(GameCore::UnitTypes eUnit) const = 0;
    virtual int GetPercentComplete(GameCore::BuildingTypes eBuilding) const = 0;
    virtual int GetPercentComplete(GameCore::DistrictTypes eDistrict) const = 0;
    virtual int GetPercentComplete(GameCore::ProjectTypes eProject) const = 0;
    virtual int GetProgress(GameCore::HashID eProductionHash) const = 0;
    virtual int GetProgress(GameCore::UnitTypes eUnit) const = 0;
    virtual int GetProgress(GameCore::BuildingTypes eBuilding) const = 0;
    virtual int GetProgress(GameCore::DistrictTypes eDistrict) const = 0;
    virtual int GetProgress(GameCore::ProjectTypes eProject) const = 0;
    virtual unsigned int GetCurrentProductionTypeHash() const = 0;
    virtual GameCore::BuildingTypes GetCurrentProductionBuilding() const = 0;
    virtual GameCore::DistrictTypes GetCurrentProductionDistrict() const = 0;
    virtual GameCore::UnitTypes GetCurrentProductionUnit() const = 0;
    virtual GameCore::ProjectTypes GetCurrentProductionProject() const = 0;
    virtual unsigned int GetUnitListSize() const = 0;
    virtual void GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetBuildingListSize() const = 0;
    virtual void GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetDistrictListSize() const = 0;
    virtual void GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetProjectListSize() const = 0;
    virtual void GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const = 0;
};

} // namespace GameCore::Interfaces
