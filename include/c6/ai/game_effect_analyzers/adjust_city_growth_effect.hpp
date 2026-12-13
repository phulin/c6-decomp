#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGrowthEffect
namespace GameCore::AI {
class AdjustCityGrowthEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c10a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c11e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityGrowthData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGrowthEffect::CityGrowthData
namespace GameCore::AI {
struct AdjustCityGrowthEffect::CityGrowthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddd10
    CityGrowthData();
    // XP2 declaration 0x20e0fd0
    virtual ~CityGrowthData();  // virtual slot 0
    GameCore::FixedPoint m_multiplier;  // offset 0x8
};
}
#endif // XP2 scaffold
