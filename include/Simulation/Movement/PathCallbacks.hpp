#pragma once

#include "GameCore/PlotCoord.hpp"

#include <cstdint>

namespace GameCore::Pathfinder { struct WorkingNode; }

namespace Simulation::Movement {

// Alternate delegates for the shared Instance search. With no delegates the
// two-layer formation callbacks and partial movement nodes remain enabled.
struct PathCallbacks {
    virtual ~PathCallbacks() = default;
    // Defaults represent absent delegates. In particular the two udFunc
    // dispatchers return one whole point for a missing cost or predicate.
    virtual void PathInitialize();
    virtual void PathUninitialize();
    virtual bool PathNodeAdd(GameCore::Pathfinder::WorkingNode&, std::int32_t);
    virtual bool PathValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&);
    virtual std::int32_t PathCost(GameCore::Pathfinder::WorkingNode&, GameCore::Pathfinder::WorkingNode&);
    virtual bool PathAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, std::int32_t);
    virtual bool PathDest(PlotCoord) const;
    virtual bool PathDestValid(PlotCoord) const;
    virtual std::int32_t PathNodeExtraChildrenCount(const GameCore::Pathfinder::WorkingNode&) const;
    virtual bool PathNodeGetExtraChildren(const GameCore::Pathfinder::WorkingNode&, std::int32_t, PlotCoord&) const;
};

} // namespace Simulation::Movement
