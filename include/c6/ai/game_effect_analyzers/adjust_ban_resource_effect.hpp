#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBanResourceEffect
namespace GameCore::AI {
class AdjustBanResourceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20e0c10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c3af0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold
