#pragma once

#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation { struct Rebase; }

namespace Simulation::Initialization {

// Borrow the different views of one unit for the duration of Placement::Set.
// Managers can operate without a starting roster, using the operation callbacks.
struct UnitPlacement {
    UnitPlacement(StartingGrants&, GameCore::Unit::Instance&);
    UnitPlacement(GameCore::Unit::Operations::Manager&, SkipTurn::MoveServices&, StartingGrants* = nullptr);

    Rebase* bases = nullptr;
    TurnUnit* turn = nullptr;
    const GameCore::Rules::Players::Shared::Instance* rules = nullptr;

    Id Set(PlotCoord, Hash options, Hash validation);

private:
    GameCore::Player::ComponentID key;
    SkipTurn::Operations& operations;
    StartingGrants* grants;
    GameCore::Unit::Instance* unit = nullptr;
    GameCore::Unit::Operations::Manager* actor = nullptr;
    SkipTurn::MoveServices* services = nullptr;

    Id LocalVisibility(Simulation::Movement::Unit&, PlotCoord, bool arriving) const;
    void Report(const PlacementReport&) const;
    void CityChanged(const GameCore::Map::IInstance::Plot&, bool arrival) const;
    void Signal(GrantStep, Id prior) const;
};

} // namespace Simulation::Initialization
