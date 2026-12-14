#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class AllCapitalCitiesAnalyzer {
public:
    // XP2 declaration 0x20bb640
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bb670
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bb740
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
