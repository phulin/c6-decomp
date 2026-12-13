#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAttacksEffect
namespace GameCore::AI {
class AdjustCityAttacksEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bfc60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bfd50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityAttacksData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAttacksEffect::CityAttacksData
namespace GameCore::AI {
struct AdjustCityAttacksEffect::CityAttacksData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddb80
    CityAttacksData();
    // XP2 declaration 0x20e0e70
    virtual ~CityAttacksData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
