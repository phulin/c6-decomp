#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    using CityPlotArray = eastl::vector<int, eastl::allocator>;

    static ::Types::GUID GetInterfaceId();
    IMapCityPlots1();

    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const = 0;
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const = 0;
    virtual unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, CityPlotArray & kOutput) const = 0;
};

} // namespace GameCore::Interfaces
