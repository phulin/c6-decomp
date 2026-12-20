#pragma once

#include "Simulation/PlotYield/Types.hpp"

namespace Simulation::PlotYield {

struct Change {
    Index yield; // Resolved yield reference. -1 represents a null reference.
    Index amount;
};

struct NamedChange {
    Hash yield;
    Index amount;
};

struct BaseChange {
    Hash type;
    NamedChange change;
};

} // namespace Simulation::PlotYield
