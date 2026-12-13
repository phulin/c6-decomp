#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyHousingEffect
namespace GameCore::AI {
class AdjustPolicyHousingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca820
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ca910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PolicyHousingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData
namespace GameCore::AI {
struct AdjustPolicyHousingEffect::PolicyHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20debc0
    PolicyHousingData();
    // XP2 declaration 0x20e1790
    virtual ~PolicyHousingData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
