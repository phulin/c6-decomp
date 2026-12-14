#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::CityBuildings::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ICityBuildings1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityBuildings1();
    static ::Types::GUID GetInterfaceId();

    virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
    virtual unsigned int GetBuildingLocationListSize() const = 0;
    virtual unsigned int GetBuildingLocationList(short * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetWonderCount() const = 0;
    virtual bool IsPillaged(GameCore::BuildingTypes eBuilding) const = 0;
    virtual bool HasBuilding(GameCore::BuildingTypes eBuilding) const = 0;
    virtual int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const = 0;
};

} // namespace GameCore::Interfaces
