#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustCityTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityTourismData;
    struct CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
        GameCore::ImprovementTypes m_improvement;
        GameCore::GreatWorkObjectTypes m_greatWorkType;
        bool m_effectsWonders;
    };
public:
    // XP2 declaration 0x20c28a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2a80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
