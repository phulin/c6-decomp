#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernmentBonusTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustGreatPersonBonusEffect : public GameCore::AI::GameEffectAnalysis {
    struct GpBonusData;
    struct GpBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_percentageBonus;
        GameCore::GovernmentBonusTypes m_bonusType;
    };
public:
    // XP2 declaration 0x20c86e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c8880
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
