#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustMoveAndAttackEffect
namespace GameCore::AI {
class AdjustMoveAndAttackEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cf0e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cf1a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AttackData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustMoveAndAttackEffect::AttackData
namespace GameCore::AI {
struct AdjustMoveAndAttackEffect::AttackData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df200
    AttackData();
    // XP2 declaration 0x20e1b00
    virtual ~AttackData();  // virtual slot 0
    bool m_enable;  // offset 0x8
};
}
#endif // XP2 scaffold
