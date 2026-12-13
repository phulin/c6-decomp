#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational
namespace GameCore::AI {
class AdjustCityTradeYieldPerDestStrategicInternational : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d83d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d8500
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTradeYieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData
namespace GameCore::AI {
struct AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0610
    CityTradeYieldChangeData();
    // XP2 declaration 0x20e2830
    virtual ~CityTradeYieldChangeData();  // virtual slot 0
    GameCore::YieldTypes m_YieldType;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
