#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameNationalParks1 : public GameCore::Interfaces::ICvUnknown {
public:
    IGameNationalParks1();
    static ::Types::GUID GetInterfaceId();

    virtual unsigned int GetCount() const = 0;
    virtual void GetAtIndex(unsigned int uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const = 0;
    virtual bool GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const = 0;
    virtual bool FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const = 0;
    virtual bool HasParkAtLocation(const GameCore::PlotCoord & kLocation) const = 0;
};

} // namespace GameCore::Interfaces
