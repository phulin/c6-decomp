#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldEffect
namespace GameCore::AI {
class AdjustCityYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c32d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c3400
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldEffect::YieldChangeData
namespace GameCore::AI {
struct AdjustCityYieldEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de1a0
    YieldChangeData();
    // XP2 declaration 0x20e1230
    virtual ~YieldChangeData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
