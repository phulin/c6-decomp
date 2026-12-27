#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class MajorMinorPlayersAnalyzer : public GameCore::AI::GameCollectionAnalysis {
public:
    // XP2 declaration 0x20bc4e0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc4f0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc5e0
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
