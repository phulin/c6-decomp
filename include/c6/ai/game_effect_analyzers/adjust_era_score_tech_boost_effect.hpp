#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreTechBoostEffect
namespace GameCore::AI {
class AdjustEraScoreTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d3f30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EraScoreData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData
namespace GameCore::AI {
struct AdjustEraScoreTechBoostEffect::EraScoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfde0
    EraScoreData();
    // XP2 declaration 0x20e2000
    virtual ~EraScoreData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
