#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldEffect
namespace GameCore::AI {
class AdjustBuildingYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20be770
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20be900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BuildingYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData
namespace GameCore::AI {
struct AdjustBuildingYieldEffect::BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd8a0
    BuildingYieldData();
    // XP2 declaration 0x20e0d70
    virtual ~BuildingYieldData();  // virtual slot 0
    GameCore::BuildingTypes m_building;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    int m_amount;  // offset 0x10
};
}
#endif // XP2 scaffold
