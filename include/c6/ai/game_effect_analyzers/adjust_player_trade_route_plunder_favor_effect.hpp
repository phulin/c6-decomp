#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect
namespace GameCore::AI {
class AdjustPlayerTradeRoutePlunderFavorEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca300
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ca3f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData
namespace GameCore::AI {
struct AdjustPlayerTradeRoutePlunderFavorEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deb60
    TradeData();
    // XP2 declaration 0x20e1730
    virtual ~TradeData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
