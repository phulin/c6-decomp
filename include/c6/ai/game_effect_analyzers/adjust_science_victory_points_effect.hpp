#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustScienceVictoryPointsEffect
namespace GameCore::AI {
class AdjustScienceVictoryPointsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6f70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d7060
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ScienceVictoryData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData
namespace GameCore::AI {
struct AdjustScienceVictoryPointsEffect::ScienceVictoryData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e02a0
    ScienceVictoryData();
    // XP2 declaration 0x20e22c0
    virtual ~ScienceVictoryData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
