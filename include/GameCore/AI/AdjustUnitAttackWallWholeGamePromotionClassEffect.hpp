#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitAttackWallWholeGamePromotionClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AttackPromotionClassData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    AttackPromotionClassData();
    ~AttackPromotionClassData() override;
private:
    friend class AdjustUnitAttackWallWholeGamePromotionClassEffect;
    bool m_enable;  // 0x8
    GameCore::UnitPromotionClassTypes m_ClassTag;  // 0xc
};

} // namespace GameCore::AI
