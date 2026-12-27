#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustTradeRouteYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        bool m_onOrigin;
        bool m_onDestination;
    };
public:
    // XP2 declaration 0x20cc7e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
