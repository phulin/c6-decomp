#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public GameCore::AI::GameCollectionAnalysis
class PlayerCitiesAnalyzer {
public:
    // XP2 declaration 0x20bca60
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bca80
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcb40
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace xp2::GameCore::AI
