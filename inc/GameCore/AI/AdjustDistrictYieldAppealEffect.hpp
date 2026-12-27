#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustDistrictYieldAppealEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        int m_requiredAppeal;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c5770
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
