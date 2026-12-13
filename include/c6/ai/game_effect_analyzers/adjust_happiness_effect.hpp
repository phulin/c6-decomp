#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHappinessEffect
namespace GameCore::AI {
class AdjustHappinessEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9510
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9600
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct HappyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHappinessEffect::HappyData
namespace GameCore::AI {
struct AdjustHappinessEffect::HappyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deac0
    HappyData();
    // XP2 declaration 0x20e1690
    virtual ~HappyData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
