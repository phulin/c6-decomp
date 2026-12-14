#pragma once

#include "GameCore/AI/GameCollectionAnalysis.hpp"

namespace GameCore::AI {

class PlayerCapitalCityAnalyzer : public GameCollectionAnalysis {
public:
    virtual void Reset(GameCore::AI::GameModifierAnalysis & analysis) const;
    virtual bool GetNext(GameCore::AI::GameModifierAnalysis & analysis) const;
    virtual void ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const;
};

} // namespace GameCore::AI
