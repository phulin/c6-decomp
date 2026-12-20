#pragma once

#include "Simulation/PlotYield/Change.hpp"
#include <variant>

namespace GameCore::Definition {
class Feature_AdjacentYield;
class Resource_YieldChange;
}

namespace Simulation::PlotYield {

// Retain borrowed definition rows when available. Small synthetic maps supply
// the corresponding resolved values directly.
template<class Definition>
struct BaseYieldRow {
    std::variant<BaseChange, const Definition*> source;
    BaseYieldRow(Hash type, NamedChange change) : source(BaseChange{type, change}) {}
    BaseYieldRow(const Definition& row) : source(&row) {}
};

template<class Definition>
struct ResolvedYieldRow {
    std::variant<Change, const Definition*> source;
    ResolvedYieldRow(Index yield, Index amount) : source(Change{yield, amount}) {}
    ResolvedYieldRow(Change change) : source(change) {}
    ResolvedYieldRow(const Definition& row) : source(&row) {}
};

using AdjacentYield = ResolvedYieldRow<GameCore::Definition::Feature_AdjacentYield>;
using ResourceYield = ResolvedYieldRow<GameCore::Definition::Resource_YieldChange>;

} // namespace Simulation::PlotYield
