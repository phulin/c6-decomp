#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictBaseYieldEffect
namespace GameCore::AI {
class AdjustDistrictBaseYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5b80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldModifierData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData
namespace GameCore::AI {
struct AdjustDistrictBaseYieldEffect::YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de630
    YieldModifierData();
    // XP2 declaration 0x20e1430
    virtual ~YieldModifierData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
