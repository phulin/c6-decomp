#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class PlayerPlotYieldsAnalyzer : public GameCore::AI::GameCollectionAnalysis {
public:
    // XP2 declaration 0x20bcc60
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcc80
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bccb0
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
