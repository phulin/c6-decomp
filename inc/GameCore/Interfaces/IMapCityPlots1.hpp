#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    using CityPlotArray = eastl::vector<int, eastl::allocator>;
    // XP2 declaration 0x2c8a830
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord &) const = 0;
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord &) const = 0;
    virtual uint GetPurchasedPlots(const GameCore::Player::CityID &, GameCore::Interfaces::IMapCityPlots1::CityPlotArray &) const = 0;
};

} // namespace GameCore::Interfaces
