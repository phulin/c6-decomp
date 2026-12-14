#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class AllianceUnitsAnalyzer {
public:
    // XP2 declaration 0x20bc190
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc1d0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc2a0
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace xp2::GameCore::AI
