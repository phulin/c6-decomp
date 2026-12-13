#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldOtherEffect
namespace GameCore::AI {
class AdjustTradeRouteYieldOtherEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ccb10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ccc40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteYieldOtherEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dee40
    TradeData();
    // XP2 declaration 0x20e1930
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
