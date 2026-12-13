#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldFromYieldRateEffect
namespace GameCore::AI {
class GrantYieldFromYieldRateEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6800
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData
namespace GameCore::AI {
struct GrantYieldFromYieldRateEffect::GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e01c0
    GrantYieldData();
    // XP2 declaration 0x20e2260
    virtual ~GrantYieldData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
    GameCore::YieldTypes m_yieldGranted;  // offset 0xc
    GameCore::YieldTypes m_yieldBased;  // offset 0x10
};
}
#endif // XP2 scaffold
