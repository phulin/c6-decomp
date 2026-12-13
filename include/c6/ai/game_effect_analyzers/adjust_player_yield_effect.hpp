#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldEffect
namespace GameCore::AI {
class AdjustPlayerYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d7a40
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d7b70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData
namespace GameCore::AI {
struct AdjustPlayerYieldEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e02e0
    YieldChangeData();
    // XP2 declaration 0x20e2300
    virtual ~YieldChangeData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
