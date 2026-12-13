#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::ExploreMapEffect
namespace GameCore::AI {
class ExploreMapEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1b90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1ba0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold
