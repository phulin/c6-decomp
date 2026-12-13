#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect
namespace GameCore::AI {
class AdjustGovernmentSlotsAllPlayersEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6690
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c67c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GovernmentData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsAllPlayersEffect::GovernmentData
namespace GameCore::AI {
struct AdjustGovernmentSlotsAllPlayersEffect::GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de850
    GovernmentData();
    // XP2 declaration 0x20e14f0
    virtual ~GovernmentData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::GovernmentSlotTypes m_slotType;  // offset 0xc
};
}
#endif // XP2 scaffold
