#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsEffect
namespace GameCore::AI {
class AdjustGovernmentSlotsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c7ec0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c7f90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GovernmentData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData
namespace GameCore::AI {
struct AdjustGovernmentSlotsEffect::GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dea10
    GovernmentData();
    // XP2 declaration 0x20e1610
    virtual ~GovernmentData();  // virtual slot 0
    GameCore::GovernmentSlotTypes m_slotType;  // offset 0x8
};
}
#endif // XP2 scaffold
