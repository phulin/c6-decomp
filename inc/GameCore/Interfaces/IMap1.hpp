#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class IMapCities1; }
namespace GameCore::Interfaces { class IMapUnits1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map::Reflection { struct Constants1; }
namespace GameCore::Map::Reflection { struct Counts1; }
namespace GameCore::Map::Reflection { struct Resources1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::Interfaces {

class IMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a7a0
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID) = 0;
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(uint) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(uint) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(int, int) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(int, int) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord &) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord &) const = 0;
    virtual GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord &, GameCore::DirectionTypes) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord &, GameCore::DirectionTypes) const = 0;
    virtual int GetPlotDistance(const GameCore::PlotCoord &, const GameCore::PlotCoord &) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(int, int) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord &) const = 0;
    virtual GameCore::PlotCoord GetPlotCoord(int) const = 0;
    virtual GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord &, const GameCore::PlotCoord &) const = 0;
    virtual GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord &, GameCore::DirectionTypes) const = 0;
    virtual uint32 GetPlotIndex(GameCore::PlotCoord) const = 0;
    virtual int GetPlotCount() const = 0;
    virtual GameCore::Interfaces::IMapUnits1 * EditUnits() = 0;
    virtual const GameCore::Interfaces::IMapUnits1 * GetUnits() const = 0;
    virtual GameCore::Interfaces::IMapCities1 * EditCities() = 0;
    virtual const GameCore::Interfaces::IMapCities1 * GetCities() const = 0;
    virtual const GameCore::Player::ComponentID GetCity(int, int) const = 0;
    virtual const GameCore::Player::ComponentID GetDistrict(int, int) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int, int, uint) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Counts1 *, bool) const = 0;
    virtual void FillCache(GameCore::Map::Reflection::Resources1 *, bool) const = 0;
};

} // namespace GameCore::Interfaces
