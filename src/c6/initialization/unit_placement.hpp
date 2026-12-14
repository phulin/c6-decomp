#pragma once

#include "c6/initialization/starting_grants.hpp"

namespace c6 { struct Rebase; }

namespace c6::initialization {

// Borrow the different views of one unit for the duration of Placement::Set.
// Managers can operate without a starting roster, using the operation callbacks.
struct UnitPlacement {
    UnitPlacement(StartingGrants&, StartingUnit&);
    UnitPlacement(skip_turn::Manager&, skip_turn::MoveServices&, StartingGrants* = nullptr);

    Rebase* bases = nullptr;
    TurnUnit* turn = nullptr;
    const movement::Placement* rules = nullptr;

    Id Set(PlotCoord, Hash options, Hash validation);

private:
    Occupant key;
    skip_turn::Operations& operations;
    StartingGrants* grants;
    StartingUnit* unit = nullptr;
    skip_turn::Manager* actor = nullptr;
    skip_turn::MoveServices* services = nullptr;

    Id LocalVisibility(movement::Unit&, PlotCoord, bool arriving) const;
    void Report(const PlacementReport&) const;
    void CityChanged(const Map::Plot&, bool arrival) const;
    void Signal(GrantStep, Id prior) const;
};

} // namespace c6::initialization
