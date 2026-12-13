#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInvalidTerrainEffect
namespace GameCore::AI {
class AdjustInvalidTerrainEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cf2c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cf390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TerrainData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInvalidTerrainEffect::TerrainData
namespace GameCore::AI {
struct AdjustInvalidTerrainEffect::TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df310
    TerrainData();
    // XP2 declaration 0x20e1b20
    virtual ~TerrainData();  // virtual slot 0
    GameCore::TerrainTypes m_terrain;  // offset 0x8
};
}
#endif // XP2 scaffold
