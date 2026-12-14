#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustUnitAttackWallWholeGamePromotionClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AttackPromotionClassData;
    // XP2 declaration 0x20cdb70
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cdc70
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20defd0
    AttackPromotionClassData();
    // XP2 declaration 0x20e1a20
    virtual ~AttackPromotionClassData();
private:
    bool m_enable;  // 0x8
    GameCore::UnitPromotionClassTypes m_ClassTag;  // 0xc
};

} // namespace xp2::GameCore::AI
