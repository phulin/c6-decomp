#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyYieldEffect
namespace GameCore::AI {
class AdjustCitySpyYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d9470
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d95e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SpyYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData
namespace GameCore::AI {
struct AdjustCitySpyYieldEffect::SpyYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0750
    SpyYieldData();
    // XP2 declaration 0x20e2910
    virtual ~SpyYieldData();  // virtual slot 0
    GameCore::FixedPoint m_percentage;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
