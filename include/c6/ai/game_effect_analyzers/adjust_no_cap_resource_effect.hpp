#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustNoCapResourceEffect
namespace GameCore::AI {
class AdjustNoCapResourceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9970
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold
