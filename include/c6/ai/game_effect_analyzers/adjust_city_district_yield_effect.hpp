#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityDistrictYieldEffect
namespace GameCore::AI {
class AdjustCityDistrictYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c3c50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c42b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData
namespace GameCore::AI {
struct AdjustCityDistrictYieldEffect::DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de2f0
    DistrictYieldData();
    // XP2 declaration 0x20e1290
    virtual ~DistrictYieldData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
