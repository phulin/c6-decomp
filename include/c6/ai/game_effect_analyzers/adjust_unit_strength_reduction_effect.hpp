#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitStrengthReductionEffect
namespace GameCore::AI {
class AdjustUnitStrengthReductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20db2a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20db390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct StengthData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData
namespace GameCore::AI {
struct AdjustUnitStrengthReductionEffect::StengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0ac0
    StengthData();
    // XP2 declaration 0x20e2a90
    virtual ~StengthData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
