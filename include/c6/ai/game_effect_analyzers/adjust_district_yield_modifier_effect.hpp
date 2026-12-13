#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldModifierEffect
namespace GameCore::AI {
class AdjustDistrictYieldModifierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5e90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5fc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldModifierData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData
namespace GameCore::AI {
struct AdjustDistrictYieldModifierEffect::YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de670
    YieldModifierData();
    // XP2 declaration 0x20e1470
    virtual ~YieldModifierData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
