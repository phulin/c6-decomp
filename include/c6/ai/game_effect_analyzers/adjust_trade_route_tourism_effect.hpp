#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteTourismEffect
namespace GameCore::AI {
class AdjustTradeRouteTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d9670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d9760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteTourismEffect::TradeData
namespace GameCore::AI {
struct AdjustTradeRouteTourismEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0780
    TradeData();
    // XP2 declaration 0x20e2930
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
