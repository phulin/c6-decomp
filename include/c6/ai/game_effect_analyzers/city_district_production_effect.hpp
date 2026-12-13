#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CityDistrictProductionEffect
namespace GameCore::AI {
class CityDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bd1c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bd310
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityDistrictProductionEffect::DistrictProductionData
namespace GameCore::AI {
struct CityDistrictProductionEffect::DistrictProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd2e0
    DistrictProductionData();
    // XP2 declaration 0x20e0c20
    virtual ~DistrictProductionData();  // virtual slot 0
    GameCore::FixedPoint m_multiplier;  // offset 0x8
};
}
#endif // XP2 scaffold
