#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class TerrainAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class TerrainData;
    // XP2 declaration 0x20d73a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7560
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class TerrainAdjacencyEffect::TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e02c0
    TerrainData();
    // XP2 declaration 0x20e22e0
    virtual ~TerrainData();
private:
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::TerrainTypes m_terrain;  // 0x10
    GameCore::DistrictTypes m_district;  // 0x14
};

} // namespace xp2::GameCore::AI
