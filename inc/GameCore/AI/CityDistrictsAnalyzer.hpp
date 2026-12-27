#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class CityDistrictsAnalyzer : public GameCore::AI::GameCollectionAnalysis {
public:
    // XP2 declaration 0x20bc2b0
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc2d0
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    // XP2 declaration 0x20bc390
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
