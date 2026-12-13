#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlotYieldEffect
namespace GameCore::AI {
class AdjustPlotYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cb200
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cb330
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AdjustYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData
namespace GameCore::AI {
struct AdjustPlotYieldEffect::AdjustYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec90
    AdjustYieldData();
    // XP2 declaration 0x20e1830
    virtual ~AdjustYieldData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
};
}
#endif // XP2 scaffold
