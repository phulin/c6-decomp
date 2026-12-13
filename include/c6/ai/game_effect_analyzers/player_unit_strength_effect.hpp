#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::PlayerUnitStrengthEffect
namespace GameCore::AI {
class PlayerUnitStrengthEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca9d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20caac0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct UnitCombatStrengthData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData
namespace GameCore::AI {
struct PlayerUnitStrengthEffect::UnitCombatStrengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20debe0
    UnitCombatStrengthData();
    // XP2 declaration 0x20e17b0
    virtual ~UnitCombatStrengthData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
