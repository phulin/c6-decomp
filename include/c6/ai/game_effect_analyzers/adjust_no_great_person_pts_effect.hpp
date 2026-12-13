#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustNoGreatPersonPtsEffect
namespace GameCore::AI {
class AdjustNoGreatPersonPtsEffect : public GameCore::AI::GameEffectAnalysis {
private:
    struct GreatPersonData;
public:
    // XP2 declaration 0x20c9cf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9d00
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold
