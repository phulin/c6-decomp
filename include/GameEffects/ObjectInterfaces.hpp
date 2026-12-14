#pragma once

#include "GameCore/Map/IInstance.hpp"

namespace c6::initialization { struct Initializer; }

namespace c6::modifiers::events {

struct Objects;
using Game = initialization::Initializer;

struct ObjectInterface {
protected:
    virtual ~ObjectInterface() = default;
};

struct GameInterface : ObjectInterface {
    virtual Game* EditGame() = 0;
    virtual const Game* GetGame() const = 0;
};

struct PlotInterface : ObjectInterface {
    virtual const Map::Plot* GetPlot() const = 0;
    virtual std::int32_t GetPlotIndex() const = 0;
    virtual PlotCoord GetPlotLocation() const = 0;
};

} // namespace c6::modifiers::events
