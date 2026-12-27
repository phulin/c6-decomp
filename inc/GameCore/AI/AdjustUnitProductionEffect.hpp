#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitProductionData;
    struct UnitProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitTypes m_unit;
        GameCore::TechTypes m_requiredTech;
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20cf3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
