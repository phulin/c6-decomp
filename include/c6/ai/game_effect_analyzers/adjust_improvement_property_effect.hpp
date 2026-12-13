#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementPropertyEffect
namespace GameCore::AI {
class AdjustImprovementPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6ad0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c6c30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ImprovementPropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData
namespace GameCore::AI {
struct AdjustImprovementPropertyEffect::ImprovementPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de870
    ImprovementPropertyData();
    // XP2 declaration 0x20e1510
    virtual ~ImprovementPropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
