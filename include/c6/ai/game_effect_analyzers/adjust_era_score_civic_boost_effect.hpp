#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreCivicBoostEffect
namespace GameCore::AI {
class AdjustEraScoreCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d3d30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d3e20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EraScoreData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData
namespace GameCore::AI {
struct AdjustEraScoreCivicBoostEffect::EraScoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfdc0
    EraScoreData();
    // XP2 declaration 0x20e1fe0
    virtual ~EraScoreData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
