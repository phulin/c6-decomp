#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteCapacityEffect
namespace GameCore::AI {
class AdjustTradeRouteCapacityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cc580
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cc670
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteCapacityEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dee00
    TradeData();
    // XP2 declaration 0x20e18f0
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
