#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernorPointsEffect
namespace GameCore::AI {
class AdjustGovernorPointsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c8130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c8220
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GovernorData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernorPointsEffect::GovernorData
namespace GameCore::AI {
struct AdjustGovernorPointsEffect::GovernorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dea30
    GovernorData();
    // XP2 declaration 0x20e1630
    virtual ~GovernorData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
