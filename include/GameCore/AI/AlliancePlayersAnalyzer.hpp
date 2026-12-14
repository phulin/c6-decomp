#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class AlliancePlayersAnalyzer {
public:
    // XP2 declaration 0x20bc080
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc0a0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc0d0
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
