#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AttachModifierEffect
namespace GameCore::AI {
class AttachModifierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bd430
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bd5d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ModifierData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AttachModifierEffect::ModifierData
namespace GameCore::AI {
struct AttachModifierEffect::ModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd330
    ModifierData();
    // XP2 declaration 0x20e0c80
    // XP2 declaration 0x20e0cb0
    virtual ~ModifierData();  // virtual slot 0
    GameCore::AI::ModifierAnalyzer m_subModifier;  // offset 0x8
};
}
#endif // XP2 scaffold
