#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class PlayerTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct TourismData;
    struct TourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20caf70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cb0b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
