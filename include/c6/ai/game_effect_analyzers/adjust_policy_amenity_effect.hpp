#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyAmenityEffect
namespace GameCore::AI {
class AdjustPolicyAmenityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca6a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ca790
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PolicyAmenityData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData
namespace GameCore::AI {
struct AdjustPolicyAmenityEffect::PolicyAmenityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deba0
    PolicyAmenityData();
    // XP2 declaration 0x20e1770
    virtual ~PolicyAmenityData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
