#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect
namespace GameCore::AI {
class AdjustUnitAttackWallWholeGamePromotionClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cdb70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cdc70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AttackPromotionClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData
namespace GameCore::AI {
struct AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20defd0
    AttackPromotionClassData();
    // XP2 declaration 0x20e1a20
    virtual ~AttackPromotionClassData();  // virtual slot 0
    bool m_enable;  // offset 0x8
    GameCore::UnitPromotionClassTypes m_ClassTag;  // offset 0xc
};
}
#endif // XP2 scaffold
