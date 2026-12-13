#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismEffect
namespace GameCore::AI {
class AdjustCityTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c28a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c2a80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTourismData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismEffect::CityTourismData
namespace GameCore::AI {
struct AdjustCityTourismEffect::CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddf20
    CityTourismData();
    // XP2 declaration 0x20e11b0
    virtual ~CityTourismData();  // virtual slot 0
    GameCore::FixedPoint m_multiplier;  // offset 0x8
    GameCore::ImprovementTypes m_improvement;  // offset 0xc
    GameCore::GreatWorkObjectTypes m_greatWorkType;  // offset 0x10
    bool m_effectsWonders;  // offset 0x14
};
}
#endif // XP2 scaffold
