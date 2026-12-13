#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismInEraEffect
namespace GameCore::AI {
class AdjustCityTourismInEraEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c2dc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c2ef0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTourismData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData
namespace GameCore::AI {
struct AdjustCityTourismInEraEffect::CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de160
    CityTourismData();
    // XP2 declaration 0x20e11f0
    virtual ~CityTourismData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
    GameCore::EraTypes m_era;  // offset 0xc
};
}
#endif // XP2 scaffold
