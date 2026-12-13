#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityRangeStrikeEffect
namespace GameCore::AI {
class AdjustCityRangeStrikeEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c20f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c21e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityRangeStrikeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData
namespace GameCore::AI {
struct AdjustCityRangeStrikeEffect::CityRangeStrikeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dde70
    CityRangeStrikeData();
    // XP2 declaration 0x20e1130
    virtual ~CityRangeStrikeData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
};
}
#endif // XP2 scaffold
