#pragma once

#include "xp2/types.hpp"

namespace GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class MajorPlayersAnalyzer {
public:
    // XP2 declaration 0x20bc5f0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc600
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc6a0
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
