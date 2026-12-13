#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerWarWearinessModEffect
namespace GameCore::AI {
class AdjustPlayerWarWearinessModEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20db8c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dba60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct WarWearinessData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData
namespace GameCore::AI {
struct AdjustPlayerWarWearinessModEffect::WarWearinessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b00
    WarWearinessData();
    // XP2 declaration 0x20e2ad0
    virtual ~WarWearinessData();  // virtual slot 0
    bool m_Halved;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
