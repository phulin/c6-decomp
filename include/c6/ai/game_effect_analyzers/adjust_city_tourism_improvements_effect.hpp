#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismImprovementsEffect
namespace GameCore::AI {
class AdjustCityTourismImprovementsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c2bc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c2cb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTourismImprovementData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData
namespace GameCore::AI {
struct AdjustCityTourismImprovementsEffect::CityTourismImprovementData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de130
    CityTourismImprovementData();
    // XP2 declaration 0x20e11d0
    virtual ~CityTourismImprovementData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
