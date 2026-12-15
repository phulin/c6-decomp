#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameEffects {

struct IGameInterface : IModifierObjectInterface {
    IGameInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Game::Instance* EditGame() = 0;
    virtual const GameCore::Game::Instance* GetGame() const = 0;
};

struct IPlotInterface : IModifierObjectInterface {
    IPlotInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual PlotReference GetPlot() const = 0;
    virtual PlotIndex GetPlotIndex() const = 0;
    virtual GameCore::PlotCoord GetPlotLocation() const = 0;
    virtual bool IsFixedLocation() const = 0;
};

struct IProposedCombatInterface : IModifierObjectInterface {
    IProposedCombatInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual ProposedCombat* EditCombat() = 0;
    virtual const ProposedCombat* GetCombat() const = 0;
};

} // namespace GameEffects

namespace Simulation::Modifiers::Events {

struct Objects;
using Game = Initialization::Initializer;
using ObjectInterface = GameEffects::IModifierObjectInterface;

// Standalone rules and player bindings live on the simulator's initializer.
struct GameContext {
    virtual Game* GetInitializer() const = 0;
};

GameEffects::PlotReference BorrowPlot(const Game* game, const GameCore::Map::IInstance::Plot* plot);

} // namespace Simulation::Modifiers::Events
