#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAirDefenseEffect
namespace GameCore::AI {
class AdjustCityAirDefenseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bf170
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bf2b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AirDefenseData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData
namespace GameCore::AI {
struct AdjustCityAirDefenseEffect::AirDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd9d0
    AirDefenseData();
    // XP2 declaration 0x20e0dd0
    virtual ~AirDefenseData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
