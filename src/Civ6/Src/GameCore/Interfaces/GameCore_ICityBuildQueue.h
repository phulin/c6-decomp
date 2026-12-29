#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::CityBuildQueue::Reflection { struct Constants1; }
namespace GameCore::CityBuildQueue::Reflection { struct Variants1; }
namespace GameCore { class HashID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class ICityBuildQueue1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7aca0
    static ::Types::GUID GetInterfaceId();
    virtual bool CanProduce(GameCore::HashID, bool, const GameCore::PlotCoord &, ::Data::TypedVariantMap *) const = 0;
    virtual int GetProductionYield() const = 0;
    virtual int GetTurnsLeft() const = 0;
    virtual int GetTurnsLeft(GameCore::HashID) const = 0;
    virtual bool HasProductionProgress(GameCore::HashID) const = 0;
    virtual bool HasProductionProgress(GameCore::UnitTypes) const = 0;
    virtual bool HasProductionProgress(GameCore::BuildingTypes) const = 0;
    virtual bool HasProductionProgress(GameCore::DistrictTypes) const = 0;
    virtual bool HasProductionProgress(GameCore::ProjectTypes) const = 0;
    virtual bool HasBeenPlaced(GameCore::HashID) const = 0;
    virtual bool HasBeenPlaced(GameCore::BuildingTypes) const = 0;
    virtual bool HasBeenPlaced(GameCore::DistrictTypes) const = 0;
    virtual int GetConstructionPlot(GameCore::HashID) const = 0;
    virtual int GetConstructionPlot(GameCore::BuildingTypes) const = 0;
    virtual int GetConstructionPlot(GameCore::DistrictTypes) const = 0;
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityBuildQueue::Reflection::Variants1 *, bool) = 0;
    virtual uint GetConstructionLocationListSize() const = 0;
    virtual uint GetConstructionLocationList(short *, uint) const = 0;
    virtual int GetPercentComplete(GameCore::HashID) const = 0;
    virtual int GetPercentComplete(GameCore::UnitTypes) const = 0;
    virtual int GetPercentComplete(GameCore::BuildingTypes) const = 0;
    virtual int GetPercentComplete(GameCore::DistrictTypes) const = 0;
    virtual int GetPercentComplete(GameCore::ProjectTypes) const = 0;
    virtual int GetProgress(GameCore::HashID) const = 0;
    virtual int GetProgress(GameCore::UnitTypes) const = 0;
    virtual int GetProgress(GameCore::BuildingTypes) const = 0;
    virtual int GetProgress(GameCore::DistrictTypes) const = 0;
    virtual int GetProgress(GameCore::ProjectTypes) const = 0;
    virtual uint GetCurrentProductionTypeHash() const = 0;
    virtual GameCore::BuildingTypes GetCurrentProductionBuilding() const = 0;
    virtual GameCore::DistrictTypes GetCurrentProductionDistrict() const = 0;
    virtual GameCore::UnitTypes GetCurrentProductionUnit() const = 0;
    virtual GameCore::ProjectTypes GetCurrentProductionProject() const = 0;
    virtual uint GetUnitListSize() const = 0;
    virtual void GetUnitsProgress(int *, uint) const = 0;
    virtual void GetUnitsCost(int *, uint) const = 0;
    virtual uint GetBuildingListSize() const = 0;
    virtual void GetBuildingsProgress(int *, uint) const = 0;
    virtual void GetBuildingsCost(int *, uint) const = 0;
    virtual uint GetDistrictListSize() const = 0;
    virtual void GetDistrictsProgress(int *, uint) const = 0;
    virtual void GetDistrictsCost(int *, uint) const = 0;
    virtual uint GetProjectListSize() const = 0;
    virtual void GetProjectsProgress(int *, uint) const = 0;
    virtual void GetProjectsCost(int *, uint) const = 0;
};

} // namespace GameCore::Interfaces

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildQueue_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityBuildQueue1::GetInterfaceId() {
    static const ::Types::GUID id = {0xbc215aaa, 0xab5c, 0x4d8b,
            {0xb6, 0x23, 0x9a, 0x1d, 0xab, 0x55, 0x2e, 0xe5}};
    return id;
}
}
