#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AdjacentPlotRequirement : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2434f90
    virtual ~AdjacentPlotRequirement();
    // XP2 declaration 0x2539b20
    AdjacentPlotRequirement();
private:
    uint8_t m_MinRange;  // 0xa0
    uint8_t m_MaxRange;  // 0xa1
};

} // namespace xp2::GameEffects::Requirements
