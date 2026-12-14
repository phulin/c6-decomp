#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapTerrainManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PlotArray = eastl::vector<int, eastl::allocator>;

    static ::Types::GUID GetInterfaceId();
    IMapTerrainManager1();

    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const = 0;
    virtual bool IsFlooded(int iPlotIndex) const = 0;
    virtual bool IsSubmerged(int iPlotIndex) const = 0;
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const = 0;
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const = 0;
    virtual void GetProtectedPlots(PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const = 0;
};

} // namespace GameCore::Interfaces
