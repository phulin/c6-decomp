#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPillageImprovementModEffect
namespace GameCore::AI {
class AdjustPillageImprovementModEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dacf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dade0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PillageModData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPillageImprovementModEffect::PillageModData
namespace GameCore::AI {
struct AdjustPillageImprovementModEffect::PillageModData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0960
    PillageModData();
    // XP2 declaration 0x20e2a50
    virtual ~PillageModData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
