#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantCityYieldEffect
namespace GameCore::AI {
class GrantCityYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4b70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4ce0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantCityYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantCityYieldEffect::GrantCityYieldData
namespace GameCore::AI {
struct GrantCityYieldEffect::GrantCityYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dffc0
    GrantCityYieldData();
    // XP2 declaration 0x20e20c0
    virtual ~GrantCityYieldData();  // virtual slot 0
    GameCore::FixedPoint m_unitCostPercentage;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
