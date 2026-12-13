#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCombatBonusEffect
namespace GameCore::AI {
class AdjustCityCombatBonusEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bff30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityCombatData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData
namespace GameCore::AI {
struct AdjustCityCombatBonusEffect::CityCombatData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddba0
    CityCombatData();
    // XP2 declaration 0x20e0e90
    virtual ~CityCombatData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
