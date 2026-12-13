#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHealingFromDispersalEffect
namespace GameCore::AI {
class AdjustHealingFromDispersalEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9710
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9800
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DispersalHealingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData
namespace GameCore::AI {
struct AdjustHealingFromDispersalEffect::DispersalHealingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deae0
    DispersalHealingData();
    // XP2 declaration 0x20e16b0
    virtual ~DispersalHealingData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
