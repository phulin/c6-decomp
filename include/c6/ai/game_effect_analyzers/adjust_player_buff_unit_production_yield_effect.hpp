#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect
namespace GameCore::AI {
class AdjustPlayerBuffUnitProductionYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d38f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d3a20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ProductionYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData
namespace GameCore::AI {
struct AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfda0
    ProductionYieldData();
    // XP2 declaration 0x20e1fc0
    virtual ~ProductionYieldData();  // virtual slot 0
    GameCore::YieldTypes yieldType;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
