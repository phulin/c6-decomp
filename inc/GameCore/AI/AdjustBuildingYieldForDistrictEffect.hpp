#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustBuildingYieldForDistrictEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictYieldData;
    struct DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
        GameCore::YieldTypes m_yield;
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20bed20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20beef0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
