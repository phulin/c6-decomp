#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::TerrainAdjacencyEffect
namespace GameCore::AI {
class TerrainAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d73a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d7560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TerrainData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TerrainAdjacencyEffect::TerrainData
namespace GameCore::AI {
struct TerrainAdjacencyEffect::TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e02c0
    TerrainData();
    // XP2 declaration 0x20e22e0
    virtual ~TerrainData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    GameCore::TerrainTypes m_terrain;  // offset 0x10
    GameCore::DistrictTypes m_district;  // offset 0x14
};
}
#endif // XP2 scaffold
