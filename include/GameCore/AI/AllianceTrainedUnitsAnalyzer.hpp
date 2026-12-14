#pragma once

#include "xp2/types.hpp"

namespace GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class AllianceTrainedUnitsAnalyzer {
public:
    // XP2 declaration 0x20bc0e0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc100
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc130
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
