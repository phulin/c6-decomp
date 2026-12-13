#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryEffect
namespace GameCore::AI {
class AdjustPlayerYieldPerTributaryEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d7f70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d80a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData
namespace GameCore::AI {
struct AdjustPlayerYieldPerTributaryEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0320
    YieldChangeData();
    // XP2 declaration 0x20e2350
    virtual ~YieldChangeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
