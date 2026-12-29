#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IMapCities1; }
namespace GameCore::Interfaces { class IMapUnits1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map::Reflection { struct Constants1; }
namespace GameCore::Map::Reflection { struct Counts1; }
namespace GameCore::Map::Reflection { struct Resources1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

inline ::Types::GUID IMap1::GetInterfaceId() {
    static const ::Types::GUID id = {0x0391da0d, 0x0158, 0x492b,
            {0xbf, 0x5d, 0xe9, 0x32, 0x82, 0x7f, 0x40, 0x37}};
    return id;
}
}
