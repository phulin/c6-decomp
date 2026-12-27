#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class AllianceCombatsAnalyzer : public GameCore::AI::GameCollectionAnalysis {
public:
    // XP2 declaration 0x20bbf00
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bbf40
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc070
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
