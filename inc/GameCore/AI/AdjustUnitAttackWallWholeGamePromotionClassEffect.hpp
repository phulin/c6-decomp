#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustUnitAttackWallWholeGamePromotionClassEffect : public GameCore::AI::GameEffectAnalysis {
    struct AttackPromotionClassData;
    struct AttackPromotionClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
        GameCore::UnitPromotionClassTypes m_ClassTag;
    };
public:
    // XP2 declaration 0x20cdb70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cdc70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
