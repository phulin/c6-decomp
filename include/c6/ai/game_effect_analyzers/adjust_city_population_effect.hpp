#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationEffect
namespace GameCore::AI {
class AdjustCityPopulationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1860
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c1950
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityPopData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationEffect::CityPopData
namespace GameCore::AI {
struct AdjustCityPopulationEffect::CityPopData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dddd0
    CityPopData();
    // XP2 declaration 0x20e1090
    virtual ~CityPopData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
