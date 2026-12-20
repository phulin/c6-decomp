#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/FoundCity/Types.hpp"

namespace GameCore::City { struct Instance; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Rules::Appeal { struct Instance; }

namespace Simulation::FoundCity {

struct CityHexspace {
    [[nodiscard]] static std::uint32_t ComputePlotsFromRadius(Id radius);
    [[nodiscard]] static std::uint32_t GetNumPlots();
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* GetPlotFromCenterLocation(const GameCore::Map::IInstance&, PlotCoord, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* GetPlotFromCityIndex(const GameCore::Map::IInstance&, const GameCore::City::Instance&, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditPlotFromCenterLocation(GameCore::Rules::Appeal::Instance&, PlotCoord, Id index);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditPlotFromCityIndex(GameCore::Rules::Appeal::Instance&, const GameCore::City::Instance&, Id index);
    [[nodiscard]] static Id GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
        bool wrap_x, bool wrap_y);
    [[nodiscard]] static Id GetCityIndexFromPlot(const GameCore::Map::IInstance&, const GameCore::City::Instance&, PlotCoord);
    [[nodiscard]] static Id GetCityIndexFromPlot(const GameCore::Map::IInstance&, const GameCore::City::Instance&, const GameCore::Map::IInstance::Plot&);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* FindClosestCityPlot(const GameCore::Map::Improvement::Yields&, const GameCore::City::Instance&, PlotCoord);
    [[nodiscard]] static const GameCore::Map::IInstance::Plot* EditClosestCityPlot(GameCore::Rules::Appeal::Instance&, const GameCore::City::Instance&, PlotCoord);
};

} // namespace Simulation::FoundCity
