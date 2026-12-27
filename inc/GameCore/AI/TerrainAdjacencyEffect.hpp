#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class TerrainAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
    struct TerrainData;
    struct TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        GameCore::TerrainTypes m_terrain;
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20d73a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
