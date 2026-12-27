#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustDistrictCreationEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictCreationData;
    struct DistrictCreationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_yield;
        GameCore::DistrictTypes m_district;
        int m_amount;
        bool m_yieldFromAppeal;
        bool m_replaceImprovement;
        GameCore::ImprovementTypes m_improvement;
    };
public:
    // XP2 declaration 0x20c6df0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
