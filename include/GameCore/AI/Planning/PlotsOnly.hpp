#pragma once

#include "XP2/Types.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/Vector.hpp"

namespace Simulation::Movement { struct Unit; }

namespace GameCore::AI::Planning {

struct PlotsOnly {
    using PlotCoordVector = ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    using iterator = PlotCoordVector::iterator;

    PlotCoordVector m_plots;
    bool m_mustHaveMovesRemaining = false;

    PlotsOnly();
    ~PlotsOnly();
    iterator begin();
    iterator end();
    void Initialize(const Simulation::Movement::Unit&, bool moves_required, std::int32_t turns);
    [[nodiscard]] bool GetsCombatInfo() const;
    void AddReachablePosition(const PlotCoord& location, const PlotCoord& parent, unsigned int turn,
                              FixedPoint movesRemaining, bool combat);
};

} // namespace GameCore::AI::Planning
