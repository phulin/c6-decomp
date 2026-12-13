#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionUnit
namespace GameCore::AI {
class AdjustCityProductionUnit : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1dc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c1eb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ProductionChange;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionUnit::ProductionChange
namespace GameCore::AI {
struct AdjustCityProductionUnit::ProductionChange : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dde30
    ProductionChange();
    // XP2 declaration 0x20e10f0
    virtual ~ProductionChange();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
