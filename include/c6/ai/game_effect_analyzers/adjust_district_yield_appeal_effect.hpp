#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldAppealEffect
namespace GameCore::AI {
class AdjustDistrictYieldAppealEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5770
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldModifierData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData
namespace GameCore::AI {
struct AdjustDistrictYieldAppealEffect::YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de610
    YieldModifierData();
    // XP2 declaration 0x20e1410
    virtual ~YieldModifierData();  // virtual slot 0
    int m_amount;  // offset 0x8
    int m_requiredAppeal;  // offset 0xc
    GameCore::YieldTypes m_yield;  // offset 0x10
};
}
#endif // XP2 scaffold
