#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallEffect
namespace GameCore::AI {
class AdjustUnitAttackWallEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cdaa0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cdb60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AttackData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallEffect::AttackData
namespace GameCore::AI {
struct AdjustUnitAttackWallEffect::AttackData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20defb0
    AttackData();
    // XP2 declaration 0x20e1a00
    virtual ~AttackData();  // virtual slot 0
    bool m_enable;  // offset 0x8
};
}
#endif // XP2 scaffold
