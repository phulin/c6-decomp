#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustBarbarianCombatEffect : public GameCore::AI::GameEffectAnalysis {
    struct CombatAdjustmentData;
    struct CombatAdjustmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20d3150
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d32a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
