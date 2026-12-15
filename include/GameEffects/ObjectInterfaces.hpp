#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace Simulation::Modifiers::Events {

struct Objects;
using Game = Initialization::Initializer;

using ObjectInterface = GameEffects::IModifierObjectInterface;

struct GameInterface : ObjectInterface {
    virtual Game* EditGame() = 0;
    virtual const Game* GetGame() const = 0;
};

struct PlotInterface : ObjectInterface {
    virtual const GameCore::Map::IInstance::Plot* GetPlot() const = 0;
    virtual std::int32_t GetPlotIndex() const = 0;
    virtual PlotCoord GetPlotLocation() const = 0;
};

} // namespace Simulation::Modifiers::Events
