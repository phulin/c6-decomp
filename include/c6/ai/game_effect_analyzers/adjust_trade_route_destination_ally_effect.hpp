#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteDestinationAllyEffect
namespace GameCore::AI {
class AdjustTradeRouteDestinationAllyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d9920
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d9a50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteDestinationAllyEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e07a0
    TradeData();
    // XP2 declaration 0x20e2950
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
};
}
#endif // XP2 scaffold
