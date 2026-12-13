#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionDistrict
namespace GameCore::AI {
class AdjustCityProductionDistrict : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1c00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c1cf0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ProductionChange;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionDistrict::ProductionChange
namespace GameCore::AI {
struct AdjustCityProductionDistrict::ProductionChange : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dde10
    ProductionChange();
    // XP2 declaration 0x20e10d0
    virtual ~ProductionChange();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
