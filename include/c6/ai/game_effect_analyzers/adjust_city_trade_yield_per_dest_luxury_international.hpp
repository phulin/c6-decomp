#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational
namespace GameCore::AI {
class AdjustCityTradeYieldPerDestLuxuryInternational : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d81d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d8300
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityTradeYieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData
namespace GameCore::AI {
struct AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0340
    CityTradeYieldChangeData();
    // XP2 declaration 0x20e2370
    virtual ~CityTradeYieldChangeData();  // virtual slot 0
    GameCore::YieldTypes m_YieldType;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
