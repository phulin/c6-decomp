#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class PlayerUnitsAnalyzer {
public:
    // XP2 declaration 0x20bccc0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcce0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcd70
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace xp2::GameCore::AI
