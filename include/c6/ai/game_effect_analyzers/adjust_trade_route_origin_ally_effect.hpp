#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteOriginAllyEffect
namespace GameCore::AI {
class AdjustTradeRouteOriginAllyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d9b90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d9cc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteOriginAllyEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0800
    TradeData();
    // XP2 declaration 0x20e2970
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
};
}
#endif // XP2 scaffold
