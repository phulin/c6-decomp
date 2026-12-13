#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteForeignEffect
namespace GameCore::AI {
class AdjustPlayerTradeRouteForeignEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20daaa0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dabd0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TradeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData
namespace GameCore::AI {
struct AdjustPlayerTradeRouteForeignEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0940
    TradeData();
    // XP2 declaration 0x20e2a30
    virtual ~TradeData();  // virtual slot 0
    int m_Amount;  // offset 0x8
    GameCore::YieldTypes m_Yield;  // offset 0xc
};
}
#endif // XP2 scaffold
