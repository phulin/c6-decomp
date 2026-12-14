#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    IMap1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID guidInterface) = 0;
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID guidInterface) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(unsigned int uiPlotIndex) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(unsigned int uiPlotIndex) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(int iX, int iY) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(int iX, int iY) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord & kLocation) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord & kLocation) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const = 0;
    virtual int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(int iPlotX, int iPlotY) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord & kLocation) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(int iIndex) const = 0;
    virtual GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const = 0;
    virtual GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const = 0;
    virtual uint32_t GetPlotIndex(GameCore::PlotCoord kCoord) const = 0;
    virtual int GetPlotCount() const = 0;
    virtual GameCore::Interfaces::IMapUnits1 * EditUnits() = 0;
    virtual const GameCore::Interfaces::IMapUnits1 * GetUnits() const = 0;
    virtual GameCore::Interfaces::IMapCities1 * EditCities() = 0;
    virtual const GameCore::Interfaces::IMapCities1 * GetCities() const = 0;
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const = 0;
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, unsigned int uiLayerID) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Constants1 * pkData) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const = 0;
};

} // namespace GameCore::Interfaces
