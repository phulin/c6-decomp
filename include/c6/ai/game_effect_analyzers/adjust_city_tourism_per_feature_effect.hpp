#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismPerFeatureEffect
namespace GameCore::AI {
class AdjustCityTourismPerFeatureEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c3090
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c3180
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTourismFeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData
namespace GameCore::AI {
struct AdjustCityTourismPerFeatureEffect::CityTourismFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de180
    CityTourismFeatureData();
    // XP2 declaration 0x20e1210
    virtual ~CityTourismFeatureData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
