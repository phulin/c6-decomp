#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustPlayerTradeRouteDomesticEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
        GameCore::YieldTypes m_Yield;
    };
public:
    // XP2 declaration 0x20da850
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
