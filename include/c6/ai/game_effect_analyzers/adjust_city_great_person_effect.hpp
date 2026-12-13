#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGreatPersonEffect
namespace GameCore::AI {
class AdjustCityGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0de0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0f30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GreatPersonData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData
namespace GameCore::AI {
struct AdjustCityGreatPersonEffect::GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddca0
    GreatPersonData();
    // XP2 declaration 0x20e0f70
    virtual ~GreatPersonData();  // virtual slot 0
    GameCore::FixedPoint m_percentIncrease;  // offset 0x8
};
}
#endif // XP2 scaffold
