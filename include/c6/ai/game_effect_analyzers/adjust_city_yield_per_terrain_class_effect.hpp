#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldPerTerrainClassEffect
namespace GameCore::AI {
class AdjustCityYieldPerTerrainClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c4870
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c49f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldTerrainClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData
namespace GameCore::AI {
struct AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de3b0
    YieldTerrainClassData();
    // XP2 declaration 0x20e1310
    virtual ~YieldTerrainClassData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::ImprovementTypes m_improvement;  // offset 0xc
    GameCore::YieldTypes m_yield;  // offset 0x10
};
}
#endif // XP2 scaffold
