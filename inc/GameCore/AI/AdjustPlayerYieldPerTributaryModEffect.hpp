#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustPlayerYieldPerTributaryModEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20da000
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da170
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
