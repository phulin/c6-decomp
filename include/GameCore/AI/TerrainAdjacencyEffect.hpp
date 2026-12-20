#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class TerrainAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d73a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7560
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct TerrainData;
};

struct TerrainAdjacencyEffect::TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e02c0
    TerrainData();
    // XP2 declaration 0x20e22e0
    virtual ~TerrainData();
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::TerrainTypes m_terrain;  // 0x10
    GameCore::DistrictTypes m_district;  // 0x14
};

} // namespace GameCore::AI
