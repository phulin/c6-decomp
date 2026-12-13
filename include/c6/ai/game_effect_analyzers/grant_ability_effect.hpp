#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantAbilityEffect
namespace GameCore::AI {
class GrantAbilityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d2a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d2cb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AbilityData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantAbilityEffect::AbilityData
namespace GameCore::AI {
struct GrantAbilityEffect::AbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfb50
    AbilityData();
    // XP2 declaration 0x20e1ef0
    // XP2 declaration 0x20e1f20
    virtual ~AbilityData();  // virtual slot 0
    Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > m_subModifiers;  // offset 0x8
};
}
#endif // XP2 scaffold
