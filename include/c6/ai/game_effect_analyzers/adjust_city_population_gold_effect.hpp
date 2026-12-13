#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationGoldEffect
namespace GameCore::AI {
class AdjustCityPopulationGoldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c4650
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c4740
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PopulationGoldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData
namespace GameCore::AI {
struct AdjustCityPopulationGoldEffect::PopulationGoldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de390
    PopulationGoldData();
    // XP2 declaration 0x20e12f0
    virtual ~PopulationGoldData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
