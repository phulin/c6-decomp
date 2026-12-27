#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class PlayerDistrictsAnalyzer : public GameCore::AI::GameCollectionAnalysis {
public:
    // XP2 declaration 0x20bcb50
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcb90
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bcc50
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
