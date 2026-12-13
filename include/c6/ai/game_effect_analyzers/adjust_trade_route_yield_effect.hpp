#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldEffect
namespace GameCore::AI {
class AdjustTradeRouteYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cc7e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cc980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteYieldEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dee20
    TradeData();
    // XP2 declaration 0x20e1910
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    bool m_onOrigin;  // offset 0x10
    bool m_onDestination;  // offset 0x11
};
}
#endif // XP2 scaffold
