#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class PlayerCapitalDistrictsAnalyzer {
public:
    // XP2 declaration 0x20bc8c0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc8d0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bca50
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
