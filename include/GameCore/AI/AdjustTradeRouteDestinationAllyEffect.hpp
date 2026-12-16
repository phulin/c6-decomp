#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustTradeRouteDestinationAllyEffect : public GameEffectAnalysis {
public:
    struct TradeData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustTradeRouteDestinationAllyEffect::TradeData : public GameEffectAnalysis::AnalysisData {
    TradeData();
    ~TradeData() override;
    int m_amount;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
};

} // namespace GameCore::AI
