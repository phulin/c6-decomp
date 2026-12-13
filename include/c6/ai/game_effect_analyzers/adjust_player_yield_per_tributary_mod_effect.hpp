#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryModEffect
namespace GameCore::AI {
class AdjustPlayerYieldPerTributaryModEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20da000
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20da170
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData
namespace GameCore::AI {
struct AdjustPlayerYieldPerTributaryModEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0880
    YieldChangeData();
    // XP2 declaration 0x20e29b0
    virtual ~YieldChangeData();  // virtual slot 0
    GameCore::FixedPoint m_multiplier;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
