#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteFavorEffect
namespace GameCore::AI {
class AdjustPlayerTradeRouteFavorEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca0f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ca1e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData
namespace GameCore::AI {
struct AdjustPlayerTradeRouteFavorEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deb40
    TradeData();
    // XP2 declaration 0x20e1710
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
