#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    static ::Types::GUID GetInterfaceId();
    IMapCityPlots1();

    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const = 0;
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const = 0;
    virtual unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, xp2::Type<"GameCore::Interfaces::IMapCityPlots1::CityPlotArray"> & kOutput) const = 0;
};

} // namespace GameCore::Interfaces
