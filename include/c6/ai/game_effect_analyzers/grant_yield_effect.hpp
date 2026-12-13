#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldEffect
namespace GameCore::AI {
class GrantYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6630
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldEffect::GrantYieldData
namespace GameCore::AI {
struct GrantYieldEffect::GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e01a0
    GrantYieldData();
    // XP2 declaration 0x20e2240
    virtual ~GrantYieldData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
