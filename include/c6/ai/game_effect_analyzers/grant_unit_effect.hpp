#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantUnitEffect
namespace GameCore::AI {
class GrantUnitEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6420
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantUnitData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantUnitEffect::GrantUnitData
namespace GameCore::AI {
struct GrantUnitEffect::GrantUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0180
    GrantUnitData();
    // XP2 declaration 0x20e2220
    virtual ~GrantUnitData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::UnitTypes m_unit;  // offset 0xc
};
}
#endif // XP2 scaffold
