#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAccumulationEffect
namespace GameCore::AI {
class AdjustCityExtraAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0830
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityAccumulationData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData
namespace GameCore::AI {
struct AdjustCityExtraAccumulationEffect::CityAccumulationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddc40
    CityAccumulationData();
    // XP2 declaration 0x20e0f10
    virtual ~CityAccumulationData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
