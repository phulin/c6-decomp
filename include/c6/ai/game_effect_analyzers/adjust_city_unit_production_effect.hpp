#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitProductionEffect
namespace GameCore::AI {
class AdjustCityUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bf380
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bf540
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityUnitsData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData
namespace GameCore::AI {
struct AdjustCityUnitProductionEffect::CityUnitsData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddaf0
    CityUnitsData();
    // XP2 declaration 0x20e0df0
    virtual ~CityUnitsData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
    GameCore::EraTypes m_startEra;  // offset 0xc
    GameCore::EraTypes m_endEra;  // offset 0x10
};
}
#endif // XP2 scaffold
