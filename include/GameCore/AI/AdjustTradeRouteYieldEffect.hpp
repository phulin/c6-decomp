#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustTradeRouteYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct TradeData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustTradeRouteYieldEffect::TradeData : public GameEffectAnalysis::AnalysisData {
    TradeData();
    ~TradeData() override;
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    bool m_onOrigin;  // 0x10
    bool m_onDestination;  // 0x11
};

} // namespace GameCore::AI
