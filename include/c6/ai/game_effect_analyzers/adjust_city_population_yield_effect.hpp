#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationYieldEffect
namespace GameCore::AI {
class AdjustCityPopulationYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c43f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c4520
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PopulationYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData
namespace GameCore::AI {
struct AdjustCityPopulationYieldEffect::PopulationYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de370
    PopulationYieldData();
    // XP2 declaration 0x20e12d0
    virtual ~PopulationYieldData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
