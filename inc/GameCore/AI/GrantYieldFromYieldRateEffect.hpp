#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantYieldFromYieldRateEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantYieldData;
    struct GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yieldGranted;
        GameCore::YieldTypes m_yieldBased;
    };
public:
    // XP2 declaration 0x20d6800
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
