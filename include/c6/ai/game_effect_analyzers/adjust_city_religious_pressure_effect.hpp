#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityReligiousPressureEffect
namespace GameCore::AI {
class AdjustCityReligiousPressureEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c2280
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c23c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityReligionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData
namespace GameCore::AI {
struct AdjustCityReligiousPressureEffect::CityReligionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dde90
    CityReligionData();
    // XP2 declaration 0x20e1150
    virtual ~CityReligionData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
