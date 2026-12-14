#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Planning {

class PlotsOnly {
public:
    // XP2 declaration 0x213cd30
    // DWARF: GameCore::AI::Planning::PlotsOnly::iterator begin();
    xp2::Type<"GameCore::AI::Planning::PlotsOnly::iterator"> begin();
    // XP2 declaration 0x213cd40
    // DWARF: GameCore::AI::Planning::PlotsOnly::iterator end();
    xp2::Type<"GameCore::AI::Planning::PlotsOnly::iterator"> end();
    // XP2 declaration 0x21b78b0
    PlotsOnly();
    // XP2 declaration 0x21b78c0
    ~PlotsOnly();
private:
    xp2::Type<"GameCore::AI::Planning::PlotsOnly::PlotCoordVector"> m_plots;  // 0x0
    bool m_mustHaveMovesRemaining;  // 0x18
};

} // namespace xp2::GameCore::AI::Planning
